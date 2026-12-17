/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_rtf.h"
#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    GString *body, *fonts, *colors;
    GHashTable *font_indexes, *color_indexes;
    gsize length;
    gboolean valid;
} RtfWriter;

static void write_bytes(RtfWriter *writer, GString *destination, const char *text, gsize length)
{
    if (!writer->valid) return;
    if (length > MG_RTF_MAX_BYTES - writer->length) {
        writer->valid = FALSE;
        return;
    }
    g_string_append_len(destination, text, length);
    writer->length += length;
}

static void write_text(RtfWriter *writer, GString *destination, const char *text)
{
    write_bytes(writer, destination, text, strlen(text));
}

G_GNUC_PRINTF(3, 4)
static void write_format(RtfWriter *writer, GString *destination, const char *format, ...)
{
    char text[160];
    va_list arguments;
    va_start(arguments, format);
    int length = g_vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    if (length < 0 || (gsize)length >= sizeof(text)) {
        writer->valid = FALSE;
        return;
    }
    write_bytes(writer, destination, text, length);
}

static void write_utf16_unit(RtfWriter *writer, GString *destination, int unit)
{
    write_format(writer, destination, "\\u%d?", unit >= 32768 ? unit - 65536 : unit);
}

static void write_character(RtfWriter *writer, GString *destination, gunichar character, gboolean font_name)
{
    if (character == '\\' || character == '{' || character == '}') {
        char quoted[] = { '\\', character };
        write_bytes(writer, destination, quoted, sizeof(quoted));
    } else if (character == '\t' && !font_name) {
        write_text(writer, destination, "\\tab ");
    } else if (character <= 0xFFFF) {
        write_utf16_unit(writer, destination, character);
    } else {
        character -= 0x10000;
        write_utf16_unit(writer, destination, 0xD800 + (character >> 10));
        write_utf16_unit(writer, destination, 0xDC00 + (character & 0x3FF));
    }
}

static gboolean plain_byte(unsigned char byte, gboolean font_name)
{
    return byte >= 32 && byte <= 126 && byte != '\\' && byte != '{' && byte != '}' &&
        (!font_name || byte != ';');
}

static void write_escaped(RtfWriter *writer, GString *destination, const char *input, gboolean font_name)
{
    const unsigned char *text = (const unsigned char *)input;
    while (*text && writer->valid) {
        const unsigned char *start = text;
        while (plain_byte(*text, font_name)) text++;
        if (text != start) write_bytes(writer, destination, (const char *)start, text - start);
        if (!*text) break;
        write_character(writer, destination, g_utf8_get_char((const char *)text), font_name);
        text = (const unsigned char *)g_utf8_next_char((const char *)text);
    }
}

static int font_index(RtfWriter *writer, const char *font)
{
    if (!font || !*font) font = "Segoe UI";
    gpointer existing = g_hash_table_lookup(writer->font_indexes, font);
    if (existing) return GPOINTER_TO_INT(existing) - 1;
    if (!g_utf8_validate(font, -1, NULL)) {
        writer->valid = FALSE;
        return 0;
    }
    int index = g_hash_table_size(writer->font_indexes);
    int charset = g_ascii_strcasecmp(font, "Symbol") == 0 ? 2 : 0;
    write_format(writer, writer->fonts, "{\\f%d\\fnil\\fcharset%d ", index, charset);
    write_escaped(writer, writer->fonts, font, TRUE);
    write_text(writer, writer->fonts, ";}");
    if (writer->valid) g_hash_table_insert(writer->font_indexes, g_strdup(font), GINT_TO_POINTER(index + 1));
    return index;
}

static int color_index(RtfWriter *writer, int color)
{
    if (color < 0) return 0;
    gpointer key = GINT_TO_POINTER(color);
    int index = GPOINTER_TO_INT(g_hash_table_lookup(writer->color_indexes, key));
    if (index) return index;
    index = g_hash_table_size(writer->color_indexes) + 1;
    write_format(writer, writer->colors, "\\red%d\\green%d\\blue%d;", (color >> 16) & 255,
                 (color >> 8) & 255, color & 255);
    if (writer->valid) g_hash_table_insert(writer->color_indexes, key, GINT_TO_POINTER(index));
    return index;
}

