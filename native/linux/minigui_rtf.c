/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_rtf.h"
#include "minigui_rtf_history.h"
#include <stdbool.h>
#include <string.h>

static const char typing_key[] = "minigui-rtf-typing";
static const char loading_key[] = "minigui-rtf-loading";

static GtkTextBuffer *rich_buffer(Node *node)
{
    GtkTextView *view = mg_rtf_view(node);
    return view ? gtk_text_view_get_buffer(view) : NULL;
}

static void release_document(MgRtfDocument *document)
{
    if (document->text) g_string_free(document->text, TRUE);
    if (document->runs) g_array_unref(document->runs);
    if (document->pictures) g_array_unref(document->pictures);
    if (document->fonts) g_string_chunk_free(document->fonts);
}

static void selection_bounds(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end)
{
    if (gtk_text_buffer_get_selection_bounds(buffer, start, end)) return;
    gtk_text_buffer_get_iter_at_mark(buffer, start, gtk_text_buffer_get_insert(buffer));
    *end = *start;
}

static GdkRGBA tag_color(int rgb)
{
    return (GdkRGBA){ ((rgb >> 16) & 255) / 255.0, ((rgb >> 8) & 255) / 255.0, (rgb & 255) / 255.0, 1.0 };
}

static void set_character_style(GtkTextTag *tag, const MgRtfStyle *style, unsigned mask)
{
    if (style->font && *style->font) g_object_set(tag, "family", style->font, NULL);
    if (style->twips > 0) g_object_set(tag, "size-points", style->twips / 20.0, NULL);
    if (style->foreground >= 0) {
        GdkRGBA color = tag_color(style->foreground);
        g_object_set(tag, "foreground-rgba", &color, NULL);
    }
    if (style->background >= 0) {
        GdkRGBA color = tag_color(style->background);
        g_object_set(tag, "background-rgba", &color, NULL);
    }
    if (mask & MG_RTF_BOLD)
        g_object_set(tag, "weight", (style->effects & MG_RTF_BOLD) ? PANGO_WEIGHT_BOLD : PANGO_WEIGHT_NORMAL, NULL);
    if (mask & MG_RTF_ITALIC)
        g_object_set(tag, "style", (style->effects & MG_RTF_ITALIC) ? PANGO_STYLE_ITALIC : PANGO_STYLE_NORMAL, NULL);
    if (mask & MG_RTF_UNDERLINE)
        g_object_set(tag, "underline", (style->effects & MG_RTF_UNDERLINE) ? PANGO_UNDERLINE_SINGLE : PANGO_UNDERLINE_NONE, NULL);
    if (mask & MG_RTF_STRIKE)
        g_object_set(tag, "strikethrough", (style->effects & MG_RTF_STRIKE) != 0, NULL);
}

static int list_label_slot(GtkTextView *view, PangoLayout **measurement, int numbering,
                          const GtkTextIter *start, const MgRtfStyle *character)
{
    if (numbering <= 0) return 0;
    char label[32], prefix[40];
    if (numbering == 1) {
        g_strlcpy(prefix, "• ", sizeof(prefix));
    } else {
        mg_rtf_number_label(label, numbering, numbering == 2 ? 0 : 1);
        g_snprintf(prefix, sizeof(prefix), "%s) ", label);
    }
    GtkTextAttributes *attributes = gtk_text_view_get_default_attributes(view);
    if (start) gtk_text_iter_get_attributes(start, attributes);
    PangoFontDescription *font = NULL;
    if (character) {
        font = attributes->font ? pango_font_description_copy(attributes->font) : pango_font_description_new();
        if (character->font && *character->font) pango_font_description_set_family(font, character->font);
        if (character->twips > 0) pango_font_description_set_size(font, (int64_t)character->twips * PANGO_SCALE / 20);
        pango_font_description_set_weight(font, character->effects & MG_RTF_BOLD ? PANGO_WEIGHT_BOLD : PANGO_WEIGHT_NORMAL);
        pango_font_description_set_style(font, character->effects & MG_RTF_ITALIC ? PANGO_STYLE_ITALIC : PANGO_STYLE_NORMAL);
    }
    if (!*measurement) *measurement = gtk_widget_create_pango_layout(GTK_WIDGET(view), NULL);
    PangoLayout *layout = *measurement;
    if (strcmp(pango_layout_get_text(layout), prefix)) pango_layout_set_text(layout, prefix, -1);
    pango_layout_set_font_description(layout, font ? font : attributes->font);
    int width;
    pango_layout_get_pixel_size(layout, &width, NULL);
    if (font) pango_font_description_free(font);
    gtk_text_attributes_unref(attributes);
    return width;
}

