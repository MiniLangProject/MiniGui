/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_rtf_history.h"

#define HISTORY_BYTES (32U * 1024U * 1024U)
enum { HISTORY_STEPS = 100, MAX_PENDING_SIGNALS = 64 };

typedef enum { INSERT, DELETE, APPLY_TAG, REMOVE_TAG, TERMINAL_TAG } EditKind;

typedef struct { int cursor, anchor; } Selection;

typedef struct {
    EditKind kind;
    int offset;
    MgRtfSpan *span;
    GtkTextTag *tag;
    GtkTextTag *previous_tag;
    GArray *ranges;
    gsize bytes;
} Edit;

typedef struct {
    Selection before, after;
    GPtrArray *edits;
    gsize bytes;
} Step;

typedef struct _MgRtfHistory MgRtfHistory;
typedef GObjectClass MgRtfHistoryClass;

typedef struct {
    MgRtfHistory *history;
    Selection before;
    Edit *edit;
    int offset;
    gsize bytes;
    gboolean lost;
} PendingEdit;

struct _MgRtfHistory {
    GObject parent;
    GtkTextBuffer *buffer; /* GtkSourceBuffer owns the manager. */
    GQueue undo, redo;
    Step *step;
    GHashTable *pending;
    gsize bytes, pending_bytes;
    unsigned group_depth, ignored_depth;
    gboolean replaying, group_lost;
};

static void history_interface_init(GtkSourceUndoManagerIface *iface);
G_DEFINE_TYPE_WITH_CODE(MgRtfHistory, mg_rtf_history, G_TYPE_OBJECT,
    G_IMPLEMENT_INTERFACE(GTK_SOURCE_TYPE_UNDO_MANAGER, history_interface_init))

static const char terminal_key[] = "minigui-rtf-terminal";

static void free_edit(gpointer data)
{
    Edit *edit = data;
    if (!edit) return;
    if (edit->span) mg_rtf_span_free(edit->span);
    g_clear_object(&edit->tag);
    g_clear_object(&edit->previous_tag);
    g_clear_pointer(&edit->ranges, g_array_unref);
    g_free(edit);
}

static void free_pending(gpointer data)
{
    PendingEdit *pending = data;
    if (!pending) return;
    if (pending->history) pending->history->pending_bytes -= pending->bytes;
    free_edit(pending->edit);
    g_free(pending);
}

static void free_step(Step *step)
{
    if (!step) return;
    g_ptr_array_unref(step->edits);
    g_free(step);
}

static Selection selection(GtkTextBuffer *buffer)
{
    GtkTextIter cursor, anchor;
    gtk_text_buffer_get_iter_at_mark(buffer, &cursor, gtk_text_buffer_get_insert(buffer));
    gtk_text_buffer_get_iter_at_mark(buffer, &anchor, gtk_text_buffer_get_selection_bound(buffer));
    return (Selection){ gtk_text_iter_get_offset(&cursor), gtk_text_iter_get_offset(&anchor) };
}

static void restore_selection(GtkTextBuffer *buffer, Selection value)
{
    GtkTextIter cursor, anchor;
    gtk_text_buffer_get_iter_at_offset(buffer, &cursor, value.cursor);
    gtk_text_buffer_get_iter_at_offset(buffer, &anchor, value.anchor);
    gtk_text_buffer_select_range(buffer, &cursor, &anchor);
}

static void clear_stack(MgRtfHistory *h, GQueue *queue)
{
    Step *step;
    while ((step = g_queue_pop_head(queue))) {
        h->bytes -= step->bytes;
        free_step(step);
    }
}

static void notify_history(MgRtfHistory *h, gboolean had_undo, gboolean had_redo)
{
    GtkSourceUndoManager *manager = GTK_SOURCE_UNDO_MANAGER(h);
    if (had_undo != !g_queue_is_empty(&h->undo)) gtk_source_undo_manager_can_undo_changed(manager);
    if (had_redo != !g_queue_is_empty(&h->redo)) gtk_source_undo_manager_can_redo_changed(manager);
}

static void lose_history(MgRtfHistory *h)
{
    gboolean had_undo = !g_queue_is_empty(&h->undo);
    gboolean had_redo = !g_queue_is_empty(&h->redo);
    clear_stack(h, &h->undo);
    clear_stack(h, &h->redo);
    g_clear_pointer(&h->step, free_step);
    g_hash_table_remove_all(h->pending);
    h->group_lost = h->group_depth != 0;
    notify_history(h, had_undo, had_redo);
}

