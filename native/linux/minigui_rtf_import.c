/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_rtf.h"
#include <errno.h>
#include <string.h>

enum { MAX_DEPTH = 256, MAX_TABLE = 4096, MAX_FONT_BYTES = 512 };
#define MAX_DECODED_PICTURES (64U * 1024U * 1024U)
typedef enum {
    BODY, IGNORE, FONT_TABLE, COLOR_TABLE, NUMBERING, LIST_TABLE, LIST_OVERRIDES,
    UNICODE_ALTERNATIVE, PICTURE, PICTURE_WRAPPER, OBJECT
} Destination;

typedef struct {
    const char *name;
    int encoding;
} Font;

typedef struct {
    int id, count;
    int numbering[9];
} List;

typedef struct {
    MgRtfStyle style;
    Destination destination;
    int uc, font, font_page, font_charset, color, background;
    int list, level, override_id, override_list;
    gboolean starred, own_numbering, own_override, own_picture, preferred_picture, plain;
} Group;

typedef struct {
    const unsigned char *data;
    gsize length, position;
    MgRtfDocument *document;
    const MgRtfStyle *inherited;
    Group stack[MAX_DEPTH];
    guint depth, paragraph_run;
    GHashTable *font_table, *overrides, *list_ids;
    GArray *colors, *lists;
    GByteArray *encoded;
    GByteArray *picture_bytes;
    GString *font_name;
    int default_font, encoding, red, green, blue, fallback;
    gunichar high_surrogate;
    gboolean color_defined, valid_header, after_cr, has_default_font;
    MgRtfImage picture;
    int picture_nibble;
    gboolean picture_type_known, picture_invalid;
    gsize picture_pixels, preferred_picture_end;
} Reader;

static Group *current(Reader *r) { return &r->stack[r->depth - 1]; }

static void reset_character(Group *g)
{
    g->font = -1;
    g->color = g->background = -1;
    g->style.twips = 0;
    g->style.effects = 0;
}

static void reset_paragraph(Group *g)
{
    g->style.alignment = 1;
    g->style.left = g->style.right = g->style.first = g->style.after = g->style.numbering = 0;
    g->list = -1;
    g->level = 0;
}

static const Font *font_for(Reader *r, Group *g)
{
    int id = g->font >= 0 ? g->font : r->default_font;
    return g_hash_table_lookup(r->font_table, GINT_TO_POINTER(id));
}

static int color_for(Reader *r, int id)
{
    return id >= 0 && (guint)id < r->colors->len ? g_array_index(r->colors, int, id) : -1;
}

static MgRtfStyle body_style(Reader *r, Group *g)
{
    MgRtfStyle style = g->style;
    const Font *font = font_for(r, g);
    style.font = font ? font->name : NULL;
    style.foreground = color_for(r, g->color);
    style.background = color_for(r, g->background);
    if (r->inherited && !g->plain) {
        if (g->font < 0 && !r->has_default_font) style.font = r->inherited->font;
        if (g->color < 0 || (guint)g->color >= r->colors->len) style.foreground = r->inherited->foreground;
        if (g->background < 0 || (guint)g->background >= r->colors->len) style.background = r->inherited->background;
    }
    return style;
}

static gboolean same_character(const MgRtfStyle *a, const MgRtfStyle *b)
{
    return a->font == b->font && a->twips == b->twips &&
        a->foreground == b->foreground && a->background == b->background &&
        a->effects == b->effects;
}

static gboolean append_payload(Reader *r, const char *data, gsize length)
{
    if (!length) return TRUE;
    Group *g = current(r);
    if (g->destination == FONT_TABLE) {
        if (length > MAX_FONT_BYTES - r->font_name->len) return FALSE;
        g_string_append_len(r->font_name, data, length);
        return TRUE;
    }
    if (g->destination != BODY) return TRUE;

    MgRtfDocument *doc = r->document;
    if (length > MG_RTF_MAX_BYTES - doc->text->len) return FALSE;
    MgRtfStyle style = body_style(r, g);
    MgRtfRun *previous = doc->runs->len > r->paragraph_run ?
        &g_array_index(doc->runs, MgRtfRun, doc->runs->len - 1) : NULL;
    if (previous && same_character(&previous->style, &style)) {
        previous->end += length;
    } else {
        if (doc->runs->len >= MG_RTF_MAX_RUNS) return FALSE;
        MgRtfRun run = { doc->text->len, doc->text->len + length, style };
        g_array_append_val(doc->runs, run);
    }
    g_string_append_len(doc->text, data, length);
    return TRUE;
}