static int color_byte(double value)
{
    return isfinite(value) ? (int)lround(CLAMP(value, 0.0, 1.0) * 255) : 0;
}

static int tag_color(GtkTextTag *tag, const char *property)
{
    GdkRGBA *color = NULL;
    g_object_get(tag, property, &color, NULL);
    if (!color) return -1;
    int rgb = (color_byte(color->red) << 16) | (color_byte(color->green) << 8) | color_byte(color->blue);
    gdk_rgba_free(color);
    return rgb;
}

static void update_effect(MgRtfStyle *style, unsigned flag, gboolean enabled)
{
    if (enabled) style->effects |= flag;
    else style->effects &= ~flag;
}

static GSList *style_tags(const GtkTextIter *at, GtkTextTag *terminal)
{
    return terminal ? g_slist_prepend(NULL, terminal) : gtk_text_iter_get_tags(at);
}

/* GTK orders the applied tags by ascending priority. Newer overrides replace
   individual attributes while preserving unrelated properties. */
static MgRtfStyle character_style(const GtkTextIter *at, GtkTextTag *terminal)
{
    MgRtfStyle style = { .foreground = -1, .background = -1 };
    GSList *tags = style_tags(at, terminal);
    for (GSList *link = tags; link; link = link->next) {
        GtkTextTag *tag = link->data;
        gboolean family, size, weight, italic, underlined, struck, foreground, background;
        g_object_get(tag, "family-set", &family, "size-set", &size, "weight-set", &weight,
                     "style-set", &italic, "underline-set", &underlined, "strikethrough-set", &struck,
                     "foreground-set", &foreground, "background-set", &background, NULL);
        if (family) {
            char *name = NULL;
            g_object_get(tag, "family", &name, NULL);
            g_free((char *)style.font);
            style.font = name;
        }
        if (size) {
            double points;
            g_object_get(tag, "size-points", &points, NULL);
            style.twips = (int)lround(CLAMP(points * 20, 0, G_MAXINT));
        }
        if (weight) {
            int value;
            g_object_get(tag, "weight", &value, NULL);
            update_effect(&style, MG_RTF_BOLD, value >= PANGO_WEIGHT_BOLD);
        }
        if (italic) {
            PangoStyle value;
            g_object_get(tag, "style", &value, NULL);
            update_effect(&style, MG_RTF_ITALIC, value != PANGO_STYLE_NORMAL);
        }
        if (underlined) {
            PangoUnderline value;
            g_object_get(tag, "underline", &value, NULL);
            update_effect(&style, MG_RTF_UNDERLINE, value != PANGO_UNDERLINE_NONE);
        }
        if (struck) {
            gboolean value;
            g_object_get(tag, "strikethrough", &value, NULL);
            update_effect(&style, MG_RTF_STRIKE, value);
        }
        if (foreground) style.foreground = tag_color(tag, "foreground-rgba");
        if (background) style.background = tag_color(tag, "background-rgba");
    }
    g_slist_free(tags);
    return style;
}

static int tag_twips(GtkTextTag *tag, const char *key, const char *property)
{
    int pixels;
    g_object_get(tag, property, &pixels, NULL);
    return mg_rtf_tag_twips(tag, key, pixels);
}