static gboolean recording(MgRtfHistory *h)
{
    return !h->replaying && !h->ignored_depth && !h->group_lost;
}

static void start_step(MgRtfHistory *h, Selection before)
{
    h->step = g_new0(Step, 1);
    h->step->before = before;
    h->step->edits = g_ptr_array_new_with_free_func(free_edit);
    h->step->bytes = sizeof(*h->step);
}

static gsize step_budget(MgRtfHistory *h)
{
    gsize used = h->pending_bytes + (h->step ? h->step->bytes : sizeof(Step));
    return used < HISTORY_BYTES ? HISTORY_BYTES - used : 0;
}

static void finish_step(MgRtfHistory *h, GtkTextBuffer *buffer)
{
    Step *step = g_steal_pointer(&h->step);
    if (!step) return;
    if (!step->edits->len) {
        free_step(step);
        return;
    }
    gboolean had_undo = !g_queue_is_empty(&h->undo);
    gboolean had_redo = !g_queue_is_empty(&h->redo);
    clear_stack(h, &h->redo);
    step->after = selection(buffer);
    g_queue_push_tail(&h->undo, step);
    h->bytes += step->bytes;
    while (h->bytes > HISTORY_BYTES || h->undo.length > HISTORY_STEPS) {
        Step *oldest = g_queue_pop_head(&h->undo);
        h->bytes -= oldest->bytes;
        free_step(oldest);
    }
    notify_history(h, had_undo, had_redo);
}

static void record_edit(MgRtfHistory *h, GtkTextBuffer *buffer, PendingEdit *pending)
{
    if (!recording(h)) return;
    if (!pending || pending->lost) {
        lose_history(h);
        return;
    }
    Edit *edit = pending->edit;
    if (!edit) return;
    if (edit->bytes > step_budget(h)) {
        lose_history(h);
        return;
    }
    if (!h->step) start_step(h, pending->before);
    h->step->bytes += edit->bytes;
    g_ptr_array_add(h->step->edits, g_steal_pointer(&pending->edit));
    if (!h->group_depth) finish_step(h, buffer);
}

static MgRtfHistory *buffer_history(GtkTextBuffer *buffer)
{
    if (!GTK_SOURCE_IS_BUFFER(buffer)) return NULL;
    GtkSourceUndoManager *manager = gtk_source_buffer_get_undo_manager(GTK_SOURCE_BUFFER(buffer));
    if (!manager || !G_TYPE_CHECK_INSTANCE_TYPE(manager, mg_rtf_history_get_type())) return NULL;
    return (MgRtfHistory *)manager;
}

gboolean mg_rtf_history_accepts_paragraph_edits(GtkTextBuffer *buffer)
{
    MgRtfHistory *history = buffer_history(buffer);
    return history && !history->replaying && !history->ignored_depth;
}

GtkTextTag *mg_rtf_terminal_tag(GtkTextBuffer *buffer)
{
    return g_object_get_data(G_OBJECT(buffer), terminal_key);
}

static void store_terminal_tag(GtkTextBuffer *buffer, GtkTextTag *tag)
{
    g_object_set_data_full(G_OBJECT(buffer), terminal_key, tag ? g_object_ref(tag) : NULL, g_object_unref);
}

void mg_rtf_set_terminal_tag(GtkTextBuffer *buffer, GtkTextTag *tag)
{
    GtkTextTag *previous = mg_rtf_terminal_tag(buffer);
    if (previous == tag) return;
    MgRtfHistory *history = buffer_history(buffer);
    PendingEdit pending = {0};
    if (history && recording(history)) {
        pending.before = history->step ? history->step->before : selection(buffer);
        pending.edit = g_new0(Edit, 1);
        *pending.edit = (Edit){ .kind = TERMINAL_TAG, .tag = tag ? g_object_ref(tag) : NULL,
            .previous_tag = previous ? g_object_ref(previous) : NULL, .bytes = sizeof(Edit) + sizeof(gpointer) };
    }
    store_terminal_tag(buffer, tag);
    if (pending.edit) {
        record_edit(history, buffer, &pending);
        free_edit(pending.edit);
    }
}