static gboolean append_utf8(Reader *r, const char *data, gsize length)
{
    if (current(r)->destination != BODY) return append_payload(r, data, length);
    while (length) {
        if (r->after_cr) {
            r->after_cr = FALSE;
            if (*data == '\n') { data++; length--; }
            if (!length) break;
        }
        const char *cr = memchr(data, '\r', length);
        if (!cr) return append_payload(r, data, length);
        if (!append_payload(r, data, cr - data) || !append_payload(r, "\n", 1))
            return FALSE;
        length -= (gsize)(cr - data) + 1;
        data = cr + 1;
        r->after_cr = TRUE;
    }
    return TRUE;
}

static gboolean append_character(Reader *r, gunichar character)
{
    char text[6];
    if (!character) character = 0xfffd;
    int size = g_unichar_to_utf8(character, text);
    return append_utf8(r, text, size);
}

static void begin_picture(Reader *r, Group *group)
{
    group->destination = PICTURE;
    group->own_picture = TRUE;
    r->picture = (MgRtfImage){.scale_x = 100, .scale_y = 100};
    r->picture_nibble = -1;
    r->picture_type_known = r->picture_invalid = FALSE;
    g_byte_array_set_size(r->picture_bytes, 0);
}

static void picture_word(Reader *r, const char *word, int value)
{
    if (!strcmp(word, "pngblip") || !strcmp(word, "jpegblip")) {
        r->picture.type = !strcmp(word, "pngblip") ? MG_RTF_PNG : MG_RTF_JPEG;
        r->picture_type_known = TRUE;
    } else if (value > 0) {
        if (!strcmp(word, "picw")) r->picture.width = value;
        else if (!strcmp(word, "pich")) r->picture.height = value;
        else if (!strcmp(word, "picwgoal")) r->picture.goal_width = value;
        else if (!strcmp(word, "pichgoal")) r->picture.goal_height = value;
        else if (!strcmp(word, "picscalex")) r->picture.scale_x = value;
        else if (!strcmp(word, "picscaley")) r->picture.scale_y = value;
    }
}

static void picture_hex(Reader *r, unsigned char byte)
{
    if (r->picture_invalid || g_ascii_isspace(byte)) return;
    int nibble = g_ascii_xdigit_value(byte);
    if (nibble < 0) {
        r->picture_invalid = TRUE;
    } else if (r->picture_nibble < 0) {
        r->picture_nibble = nibble;
    } else {
        unsigned char encoded = (r->picture_nibble << 4) | nibble;
        g_byte_array_append(r->picture_bytes, &encoded, 1);
        r->picture_nibble = -1;
    }
}

static gboolean finish_picture(Reader *r, gboolean preferred)
{
    if (!r->picture_type_known || r->picture_invalid || r->picture_nibble >= 0 ||
        !r->picture_bytes->len || r->picture_pixels >= MAX_DECODED_PICTURES)
        return TRUE;

    r->picture.data = g_byte_array_free_to_bytes(r->picture_bytes);
    r->picture_bytes = g_byte_array_new();
    gsize bytes = 0;
    GdkPixbuf *pixbuf = mg_rtf_decode_picture(&r->picture, MAX_DECODED_PICTURES - r->picture_pixels, &bytes);
    g_clear_pointer(&r->picture.data, g_bytes_unref);
    if (!pixbuf) return TRUE;

    MgRtfDocument *doc = r->document;
    MgRtfPicture picture = {doc->text->len, pixbuf};
    Group *parent = current(r);
    Destination destination = parent->destination;
    parent->destination = BODY;
    gboolean accepted = append_character(r, 0xfffc);
    parent->destination = destination;
    if (!accepted) {
        g_object_unref(pixbuf);
        return FALSE;
    }
    if (!doc->pictures) {
        doc->pictures = g_array_new(FALSE, FALSE, sizeof(MgRtfPicture));
        g_array_set_clear_func(doc->pictures, mg_rtf_picture_clear);
    }
    g_array_append_val(doc->pictures, picture);
    r->picture_pixels += bytes;
    if (preferred) r->preferred_picture_end = doc->text->len;
    return TRUE;
}