static MgRtfStyle paragraph_style(const GtkTextIter *at, GtkTextTag *terminal)
{
    GtkTextIter start = *at;
    gtk_text_iter_set_line_offset(&start, 0);
    MgRtfStyle style = { .alignment = 1 };
    GSList *tags = style_tags(&start, terminal);
    for (GSList *link = tags; link; link = link->next) {
        GtkTextTag *tag = link->data;
        gboolean aligned, left, right, first, after;
        g_object_get(tag, "justification-set", &aligned, "left-margin-set", &left, "right-margin-set", &right,
                     "indent-set", &first, "pixels-below-lines-set", &after, NULL);
        if (aligned) {
            const int alignment[] = { 1, 2, 3, 4 };
            GtkJustification value;
            g_object_get(tag, "justification", &value, NULL);
            style.alignment = alignment[value];
        }
        if (left) style.left = tag_twips(tag, MG_RTF_LEFT_TWIPS, "left-margin");
        if (right) style.right = tag_twips(tag, MG_RTF_RIGHT_TWIPS, "right-margin");
        if (first) style.first = tag_twips(tag, MG_RTF_FIRST_TWIPS, "indent");
        if (after) style.after = tag_twips(tag, MG_RTF_AFTER_TWIPS, "pixels-below-lines");
        gpointer numbering = g_object_get_data(G_OBJECT(tag), MG_RTF_NUMBERING);
        if (numbering) style.numbering = GPOINTER_TO_INT(numbering) - 1;
    }
    g_slist_free(tags);
    return style;
}

MgRtfStyle mg_rtf_style_at(GtkTextBuffer *buffer, const GtkTextIter *at)
{
    GtkTextTag *terminal = gtk_text_iter_is_end(at) && gtk_text_iter_starts_line(at)
        ? mg_rtf_terminal_tag(buffer) : NULL;
    MgRtfStyle style = paragraph_style(at, terminal);
    MgRtfStyle character = character_style(at, terminal);
    style.font = character.font;
    style.twips = character.twips;
    style.foreground = character.foreground;
    style.background = character.background;
    style.effects = character.effects;
    return style;
}

static gboolean same_character(const MgRtfStyle *a, const MgRtfStyle *b)
{
    return a->twips == b->twips && a->effects == b->effects && a->foreground == b->foreground &&
        a->background == b->background && g_strcmp0(a->font, b->font) == 0;
}

static gboolean same_paragraph(const MgRtfStyle *a, const MgRtfStyle *b)
{
    return a->alignment == b->alignment && a->left == b->left && a->right == b->right && a->first == b->first &&
        a->after == b->after && a->numbering == b->numbering;
}

static void characters(RtfWriter *writer, const MgRtfStyle *style)
{
    int font = font_index(writer, style->font);
    int foreground = color_index(writer, style->foreground);
    int background = color_index(writer, style->background);
    write_format(writer, writer->body, "\\plain\\f%d", font);
    if (style->twips > 0) write_format(writer, writer->body, "\\fs%d", (int)(((int64_t)style->twips + 5) / 10));
    if (foreground > 0) write_format(writer, writer->body, "\\cf%d", foreground);
    if (background > 0) write_format(writer, writer->body, "\\highlight%d", background);
    if (style->effects & MG_RTF_BOLD) write_text(writer, writer->body, "\\b");
    if (style->effects & MG_RTF_ITALIC) write_text(writer, writer->body, "\\i");
    if (style->effects & MG_RTF_UNDERLINE) write_text(writer, writer->body, "\\ul");
    if (style->effects & MG_RTF_STRIKE) write_text(writer, writer->body, "\\strike");
    write_text(writer, writer->body, " ");
}

static void paragraph(RtfWriter *writer, const MgRtfStyle *style, gboolean changed, int counter)
{
    GString *body = writer->body;
    if (changed) write_text(writer, body, "\\pard");
    if (style->numbering == 1) {
        int symbol = font_index(writer, "Symbol");
        write_format(writer, body, "{\\pntext\\f%d\\'b7\\tab}", symbol);
        if (changed) write_format(writer, body, "{\\*\\pn\\pnlvlblt\\pnf%d\\pnindent0{\\pntxtb\\'b7}}", symbol);
    } else if (style->numbering >= 2 && style->numbering <= 7) {
        const char *commands[] = { "pndec", "pnlcltr", "pnucltr", "pnlcrm", "pnucrm", "pnseq" };
        char label[32];
        mg_rtf_number_label(label, style->numbering, counter);
        write_format(writer, body, "{\\pntext\\f0 %s)\\tab}", label);
        if (changed) write_format(writer, body, "{\\*\\pn\\pnlvlbody\\pnf0\\pnindent0\\pnstart%d\\%s{\\pntxta)}}",
                                  counter, commands[style->numbering - 2]);
    }
    if (changed) {
        const char *alignment[] = { "ql", "qr", "qc", "qj" };
        write_format(writer, body, "\\%s\\li%d\\fi%d\\sa%d", alignment[style->alignment - 1],
                     style->left, style->first, style->after);
        if (style->right) write_format(writer, body, "\\ri%d", style->right);
        write_text(writer, body, " ");
    }
}

