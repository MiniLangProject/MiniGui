/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_rtf.h"
#include <string.h>

static const char picture_key[] = "minigui-rtf-picture";

typedef struct {
    const MgRtfImage *image;
    gsize budget;
    int source_width, source_height;
    gboolean accepted;
} PictureSize;

static gboolean fits_picture(int width, int height, gsize budget)
{
    return width > 0 && height > 0 && (gsize)height <= budget / 4 / width;
}

static int target_dimension(int source, int goal, int scale)
{
    int64_t twips = goal > 0 ? goal : (int64_t)source * 15;
    int64_t pixels = (twips * scale + 750) / 1500;
    return CLAMP(pixels, 1, G_MAXINT);
}

static void prepare_picture_size(GdkPixbufLoader *loader, int width, int height, PictureSize *size)
{
    size->source_width = width;
    size->source_height = height;
    // Bound the source before applying the goal size to compressed pictures.
    if (fits_picture(width, height, size->budget)) {
        int target_width = target_dimension(width, size->image->goal_width, size->image->scale_x);
        int target_height = target_dimension(height, size->image->goal_height, size->image->scale_y);
        if (fits_picture(target_width, target_height, size->budget)) {
            size->accepted = TRUE;
            gdk_pixbuf_loader_set_size(loader, target_width, target_height);
            return;
        }
    }
    gdk_pixbuf_loader_set_size(loader, 1, 1);
}

static void free_image(gpointer data)
{
    MgRtfImage *image = data;
    g_bytes_unref(image->data);
    g_free(image);
}

GdkPixbuf *mg_rtf_decode_picture(const MgRtfImage *image, gsize budget, gsize *decoded_bytes)
{
    GdkPixbufLoader *loader = gdk_pixbuf_loader_new_with_type(
        image->type == MG_RTF_PNG ? "png" : "jpeg", NULL);
    if (!loader) return NULL;

    PictureSize size = {.image = image, .budget = budget};
    g_signal_connect(loader, "size-prepared", G_CALLBACK(prepare_picture_size), &size);
    gsize length;
    const guchar *data = g_bytes_get_data(image->data, &length);
    gboolean valid = TRUE;
    for (gsize offset = 0; offset < length && valid;) {
        gsize chunk = MIN(length - offset, 4096);
        valid = gdk_pixbuf_loader_write(loader, data + offset, chunk, NULL);
        if (size.source_width && !size.accepted) valid = FALSE;
        offset += chunk;
    }
    gboolean closed = gdk_pixbuf_loader_close(loader, NULL);
    GdkPixbuf *pixbuf = gdk_pixbuf_loader_get_pixbuf(loader);
    if (valid && closed && size.accepted && pixbuf && gdk_pixbuf_get_byte_length(pixbuf) <= budget) {
        MgRtfImage *stored = g_new(MgRtfImage, 1);
        *stored = *image;
        stored->data = g_bytes_ref(image->data);
        if (stored->width <= 0) stored->width = size.source_width;
        if (stored->height <= 0) stored->height = size.source_height;
        g_object_set_data_full(G_OBJECT(pixbuf), picture_key, stored, free_image);
        *decoded_bytes = gdk_pixbuf_get_byte_length(pixbuf);
        g_object_ref(pixbuf);
    } else {
        pixbuf = NULL;
    }
    g_object_unref(loader);
    return pixbuf;
}

const MgRtfImage *mg_rtf_picture_image(GdkPixbuf *pixbuf)
{
    return pixbuf ? g_object_get_data(G_OBJECT(pixbuf), picture_key) : NULL;
}

gsize mg_rtf_picture_bytes(GdkPixbuf *pixbuf)
{
    const MgRtfImage *image = mg_rtf_picture_image(pixbuf);
    return gdk_pixbuf_get_byte_length(pixbuf) +
        (image ? sizeof(*image) + g_bytes_get_size(image->data) : 0);
}

void mg_rtf_picture_clear(gpointer item)
{
    MgRtfPicture *picture = item;
    g_object_unref(picture->pixbuf);
}

void mg_rtf_insert_payload(GtkTextBuffer *buffer, GtkTextIter *at, const char *text, gsize length,
                           const GArray *pictures)
{
    gsize from = 0;
    for (guint index = 0; pictures && index < pictures->len; index++) {
        const MgRtfPicture *picture = &g_array_index(pictures, MgRtfPicture, index);
        if (picture->offset > from)
            gtk_text_buffer_insert(buffer, at, text + from, picture->offset - from);
        gtk_text_buffer_insert_pixbuf(buffer, at, picture->pixbuf);
        from = picture->offset + sizeof(MG_RTF_OBJECT_MARKER) - 1;
    }
    if (from < length) gtk_text_buffer_insert(buffer, at, text + from, length - from);
}

char *mg_rtf_plain_text(const GtkTextIter *start, const GtkTextIter *end, gboolean include_hidden)
{
    char *slice = gtk_text_iter_get_slice(start, end);
    const char *marker = strstr(slice, MG_RTF_OBJECT_MARKER);
    if (!marker) {
        if (include_hidden) return slice;
        g_free(slice);
        return gtk_text_iter_get_visible_text(start, end);
    }

    GString *text = g_string_new(NULL);
    GtkTextIter cursor = *start;
    const char *from = slice;
    while (marker) {
        GtkTextIter at = cursor;
        gtk_text_iter_forward_chars(&at, g_utf8_pointer_to_offset(from, marker));
        char *part = include_hidden ? gtk_text_iter_get_text(&cursor, &at)
                                    : gtk_text_iter_get_visible_text(&cursor, &at);
        g_string_append(text, part);
        g_free(part);
        cursor = at;
        gtk_text_iter_forward_char(&cursor);
        char *visible = include_hidden ? NULL : gtk_text_iter_get_visible_slice(&at, &cursor);
        if (include_hidden || *visible) {
            // Rich Edit returns a plain-text space at an embedded object's position.
            gboolean object = gtk_text_iter_get_pixbuf(&at) || gtk_text_iter_get_child_anchor(&at);
            g_string_append(text, object ? " " : MG_RTF_OBJECT_MARKER);
        }
        g_free(visible);
        from = marker + sizeof(MG_RTF_OBJECT_MARKER) - 1;
        marker = strstr(from, MG_RTF_OBJECT_MARKER);
    }
    char *tail = include_hidden ? gtk_text_iter_get_text(&cursor, end)
                                : gtk_text_iter_get_visible_text(&cursor, end);
    g_string_append(text, tail);
    g_free(tail);
    g_free(slice);
    return g_string_free(text, FALSE);
}