static gboolean flush_surrogate(Reader *r)
{
    if (!r->high_surrogate) return TRUE;
    r->high_surrogate = 0;
    return append_character(r, 0xfffd);
}

static int charset_page(int charset)
{
    switch (charset) {
    case 77: return 10000;
    case 128: return 932;
    case 129: return 949;
    case 130: return 1361;
    case 134: return 936;
    case 136: return 950;
    case 161: return 1253;
    case 162: return 1254;
    case 163: return 1258;
    case 177: return 1255;
    case 178: return 1256;
    case 186: return 1257;
    case 204: return 1251;
    case 222: return 874;
    case 238: return 1250;
    case 255: return 437;
    default: return 0;
    }
}

static int group_page(Reader *r)
{
    Group *g = current(r);
    if (g->destination == FONT_TABLE) {
        int page = g->font_page ? g->font_page : charset_page(g->font_charset);
        return page ? page : r->encoding;
    }
    const Font *font = font_for(r, g);
    return font && font->encoding ? font->encoding : r->encoding;
}

static gboolean append_converted(Reader *r, const char *text, gsize size)
{
    // Neither GTK text nor font names can contain an embedded NUL.
    while (size) {
        const char *zero = memchr(text, 0, size);
        gsize length = zero ? (gsize)(zero - text) : size;
        if (!append_utf8(r, text, length)) return FALSE;
        if (!zero) return TRUE;
        if (!append_character(r, 0xfffd)) return FALSE;
        size -= length + 1;
        text = zero + 1;
    }
    return TRUE;
}

static gboolean flush_encoded(Reader *r)
{
    if (!r->encoded->len) return TRUE;
    if (!flush_surrogate(r)) return FALSE;
    char *source = (char *)r->encoded->data;
    gsize remaining = r->encoded->len;
    gsize ascii = 0;
    while (ascii < remaining && (unsigned char)source[ascii] < 128) ascii++;
    gboolean accepted;
    if (ascii == remaining) {
        accepted = append_converted(r, source, remaining);
    } else {
        int page = group_page(r);
        char encoding[32];
        if (page == 65001) g_strlcpy(encoding, "UTF-8", sizeof(encoding));
        else if (page == 10000) g_strlcpy(encoding, "MACINTOSH", sizeof(encoding));
        else g_snprintf(encoding, sizeof(encoding), "CP%d", page);
        GIConv decoder = g_iconv_open("UTF-8", encoding);
        if (decoder == (GIConv)-1) return FALSE;
        accepted = TRUE;
        while (remaining && accepted) {
            char text[4096], *out = text;
            gsize space = sizeof(text);
            gsize result = g_iconv(decoder, &source, &remaining, &out, &space);
            int failure = errno;
            accepted = append_converted(r, text, sizeof(text) - space);
            if (accepted && result == (gsize)-1 && failure != E2BIG) {
                if (failure != EILSEQ && failure != EINVAL) {
                    accepted = FALSE;
                    break;
                }
                accepted = append_character(r, 0xfffd);
                source++;
                remaining--;
                g_iconv(decoder, NULL, NULL, NULL, NULL);
            }
        }
        g_iconv_close(decoder);
    }
    g_byte_array_set_size(r->encoded, 0);
    return accepted;
}

static gboolean flush_text(Reader *r)
{
    return flush_encoded(r) && flush_surrogate(r);
}

static gboolean emit_unicode(Reader *r, int value)
{
    if (value < -32768 || value > 65535 || !flush_encoded(r)) return FALSE;
    gunichar code = (guint16)value;
    r->fallback = current(r)->uc;
    if (code >= 0xd800 && code <= 0xdbff) {
        if (!flush_surrogate(r)) return FALSE;
        r->high_surrogate = code;
        return TRUE;
    }
    if (code >= 0xdc00 && code <= 0xdfff) {
        code = r->high_surrogate ? 0x10000 + ((r->high_surrogate - 0xd800) << 10) + code - 0xdc00 : 0xfffd;
        r->high_surrogate = 0;
    } else if (!flush_surrogate(r)) {
        return FALSE;
    }
    return append_character(r, code);
}