static void store_twips(GtkTextTag *tag, const char *key, int value)
{
    int *exact = g_new(int, 1);
    *exact = value;
    g_object_set_data_full(G_OBJECT(tag), key, exact, g_free);
}

static void set_paragraph_style(GtkTextTag *tag, const MgRtfStyle *style, gboolean margins, int marker_slot)
{
    const GtkJustification alignments[] = { GTK_JUSTIFY_LEFT, GTK_JUSTIFY_LEFT, GTK_JUSTIFY_RIGHT,
        GTK_JUSTIFY_CENTER, GTK_JUSTIFY_FILL };
    if (style->alignment >= 1 && style->alignment <= 4)
        g_object_set(tag, "justification", alignments[style->alignment], NULL);
    if (margins) {
        int left = MAX(0, mg_rtf_pixels(style->left));
        int indent = mg_rtf_pixels(style->first);
        if (marker_slot > 0) {
            int marker = mg_rtf_list_marker_margin(style->left, style->first);
            indent = MAX(0, marker + marker_slot - left);
            if (style->alignment == 2) {
                // Reserve the first-line marker space on the left. A positive
                // Pango indent would shift right-aligned text off the right edge.
                left += indent;
                indent = 0;
            } else if (style->alignment == 3) {
                // Pango ignores paragraph indentation for centered text. Reserve the
                // marker width in the margin and keep the marker's offset from the text.
                int gap = left + indent - marker;
                left += gap;
                indent -= gap;
            }
        } else if (style->alignment == 2) {
            // GTK applies a positive first-line indent from the right edge.
            // Preserve the RTF indent in the tag without shifting that edge.
            indent = MIN(0, indent);
        }
        g_object_set(tag, "left-margin", left, "indent", indent, NULL);
        store_twips(tag, MG_RTF_LEFT_TWIPS, style->left);
        store_twips(tag, MG_RTF_FIRST_TWIPS, style->first);
    }
    if (style->after >= 0) {
        g_object_set(tag, "pixels-below-lines", mg_rtf_pixels(style->after), NULL);
        store_twips(tag, MG_RTF_AFTER_TWIPS, style->after);
    }
    if (style->numbering >= 0)
        g_object_set_data(G_OBJECT(tag), MG_RTF_NUMBERING, GINT_TO_POINTER(style->numbering + 1));
}

/* Imported runs never overlap. Identical runs can reuse a tag without changing
 * the priority of manual formatting elsewhere in the buffer. */
static GtkTextTag *import_tag(GtkTextView *view, GtkTextBuffer *buffer, PangoLayout **measurement, const MgRtfStyle *style)
{
    char *key = g_strdup_printf("minigui-rtf:%d,%d,%d,%u,%d,%d,%d,%d,%d,%d:%s",
        style->twips, style->foreground, style->background, style->effects, style->alignment, style->left,
        style->right, style->first, style->after, style->numbering, style->font ? style->font : "");
    GtkTextTag *tag = gtk_text_tag_table_lookup(gtk_text_buffer_get_tag_table(buffer), key);
    if (!tag) {
        tag = gtk_text_buffer_create_tag(buffer, key, NULL);
        set_character_style(tag, style, 15);
        set_paragraph_style(tag, style, TRUE, list_label_slot(view, measurement, style->numbering, NULL, style));
        g_object_set(tag, "right-margin", MAX(0, mg_rtf_pixels(style->right)), NULL);
        store_twips(tag, MG_RTF_RIGHT_TWIPS, style->right);
    }
    g_free(key);
    return tag;
}

