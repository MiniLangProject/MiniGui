/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_rtf.h"

typedef struct {
    int kind, ordinal;
} Number;

typedef struct {
    GtkTextView *view;
    GtkTextBuffer *buffer;
    GArray *prefix;
    gboolean numbered;
} Lists;

void mg_rtf_number_label(char label[32], int numbering, int counter)
{
    if (numbering == 1) {
        g_strlcpy(label, "•", 32);
    } else if ((numbering == 3 || numbering == 4) && counter > 0) {
        char reversed[32];
        int length = 0;
        while (counter > 0) {
            counter--;
            reversed[length++] = (numbering == 3 ? 'a' : 'A') + counter % 26;
            counter /= 26;
        }
        for (int i = 0; i < length; i++) label[i] = reversed[length - 1 - i];
        label[length] = '\0';
    } else if ((numbering == 5 || numbering == 6) && counter > 0 && counter < 4000) {
        const struct { int value; const char *roman; } digits[] = {
            { 1000, "M" }, { 900, "CM" }, { 500, "D" }, { 400, "CD" }, { 100, "C" }, { 90, "XC" },
            { 50, "L" }, { 40, "XL" }, { 10, "X" }, { 9, "IX" }, { 5, "V" }, { 4, "IV" }, { 1, "I" }
        };
        char *end = label;
        for (gsize i = 0; i < G_N_ELEMENTS(digits) && counter; i++) {
            while (counter >= digits[i].value) {
                for (const char *roman = digits[i].roman; *roman; roman++)
                    *end++ = numbering == 5 ? g_ascii_tolower(*roman) : *roman;
                counter -= digits[i].value;
            }
        }
        *end = '\0';
    } else {
        g_snprintf(label, 32, "%d", counter);
    }
}

static int tag_numbering(GtkTextTag *tag)
{
    return GPOINTER_TO_INT(g_object_get_data(G_OBJECT(tag), MG_RTF_NUMBERING)) - 1;
}

static int paragraph_numbering(const GtkTextIter *at)
{
    int kind = 0;
    GSList *tags = gtk_text_iter_get_tags(at);
    for (GSList *link = tags; link; link = link->next) {
        int value = tag_numbering(link->data);
        if (value >= 0) kind = value <= 7 ? value : 0;
    }
    g_slist_free(tags);
    return kind;
}

static Number following_number(int kind, Number previous)
{
    int ordinal = 0;
    if (kind) {
        if (kind == previous.kind) ordinal = MIN(previous.ordinal, G_MAXINT - 1) + 1;
        else if (kind != 2) ordinal = 1;
    }
    return (Number){kind, ordinal};
}

static Number number_at(Lists *lists, guint line)
{
    GArray *prefix = lists->prefix;
    if (prefix->len <= line) {
        GtkTextIter iter;
        gtk_text_buffer_get_iter_at_line(lists->buffer, &iter, prefix->len);
        Number previous = prefix->len ? g_array_index(prefix, Number, prefix->len - 1) : (Number){0};
        while (prefix->len <= line) {
            previous = following_number(paragraph_numbering(&iter), previous);
            g_array_append_val(prefix, previous);
            if (!gtk_text_iter_forward_line(&iter)) break;
        }
    }
    return line < prefix->len ? g_array_index(prefix, Number, line) : (Number){0};
}

static void invalidate(Lists *lists, guint line)
{
    if (line < lists->prefix->len) g_array_set_size(lists->prefix, line);
    gtk_widget_queue_draw(GTK_WIDGET(lists->view));
}

static void inserted(GtkTextBuffer *buffer, GtkTextIter *end, const char *text, int length, Lists *lists)
{
    if (!lists->numbered) return;
    GtkTextIter start = *end;
    gtk_text_iter_backward_chars(&start, g_utf8_strlen(text, length));
    invalidate(lists, gtk_text_iter_get_line(&start));
}

static void deleted(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end, Lists *lists)
{
    if (!lists->numbered) return;
    if (!gtk_text_buffer_get_char_count(buffer)) lists->numbered = FALSE;
    invalidate(lists, gtk_text_iter_get_line(start));
}

static void applied(GtkTextBuffer *buffer, GtkTextTag *tag, GtkTextIter *start, GtkTextIter *end, Lists *lists)
{
    int kind = tag_numbering(tag);
    if (kind > 0 && kind <= 7) lists->numbered = TRUE;
    if (lists->numbered && kind >= 0) invalidate(lists, gtk_text_iter_get_line(start));
}

static void removed(GtkTextBuffer *buffer, GtkTextTag *tag, GtkTextIter *start, GtkTextIter *end, Lists *lists)
{
    if (lists->numbered && tag_numbering(tag) >= 0) invalidate(lists, gtk_text_iter_get_line(start));
}

static void removed_tag(GtkTextTagTable *table, GtkTextTag *tag, Lists *lists)
{
    if (lists->numbered && tag_numbering(tag) >= 0) invalidate(lists, 0);
}

