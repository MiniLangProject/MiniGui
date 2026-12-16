/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_rtf_history.h"
#include "minigui_rtf.h"
#include <string.h>

typedef struct {
    GtkTextTag *tag;
    MgRtfRange range;
} SavedTag;

struct MgRtfSpan {
    char *text;
    GArray *tags;
    GArray *pictures;
    gsize bytes, picture_bytes;
    int length;
};

static gboolean ordered_range(const GtkTextIter *start, const GtkTextIter *end)
{
    return start && end && gtk_text_iter_get_buffer(start) == gtk_text_iter_get_buffer(end) &&
        gtk_text_iter_compare(start, end) <= 0;
}

/* Bound the allocation before asking GTK to copy any text. GTK line indices
   are measured in UTF-8 bytes, including line endings and object markers. */
static gboolean fits_text(const GtkTextIter *start, const GtkTextIter *end, gsize budget)
{
    GtkTextIter cursor = *start;
    int finish_line = gtk_text_iter_get_line(end);
    for (int line = gtk_text_iter_get_line(start); line < finish_line; line++) {
        int bytes = gtk_text_iter_get_bytes_in_line(&cursor) - gtk_text_iter_get_line_index(&cursor);
        if ((gsize)bytes > budget) return FALSE;
        budget -= bytes;
        gtk_text_iter_forward_line(&cursor);
    }
    return (gsize)(gtk_text_iter_get_line_index(end) - gtk_text_iter_get_line_index(&cursor)) <= budget;
}

static gboolean capture_pictures(MgRtfSpan *span, const GtkTextIter *start, gsize budget)
{
    const char *from = span->text;
    GtkTextIter iter = *start;
    for (const char *marker = strstr(from, MG_RTF_OBJECT_MARKER); marker;
         marker = strstr(from + sizeof(MG_RTF_OBJECT_MARKER) - 1, MG_RTF_OBJECT_MARKER)) {
        gtk_text_iter_forward_chars(&iter, g_utf8_pointer_to_offset(from, marker));
        if (gtk_text_iter_get_child_anchor(&iter)) return FALSE;
        GdkPixbuf *pixbuf = gtk_text_iter_get_pixbuf(&iter);
        if (pixbuf) {
            gsize bytes = mg_rtf_picture_bytes(pixbuf) + sizeof(MgRtfPicture);
            if (!span->pictures) bytes += sizeof(GArray);
            if (bytes > budget - span->picture_bytes) return FALSE;
            if (!span->pictures) {
                span->pictures = g_array_new(FALSE, FALSE, sizeof(MgRtfPicture));
                g_array_set_clear_func(span->pictures, mg_rtf_picture_clear);
            }
            MgRtfPicture picture = {marker - span->text, g_object_ref(pixbuf)};
            g_array_append_val(span->pictures, picture);
            span->picture_bytes += bytes;
        }
        from = marker;
    }
    return TRUE;
}

static void release_saved_tag(gpointer data)
{
    SavedTag *saved = data;
    g_object_unref(saved->tag);
}

static void save_tag(GArray *tags, GtkTextTag *tag, int start, int end)
{
    if (start >= end) return;
    SavedTag entry = { g_object_ref(tag), {start, end} };
    g_array_append_val(tags, entry);
}

static gint compare_tags(gconstpointer a, gconstpointer b)
{
    const SavedTag *first = a, *second = b;
    int order = gtk_text_tag_get_priority(first->tag) - gtk_text_tag_get_priority(second->tag);
    return order ? order : first->range.start - second->range.start;
}

static gboolean track_tags(GHashTable *open, GArray *saved, GSList *tags, int offset, gsize limit)
{
    gboolean valid = TRUE;
    for (GSList *link = tags; link; link = link->next) {
        if ((gsize)saved->len + g_hash_table_size(open) >= limit) {
            valid = FALSE;
            break;
        }
        g_hash_table_insert(open, link->data, GINT_TO_POINTER(offset + 1));
    }
    g_slist_free(tags);
    return valid;
}

/* Each toggle only visits the tags changing at that boundary. Remaining
   active tags are closed at the end of the captured range. */
static gboolean capture_tags(GArray *saved, const GtkTextIter *start, const GtkTextIter *end,
                             int length, gsize limit)
{
    if (length == 0) return TRUE;
    GHashTable *open = g_hash_table_new(g_direct_hash, g_direct_equal);
    gboolean valid = track_tags(open, saved, gtk_text_iter_get_tags(start), 0, limit);
    int origin = gtk_text_iter_get_offset(start);
    GtkTextIter iter = *start;
    while (valid && gtk_text_iter_forward_to_tag_toggle(&iter, NULL) && gtk_text_iter_compare(&iter, end) < 0) {
        int offset = gtk_text_iter_get_offset(&iter) - origin;
        GSList *ending = gtk_text_iter_get_toggled_tags(&iter, FALSE);
        for (GSList *link = ending; link; link = link->next) {
            int position = GPOINTER_TO_INT(g_hash_table_lookup(open, link->data));
            if (position) {
                save_tag(saved, link->data, position - 1, offset);
                g_hash_table_remove(open, link->data);
            }
        }
        g_slist_free(ending);
        valid = track_tags(open, saved, gtk_text_iter_get_toggled_tags(&iter, TRUE), offset, limit);
    }
    if (valid) {
        GHashTableIter tags;
        gpointer tag, position;
        g_hash_table_iter_init(&tags, open);
        while (g_hash_table_iter_next(&tags, &tag, &position))
            save_tag(saved, tag, GPOINTER_TO_INT(position) - 1, length);
        g_array_sort(saved, compare_tags);
    }
    g_hash_table_unref(open);
    return valid;
}