static gboolean end_font(Reader *r)
{
    if (!flush_text(r)) return FALSE;
    Group *g = current(r);
    const char *family = g_strstrip(r->font_name->str);
    if (g->font >= 0 && *family) {
        if (g_hash_table_size(r->font_table) == MAX_TABLE &&
            !g_hash_table_contains(r->font_table, GINT_TO_POINTER(g->font))) return FALSE;
        Font *font = g_new(Font, 1);
        font->name = g_string_chunk_insert_const(r->document->fonts, family);
        font->encoding = g->font_page ? g->font_page : charset_page(g->font_charset);
        g_hash_table_replace(r->font_table, GINT_TO_POINTER(g->font), font);
    }
    g_string_truncate(r->font_name, 0);
    return TRUE;
}

static gboolean end_color(Reader *r)
{
    if (r->colors->len == MAX_TABLE) return FALSE;
    int color = r->color_defined ? (r->red << 16) | (r->green << 8) | r->blue : -1;
    g_array_append_val(r->colors, color);
    r->red = r->green = r->blue = 0;
    r->color_defined = FALSE;
    return TRUE;
}

static void emit_byte(Reader *r, unsigned char byte)
{
    Destination dest = current(r)->destination;
    if (dest == BODY || dest == FONT_TABLE)
        g_byte_array_append(r->encoded, &byte, 1);
}

static int paragraph_numbering(Reader *r, Group *g)
{
    if (g->style.numbering || g->list <= 0) return g->style.numbering;
    gpointer list_id;
    if (!g_hash_table_lookup_extended(r->overrides, GINT_TO_POINTER(g->list), NULL, &list_id)) return 0;
    int index = GPOINTER_TO_INT(g_hash_table_lookup(r->list_ids, list_id)) - 1;
    if (index < 0 || (guint)index >= r->lists->len) return 0;
    List *list = &g_array_index(r->lists, List, index);
    return list->numbering[g->level];
}

static void end_paragraph(Reader *r)
{
    Group *g = current(r);
    int numbering = paragraph_numbering(r, g);
    GArray *runs = r->document->runs;
    for (guint i = r->paragraph_run; i < runs->len; i++) {
        MgRtfStyle *style = &g_array_index(runs, MgRtfRun, i).style;
        style->alignment = g->style.alignment;
        style->left = g->style.left;
        style->right = g->style.right;
        style->first = g->style.first;
        style->after = g->style.after;
        style->numbering = numbering;
    }
    if (r->paragraph_run > 0 && r->paragraph_run < runs->len) {
        MgRtfRun *previous = &g_array_index(runs, MgRtfRun, r->paragraph_run - 1);
        const MgRtfRun *first = &g_array_index(runs, MgRtfRun, r->paragraph_run);
        const MgRtfStyle *a = &previous->style;
        const MgRtfStyle *b = &first->style;
        if (same_character(a, b) && a->alignment == b->alignment && a->left == b->left &&
            a->right == b->right && a->first == b->first && a->after == b->after && a->numbering == b->numbering) {
            previous->end = first->end;
            g_array_remove_index(runs, r->paragraph_run);
        }
    }
    r->paragraph_run = runs->len;
}

static void change_effect(Group *g, unsigned effect, gboolean enabled)
{
    if (enabled) g->style.effects |= effect;
    else g->style.effects &= ~effect;
}

static gboolean enter_destination(Group *g, const char *word)
{
    if (!strcmp(word, "fonttbl")) g->destination = FONT_TABLE;
    else if (!strcmp(word, "colortbl")) g->destination = COLOR_TABLE;
    else if (!strcmp(word, "listtable")) {
        g->destination = LIST_TABLE;
        g->list = -1;
    } else if (!strcmp(word, "listoverridetable")) {
        g->destination = LIST_OVERRIDES;
    } else if (!strcmp(word, "pn")) {
        g->destination = NUMBERING;
        g->own_numbering = TRUE;
        g->style.numbering = 0;
    } else if (!strcmp(word, "upr")) {
        g->destination = UNICODE_ALTERNATIVE;
    } else if (!strcmp(word, "ud") && g->destination == UNICODE_ALTERNATIVE) {
        g->destination = BODY;
    } else {
        static const char *const ignored[] = {
            "annotation", "atnauthor", "atnid", "colorschememapping", "datastore",
            "datafield", "filetbl", "fldinst", "footer", "footerf", "footerl", "footerr",
            "footnote", "generator", "header", "headerf", "headerl", "headerr", "info",
            "listtext", "leveltext", "levelnumbers", "nonshppict", "object", "objdata",
            "pict", "pntext", "pntxta", "pntxtb", "rsidtbl", "shp", "shpinst", "shppict",
            "shprslt", "stylesheet", "themedata", "xmlnstbl"
        };
        for (guint i = 0; i < G_N_ELEMENTS(ignored); i++) {
            if (!strcmp(word, ignored[i])) {
                g->destination = IGNORE;
                return TRUE;
            }
        }
        return FALSE;
    }
    return TRUE;
}