static void write_picture(RtfWriter *writer, const MgRtfImage *image)
{
    GString *body = writer->body;
    write_format(writer, body, "{\\pict\\%s\\picw%d\\pich%d",
                 image->type == MG_RTF_PNG ? "pngblip" : "jpegblip",
                 image->width, image->height);
    if (image->goal_width > 0) write_format(writer, body, "\\picwgoal%d", image->goal_width);
    if (image->goal_height > 0) write_format(writer, body, "\\pichgoal%d", image->goal_height);
    if (image->scale_x != 100) write_format(writer, body, "\\picscalex%d", image->scale_x);
    if (image->scale_y != 100) write_format(writer, body, "\\picscaley%d", image->scale_y);

    gsize length;
    const unsigned char *data = g_bytes_get_data(image->data, &length);
    if (length >= (MG_RTF_MAX_BYTES - writer->length) / 2) {
        write_format(writer, body, "\\bin%zu ", length);
        write_bytes(writer, body, (const char *)data, length);
    } else {
        write_text(writer, body, " ");
        static const char digits[] = "0123456789abcdef";
        char hex[1024];
        for (gsize offset = 0; writer->valid && offset < length;) {
            gsize chunk = MIN(length - offset, sizeof(hex) / 2);
            for (gsize index = 0; index < chunk; index++) {
                unsigned char byte = data[offset + index];
                hex[2 * index] = digits[byte >> 4];
                hex[2 * index + 1] = digits[byte & 15];
            }
            write_bytes(writer, body, hex, 2 * chunk);
            offset += chunk;
        }
    }
    write_text(writer, body, "}");
}

static void write_run(RtfWriter *writer, const GtkTextIter *start, const GtkTextIter *end)
{
    // A run never crosses a GtkTextBuffer line. Its raw UTF-8 bytes form a
    // lower bound on RTF size, so the extracted slice also stays bounded.
    int bytes = gtk_text_iter_get_line_index(end) - gtk_text_iter_get_line_index(start);
    if (bytes < 0 || (gsize)bytes > MG_RTF_MAX_BYTES - writer->length) {
        writer->valid = FALSE;
        return;
    }
    char *text = gtk_text_iter_get_slice(start, end);
    char *from = text;
    GtkTextIter at = *start;
    for (char *marker = strstr(from, MG_RTF_OBJECT_MARKER); writer->valid && marker;
         marker = strstr(from, MG_RTF_OBJECT_MARKER)) {
        gtk_text_iter_forward_chars(&at, g_utf8_pointer_to_offset(from, marker));
        *marker = 0;
        write_escaped(writer, writer->body, from, FALSE);
        const MgRtfImage *image = mg_rtf_picture_image(gtk_text_iter_get_pixbuf(&at));
        if (image) write_picture(writer, image);
        else write_character(writer, writer->body, 0xfffc, FALSE);
        gtk_text_iter_forward_char(&at);
        from = marker + sizeof(MG_RTF_OBJECT_MARKER) - 1;
    }
    write_escaped(writer, writer->body, from, FALSE);
    g_free(text);
}