static GtkTextTag *terminal_style_tag(GtkTextView *view, GtkTextBuffer *buffer, const MgRtfStyle *style)
{
    PangoLayout *measurement = NULL;
    GtkTextTag *tag = import_tag(view, buffer, &measurement, style);
    g_clear_object(&measurement);
    return tag;
}

static gboolean track_paragraphs(GtkTextBuffer *buffer)
{
    return mg_rtf_history_accepts_paragraph_edits(buffer) && !g_object_get_data(G_OBJECT(buffer), loading_key);
}

static void insert_at_tail(GtkTextBuffer *buffer, GtkTextIter *end, const char *text, int length, GtkTextView *view)
{
    if (!gtk_text_iter_is_end(end) || !track_paragraphs(buffer) || !length) return;
    GtkTextIter start = *end;
    gtk_text_iter_backward_chars(&start, g_utf8_strlen(text, length));
    gboolean empty_tail = gtk_text_iter_starts_line(end);
    GtkTextTag *terminal = mg_rtf_terminal_tag(buffer);
    if (terminal && gtk_text_iter_starts_line(&start)) {
        /* There was no character for the terminal tag until this insertion. */
        GtkTextTag *tag = terminal;
        if (length == 1 && text[0] == '\n' && GPOINTER_TO_INT(g_object_get_data(G_OBJECT(tag), MG_RTF_NUMBERING)) > 1) {
            MgRtfStyle style = mg_rtf_style_at(buffer, end);
            style.numbering = style.left = style.first = 0;
            tag = terminal_style_tag(view, buffer, &style);
            g_free((char *)style.font);
        }
        gtk_text_buffer_apply_tag(buffer, tag, &start, end);
        mg_rtf_set_terminal_tag(buffer, empty_tail ? tag : NULL);
        return;
    }

    GtkTextIter previous = start;
    if (gtk_text_iter_starts_line(&start) || !gtk_text_iter_backward_char(&previous)) return;
    GSList *tags = gtk_text_iter_get_tags(&previous);
    int numbering = 0;
    for (GSList *link = tags; link; link = link->next) {
        gpointer kind = g_object_get_data(G_OBJECT(link->data), MG_RTF_NUMBERING);
        if (kind) numbering = GPOINTER_TO_INT(kind) - 1;
    }
    MgRtfStyle continuation = {0};
    if (empty_tail) continuation = mg_rtf_style_at(buffer, &previous);
    if (numbering || continuation.numbering) {
        for (GSList *link = tags; link; link = link->next)
            gtk_text_buffer_apply_tag(buffer, link->data, &start, end);
    }
    if (continuation.numbering)
        mg_rtf_set_terminal_tag(buffer, terminal_style_tag(view, buffer, &continuation));
    g_free((char *)continuation.font);
    g_slist_free(tags);
}

static void delete_at_tail(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end, GtkTextView *view)
{
    if (!gtk_text_iter_is_end(end) || gtk_text_iter_equal(start, end) || !track_paragraphs(buffer)) return;
    GtkTextTag *tag = NULL;
    if (gtk_text_iter_starts_line(start)) {
        MgRtfStyle style = mg_rtf_style_at(buffer, start);
        if (style.numbering || style.left || style.right || style.first || style.after || style.alignment != 1)
            tag = terminal_style_tag(view, buffer, &style);
        g_free((char *)style.font);
    }
    mg_rtf_set_terminal_tag(buffer, tag);
}