static void find_numbering(GtkTextTag *tag, gpointer data)
{
    Lists *lists = data;
    int kind = tag_numbering(tag);
    if (kind > 0 && kind <= 7) lists->numbered = TRUE;
}

static void detach_buffer(Lists *lists)
{
    if (!lists->buffer) return;
    g_signal_handlers_disconnect_by_data(gtk_text_buffer_get_tag_table(lists->buffer), lists);
    g_signal_handlers_disconnect_by_data(lists->buffer, lists);
    g_clear_object(&lists->buffer);
}

static void bind_buffer(GtkTextView *view, GParamSpec *spec, Lists *lists)
{
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(view);
    if (buffer == lists->buffer) return;
    detach_buffer(lists);
    g_array_set_size(lists->prefix, 0);
    lists->numbered = FALSE;
    lists->buffer = g_object_ref(buffer);
    GtkTextTagTable *tags = gtk_text_buffer_get_tag_table(buffer);
    gtk_text_tag_table_foreach(tags, find_numbering, lists);
    g_signal_connect_after(buffer, "insert-text", G_CALLBACK(inserted), lists);
    g_signal_connect_after(buffer, "delete-range", G_CALLBACK(deleted), lists);
    g_signal_connect_after(buffer, "apply-tag", G_CALLBACK(applied), lists);
    g_signal_connect_after(buffer, "remove-tag", G_CALLBACK(removed), lists);
    g_signal_connect(tags, "tag-removed", G_CALLBACK(removed_tag), lists);
}

static void free_lists(gpointer data)
{
    Lists *lists = data;
    detach_buffer(lists);
    g_array_unref(lists->prefix);
    g_free(lists);
}

static void tag_marker_style(GtkTextTag *tag, int *left, int *first, GdkRGBA *color)
{
    gboolean has_left, has_first, foreground;
    int left_pixels, first_pixels;
    g_object_get(tag, "left-margin-set", &has_left, "left-margin", &left_pixels,
        "indent-set", &has_first, "indent", &first_pixels, "foreground-set", &foreground, NULL);
    if (has_left) *left = mg_rtf_tag_twips(tag, MG_RTF_LEFT_TWIPS, left_pixels);
    if (has_first) *first = mg_rtf_tag_twips(tag, MG_RTF_FIRST_TWIPS, first_pixels);
    if (foreground) {
        GdkRGBA *value = NULL;
        g_object_get(tag, "foreground-rgba", &value, NULL);
        if (value) {
            *color = *value;
            gdk_rgba_free(value);
        }
    }
}

static void paint_label(GtkTextView *view, cairo_t *cr, PangoLayout *layout, GdkRectangle location,
                        Number number, GdkRGBA color, const PangoFontDescription *font,
                        int origin, GtkJustification justification, int64_t width_limit)
{
    char label[32], marker[34];
    mg_rtf_number_label(label, number.kind, number.ordinal);
    g_snprintf(marker, sizeof(marker), number.kind == 1 ? "%s" : "%s)", label);
    pango_layout_set_text(layout, marker, -1);
    pango_layout_set_font_description(layout, font);
    int width, height;
    pango_layout_get_pixel_size(layout, &width, &height);
    if (justification == GTK_JUSTIFY_CENTER) origin -= width / 2;
    else if (justification == GTK_JUSTIFY_RIGHT) origin -= width;
    int x, y;
    gtk_text_view_buffer_to_window_coords(view, GTK_TEXT_WINDOW_TEXT, origin,
        location.y + MAX(0, (location.height - height) / 2), &x, &y);
    cairo_save(cr);
    cairo_translate(cr, x, y);
    if (width_limit > 0 && width > width_limit) cairo_scale(cr, (double)width_limit / width, 1);
    gdk_cairo_set_source_rgba(cr, &color);
    pango_cairo_show_layout(cr, layout);
    cairo_restore(cr);
}

static void draw_marker(GtkTextView *view, cairo_t *cr, PangoLayout *layout, const GtkTextIter *at,
                        GdkRectangle location, Number number, GdkRGBA color)
{
    GtkTextAttributes *attributes = gtk_text_view_get_default_attributes(view);
    gtk_text_iter_get_attributes(at, attributes);
    int left = 0, first = 0;
    GSList *tags = gtk_text_iter_get_tags(at);
    for (GSList *link = tags; link; link = link->next) tag_marker_style(link->data, &left, &first, &color);
    g_slist_free(tags);
    int64_t gap = (int64_t)attributes->left_margin + attributes->indent - mg_rtf_list_marker_margin(left, first);
    if (gap > 2 && !attributes->invisible)
        paint_label(view, cr, layout, location, number, color, attributes->font,
            CLAMP((int64_t)location.x - gap, G_MININT, G_MAXINT), GTK_JUSTIFY_LEFT, gap - 2);
    gtk_text_attributes_unref(attributes);
}

