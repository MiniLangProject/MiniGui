/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MINIGUI_RTF_H
#define MINIGUI_RTF_H

#include "minigui_host.h"

#define MG_RTF_MAX_BYTES (16U * 1024U * 1024U)
#define MG_RTF_MAX_RUNS 65536U
#define MG_RTF_NUMBERING "minigui-rtf-numbering"
#define MG_RTF_LEFT_TWIPS "minigui-rtf-left-twips"
#define MG_RTF_FIRST_TWIPS "minigui-rtf-first-twips"
#define MG_RTF_AFTER_TWIPS "minigui-rtf-after-twips"

static inline int mg_rtf_pixels(int twips)
{
    return (int)(((int64_t)twips + (twips < 0 ? -7 : 7)) / 15);
}

static inline int mg_rtf_tag_twips(GtkTextTag *tag, const char *key, int rendered_pixels)
{
    const int *exact = g_object_get_data(G_OBJECT(tag), key);
    if (exact) return *exact;
    return CLAMP((int64_t)rendered_pixels * 15, G_MININT, G_MAXINT);
}

/* RTF first-line indent locates the marker, before the tab to the text. */
static inline int mg_rtf_list_marker_margin(int left, int first)
{
    return MAX(0, mg_rtf_pixels(CLAMP((int64_t)left + first, G_MININT, G_MAXINT)));
}

enum {
    MG_RTF_BOLD = 1,
    MG_RTF_ITALIC = 2,
    MG_RTF_UNDERLINE = 4,
    MG_RTF_STRIKE = 8
};

typedef struct {
    const char *font;
    int twips, foreground, background;
    unsigned effects;
    int alignment, left, first, after, numbering;
} MgRtfStyle;

typedef struct {
    gsize start, end;
    MgRtfStyle style;
} MgRtfRun;

typedef struct {
    GString *text;
    GArray *runs;
    GStringChunk *fonts;
    MgRtfStyle terminal;
    gboolean has_terminal;
} MgRtfDocument;

/* RTF font size and paragraph measurements use twips. Colors are RGB or -1.
 * Alignment values follow Rich Edit (1 left, 2 right, 3 center, 4 justify).
 * A null font and zero size inherit the editor default. */
gboolean mg_rtf_parse(const unsigned char *data, gsize size, gboolean selection, MgRtfDocument *document);
GString *mg_rtf_export(GtkTextBuffer *buffer, gboolean selection);
/* The returned style's font string belongs to the caller. */
MgRtfStyle mg_rtf_style_at(GtkTextBuffer *buffer, const GtkTextIter *at);
GtkTextTag *mg_rtf_terminal_tag(GtkTextBuffer *buffer);
void mg_rtf_install(GtkTextView *view, Node *node);
void mg_rtf_lists_install(GtkTextView *view);
void mg_rtf_number_label(char label[32], int numbering, int counter);

GtkTextView *mg_rtf_view(Node *node);
void mg_rtf_change_begin(Node *node);
void mg_rtf_change_end(Node *node, GtkTextBuffer *buffer);
void mg_rtf_iter_at_utf16(GtkTextBuffer *buffer, int64_t offset, GtkTextIter *iter);

#endif