static void apply_runs(GtkTextView *view, GtkTextBuffer *buffer, const MgRtfDocument *document, GtkTextIter position)
{
    const char *text = document->text->str;
    gsize previous = 0;
    PangoLayout *measurement = NULL;
    for (guint index = 0; index < document->runs->len; index++) {
        const MgRtfRun *run = &g_array_index(document->runs, MgRtfRun, index);
        gtk_text_iter_forward_chars(&position, g_utf8_strlen(text + previous, run->start - previous));
        GtkTextIter start = position;
        gtk_text_iter_forward_chars(&position, g_utf8_strlen(text + run->start, run->end - run->start));
        gtk_text_buffer_apply_tag(buffer, import_tag(view, buffer, &measurement, &run->style), &start, &position);
        previous = run->end;
    }
    g_clear_object(&measurement);
}

static void insert_document(Node *node, GtkTextBuffer *buffer, const MgRtfDocument *document, gboolean selected)
{
    GtkTextView *view = mg_rtf_view(node);
    GtkSourceBuffer *history = GTK_SOURCE_BUFFER(buffer);
    GtkTextIter start, end;
    if (selected) {
        selection_bounds(buffer, &start, &end);
        gtk_text_buffer_begin_user_action(buffer);
    } else {
        gtk_text_buffer_get_bounds(buffer, &start, &end);
        gtk_source_buffer_begin_not_undoable_action(history);
    }
    g_object_set_data(G_OBJECT(buffer), typing_key, NULL);
    int offset = gtk_text_iter_get_offset(&start);
    mg_rtf_change_begin(node);
    g_object_set_data(G_OBJECT(buffer), loading_key, GINT_TO_POINTER(1));
    if (gtk_text_iter_is_end(&end)) mg_rtf_set_terminal_tag(buffer, NULL);
    gtk_text_buffer_delete(buffer, &start, &end);
    mg_rtf_insert_payload(buffer, &start, document->text->str, document->text->len, document->pictures);
    gtk_text_buffer_get_iter_at_offset(buffer, &end, offset);
    gtk_text_buffer_remove_all_tags(buffer, &end, &start);
    apply_runs(view, buffer, document, end);
    if (!selected && document->has_terminal)
        mg_rtf_set_terminal_tag(buffer, terminal_style_tag(view, buffer, &document->terminal));
    g_object_set_data(G_OBJECT(buffer), loading_key, NULL);
    gtk_text_buffer_place_cursor(buffer, selected ? &start : &end);
    if (selected) gtk_text_buffer_end_user_action(buffer);
    else gtk_source_buffer_end_not_undoable_action(history);
    mg_rtf_change_end(node, buffer);
}

int mg_rtf_load(Node *node, const unsigned char *data, int size, bool selection)
{
    GtkTextBuffer *buffer = rich_buffer(node);
    if (!buffer || size < 0 || (unsigned)size > MG_RTF_MAX_BYTES) return 0;
    MgRtfStyle inherited = {0};
    if (selection) {
        GtkTextIter start, end;
        selection_bounds(buffer, &start, &end);
        if (gtk_text_iter_equal(&start, &end) && !gtk_text_iter_starts_line(&start))
            gtk_text_iter_backward_char(&start);
        inherited = mg_rtf_style_at(buffer, &start);
    }
    MgRtfDocument document = { 0 };
    gboolean valid = mg_rtf_parse(data, size, selection ? &inherited : NULL, &document);
    if (valid) insert_document(node, buffer, &document, selection);
    release_document(&document);
    g_free((char *)inherited.font);
    return valid;
}

int mg_rtf_save(Node *node, unsigned char *output, int capacity, bool selection)
{
    GtkTextBuffer *buffer = rich_buffer(node);
    if (!buffer || capacity < 0) return -1;
    GString *document = mg_rtf_export(buffer, selection);
    if (!document) return -1;
    int size = document->len;
    if (output && size <= capacity) memcpy(output, document->str, size);
    g_string_free(document, TRUE);
    return size;
}