static void draw_terminal(Lists *lists, cairo_t *cr, PangoLayout **layout, GtkTextTag *tag, int kind,
                          GdkRectangle visible, GdkRGBA color)
{
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(lists->buffer, &end);
    if (!gtk_text_iter_starts_line(&end)) return;
    GdkRectangle location;
    gtk_text_view_get_iter_location(lists->view, &end, &location);
    if ((int64_t)location.y + location.height <= visible.y ||
        (int64_t)location.y >= (int64_t)visible.y + visible.height)
        return;
    int line = gtk_text_iter_get_line(&end);
    Number previous = lists->numbered && line ? number_at(lists, line - 1) : (Number){0};
    int left = 0, first = 0;
    tag_marker_style(tag, &left, &first, &color);
    int origin = CLAMP((int64_t)location.x + mg_rtf_list_marker_margin(left, first), G_MININT, G_MAXINT);
    if (!*layout) *layout = gtk_widget_create_pango_layout(GTK_WIDGET(lists->view), NULL);
    GtkTextAttributes *attributes = gtk_text_view_get_default_attributes(lists->view);
    PangoFontDescription *font = NULL;
    GtkJustification justification;
    int right_margin;
    g_object_get(tag, "font-desc", &font, "justification", &justification, "right-margin", &right_margin, NULL);
    if (font && attributes->font) pango_font_description_merge(font, attributes->font, FALSE);
    int64_t right = (int64_t)visible.width - right_margin;
    if (justification == GTK_JUSTIFY_CENTER) {
        int64_t start = (int64_t)location.x + MAX(0, mg_rtf_pixels(left));
        origin = CLAMP((start + right) / 2, G_MININT, G_MAXINT);
    } else if (justification == GTK_JUSTIFY_RIGHT)
        origin = CLAMP(right, G_MININT, G_MAXINT);
    paint_label(lists->view, cr, *layout, location, following_number(kind, previous), color,
        font ? font : attributes->font, origin, justification, 0);
    if (font) pango_font_description_free(font);
    gtk_text_attributes_unref(attributes);
}

static gboolean draw_numbers(GtkWidget *widget, cairo_t *cr, Lists *lists)
{
    GtkTextTag *terminal = mg_rtf_terminal_tag(lists->buffer);
    int terminal_kind = terminal ? tag_numbering(terminal) : 0;
    gboolean numbered_terminal = terminal_kind > 0 && terminal_kind <= 7;
    if (!lists->numbered && !numbered_terminal) return FALSE;
    GtkTextView *view = GTK_TEXT_VIEW(widget);
    GdkWindow *text_window = gtk_text_view_get_window(view, GTK_TEXT_WINDOW_TEXT);
    if (!text_window || !gtk_cairo_should_draw_window(cr, text_window)) return FALSE;
    GdkRectangle visible;
    gtk_text_view_get_visible_rect(view, &visible);
    GtkTextIter at;
    gtk_text_view_get_line_at_y(view, &at, visible.y, NULL);
    gtk_text_iter_set_line_offset(&at, 0);
    GdkRGBA color;
    gtk_style_context_get_color(gtk_widget_get_style_context(widget), gtk_widget_get_state_flags(widget), &color);
    cairo_save(cr);
    gtk_cairo_transform_to_window(cr, widget, text_window);
    cairo_rectangle(cr, 0, 0, gdk_window_get_width(text_window), gdk_window_get_height(text_window));
    cairo_clip(cr);
    PangoLayout *layout = NULL;
    while (lists->numbered && !gtk_text_iter_is_end(&at)) {
        GdkRectangle location;
        gtk_text_view_get_iter_location(view, &at, &location);
        if ((int64_t)location.y >= (int64_t)visible.y + visible.height) break;
        if ((int64_t)location.y + location.height > visible.y) {
            Number number = number_at(lists, gtk_text_iter_get_line(&at));
            if (number.kind) {
                if (!layout) layout = gtk_widget_create_pango_layout(widget, NULL);
                draw_marker(view, cr, layout, &at, location, number, color);
            }
        }
        if (!gtk_text_iter_forward_line(&at)) break;
    }
    if (numbered_terminal) draw_terminal(lists, cr, &layout, terminal, terminal_kind, visible, color);
    if (layout) g_object_unref(layout);
    cairo_restore(cr);
    return FALSE;
}

void mg_rtf_lists_install(GtkTextView *view)
{
    const char key[] = "minigui-rtf-lists";
    if (g_object_get_data(G_OBJECT(view), key)) return;
    Lists *lists = g_new0(Lists, 1);
    lists->view = view;
    lists->prefix = g_array_new(FALSE, FALSE, sizeof(Number));
    g_object_set_data_full(G_OBJECT(view), key, lists, free_lists);
    bind_buffer(view, NULL, lists);
    g_signal_connect(view, "notify::buffer", G_CALLBACK(bind_buffer), lists);
    g_signal_connect_after(view, "draw", G_CALLBACK(draw_numbers), lists);
}