static gboolean list_word(Reader *r, Group *g, const char *word, int value)
{
    if (!strcmp(word, "list")) {
        if (r->lists->len == MAX_TABLE) return FALSE;
        g->list = r->lists->len;
        g->level = -1;
        List list = {0};
        g_array_append_val(r->lists, list);
    } else if (g->list >= 0 && (guint)g->list < r->lists->len) {
        List *list = &g_array_index(r->lists, List, g->list);
        if (!strcmp(word, "listid")) {
            if (g_hash_table_size(r->list_ids) == MAX_TABLE &&
                !g_hash_table_contains(r->list_ids, GINT_TO_POINTER(value))) return FALSE;
            list->id = value;
            g_hash_table_insert(r->list_ids, GINT_TO_POINTER(list->id), GINT_TO_POINTER(g->list + 1));
        } else if (!strcmp(word, "listlevel")) {
            g->level = list->count++;
        } else if ((!strcmp(word, "levelnfc") || !strcmp(word, "levelnfcn")) &&
                   g->level >= 0 && g->level < (int)G_N_ELEMENTS(list->numbering)) {
            static const int numbering[] = {2, 6, 5, 4, 3};
            list->numbering[g->level] = value == 23 ? 1 :
                value >= 0 && value < (int)G_N_ELEMENTS(numbering) ? numbering[value] : 0;
        }
    }
    return TRUE;
}

static void numbering_word(Group *g, const char *word)
{
    static const char *const names[] = { "pnlvlblt", "pndec", "pnlcltr", "pnucltr", "pnlcrm", "pnucrm", "pnseq" };
    for (guint i = 0; i < G_N_ELEMENTS(names); i++)
        if (!strcmp(word, names[i])) g->style.numbering = i + 1;
}