int mg_rtf_selection(Node *node, void *positions, int write)
{
    GtkTextBuffer *buffer = rich_buffer(node);
    if (!buffer || !positions) return 0;
    int32_t offsets[2];
    GtkTextIter start, end;
    if (write) {
        memcpy(offsets, positions, sizeof(offsets));
        mg_rtf_iter_at_utf16(buffer, offsets[0], &start);
        mg_rtf_iter_at_utf16(buffer, offsets[1], &end);
        g_object_set_data(G_OBJECT(buffer), typing_key, NULL);
        gtk_text_buffer_select_range(buffer, &end, &start);
    } else {
        selection_bounds(buffer, &start, &end);
        GtkTextIter iter;
        gtk_text_buffer_get_start_iter(buffer, &iter);
        int32_t offset = 0;
        while (gtk_text_iter_compare(&iter, &start) < 0) {
            offset += gtk_text_iter_get_char(&iter) > 0xffff ? 2 : 1;
            gtk_text_iter_forward_char(&iter);
        }
        offsets[0] = offset;
        while (gtk_text_iter_compare(&iter, &end) < 0) {
            offset += gtk_text_iter_get_char(&iter) > 0xffff ? 2 : 1;
            gtk_text_iter_forward_char(&iter);
        }
        offsets[1] = offset;
        memcpy(positions, offsets, sizeof(offsets));
    }
    return 1;
}

typedef struct {
    GPtrArray *tags;
    int offset;
} TypingStyle;

static void release_typing(gpointer data)
{
    TypingStyle *typing = data;
    g_ptr_array_unref(typing->tags);
    g_free(typing);
}

static void apply_typing(GtkTextBuffer *buffer, GtkTextIter *end, const char *text, int length, gpointer unused)
{
    TypingStyle *typing = g_object_get_data(G_OBJECT(buffer), typing_key);
    if (!typing) return;
    GtkTextIter start = *end;
    gtk_text_iter_backward_chars(&start, g_utf8_strlen(text, length));
    if (gtk_text_iter_get_offset(&start) != typing->offset) {
        g_object_set_data(G_OBJECT(buffer), typing_key, NULL);
        return;
    }
    for (guint i = 0; i < typing->tags->len; i++)
        gtk_text_buffer_apply_tag(buffer, g_ptr_array_index(typing->tags, i), &start, end);
    typing->offset = gtk_text_iter_get_offset(end);
}

int mg_rtf_character(Node *node, const char *font, int twips, int foreground, int background, int mask, int effects)
{
    GtkTextBuffer *buffer = rich_buffer(node);
    if (!buffer || !font || twips > 65535) return 0;
    if (!*font && twips <= 0 && foreground < 0 && background < 0 && !(mask & 15)) return 1;
    GtkTextTag *tag = gtk_text_buffer_create_tag(buffer, NULL, NULL);
    MgRtfStyle style = { .font = font, .twips = twips, .foreground = foreground, .background = background,
        .effects = effects };
    set_character_style(tag, &style, mask);
    GtkTextIter start, end;
    selection_bounds(buffer, &start, &end);
    if (!gtk_text_iter_equal(&start, &end)) {
        gtk_text_buffer_begin_user_action(buffer);
        gtk_text_buffer_apply_tag(buffer, tag, &start, &end);
        gtk_text_buffer_end_user_action(buffer);
        return 1;
    }
    if (!g_object_get_data(G_OBJECT(buffer), "minigui-rtf-typing-hook")) {
        g_signal_connect_after(buffer, "insert-text", G_CALLBACK(apply_typing), NULL);
        g_object_set_data(G_OBJECT(buffer), "minigui-rtf-typing-hook", GINT_TO_POINTER(1));
    }
    int offset = gtk_text_iter_get_offset(&start);
    TypingStyle *typing = g_object_get_data(G_OBJECT(buffer), typing_key);
    if (!typing || typing->offset != offset) {
        typing = g_new0(TypingStyle, 1);
        typing->offset = offset;
        typing->tags = g_ptr_array_new();
        g_object_set_data_full(G_OBJECT(buffer), typing_key, typing, release_typing);
    }
    g_ptr_array_add(typing->tags, tag);
    return 1;
}