static PendingEdit *prepare_edit(MgRtfHistory *h, GtkTextBuffer *buffer)
{
    if (!recording(h)) return NULL;
    const GSignalInvocationHint *hint = g_signal_get_invocation_hint(buffer);
    if (!hint) return NULL;
    g_hash_table_remove(h->pending, hint);
    // GTK can stop an emission before its after handler and issue a nested
    // edit instead (for example when maxLength truncates insert-text).
    if (g_hash_table_size(h->pending) >= MAX_PENDING_SIGNALS)
        g_hash_table_remove_all(h->pending);
    PendingEdit *pending = g_new0(PendingEdit, 1);
    pending->history = h;
    pending->before = h->step ? h->step->before : selection(buffer);
    g_hash_table_insert(h->pending, (gpointer)hint, pending);
    return pending;
}

static PendingEdit *take_pending(MgRtfHistory *h, GtkTextBuffer *buffer)
{
    gpointer value;
    const GSignalInvocationHint *hint = g_signal_get_invocation_hint(buffer);
    if (!g_hash_table_steal_extended(h->pending, hint, NULL, &value)) return NULL;
    PendingEdit *pending = value;
    h->pending_bytes -= pending->bytes;
    pending->history = NULL;
    return pending;
}

static void charge_pending(PendingEdit *pending, Edit *edit)
{
    pending->edit = edit;
    pending->bytes = edit->bytes;
    if (pending->history) pending->history->pending_bytes += pending->bytes;
}

static void remember_insert(GtkTextBuffer *buffer, GtkTextIter *where, MgRtfHistory *h)
{
    PendingEdit *pending = prepare_edit(h, buffer);
    if (pending) pending->offset = gtk_text_iter_get_offset(where);
}

static void before_insert(GtkTextBuffer *buffer, GtkTextIter *where, const char *text, int length, MgRtfHistory *h)
{
    remember_insert(buffer, where, h);
}

static void before_picture(GtkTextBuffer *buffer, GtkTextIter *where, GdkPixbuf *pixbuf, MgRtfHistory *h)
{
    remember_insert(buffer, where, h);
}

static void capture_text(MgRtfHistory *h, PendingEdit *pending, EditKind kind,
                         const GtkTextIter *start, const GtkTextIter *end)
{
    if (gtk_text_iter_equal(start, end)) return;
    gsize base = sizeof(Edit) + sizeof(gpointer);
    gsize budget = step_budget(h);
    MgRtfSpan *span = budget > base ? mg_rtf_span_capture(start, end, budget - base) : NULL;
    if (!span) {
        pending->lost = TRUE;
        return;
    }
    Edit *edit = g_new0(Edit, 1);
    *edit = (Edit){ .kind = kind, .offset = gtk_text_iter_get_offset(start),
        .span = span, .bytes = base + mg_rtf_span_size(span) };
    charge_pending(pending, edit);
}

static void finish_insert(GtkTextBuffer *buffer, GtkTextIter *end, int characters, MgRtfHistory *h)
{
    PendingEdit *pending = take_pending(h, buffer);
    if (pending && recording(h)) {
        int start_offset = gtk_text_iter_get_offset(end) - characters;
        if (start_offset != pending->offset) {
            pending->lost = TRUE;
        } else {
            GtkTextIter start;
            gtk_text_buffer_get_iter_at_offset(buffer, &start, start_offset);
            capture_text(h, pending, INSERT, &start, end);
        }
    }
    record_edit(h, buffer, pending);
    free_pending(pending);
}

static void after_insert(GtkTextBuffer *buffer, GtkTextIter *end, const char *text, int length, MgRtfHistory *h)
{
    finish_insert(buffer, end, g_utf8_strlen(text, length), h);
}

static void after_picture(GtkTextBuffer *buffer, GtkTextIter *end, GdkPixbuf *pixbuf, MgRtfHistory *h)
{
    finish_insert(buffer, end, 1, h);
}

static void before_delete(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end, MgRtfHistory *h)
{
    PendingEdit *pending = prepare_edit(h, buffer);
    if (pending) capture_text(h, pending, DELETE, start, end);
}

static void after_delete(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end, MgRtfHistory *h)
{
    PendingEdit *pending = take_pending(h, buffer);
    record_edit(h, buffer, pending);
    free_pending(pending);
}

static void before_tag(GtkTextBuffer *buffer, GtkTextTag *tag, const GtkTextIter *start,
                       const GtkTextIter *end, MgRtfHistory *h, gboolean apply)
{
    PendingEdit *pending = prepare_edit(h, buffer);
    if (!pending) return;
    gsize base = sizeof(Edit) + sizeof(GArray) + sizeof(gpointer);
    gsize budget = step_budget(h);
    GArray *ranges = budget > base ? mg_rtf_tag_changes(tag, start, end, apply, budget - base) : NULL;
    if (!ranges) {
        pending->lost = TRUE;
        return;
    }
    if (!ranges->len) {
        g_array_unref(ranges);
        return;
    }
    Edit *edit = g_new0(Edit, 1);
    *edit = (Edit){ .kind = apply ? APPLY_TAG : REMOVE_TAG, .tag = g_object_ref(tag),
        .ranges = ranges, .bytes = base + ranges->len * sizeof(MgRtfRange) };
    charge_pending(pending, edit);
}