static gboolean control_word(Reader *r, const char *word, gboolean has_value, int value)
{
    Group *g = current(r);
    if (!strcmp(word, "bin")) {
        if (!has_value || value < 0 || (gsize)value > r->length - r->position) return FALSE;
        if (g->destination == PICTURE && !r->picture_invalid) {
            if (r->picture_nibble >= 0) r->picture_invalid = TRUE;
            else g_byte_array_append(r->picture_bytes, r->data + r->position, value);
        }
        r->position += value;
    }
    if (r->fallback) {
        r->fallback--;
        return TRUE;
    }
    if (g->destination == IGNORE) return TRUE;
    if (g->destination == PICTURE) {
        picture_word(r, word, value);
        return TRUE;
    }
    if (g->destination == OBJECT) {
        if (!strcmp(word, "result")) {
            g->destination = BODY;
            g->starred = FALSE;
        }
        return TRUE;
    }
    if ((!strcmp(word, "u")) && (g->destination == BODY || g->destination == FONT_TABLE))
        return has_value && emit_unicode(r, value);
    if (!flush_text(r)) return FALSE;
    gboolean starred = g->starred;
    g->starred = FALSE;
    if (r->depth > 1 && g->destination == BODY && !strcmp(word, "object")) {
        // Rich Edit can publish a regular picture as the object's stored result.
        // Only that result enters the document. Object class and data stay opaque.
        g->destination = OBJECT;
        return TRUE;
    }
    if (r->depth > 1 && g->destination == BODY &&
        (!strcmp(word, "shppict") || !strcmp(word, "nonshppict"))) {
        g->preferred_picture = !strcmp(word, "shppict");
        gboolean duplicate = !g->preferred_picture && r->preferred_picture_end &&
            r->preferred_picture_end == r->document->text->len;
        g->destination = duplicate ? IGNORE : PICTURE_WRAPPER;
        return TRUE;
    }
    if (r->depth > 1 && (g->destination == BODY || g->destination == PICTURE_WRAPPER) &&
        !strcmp(word, "pict")) {
        begin_picture(r, g);
        return TRUE;
    }
    if (enter_destination(g, word)) return TRUE;
    if (starred) { g->destination = IGNORE; return TRUE; }
    if (!strcmp(word, "uc") && has_value) {
        if (value < 0 || value > 32767) return FALSE;
        g->uc = value;
        return TRUE;
    }
    if (g->destination == UNICODE_ALTERNATIVE) return TRUE;
    if (g->destination == COLOR_TABLE) {
        int *component = NULL;
        if (!strcmp(word, "red")) component = &r->red;
        else if (!strcmp(word, "green")) component = &r->green;
        else if (!strcmp(word, "blue")) component = &r->blue;
        if (component) {
            *component = CLAMP(value, 0, 255);
            r->color_defined = TRUE;
        }
        return TRUE;
    }
    if (g->destination == FONT_TABLE) {
        if (!strcmp(word, "f")) {
            g_string_truncate(r->font_name, 0);
            g->font = value;
            g->font_page = g->font_charset = 0;
        } else if (!strcmp(word, "fcharset")) g->font_charset = value;
        else if (!strcmp(word, "cpg")) g->font_page = value;
        return TRUE;
    }
    if (g->destination == LIST_TABLE) return list_word(r, g, word, value);
    if (g->destination == LIST_OVERRIDES) {
        if (!strcmp(word, "listoverride")) {
            g->own_override = TRUE;
            g->override_id = g->override_list = -1;
        } else if (!strcmp(word, "listid")) g->override_list = value;
        else if (!strcmp(word, "ls")) g->override_id = value;
        return TRUE;
    }
    if (g->destination == NUMBERING) {
        numbering_word(g, word);
        return TRUE;
    }
    if (!strcmp(word, "rtf")) {
        if (r->depth != 1 || r->valid_header || !has_value || value != 1) return FALSE;
        r->valid_header = TRUE;
    } else if (!r->valid_header) return FALSE;
    else if (!strcmp(word, "ansi")) r->encoding = 1252;
    else if (!strcmp(word, "mac")) r->encoding = 10000;
    else if (!strcmp(word, "pc")) r->encoding = 437;
    else if (!strcmp(word, "pca")) r->encoding = 850;
    else if (!strcmp(word, "ansicpg")) {
        if (!has_value || value < 1 || value > 65535) return FALSE;
        r->encoding = value;
    } else if (!strcmp(word, "deff")) {
        r->default_font = value;
        r->has_default_font = TRUE;
    } else if (!strcmp(word, "pard")) reset_paragraph(g);
    else if (!strcmp(word, "plain")) {
        reset_character(g);
        g->plain = TRUE;
        if (r->inherited) g->style.twips = r->inherited->twips;
    }
    else if (!strcmp(word, "f")) g->font = value;
    else if (!strcmp(word, "fs")) g->style.twips = CLAMP(value, 0, 3276) * 10;
    else if (!strcmp(word, "cf")) g->color = value;
    else if (!strcmp(word, "highlight") || !strcmp(word, "cb") || !strcmp(word, "chcbpat")) g->background = value;
    else if (!strcmp(word, "b")) change_effect(g, MG_RTF_BOLD, !has_value || value != 0);
    else if (!strcmp(word, "i")) change_effect(g, MG_RTF_ITALIC, !has_value || value != 0);
    else if (!strcmp(word, "ulnone")) change_effect(g, MG_RTF_UNDERLINE, FALSE);
    else if (!strcmp(word, "ul") || !strcmp(word, "uldb") || !strcmp(word, "ulw") ||
             !strcmp(word, "uld") || !strcmp(word, "ulwave"))
        change_effect(g, MG_RTF_UNDERLINE, !has_value || value != 0);
    else if (!strcmp(word, "strike") || !strcmp(word, "striked"))
        change_effect(g, MG_RTF_STRIKE, !has_value || value != 0);
    else if (!strcmp(word, "ql")) g->style.alignment = 1;
    else if (!strcmp(word, "qr")) g->style.alignment = 2;
    else if (!strcmp(word, "qc")) g->style.alignment = 3;
    else if (!strcmp(word, "qj")) g->style.alignment = 4;
    else if (!strcmp(word, "li")) g->style.left = CLAMP(value, -31680, 31680);
    else if (!strcmp(word, "ri")) g->style.right = CLAMP(value, -31680, 31680);
    else if (!strcmp(word, "fi")) g->style.first = CLAMP(value, -31680, 31680);
    else if (!strcmp(word, "sa")) g->style.after = CLAMP(value, 0, 31680);
    else if (!strcmp(word, "ls")) {
        g->list = value;
        g->style.numbering = 0;
    } else if (!strcmp(word, "ilvl")) g->level = CLAMP(value, 0, 8);
    else if (!strcmp(word, "par") || !strcmp(word, "sect") || !strcmp(word, "page")) {
        r->after_cr = FALSE;
        if (!append_character(r, '\n')) return FALSE;
        end_paragraph(r);
    } else {
        static const struct { const char *word; gunichar text; } characters[] = {
            {"tab", '\t'}, {"line", '\n'}, {"cell", '\t'}, {"row", '\n'}, {"emdash", 0x2014},
            {"endash", 0x2013}, {"emspace", 0x2003}, {"enspace", 0x2002}, {"qmspace", 0x2005},
            {"bullet", 0x2022}, {"lquote", 0x2018}, {"rquote", 0x2019}, {"ldblquote", 0x201c},
            {"rdblquote", 0x201d}, {"zwj", 0x200d}, {"zwnj", 0x200c},
            {"ltrmark", 0x200e}, {"rtlmark", 0x200f}
        };
        for (guint i = 0; i < G_N_ELEMENTS(characters); i++) {
            if (!strcmp(word, characters[i].word)) {
                if (characters[i].text == '\n') r->after_cr = FALSE;
                return append_character(r, characters[i].text);
            }
        }
    }
    return TRUE;
}