MgRtfSpan *mg_rtf_span_capture(const GtkTextIter *start, const GtkTextIter *end, gsize budget)
{
    gsize overhead = sizeof(MgRtfSpan) + sizeof(GArray) + 1;
    if (budget < overhead || !ordered_range(start, end)) return NULL;
    int length = gtk_text_iter_get_offset(end) - gtk_text_iter_get_offset(start);
    gsize text_budget = MIN(budget - overhead, (gsize)G_MAXINT);
    if ((gsize)length > text_budget ||
        ((gsize)length > text_budget / 4 && !fits_text(start, end, text_budget)))
        return NULL;
    char *text = gtk_text_iter_get_slice(start, end);
    gsize bytes = strlen(text);
    if (bytes > text_budget) {
        g_free(text);
        return NULL;
    }
    MgRtfSpan *span = g_new(MgRtfSpan, 1);
    *span = (MgRtfSpan){.text = text, .tags = g_array_new(FALSE, FALSE, sizeof(SavedTag)),
                        .bytes = bytes, .length = length};
    g_array_set_clear_func(span->tags, release_saved_tag);
    gsize remaining = budget - overhead - bytes;
    if (!capture_pictures(span, start, remaining) ||
        !capture_tags(span->tags, start, end, length, (remaining - span->picture_bytes) / sizeof(SavedTag))) {
        mg_rtf_span_free(span);
        return NULL;
    }
    return span;
}

gsize mg_rtf_span_size(const MgRtfSpan *span)
{
    return span ? sizeof(*span) + sizeof(GArray) + span->bytes + 1 + span->picture_bytes +
        (gsize)span->tags->len * sizeof(SavedTag) : 0;
}

int mg_rtf_span_length(const MgRtfSpan *span)
{
    return span ? span->length : 0;
}

void mg_rtf_span_insert(GtkTextBuffer *buffer, int offset, const MgRtfSpan *span)
{
    if (!span || span->length == 0 || !buffer || offset < 0) return;
    int before = gtk_text_buffer_get_char_count(buffer);
    if (offset > before || span->length > G_MAXINT - before) return;
    GtkTextIter start, end;
    gtk_text_buffer_get_iter_at_offset(buffer, &end, offset);
    mg_rtf_insert_payload(buffer, &end, span->text, span->bytes, span->pictures);
    int inserted = MIN(span->length, gtk_text_buffer_get_char_count(buffer) - before);
    if (inserted <= 0) return;
    gtk_text_buffer_get_iter_at_offset(buffer, &start, offset);
    gtk_text_buffer_get_iter_at_offset(buffer, &end, offset + inserted);
    gtk_text_buffer_remove_all_tags(buffer, &start, &end);
    for (guint i = 0; i < span->tags->len; i++) {
        const SavedTag *saved = &g_array_index(span->tags, SavedTag, i);
        if (saved->range.start >= inserted) continue;
        gtk_text_buffer_get_iter_at_offset(buffer, &start, offset + saved->range.start);
        gtk_text_buffer_get_iter_at_offset(buffer, &end, offset + MIN(saved->range.end, inserted));
        gtk_text_buffer_apply_tag(buffer, saved->tag, &start, &end);
    }
}

void mg_rtf_span_free(MgRtfSpan *span)
{
    if (!span) return;
    g_array_unref(span->tags);
    g_clear_pointer(&span->pictures, g_array_unref);
    g_free(span->text);
    g_free(span);
}

GArray *mg_rtf_tag_changes(GtkTextTag *tag, const GtkTextIter *start, const GtkTextIter *end,
                         gboolean applying, gsize budget)
{
    if (!tag || budget < sizeof(GArray) || !ordered_range(start, end)) return NULL;
    GArray *changes = g_array_new(FALSE, FALSE, sizeof(MgRtfRange));
    gsize limit = (budget - sizeof(GArray)) / sizeof(MgRtfRange);
    GtkTextIter at = *start;
    gboolean present = gtk_text_iter_has_tag(&at, tag);
    while (gtk_text_iter_compare(&at, end) < 0) {
        GtkTextIter next = at;
        if (!gtk_text_iter_forward_to_tag_toggle(&next, tag) || gtk_text_iter_compare(&next, end) > 0) next = *end;
        if (applying != present) {
            if (changes->len >= limit) {
                g_array_unref(changes);
                return NULL;
            }
            MgRtfRange range = {gtk_text_iter_get_offset(&at), gtk_text_iter_get_offset(&next)};
            g_array_append_val(changes, range);
        }
        at = next;
        present = !present;
    }
    return changes;
}