static void write_document(RtfWriter *writer, GtkTextBuffer *buffer, GtkTextIter start,
                           const GtkTextIter *end, gboolean selection)
{
    MgRtfStyle previous_paragraph = {0};
    MgRtfStyle previous_character = { .foreground = -1, .background = -1 };
    int counter = 0;
    while (writer->valid && gtk_text_iter_compare(&start, end) < 0) {
        MgRtfStyle style = paragraph_style(&start, NULL);
        if (style.numbering != previous_paragraph.numbering) counter = style.numbering == 2 ? 0 : 1;
        paragraph(writer, &style, !same_paragraph(&style, &previous_paragraph), counter++);
        previous_paragraph = style;

        GtkTextIter limit = start;
        if (!gtk_text_iter_ends_line(&limit)) gtk_text_iter_forward_to_line_end(&limit);
        if (gtk_text_iter_compare(&limit, end) > 0) limit = *end;
        while (writer->valid && gtk_text_iter_compare(&start, &limit) < 0) {
            MgRtfStyle current = character_style(&start, NULL);
            if (!same_character(&current, &previous_character)) characters(writer, &current);
            g_free((char *)previous_character.font);
            previous_character = current;
            GtkTextIter next = start;
            if (!gtk_text_iter_forward_to_tag_toggle(&next, NULL) || gtk_text_iter_compare(&next, &limit) > 0)
                next = limit;
            write_run(writer, &start, &next);
            start = next;
        }
        if (writer->valid && gtk_text_iter_compare(&start, end) < 0) {
            gunichar separator = gtk_text_iter_get_char(&start);
            gtk_text_iter_forward_char(&start);
            if (separator == '\r' && gtk_text_iter_compare(&start, end) < 0 &&
                gtk_text_iter_get_char(&start) == '\n') gtk_text_iter_forward_char(&start);
            if (separator == '\n' || separator == '\r') write_text(writer, writer->body, "\\par\n");
            else write_character(writer, writer->body, separator, FALSE);
        }
    }
    if (writer->valid && !selection && gtk_text_iter_starts_line(end)) {
        MgRtfStyle terminal = mg_rtf_style_at(buffer, end);
        if (terminal.numbering != previous_paragraph.numbering) counter = terminal.numbering == 2 ? 0 : 1;
        paragraph(writer, &terminal, !same_paragraph(&terminal, &previous_paragraph), counter);
        if (!same_character(&terminal, &previous_character)) characters(writer, &terminal);
        g_free((char *)terminal.font);
    }
    g_free((char *)previous_character.font);
}

GString *mg_rtf_export(GtkTextBuffer *buffer, gboolean selection)
{
    GtkTextIter start, end;
    if (selection) gtk_text_buffer_get_selection_bounds(buffer, &start, &end);
    else gtk_text_buffer_get_bounds(buffer, &start, &end);
    if ((guint)(gtk_text_iter_get_offset(&end) - gtk_text_iter_get_offset(&start)) > MG_RTF_MAX_BYTES) return NULL;

    GString *output = g_string_new(NULL);
    RtfWriter writer = {
        .body = g_string_new(NULL), .fonts = g_string_new(NULL), .colors = g_string_new(NULL),
        .font_indexes = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL),
        .color_indexes = g_hash_table_new(g_direct_hash, g_direct_equal), .valid = TRUE
    };
    font_index(&writer, NULL);
    write_document(&writer, buffer, start, &end, selection);
    // Rich Edit treats the terminal paragraph marker of a whole document as
    // implicit. Selected streams keep their last newline as part of the text.
    if (!selection) write_text(&writer, writer.body, "\\par\n");
    write_text(&writer, output, "{\\rtf1\\ansi\\ansicpg1252\\deff0\\uc1{\\fonttbl");
    if (writer.valid) g_string_append_len(output, writer.fonts->str, writer.fonts->len);
    write_text(&writer, output, "}{\\colortbl;");
    if (writer.valid) g_string_append_len(output, writer.colors->str, writer.colors->len);
    write_text(&writer, output, "}\n");
    if (writer.valid) g_string_append_len(output, writer.body->str, writer.body->len);
    write_text(&writer, output, "}");
    g_hash_table_unref(writer.font_indexes);
    g_hash_table_unref(writer.color_indexes);
    g_string_free(writer.body, TRUE);
    g_string_free(writer.fonts, TRUE);
    g_string_free(writer.colors, TRUE);
    if (writer.valid) return output;
    g_string_free(output, TRUE);
    return NULL;
}