static void before_apply(GtkTextBuffer *buffer, GtkTextTag *tag, GtkTextIter *start,
                         GtkTextIter *end, MgRtfHistory *h)
{
    before_tag(buffer, tag, start, end, h, TRUE);
}

static void before_remove(GtkTextBuffer *buffer, GtkTextTag *tag, GtkTextIter *start,
                          GtkTextIter *end, MgRtfHistory *h)
{
    before_tag(buffer, tag, start, end, h, FALSE);
}

static void after_tag(GtkTextBuffer *buffer, GtkTextTag *tag, GtkTextIter *start,
                      GtkTextIter *end, MgRtfHistory *h)
{
    PendingEdit *pending = take_pending(h, buffer);
    record_edit(h, buffer, pending);
    free_pending(pending);
}

static void begin_group(GtkTextBuffer *buffer, MgRtfHistory *h)
{
    if (h->replaying) return;
    if (h->group_depth++ == 0) {
        g_hash_table_remove_all(h->pending);
        if (recording(h)) start_step(h, selection(buffer));
    }
}

static void end_group(GtkTextBuffer *buffer, MgRtfHistory *h)
{
    if (h->replaying || !h->group_depth) return;
    if (--h->group_depth == 0) {
        g_hash_table_remove_all(h->pending);
        finish_step(h, buffer);
        h->group_lost = FALSE;
    }
}

static void unsupported_insert(GtkTextBuffer *buffer, GtkTextIter *where, gpointer object, MgRtfHistory *h)
{
    if (recording(h)) lose_history(h);
}

static void removed_tag(GtkTextTagTable *table, GtkTextTag *tag, MgRtfHistory *h)
{
    if (recording(h)) lose_history(h);
}

static void replay_edit(GtkTextBuffer *buffer, const Edit *edit, gboolean forward)
{
    if (edit->kind == TERMINAL_TAG) {
        store_terminal_tag(buffer, forward ? edit->tag : edit->previous_tag);
        return;
    }
    GtkTextIter start, end;
    if (edit->span) {
        if ((edit->kind == INSERT) == forward) {
            mg_rtf_span_insert(buffer, edit->offset, edit->span);
        } else {
            gtk_text_buffer_get_iter_at_offset(buffer, &start, edit->offset);
            gtk_text_buffer_get_iter_at_offset(buffer, &end, edit->offset + mg_rtf_span_length(edit->span));
            gtk_text_buffer_delete(buffer, &start, &end);
        }
        return;
    }
    gboolean apply = (edit->kind == APPLY_TAG) == forward;
    for (guint i = 0; i < edit->ranges->len; i++) {
        MgRtfRange range = g_array_index(edit->ranges, MgRtfRange, i);
        gtk_text_buffer_get_iter_at_offset(buffer, &start, range.start);
        gtk_text_buffer_get_iter_at_offset(buffer, &end, range.end);
        if (apply) gtk_text_buffer_apply_tag(buffer, edit->tag, &start, &end);
        else gtk_text_buffer_remove_tag(buffer, edit->tag, &start, &end);
    }
}

static void replay(MgRtfHistory *h, gboolean forward)
{
    if (!h->buffer || h->group_depth || !recording(h)) return;
    GQueue *from = forward ? &h->redo : &h->undo;
    GQueue *to = forward ? &h->undo : &h->redo;
    gboolean had_undo = !g_queue_is_empty(&h->undo);
    gboolean had_redo = !g_queue_is_empty(&h->redo);
    Step *step = g_queue_pop_tail(from);
    if (!step) return;
    GtkTextBuffer *buffer = g_object_ref(h->buffer);
    h->replaying = TRUE;
    gtk_text_buffer_begin_user_action(buffer);
    for (guint i = 0; i < step->edits->len; i++) {
        guint index = forward ? i : step->edits->len - i - 1;
        replay_edit(buffer, g_ptr_array_index(step->edits, index), forward);
    }
    restore_selection(buffer, forward ? step->after : step->before);
    gtk_text_buffer_end_user_action(buffer);
    h->replaying = FALSE;
    g_queue_push_tail(to, step);
    notify_history(h, had_undo, had_redo);
    g_object_unref(buffer);
}