static gboolean read_control(Reader *r)
{
    if (r->position == r->length) return FALSE;
    unsigned char next = r->data[r->position++];
    if (g_ascii_isalpha(next)) {
        gsize start = r->position - 1;
        while (r->position < r->length && g_ascii_isalpha(r->data[r->position])) r->position++;
        gsize length = r->position - start;
        gboolean negative = r->position < r->length && r->data[r->position] == '-';
        if (negative) r->position++;
        gboolean has_value = r->position < r->length && g_ascii_isdigit(r->data[r->position]);
        int64_t number = 0;
        while (r->position < r->length && g_ascii_isdigit(r->data[r->position])) {
            number = number * 10 + r->data[r->position++] - '0';
            if (number > (int64_t)G_MAXINT + negative) return FALSE;
        }
        if (negative && !has_value) return FALSE;
        if (r->position < r->length && r->data[r->position] == ' ') r->position++;
        char word[64] = {0};
        if (length < sizeof(word)) memcpy(word, r->data + start, length);
        return control_word(r, word, has_value, negative ? -number : number);
    }
    if (next == '\'') {
        if (r->length - r->position < 2) return FALSE;
        int high = g_ascii_xdigit_value(r->data[r->position++]);
        int low = g_ascii_xdigit_value(r->data[r->position++]);
        if (high < 0 || low < 0) return FALSE;
        if (r->fallback) { r->fallback--; return TRUE; }
        emit_byte(r, (unsigned char)((high << 4) | low));
        return TRUE;
    }
    if (r->fallback) { r->fallback--; return TRUE; }
    if (next == '\\' || next == '{' || next == '}') {
        emit_byte(r, next);
        return TRUE;
    }
    if (!flush_text(r)) return FALSE;
    if (next == '*') current(r)->starred = TRUE;
    else if (next == '~') return append_character(r, 0x00a0);
    else if (next == '-') return append_character(r, 0x00ad);
    else if (next == '_') return append_character(r, 0x2011);
    else if (next == '\n' || next == '\r') {
        if (next == '\r' && r->position < r->length && r->data[r->position] == '\n') r->position++;
        r->after_cr = FALSE;
        if (!append_character(r, '\n')) return FALSE;
        if (current(r)->destination == BODY) end_paragraph(r);
    }
    return TRUE;
}