static int effective_list_and_margins(const GtkTextIter *start, int *left, int *first, int *alignment)
{
    int numbering = 0;
    GSList *tags = gtk_text_iter_get_tags(start);
    for (GSList *link = tags; link; link = link->next) {
        GtkTextTag *tag = link->data;
        gboolean has_left, has_first, has_alignment;
        gint left_pixels, first_pixels;
        GtkJustification justification;
        g_object_get(tag, "left-margin-set", &has_left, "left-margin", &left_pixels,
            "indent-set", &has_first, "indent", &first_pixels,
            "justification-set", &has_alignment, "justification", &justification, NULL);
        if (has_left) *left = mg_rtf_tag_twips(tag, MG_RTF_LEFT_TWIPS, left_pixels);
        if (has_first) *first = mg_rtf_tag_twips(tag, MG_RTF_FIRST_TWIPS, first_pixels);
        if (has_alignment) {
            const int alignments[] = {1, 2, 3, 4};
            *alignment = alignments[justification];
        }
        gpointer kind = g_object_get_data(G_OBJECT(tag), MG_RTF_NUMBERING);
        if (kind) numbering = GPOINTER_TO_INT(kind) - 1;
    }
    g_slist_free(tags);
    return numbering;
}

int mg_rtf_paragraph(Node *node, int alignment, int indent, int hanging, int spacing, int numbering)
{
    GtkTextView *view = mg_rtf_view(node);
    if (!view || indent > 1000000 || hanging > 1000000 || spacing > 1000000 || numbering > 7) return 0;
    if (alignment <= 0 && indent < 0 && hanging < 0 && spacing < 0 && numbering < 0) return 1;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(view);
    GtkTextIter start, end;
    selection_bounds(buffer, &start, &end);
    if (gtk_text_iter_is_end(&start) && gtk_text_iter_starts_line(&start)) {
        MgRtfStyle style = mg_rtf_style_at(buffer, &start);
        if (alignment > 0 && alignment <= 4) style.alignment = alignment;
        int leading = indent >= 0 ? indent : style.left + style.first;
        if (hanging >= 0) style.first = -hanging;
        style.left = leading - style.first;
        if (spacing >= 0) style.after = spacing;
        if (numbering >= 0) style.numbering = numbering;
        gtk_text_buffer_begin_user_action(buffer);
        mg_rtf_set_terminal_tag(buffer, terminal_style_tag(view, buffer, &style));
        gtk_text_buffer_end_user_action(buffer);
        gtk_widget_queue_draw(GTK_WIDGET(view));
        g_free((char *)style.font);
        return 1;
    }
    if (gtk_text_iter_equal(&start, &end) || !gtk_text_iter_starts_line(&end)) gtk_text_iter_forward_line(&end);
    gtk_text_iter_set_line_offset(&start, 0);
    gtk_text_buffer_begin_user_action(buffer);
    PangoLayout *measurement = NULL;
    while (gtk_text_iter_compare(&start, &end) < 0) {
        GtkTextIter next = start;
        gtk_text_iter_forward_line(&next);
        int left = 0, first = 0;
        gboolean margins = indent >= 0 || hanging >= 0 || numbering >= 0;
        gboolean align = alignment >= 1 && alignment <= 4;
        int previous = 0;
        int previous_alignment = 1;
        if (margins || align)
            previous = effective_list_and_margins(&start, &left, &first, &previous_alignment);
        gboolean right = alignment == 2 || previous_alignment == 2;
        gboolean centered_list = previous > 0 && (alignment == 3 || previous_alignment == 3);
        if (align && alignment != previous_alignment && (right || centered_list))
            margins = TRUE;
        if (margins) {
            int leading = indent >= 0 ? indent : left + first;
            if (hanging >= 0) first = -hanging;
            left = leading - first;
        }
        MgRtfStyle style = { .alignment = align ? alignment : margins ? previous_alignment : alignment,
            .left = left, .first = first,
            .after = spacing, .numbering = numbering };
        GtkTextTag *tag = gtk_text_buffer_create_tag(buffer, NULL, NULL);
        int kind = numbering < 0 ? previous : numbering;
        int marker_slot = margins ? list_label_slot(view, &measurement, kind, &start, NULL) : 0;
        set_paragraph_style(tag, &style, margins, marker_slot);
        gtk_text_buffer_apply_tag(buffer, tag, &start, &next);
        start = next;
    }
    g_clear_object(&measurement);
    gtk_text_buffer_end_user_action(buffer);
    return 1;
}