static gboolean can_undo(GtkSourceUndoManager *manager)
{
    MgRtfHistory *h = (MgRtfHistory *)manager;
    return !g_queue_is_empty(&h->undo);
}

static gboolean can_redo(GtkSourceUndoManager *manager)
{
    MgRtfHistory *h = (MgRtfHistory *)manager;
    return !g_queue_is_empty(&h->redo);
}

static void undo(GtkSourceUndoManager *manager) { replay((MgRtfHistory *)manager, FALSE); }
static void redo(GtkSourceUndoManager *manager) { replay((MgRtfHistory *)manager, TRUE); }

static void begin_ignored(GtkSourceUndoManager *manager)
{
    MgRtfHistory *h = (MgRtfHistory *)manager;
    if (!h->ignored_depth++) lose_history(h);
}

static void end_ignored(GtkSourceUndoManager *manager)
{
    MgRtfHistory *h = (MgRtfHistory *)manager;
    if (h->ignored_depth) h->ignored_depth--;
}

static void history_interface_init(GtkSourceUndoManagerIface *iface)
{
    iface->can_undo = can_undo;
    iface->can_redo = can_redo;
    iface->undo = undo;
    iface->redo = redo;
    iface->begin_not_undoable_action = begin_ignored;
    iface->end_not_undoable_action = end_ignored;
}

static void mg_rtf_history_finalize(GObject *object)
{
    MgRtfHistory *h = (MgRtfHistory *)object;
    if (h->buffer) g_object_remove_weak_pointer(G_OBJECT(h->buffer), (gpointer *)&h->buffer);
    clear_stack(h, &h->undo);
    clear_stack(h, &h->redo);
    g_clear_pointer(&h->step, free_step);
    g_hash_table_unref(h->pending);
    G_OBJECT_CLASS(mg_rtf_history_parent_class)->finalize(object);
}

static void mg_rtf_history_init(MgRtfHistory *h)
{
    h->pending = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, free_pending);
}

static void mg_rtf_history_class_init(MgRtfHistoryClass *klass)
{
    G_OBJECT_CLASS(klass)->finalize = mg_rtf_history_finalize;
}

void mg_rtf_history_install(GtkSourceBuffer *source)
{
    MgRtfHistory *h = g_object_new(mg_rtf_history_get_type(), NULL);
    GtkTextBuffer *buffer = GTK_TEXT_BUFFER(source);
    h->buffer = buffer;
    g_object_add_weak_pointer(G_OBJECT(buffer), (gpointer *)&h->buffer);
    g_signal_connect_object(buffer, "begin-user-action", G_CALLBACK(begin_group), h, 0);
    g_signal_connect_object(buffer, "end-user-action", G_CALLBACK(end_group), h, G_CONNECT_AFTER);
    g_signal_connect_object(buffer, "insert-text", G_CALLBACK(before_insert), h, 0);
    g_signal_connect_object(buffer, "insert-text", G_CALLBACK(after_insert), h, G_CONNECT_AFTER);
    g_signal_connect_object(buffer, "delete-range", G_CALLBACK(before_delete), h, 0);
    g_signal_connect_object(buffer, "delete-range", G_CALLBACK(after_delete), h, G_CONNECT_AFTER);
    g_signal_connect_object(buffer, "apply-tag", G_CALLBACK(before_apply), h, 0);
    g_signal_connect_object(buffer, "apply-tag", G_CALLBACK(after_tag), h, G_CONNECT_AFTER);
    g_signal_connect_object(buffer, "remove-tag", G_CALLBACK(before_remove), h, 0);
    g_signal_connect_object(buffer, "remove-tag", G_CALLBACK(after_tag), h, G_CONNECT_AFTER);
    g_signal_connect_object(buffer, "insert-pixbuf", G_CALLBACK(before_picture), h, 0);
    g_signal_connect_object(buffer, "insert-pixbuf", G_CALLBACK(after_picture), h, G_CONNECT_AFTER);
    g_signal_connect_object(buffer, "insert-child-anchor", G_CALLBACK(unsupported_insert), h, G_CONNECT_AFTER);
    g_signal_connect_object(gtk_text_buffer_get_tag_table(buffer), "tag-removed", G_CALLBACK(removed_tag), h, 0);
    gtk_source_buffer_set_undo_manager(source, GTK_SOURCE_UNDO_MANAGER(h));
    g_object_unref(h);
}