static gboolean read_document(Reader *r)
{
    Group initial = { .destination = BODY, .uc = 1 };
    reset_character(&initial);
    reset_paragraph(&initial);
    if (r->inherited) {
        initial.style.twips = r->inherited->twips;
        initial.style.effects = r->inherited->effects;
    }
    r->stack[0] = initial;
    r->depth = 1;
    r->position = 1;
    while (r->position < r->length) {
        unsigned char byte = r->data[r->position++];
        Group *g = current(r);
        if (byte == '{') {
            if (r->depth == MAX_DEPTH || !flush_text(r)) return FALSE;
            r->fallback = 0;
            Group child = *g;
            child.own_numbering = child.own_override = FALSE;
            child.own_picture = FALSE;
            if (g->destination == PICTURE) child.destination = IGNORE;
            r->stack[r->depth++] = child;
        } else if (byte == '}') {
            if (!flush_text(r)) return FALSE;
            r->fallback = 0;
            if (r->depth == 1) {
                if (!r->valid_header) return FALSE;
                end_paragraph(r);
                while (r->position < r->length && g_ascii_isspace(r->data[r->position])) r->position++;
                if (r->position < r->length && r->data[r->position] == 0) r->position++;
                while (r->position < r->length && g_ascii_isspace(r->data[r->position])) r->position++;
                return r->position == r->length;
            }
            if (g->own_numbering && g->destination == NUMBERING)
                r->stack[r->depth - 2].style.numbering = g->style.numbering;
            if (g->own_override && g->destination == LIST_OVERRIDES && g->override_id > 0) {
                if (g_hash_table_size(r->overrides) == MAX_TABLE &&
                    !g_hash_table_contains(r->overrides, GINT_TO_POINTER(g->override_id))) return FALSE;
                g_hash_table_insert(r->overrides, GINT_TO_POINTER(g->override_id), GINT_TO_POINTER(g->override_list));
            }
            gboolean picture = g->own_picture;
            gboolean preferred = g->preferred_picture;
            r->depth--;
            if (picture && !finish_picture(r, preferred)) return FALSE;
        } else if (byte == '\\') {
            if (!read_control(r)) return FALSE;
        } else if (byte != '\r' && byte != '\n') {
            if (r->fallback) r->fallback--;
            else if (g->destination == PICTURE) picture_hex(r, byte);
            else if (g->starred && g_ascii_isspace(byte)) continue;
            else if (g->starred) g->destination = IGNORE;
            else if (byte == ';' && g->destination == FONT_TABLE) {
                if (!end_font(r)) return FALSE;
            } else if (byte == ';' && g->destination == COLOR_TABLE) {
                if (!end_color(r)) return FALSE;
            } else emit_byte(r, byte);
        }
    }
    return FALSE;
}

gboolean mg_rtf_parse(const unsigned char *data, gsize size, const MgRtfStyle *inherited,
                      MgRtfDocument *document)
{
    if (!document || !data || size < 7 || size > MG_RTF_MAX_BYTES || memcmp(data, "{\\rtf", 5))
        return FALSE;
    Reader *r = g_new0(Reader, 1);
    r->data = data;
    r->length = size;
    r->document = document;
    r->inherited = inherited;
    document->text = g_string_new(NULL);
    document->runs = g_array_new(FALSE, FALSE, sizeof(MgRtfRun));
    document->fonts = g_string_chunk_new(4096);
    document->has_terminal = FALSE;
    r->font_table = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, g_free);
    r->overrides = g_hash_table_new(g_direct_hash, g_direct_equal);
    r->list_ids = g_hash_table_new(g_direct_hash, g_direct_equal);
    r->colors = g_array_new(FALSE, FALSE, sizeof(int));
    r->lists = g_array_new(FALSE, FALSE, sizeof(List));
    r->encoded = g_byte_array_new();
    r->picture_bytes = g_byte_array_new();
    r->font_name = g_string_new(NULL);
    r->encoding = 1252;
    gboolean accepted = read_document(r);
    if (accepted && !inherited) {
        Group *body = current(r);
        MgRtfStyle terminal = body_style(r, body);
        terminal.numbering = paragraph_numbering(r, body);
        if (document->text->len && document->text->str[document->text->len - 1] == '\n') {
            MgRtfRun *last = &g_array_index(document->runs, MgRtfRun, document->runs->len - 1);
            terminal = last->style;
            g_string_truncate(document->text, document->text->len - 1);
            if (--last->end == last->start) g_array_set_size(document->runs, document->runs->len - 1);
        }
        if (!document->text->len || document->text->str[document->text->len - 1] == '\n') {
            document->terminal = terminal;
            document->has_terminal = TRUE;
        }
    }
    g_string_free(r->font_name, TRUE);
    g_byte_array_unref(r->picture_bytes);
    g_byte_array_unref(r->encoded);
    g_array_unref(r->lists);
    g_array_unref(r->colors);
    g_hash_table_destroy(r->list_ids);
    g_hash_table_destroy(r->overrides);
    g_hash_table_destroy(r->font_table);
    g_free(r);
    return accepted;
}