typedef struct {
    char *text;
    GString *rtf;
} ClipboardText;

static void provide_clipboard(GtkClipboard *clipboard, GtkSelectionData *selection, guint type, gpointer data)
{
    ClipboardText *text = data;
    if (type == 1) {
        gtk_selection_data_set(selection, gtk_selection_data_get_target(selection), 8,
            (const unsigned char *)text->rtf->str, text->rtf->len);
    } else {
        gtk_selection_data_set_text(selection, text->text, -1);
    }
}

static void release_clipboard(GtkClipboard *clipboard, gpointer data)
{
    ClipboardText *text = data;
    if (text->rtf) g_string_free(text->rtf, TRUE);
    g_free(text->text);
    g_free(text);
}

static gboolean copy_text(GtkTextBuffer *buffer, GtkClipboard *clipboard)
{
    GtkTextIter start, end;
    if (!gtk_text_buffer_get_selection_bounds(buffer, &start, &end)) return TRUE;
    ClipboardText *text = g_new0(ClipboardText, 1);
    text->text = mg_rtf_plain_text(&start, &end, FALSE);
    text->rtf = mg_rtf_export(buffer, TRUE);
    GtkTargetList *list = gtk_target_list_new(NULL, 0);
    gtk_target_list_add_text_targets(list, 0);
    if (text->rtf) gtk_target_list_add(list, gdk_atom_intern_static_string("text/rtf"), 0, 1);
    int count;
    GtkTargetEntry *targets = gtk_target_table_new_from_list(list, &count);
    gboolean copied = gtk_clipboard_set_with_data(clipboard, targets, count, provide_clipboard, release_clipboard, text);
    if (copied) gtk_clipboard_set_can_store(clipboard, targets, count);
    else release_clipboard(clipboard, text);
    gtk_target_table_free(targets, count);
    gtk_target_list_unref(list);
    return copied;
}

static void replace_text(Node *node, GtkTextBuffer *buffer, const char *text)
{
    GString *normalized = NULL;
    if (strchr(text, '\r')) {
        normalized = g_string_sized_new(strlen(text));
        for (const char *position = text; *position; position++) {
            if (*position == '\r') {
                if (position[1] != '\n') g_string_append_c(normalized, '\n');
            } else {
                g_string_append_c(normalized, *position);
            }
        }
        text = normalized->str;
    }
    GtkTextIter start, end;
    selection_bounds(buffer, &start, &end);
    /* Rich Edit takes replacement formatting from the first selected character.
     * GTK would lose an isolated tag when deleting its entire range. */
    GSList *tags = *text && !gtk_text_iter_equal(&start, &end) ? gtk_text_iter_get_tags(&start) : NULL;
    int offset = gtk_text_iter_get_offset(&start);
    gtk_text_buffer_begin_user_action(buffer);
    mg_rtf_change_begin(node);
    gtk_text_buffer_delete(buffer, &start, &end);
    gtk_text_buffer_insert(buffer, &start, text, -1);
    if (tags) {
        gtk_text_buffer_get_iter_at_offset(buffer, &end, offset);
        for (GSList *link = tags; link; link = link->next)
            gtk_text_buffer_apply_tag(buffer, link->data, &end, &start);
        g_slist_free(tags);
    }
    gtk_text_buffer_place_cursor(buffer, &start);
    gtk_text_buffer_end_user_action(buffer);
    mg_rtf_change_end(node, buffer);
    if (normalized) g_string_free(normalized, TRUE);
}

