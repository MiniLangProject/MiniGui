/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MINIGUI_RTF_HISTORY_H
#define MINIGUI_RTF_HISTORY_H

#include <gtksourceview/gtksource.h>

typedef struct MgRtfSpan MgRtfSpan;

typedef struct {
    int start, end;
} MgRtfRange;

/* Ranges use GTK character offsets. Captured tags remain in the same buffer.
 * A capture returns NULL when it cannot be represented within the byte budget. */
MgRtfSpan *mg_rtf_span_capture(const GtkTextIter *start, const GtkTextIter *end, gsize budget);
gsize mg_rtf_span_size(const MgRtfSpan *span);
int mg_rtf_span_length(const MgRtfSpan *span);
void mg_rtf_span_insert(GtkTextBuffer *buffer, int offset, const MgRtfSpan *span);
void mg_rtf_span_free(MgRtfSpan *span);

/* Return the intervals whose membership will change when applying or removing
 * the tag. An empty array indicates a no-op. */
GArray *mg_rtf_tag_changes(GtkTextTag *tag, const GtkTextIter *start, const GtkTextIter *end,
                         gboolean applying, gsize budget);

void mg_rtf_history_install(GtkSourceBuffer *buffer);
gboolean mg_rtf_history_accepts_paragraph_edits(GtkTextBuffer *buffer);
GtkTextTag *mg_rtf_terminal_tag(GtkTextBuffer *buffer);
void mg_rtf_set_terminal_tag(GtkTextBuffer *buffer, GtkTextTag *tag);

#endif