int mg_rtf_edit(Node *node, int action, const char *text)
{
    GtkTextView *view = mg_rtf_view(node);
    if (!view) return 0;
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(view);
    GtkSourceBuffer *history = GTK_SOURCE_BUFFER(buffer);
    if (action == 2 || action == 3) {
        if (action == 2 && !gtk_source_buffer_can_undo(history)) return 0;
        if (action == 3 && !gtk_source_buffer_can_redo(history)) return 0;
        g_object_set_data(G_OBJECT(buffer), typing_key, NULL);
        mg_rtf_change_begin(node);
        if (action == 2) gtk_source_buffer_undo(history);
        else gtk_source_buffer_redo(history);
        mg_rtf_change_end(node, buffer);
        return 1;
    }
    if (action == 1) {
        if (!text || !g_utf8_validate(text, -1, NULL)) return 0;
        if (gtk_text_view_get_editable(view)) replace_text(node, buffer, text);
        return 1;
    }
    GtkClipboard *clipboard = gtk_widget_get_clipboard(GTK_WIDGET(view), GDK_SELECTION_CLIPBOARD);
    if (action == 4 || action == 5) {
        if (action == 4 && !gtk_text_view_get_editable(view)) return 1;
        if (!copy_text(buffer, clipboard)) return 0;
        if (action == 4 && gtk_text_buffer_get_has_selection(buffer)) replace_text(node, buffer, "");
        return 1;
    }
    if (action != 6) return 0;
    if (!gtk_text_view_get_editable(view)) return 1;
    GtkSelectionData *content = gtk_clipboard_wait_for_contents(clipboard, gdk_atom_intern_static_string("text/rtf"));
    if (content) {
        // Waiting for clipboard data can dispatch close and read-only changes.
        view = mg_rtf_view(node);
        gboolean editable = view && gtk_text_view_get_editable(view);
        gboolean loaded = editable && mg_rtf_load(node, gtk_selection_data_get_data(content), gtk_selection_data_get_length(content), true);
        gtk_selection_data_free(content);
        if (loaded || !editable) return 1;
    }
    char *plain = gtk_clipboard_wait_for_text(clipboard);
    if (plain) {
        view = mg_rtf_view(node);
        if (view && gtk_text_view_get_editable(view))
            replace_text(node, gtk_text_view_get_buffer(view), plain);
        g_free(plain);
    }
    return 1;
}

static void cut_clipboard(GtkTextView *view, Node *node)
{
    g_signal_stop_emission_by_name(view, "cut-clipboard");
    mg_rtf_edit(node, 4, NULL);
}

static void copy_clipboard(GtkTextView *view, Node *node)
{
    g_signal_stop_emission_by_name(view, "copy-clipboard");
    mg_rtf_edit(node, 5, NULL);
}

static void paste_clipboard(GtkTextView *view, Node *node)
{
    g_signal_stop_emission_by_name(view, "paste-clipboard");
    mg_rtf_edit(node, 6, NULL);
}

void mg_rtf_install(GtkTextView *view, Node *node)
{
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(view);
    g_signal_connect_object(buffer, "insert-text", G_CALLBACK(insert_at_tail), view, G_CONNECT_AFTER);
    g_signal_connect_object(buffer, "delete-range", G_CALLBACK(delete_at_tail), view, 0);
    g_signal_connect(view, "cut-clipboard", G_CALLBACK(cut_clipboard), node);
    g_signal_connect(view, "copy-clipboard", G_CALLBACK(copy_clipboard), node);
    g_signal_connect(view, "paste-clipboard", G_CALLBACK(paste_clipboard), node);
    mg_rtf_lists_install(view);
}
