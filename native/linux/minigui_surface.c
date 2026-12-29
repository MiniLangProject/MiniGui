/* Copyright 2026 Nils Kopal. SPDX-License-Identifier: Apache-2.0 */
#include <gtk/gtk.h>
#ifdef GDK_WINDOWING_X11
#include <gdk/gdkx.h>
#endif
#include <libayatana-appindicator/app-indicator.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "minigui_host.h"

enum { CLOSE = 1, REDRAW, RESIZE, DPI_CHANGED, CAPTURE_LOST, DOWN, UP, MOVE, WHEEL, KEY,
       TRAY_RESTORE, TRAY_EXIT };

typedef struct {
    int32_t kind, key, x, y, modifiers, count;
    char text[8];
} SurfaceEvent;

typedef struct {
    GtkWidget *window, *area, *overlay;
    Node *host;
    cairo_surface_t *back, *front;
    cairo_t *paint;
    PangoLayout *layout;
    GtkIMContext *input;
    GQueue events;
    GHashTable *images;
    AppIndicator *tray;
    GtkWidget *tray_menu, *tray_restore_item;
    GDBusConnection *notification_bus;
    guint notification_id, notification_subscription;
    char *result;
    int width, height, scale, clips;
    int input_modifiers, font_size, font_bold;
    char *font_family;
    gboolean present_pending;
    unsigned buttons, last_button;
    guint32 last_click;
    int last_x, last_y, click_count;
    int normal_x, normal_y, normal_width, normal_height;
    double wheel;
} Surface;

static void close_tray(Surface *s);
GtkWidget *mg_accessible_canvas_new(void);

GtkWidget *mgs_accessibility_widget(void *surface)
{
    return ((Surface *)surface)->area;
}

static void enqueue(Surface *s, SurfaceEvent event)
{
    SurfaceEvent *last = g_queue_peek_tail(&s->events);
    if (last && last->kind == event.kind && (event.kind == MOVE || event.kind == RESIZE)) {
        *last = event;
        return;
    }
    if (g_queue_get_length(&s->events) >= 4096) {
        if (event.kind == MOVE) return;
        g_free(g_queue_pop_head(&s->events));
    }
    SurfaceEvent *copy = g_new(SurfaceEvent, 1);
    *copy = event;
    g_queue_push_tail(&s->events, copy);
}

static void free_buffers(Surface *s)
{
    if (s->paint) cairo_destroy(s->paint);
    if (s->front) cairo_surface_destroy(s->front);
    if (s->back) cairo_surface_destroy(s->back);
}

static gboolean resize_buffers(Surface *s, int width, int height, int scale)
{
    if (s->width == width && s->height == height && s->scale == scale) return TRUE;
    cairo_surface_t *back = cairo_image_surface_create(CAIRO_FORMAT_RGB24, width, height);
    cairo_surface_t *front = cairo_image_surface_create(CAIRO_FORMAT_RGB24, width, height);
    if (cairo_surface_status(back) != CAIRO_STATUS_SUCCESS || cairo_surface_status(front) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(back);
        cairo_surface_destroy(front);
        return FALSE;
    }
    if (s->front) {
        cairo_t *copy = cairo_create(front);
        cairo_set_source_surface(copy, s->front, 0, 0);
        cairo_paint(copy);
        cairo_destroy(copy);
    }
    free_buffers(s);
    s->back = back;
    s->front = front;
    s->paint = cairo_create(back);
    s->clips = 0;
    s->width = width;
    s->height = height;
    s->scale = scale;
    return TRUE;
}

static void allocate(GtkWidget *area, GtkAllocation *size, Surface *s)
{
    int scale = gtk_widget_get_scale_factor(area);
    int width = size->width * scale, height = size->height * scale;
    if (width == s->width && height == s->height && scale == s->scale) return;
    gboolean dpi_changed = s->scale != scale;
    if (!resize_buffers(s, width, height, scale)) return;
    if (dpi_changed) enqueue(s, (SurfaceEvent){ .kind = DPI_CHANGED, .key = scale * 96 });
    enqueue(s, (SurfaceEvent){ .kind = RESIZE });
}

static void scale_changed(GtkWidget *area, GParamSpec *property, Surface *s)
{
    GtkAllocation size;
    gtk_widget_get_allocation(area, &size);
    allocate(area, &size, s);
    gtk_widget_queue_draw(area);
}

static gboolean draw(GtkWidget *area, cairo_t *cr, Surface *s)
{
    if (!s->present_pending) enqueue(s, (SurfaceEvent){ .kind = REDRAW });
    s->present_pending = FALSE;
    cairo_scale(cr, 1.0 / s->scale, 1.0 / s->scale);
    cairo_set_source_surface(cr, s->front, 0, 0);
    cairo_paint(cr);
    return TRUE;
}

static gboolean close_requested(GtkWidget *window, GdkEvent *event, Surface *s)
{
    enqueue(s, (SurfaceEvent){ .kind = CLOSE });
    return TRUE;
}

static gboolean configured(GtkWidget *window, GdkEventConfigure *event, Surface *s)
{
    GdkWindowState state = gdk_window_get_state(gtk_widget_get_window(window));
    if (!(state & GDK_WINDOW_STATE_MAXIMIZED) && !gtk_window_is_maximized(GTK_WINDOW(window))) {
        gtk_window_get_position(GTK_WINDOW(window), &s->normal_x, &s->normal_y);
        gtk_window_get_size(GTK_WINDOW(window), &s->normal_width, &s->normal_height);
    }
    return FALSE;
}

static int modifiers(guint state)
{
    return ((state & GDK_CONTROL_MASK) ? 1 : 0) |
           ((state & GDK_SHIFT_MASK) ? 2 : 0) |
           ((state & GDK_MOD1_MASK) ? 4 : 0);
}

static int command_key(guint key)
{
    switch (key) {
    case GDK_KEY_Return: case GDK_KEY_KP_Enter: return 13;
    case GDK_KEY_BackSpace: return 8;
    case GDK_KEY_Escape: return 27;
    case GDK_KEY_Tab: case GDK_KEY_ISO_Left_Tab: case GDK_KEY_KP_Tab: return 9;
    case GDK_KEY_Delete: case GDK_KEY_KP_Delete: return 46;
    case GDK_KEY_Insert: case GDK_KEY_KP_Insert: return 45;
    case GDK_KEY_Left: case GDK_KEY_KP_Left: return 37;
    case GDK_KEY_Up: case GDK_KEY_KP_Up: return 38;
    case GDK_KEY_Right: case GDK_KEY_KP_Right: return 39;
    case GDK_KEY_Down: case GDK_KEY_KP_Down: return 40;
    case GDK_KEY_Home: case GDK_KEY_KP_Home: return 36;
    case GDK_KEY_End: case GDK_KEY_KP_End: return 35;
    case GDK_KEY_Page_Up: case GDK_KEY_KP_Page_Up: return 33;
    case GDK_KEY_Page_Down: case GDK_KEY_KP_Page_Down: return 34;
    default: return key >= GDK_KEY_F1 && key <= GDK_KEY_F24 ? 112 + key - GDK_KEY_F1 : 0;
    }
}

static void text_committed(GtkIMContext *input, const char *text, Surface *s)
{
    for (const char *start = text; *start;) {
        const char *end = g_utf8_next_char(start);
        SurfaceEvent event = { .kind = KEY, .key = g_utf8_get_char(start),
            .modifiers = s->input_modifiers, .count = 1 };
        memcpy(event.text, start, end - start);
        enqueue(s, event);
        start = end;
    }
}

static gboolean focus_changed(GtkWidget *area, GdkEventFocus *event, Surface *s)
{
    if (event->in) gtk_im_context_focus_in(s->input);
    else gtk_im_context_focus_out(s->input);
    return FALSE;
}

static gboolean key_pressed(GtkWidget *widget, GdkEventKey *event, Surface *s)
{
    if (event->is_modifier) return FALSE;
    SurfaceEvent input = { .kind = KEY, .modifiers = modifiers(event->state), .count = 1 };
    input.key = command_key(event->keyval);
    if (!input.key) {
        gboolean altgr = (event->state & GDK_MOD5_MASK) != 0;
        gboolean command = (input.modifiers & 5) != 0 && !altgr;
        if (!command) {
            s->input_modifiers = input.modifiers;
            if (gtk_im_context_filter_keypress(s->input, event)) return TRUE;
        }
        guint keyval = command ? gdk_keyval_to_upper(event->keyval) : event->keyval;
        gunichar code = gdk_keyval_to_unicode(keyval);
        if (!code || !g_unichar_isprint(code)) return FALSE;
        input.key = code;
        if (!command) g_unichar_to_utf8(code, input.text);
    }
    enqueue(s, input);
    return (input.modifiers & 4) == 0;
}

static gboolean key_released(GtkWidget *widget, GdkEventKey *event, Surface *s)
{
    return gtk_im_context_filter_keypress(s->input, event);
}

static gboolean button_changed(GtkWidget *area, GdkEventButton *event, Surface *s)
{
    if (event->button < 1 || event->button > 3) return FALSE;
    if (event->type != GDK_BUTTON_PRESS && event->type != GDK_BUTTON_RELEASE) return TRUE;
    gboolean pressed = event->type == GDK_BUTTON_PRESS;
    int count = 1;
    if (pressed) {
        int time = 0, distance = 0;
        g_object_get(gtk_widget_get_settings(area), "gtk-double-click-time", &time,
                     "gtk-double-click-distance", &distance, NULL);
        gboolean double_click = s->last_button == event->button && s->click_count == 1 &&
            event->time - s->last_click <= (guint)time &&
            fabs(event->x - s->last_x) <= distance && fabs(event->y - s->last_y) <= distance;
        count = double_click ? 2 : 1;
        s->last_button = event->button;
        s->last_click = event->time;
        s->last_x = event->x;
        s->last_y = event->y;
        s->click_count = count;
        s->buttons |= 1U << event->button;
        gtk_widget_grab_focus(area);
    } else {
        s->buttons &= ~(1U << event->button);
    }
    enqueue(s, (SurfaceEvent){ pressed ? DOWN : UP, event->button,
        event->x * s->scale, event->y * s->scale, modifiers(event->state), count, "" });
    return TRUE;
}

static gboolean motion(GtkWidget *area, GdkEventMotion *event, Surface *s)
{
    enqueue(s, (SurfaceEvent){ MOVE, 0, event->x * s->scale, event->y * s->scale,
        modifiers(event->state), 1, "" });
    return TRUE;
}

static gboolean scroll(GtkWidget *area, GdkEventScroll *event, Surface *s)
{
    double dx, dy;
    if (gdk_event_get_scroll_deltas((GdkEvent *)event, &dx, &dy)) s->wheel -= dy;
    else if (event->direction == GDK_SCROLL_UP) s->wheel += 1;
    else if (event->direction == GDK_SCROLL_DOWN) s->wheel -= 1;
    int steps = (int)s->wheel;
    if (steps) {
        s->wheel -= steps;
        enqueue(s, (SurfaceEvent){ WHEEL, steps, event->x * s->scale, event->y * s->scale,
            modifiers(event->state), 1, "" });
    }
    return TRUE;
}

static gboolean grab_broken(GtkWidget *area, GdkEventGrabBroken *event, Surface *s)
{
    if (s->buttons && !event->keyboard) {
        s->buttons = 0;
        enqueue(s, (SurfaceEvent){ .kind = CAPTURE_LOST });
    }
    return FALSE;
}

Surface *mgs_open(const char *title, int width, int height, int transient, int percent,
                  int x, int y, int placed, int maximized)
{
    if (!gtk_init_check(NULL, NULL)) return NULL;
    gboolean centered = placed == 2;
    if (centered) placed = 0;
    Surface *s = g_new0(Surface, 1);
    s->window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    s->area = mg_accessible_canvas_new();
    s->overlay = gtk_overlay_new();
    gtk_container_add(GTK_CONTAINER(s->overlay), s->area);
    gtk_container_add(GTK_CONTAINER(s->window), s->overlay);
    if (transient) {
        gtk_window_set_decorated(GTK_WINDOW(s->window), FALSE);
        gtk_window_set_skip_taskbar_hint(GTK_WINDOW(s->window), TRUE);
    }
    gtk_widget_realize(s->window);
    int scale = gtk_widget_get_scale_factor(s->window);
    if ((percent || transient || centered) && !placed) {
        GdkDisplay *display = gtk_widget_get_display(s->window);
        GdkMonitor *monitor = gdk_display_get_monitor_at_window(display, gtk_widget_get_window(s->window));
        GdkSeat *seat = gdk_display_get_default_seat(display);
        GdkDevice *pointer = seat ? gdk_seat_get_pointer(seat) : NULL;
        if (pointer) {
            GdkScreen *screen = NULL;
            int pointer_x = 0, pointer_y = 0;
            gdk_device_get_position(pointer, &screen, &pointer_x, &pointer_y);
            if (screen) monitor = gdk_display_get_monitor_at_point(display, pointer_x, pointer_y);
        }
        if (monitor) {
            GdkRectangle area;
            gdk_monitor_get_workarea(monitor, &area);
            if (percent) {
                width = MAX(1, area.width * percent / 100) * scale;
                height = MAX(1, area.height * percent / 100) * scale;
            }
            if (centered) {
                mg_monitor_center(monitor, (width + scale - 1) / scale,
                                  (height + scale - 1) / scale, &x, &y);
                x *= scale;
                y *= scale;
            } else {
                x = (area.x + (area.width - width / scale) / 2) * scale;
                y = (area.y + (area.height - height / scale) / 2) * scale;
            }
            placed = TRUE;
        }
    }
    if (!resize_buffers(s, width, height, scale)) {
        gtk_widget_destroy(s->window);
        g_free(s);
        return NULL;
    }
    s->images = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, (GDestroyNotify)cairo_surface_destroy);
    s->layout = gtk_widget_create_pango_layout(s->area, NULL);
    s->input = gtk_im_multicontext_new();
    gtk_im_context_set_use_preedit(s->input, FALSE);
    g_signal_connect(s->input, "commit", G_CALLBACK(text_committed), s);
    s->normal_x = x / scale;
    s->normal_y = y / scale;
    s->normal_width = (width + scale - 1) / scale;
    s->normal_height = (height + scale - 1) / scale;
    gtk_window_set_title(GTK_WINDOW(s->window), title);
    gtk_window_set_default_size(GTK_WINDOW(s->window), s->normal_width, s->normal_height);
    if (placed) gtk_window_move(GTK_WINDOW(s->window), s->normal_x, s->normal_y);
    if (maximized) gtk_window_maximize(GTK_WINDOW(s->window));
    gtk_widget_set_can_focus(s->area, TRUE);
    gtk_widget_add_events(s->area, GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK |
        GDK_POINTER_MOTION_MASK | GDK_SCROLL_MASK | GDK_SMOOTH_SCROLL_MASK |
        GDK_KEY_PRESS_MASK | GDK_KEY_RELEASE_MASK | GDK_FOCUS_CHANGE_MASK);
    g_signal_connect(s->window, "delete-event", G_CALLBACK(close_requested), s);
    g_signal_connect(s->window, "configure-event", G_CALLBACK(configured), s);
    g_signal_connect(s->area, "size-allocate", G_CALLBACK(allocate), s);
    g_signal_connect(s->area, "notify::scale-factor", G_CALLBACK(scale_changed), s);
    g_signal_connect(s->area, "draw", G_CALLBACK(draw), s);
    g_signal_connect(s->area, "key-press-event", G_CALLBACK(key_pressed), s);
    g_signal_connect(s->area, "key-release-event", G_CALLBACK(key_released), s);
    g_signal_connect(s->area, "focus-in-event", G_CALLBACK(focus_changed), s);
    g_signal_connect(s->area, "focus-out-event", G_CALLBACK(focus_changed), s);
    g_signal_connect(s->area, "button-press-event", G_CALLBACK(button_changed), s);
    g_signal_connect(s->area, "button-release-event", G_CALLBACK(button_changed), s);
    g_signal_connect(s->area, "motion-notify-event", G_CALLBACK(motion), s);
    g_signal_connect(s->area, "scroll-event", G_CALLBACK(scroll), s);
    g_signal_connect(s->area, "grab-broken-event", G_CALLBACK(grab_broken), s);
    gtk_widget_show_all(s->window);
    gtk_im_context_set_client_window(s->input, gtk_widget_get_window(s->area));
    gtk_widget_grab_focus(s->area);
    enqueue(s, (SurfaceEvent){ .kind = REDRAW });
    return s;
}

Node *mgs_host(Surface *s, int64_t id)
{
    if (!s->host) s->host = mg_attach_surface(s->window, GTK_OVERLAY(s->overlay), id);
    return s->host;
}

void mgs_close(Surface *s)
{
    close_tray(s);
    gtk_im_context_set_client_window(s->input, NULL);
    if (s->host) mg_release_surface(s->host);
    gtk_widget_destroy(s->window);
    while (!g_queue_is_empty(&s->events)) g_free(g_queue_pop_head(&s->events));
    g_hash_table_destroy(s->images);
    g_object_unref(s->input);
    g_object_unref(s->layout);
    free_buffers(s);
    g_free(s->result);
    g_free(s->font_family);
    g_free(s);
}

int mgs_poll(Surface *s, unsigned char *packet)
{
    for (int i = 0; i < 64 && g_queue_is_empty(&s->events); i++) {
        if (!g_main_context_iteration(NULL, FALSE)) break;
    }
    SurfaceEvent *event = g_queue_pop_head(&s->events);
    int32_t values[] = { event ? event->key : 0, event ? event->x : 0, event ? event->y : 0,
        event ? event->modifiers : 0, event && event->count ? event->count : 1,
        s->width, s->height, s->scale * 96 };
    memcpy(packet, values, sizeof(values));
    memset(packet + sizeof(values), 0, sizeof(((SurfaceEvent *)0)->text));
    if (!event) return 0;
    memcpy(packet + sizeof(values), event->text, sizeof(event->text));
    int kind = event->kind;
    g_free(event);
    return kind;
}

void mgs_dimensions(Surface *s, void *packet)
{
    int32_t values[] = { s->width, s->height, s->scale * 96 };
    memcpy(packet, values, sizeof(values));
}

void mgs_placement(Surface *s, int32_t *packet)
{
    int32_t placement[] = { s->normal_x * s->scale, s->normal_y * s->scale,
        (s->normal_x + s->normal_width) * s->scale, (s->normal_y + s->normal_height) * s->scale,
        gtk_window_is_maximized(GTK_WINDOW(s->window)) };
    memcpy(packet, placement, sizeof(placement));
}

int mgs_client_position(Surface *s, int pointer_position, int32_t *packet)
{
    GdkWindow *client = gtk_widget_get_window(s->area);
    if (!client) return FALSE;
    GdkDisplay *display = gdk_window_get_display(client);
    gboolean global_position = FALSE;
#ifdef GDK_WINDOWING_X11
    global_position = GDK_IS_X11_DISPLAY(display);
#endif
    if (!pointer_position) {
        int x, y;
        if (!global_position || !gdk_window_get_origin(client, &x, &y)) return FALSE;
        int32_t coordinates[] = { x * s->scale, y * s->scale };
        memcpy(packet, coordinates, sizeof(coordinates));
        return TRUE;
    }

    GdkSeat *seat = gdk_display_get_default_seat(display);
    GdkDevice *pointer = seat ? gdk_seat_get_pointer(seat) : NULL;
    if (!pointer) return FALSE;
    if (!global_position) {
        GdkWindow *under_pointer = gdk_device_get_window_at_position(pointer, NULL, NULL);
        if (!under_pointer || gdk_window_get_toplevel(under_pointer) != gtk_widget_get_window(s->window))
            return FALSE;
    }
    double x = NAN, y = NAN;
    gdk_window_get_device_position_double(client, pointer, &x, &y, NULL);
    if (!isfinite(x) || !isfinite(y)) return FALSE;
    int32_t coordinates[] = { x * s->scale, y * s->scale };
    memcpy(packet, coordinates, sizeof(coordinates));
    return TRUE;
}

int mgs_pointer(Surface *s, const char *shape)
{
    GdkWindow *window = gtk_widget_get_window(s->area);
    if (!window) return FALSE;
    const char *names[][2] = { { "text", "text" }, { "wait", "wait" }, { "cross", "crosshair" },
        { "resizeNWSE", "nwse-resize" }, { "resizeWE", "ew-resize" }, { "resizeNS", "ns-resize" },
        { "pan", "move" }, { "hand", "pointer" } };
    const char *name = "default";
    for (gsize i = 0; i < G_N_ELEMENTS(names); i++)
        if (!strcmp(shape, names[i][0])) { name = names[i][1]; break; }
    GdkCursor *cursor = gdk_cursor_new_from_name(gdk_window_get_display(window), name);
    if (!cursor) return FALSE;
    gdk_window_set_cursor(window, cursor);
    g_object_unref(cursor);
    return TRUE;
}

static void color(cairo_t *cr, unsigned rgb)
{
    cairo_set_source_rgb(cr, ((rgb >> 16) & 255) / 255.0, ((rgb >> 8) & 255) / 255.0, (rgb & 255) / 255.0);
}

int mgs_shape(Surface *s, int shape, int x, int y, int w, int h, int radius, unsigned rgb)
{
    cairo_t *cr = s->paint;
    color(cr, rgb);
    if (shape == 0) {
        cairo_paint(cr);
        return TRUE;
    }
    if (shape == 2) {
        cairo_set_line_width(cr, 1);
        cairo_move_to(cr, x + .5, y + .5);
        cairo_line_to(cr, w + .5, h + .5);
        cairo_stroke(cr);
        return TRUE;
    }
    if (w <= 0 || h <= 0) return FALSE;
    if (shape == 3 && radius > 0) {
        double r = MIN(radius, MIN(w, h) / 2.0);
        cairo_new_sub_path(cr);
        cairo_arc(cr, x + w - r, y + r, r, -G_PI_2, 0);
        cairo_arc(cr, x + w - r, y + h - r, r, 0, G_PI_2);
        cairo_arc(cr, x + r, y + h - r, r, G_PI_2, G_PI);
        cairo_arc(cr, x + r, y + r, r, G_PI, 3 * G_PI_2);
        cairo_close_path(cr);
    } else if (shape == 4) {
        cairo_save(cr);
        cairo_translate(cr, x + w / 2.0, y + h / 2.0);
        cairo_scale(cr, w / 2.0, h / 2.0);
        cairo_arc(cr, 0, 0, 1, 0, 2 * G_PI);
        cairo_restore(cr);
    } else {
        cairo_rectangle(cr, x, y, w, h);
    }
    cairo_fill(cr);
    return TRUE;
}

int mgs_polygon(Surface *s, const void *points, int count, unsigned rgb)
{
    const unsigned char *input = points;
    color(s->paint, rgb);
    for (int i = 0; i < count; i++) {
        int32_t point[2];
        memcpy(point, input + i * sizeof(point), sizeof(point));
        if (i == 0) cairo_move_to(s->paint, point[0], point[1]);
        else cairo_line_to(s->paint, point[0], point[1]);
    }
    cairo_close_path(s->paint);
    cairo_fill(s->paint);
    return TRUE;
}

int mgs_clip(Surface *s, int x, int y, int width, int height, int restore)
{
    if (restore) {
        if (!s->clips) return FALSE;
        cairo_restore(s->paint);
        s->clips--;
    } else {
        cairo_save(s->paint);
        cairo_rectangle(s->paint, x, y, MAX(0, width), MAX(0, height));
        cairo_clip(s->paint);
        s->clips++;
    }
    return TRUE;
}

int mgs_focus(Surface *s)
{
    gtk_widget_grab_focus(s->area);
    return gtk_widget_has_focus(s->area);
}

static void select_font(Surface *s, int size, int weight, const char *family)
{
    size = CLAMP(size, 1, 4096);
    if (!*family) family = "Segoe UI, Sans";
    if (size != s->font_size || weight != s->font_bold || g_strcmp0(s->font_family, family)) {
        g_free(s->font_family);
        s->font_family = g_strdup(family);
        PangoFontDescription *font = pango_font_description_new();
        pango_font_description_set_family(font, family);
        pango_font_description_set_absolute_size(font, (double)size * PANGO_SCALE);
        pango_font_description_set_weight(font, (PangoWeight)weight);
        pango_layout_set_font_description(s->layout, font);
        pango_font_description_free(font);
        pango_layout_set_single_paragraph_mode(s->layout, TRUE);
        s->font_size = size;
        s->font_bold = weight;
    }
}

int mgs_font_text(Surface *s, int x, int y, const char *text, unsigned rgb, int size,
                  int bold, int show, const char *family)
{
    select_font(s, size, bold ? 700 : 400, family);
    pango_layout_set_text(s->layout, text, -1);
    if (show) {
        color(s->paint, rgb);
        cairo_move_to(s->paint, x, y);
        pango_cairo_show_layout(s->paint, s->layout);
    }
    int width;
    pango_layout_get_pixel_size(s->layout, &width, NULL);
    return width;
}

int mgs_text(Surface *s, int x, int y, const char *text, unsigned rgb, int size, int bold, int show)
{
    return mgs_font_text(s, x, y, text, rgb, size, bold, show, "");
}

int mgs_text_box(Surface *s, int x, int y, int width, int height, const char *text,
                 unsigned rgb, int size, int weight, int center, int ellipsis)
{
    if (width <= 0 || height <= 0)
        return 0;
    select_font(s, size, weight, "");
    pango_layout_set_text(s->layout, text, -1);
    if (ellipsis) {
        pango_layout_set_width(s->layout, width * PANGO_SCALE);
        pango_layout_set_ellipsize(s->layout, PANGO_ELLIPSIZE_END);
    }
    int text_width, text_height;
    pango_layout_get_pixel_size(s->layout, &text_width, &text_height);
    cairo_save(s->paint);
    cairo_rectangle(s->paint, x, y, width, height);
    cairo_clip(s->paint);
    color(s->paint, rgb);
    if (center) x += (width - text_width) / 2;
    cairo_move_to(s->paint, x, y + (height - text_height) / 2);
    pango_cairo_show_layout(s->paint, s->layout);
    cairo_restore(s->paint);
    pango_layout_set_ellipsize(s->layout, PANGO_ELLIPSIZE_NONE);
    pango_layout_set_width(s->layout, -1);
    return 1;
}

static gboolean paint_image(Surface *s, cairo_surface_t *image, int x, int y, int width, int height)
{
    if (width <= 0 || height <= 0) return TRUE;
    cairo_save(s->paint);
    cairo_translate(s->paint, x, y);
    cairo_scale(s->paint, (double)width / cairo_image_surface_get_width(image),
                (double)height / cairo_image_surface_get_height(image));
    cairo_set_source_surface(s->paint, image, 0, 0);
    cairo_pattern_set_extend(cairo_get_source(s->paint), CAIRO_EXTEND_PAD);
    cairo_rectangle(s->paint, 0, 0, cairo_image_surface_get_width(image), cairo_image_surface_get_height(image));
    cairo_fill(s->paint);
    cairo_restore(s->paint);
    return TRUE;
}

static void cache_image(Surface *s, char *key, cairo_surface_t *image)
{
    if (g_hash_table_size(s->images) >= 512) {
        GHashTableIter iter;
        g_hash_table_iter_init(&iter, s->images);
        if (g_hash_table_iter_next(&iter, NULL, NULL)) g_hash_table_iter_remove(&iter);
    }
    g_hash_table_insert(s->images, key, image);
}

int mgs_bitmap(Surface *s, int x, int y, int width, int height, const char *path)
{
    char *key = g_strconcat("file:", path, NULL);
    cairo_surface_t *image = g_hash_table_lookup(s->images, key);
    if (image) {
        g_free(key);
        return paint_image(s, image, x, y, width, height);
    }
    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(path, NULL);
    if (!pixbuf) { g_free(key); return FALSE; }
    int w = gdk_pixbuf_get_width(pixbuf), h = gdk_pixbuf_get_height(pixbuf);
    if (w < 1 || h < 1 || w > 8192 || h > 8192) {
        g_object_unref(pixbuf);
        g_free(key);
        return FALSE;
    }
    image = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, w, h);
    if (cairo_surface_status(image) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(image);
        g_object_unref(pixbuf);
        g_free(key);
        return FALSE;
    }
    cairo_t *copy = cairo_create(image);
    gdk_cairo_set_source_pixbuf(copy, pixbuf, 0, 0);
    cairo_paint(copy);
    cairo_destroy(copy);
    g_object_unref(pixbuf);
    cache_image(s, key, image);
    return paint_image(s, image, x, y, width, height);
}

int mgs_alpha_bitmap(Surface *s, int x, int y, int width, int height, const char *name,
                     const unsigned char *pixels, int w, int h)
{
    char *key = g_strconcat("alpha:", name, NULL);
    cairo_surface_t *image = g_hash_table_lookup(s->images, key);
    if (image) {
        g_free(key);
        return paint_image(s, image, x, y, width, height);
    }
    image = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, w, h);
    if (cairo_surface_status(image) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(image);
        g_free(key);
        return FALSE;
    }
    unsigned char *destination = cairo_image_surface_get_data(image);
    int stride = cairo_image_surface_get_stride(image);
    for (int row = 0; row < h; row++)
        memcpy(destination + row * stride, pixels + 54 + (h - 1 - row) * w * 4, w * 4);
    cairo_surface_mark_dirty(image);
    cache_image(s, key, image);
    return paint_image(s, image, x, y, width, height);
}

int mgs_present(Surface *s)
{
    cairo_surface_flush(s->back);
    cairo_surface_flush(s->front);
    int stride = cairo_image_surface_get_stride(s->back);
    memcpy(cairo_image_surface_get_data(s->front), cairo_image_surface_get_data(s->back),
           (size_t)stride * s->height);
    cairo_surface_mark_dirty(s->front);
    s->present_pending = TRUE;
    gtk_widget_queue_draw(s->area);
    return TRUE;
}

static GtkClipboard *clipboard(Surface *s)
{
    return gtk_clipboard_get_for_display(gtk_widget_get_display(s->window), GDK_SELECTION_CLIPBOARD);
}

int mgs_set_clipboard(Surface *s, const char *text)
{
    GtkClipboard *selection = clipboard(s);
    gtk_clipboard_set_text(selection, text, -1);
    gtk_clipboard_set_can_store(selection, NULL, 0);
    return TRUE;
}

static int set_result(Surface *s, char *text, size_t limit)
{
    g_free(s->result);
    s->result = text;
    size_t length = text ? strlen(text) : 0;
    if (length <= limit) return (int)length;
    g_clear_pointer(&s->result, g_free);
    return -1;
}

int mgs_get_clipboard(Surface *s)
{
    return set_result(s, gtk_clipboard_wait_for_text(clipboard(s)), 3 * (16777216 / 2 - 1));
}

void mgs_copy_result(Surface *s, unsigned char *output, int length)
{
    if (s->result && length > 0) memcpy(output, s->result, length);
    g_clear_pointer(&s->result, g_free);
}

int mgs_pick_file(Surface *s, int save, const char *initial)
{
    GtkWidget *dialog = gtk_file_chooser_dialog_new(save ? "Save workspace as" : "Open workspace", GTK_WINDOW(s->window),
        save ? GTK_FILE_CHOOSER_ACTION_SAVE : GTK_FILE_CHOOSER_ACTION_OPEN, "_Cancel", GTK_RESPONSE_CANCEL,
        save ? "_Save" : "_Open", GTK_RESPONSE_ACCEPT, NULL);
    GtkFileChooser *chooser = GTK_FILE_CHOOSER(dialog);
    gtk_file_chooser_set_do_overwrite_confirmation(chooser, TRUE);
    if (*initial) {
        char *absolute = g_canonicalize_filename(initial, NULL);
        if (g_file_test(absolute, G_FILE_TEST_IS_DIR)) gtk_file_chooser_set_current_folder(chooser, absolute);
        else if (save) {
            char *directory = g_path_get_dirname(absolute);
            char *name = g_path_get_basename(absolute);
            gtk_file_chooser_set_current_folder(chooser, directory);
            gtk_file_chooser_set_current_name(chooser, name);
            g_free(directory);
            g_free(name);
        } else gtk_file_chooser_set_filename(chooser, absolute);
        g_free(absolute);
    }
    const char *filters[][3] = { { "CrypTool workspaces (*.mct2;*.cwm)", "*.mct2", "*.cwm" },
        { "MiniCrypTool workspace (*.mct2)", "*.mct2", NULL },
        { "CrypTool 2 workspace (*.cwm)", "*.cwm", NULL }, { "All files (*.*)", "*", NULL } };
    for (gsize i = save ? 1 : 0; i < G_N_ELEMENTS(filters); i++) {
        GtkFileFilter *filter = gtk_file_filter_new();
        gtk_file_filter_set_name(filter, filters[i][0]);
        gtk_file_filter_add_pattern(filter, filters[i][1]);
        if (filters[i][2]) gtk_file_filter_add_pattern(filter, filters[i][2]);
        gtk_file_chooser_add_filter(chooser, filter);
    }
    char *filename = NULL;
    while (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        filename = gtk_file_chooser_get_filename(chooser);
        if (!save || !filename) break;
        const char *name = strrchr(filename, G_DIR_SEPARATOR);
        if (strchr(name ? name + 1 : filename, '.')) break;
        char *extended = g_strconcat(filename, ".mct2", NULL);
        g_free(filename);
        filename = extended;
        if (!g_file_test(filename, G_FILE_TEST_EXISTS)) break;
        GtkWidget *overwrite = gtk_message_dialog_new(GTK_WINDOW(dialog), GTK_DIALOG_MODAL,
            GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO, "Replace the existing workspace?");
        gtk_message_dialog_format_secondary_text(GTK_MESSAGE_DIALOG(overwrite), "%s", filename);
        int answer = gtk_dialog_run(GTK_DIALOG(overwrite));
        gtk_widget_destroy(overwrite);
        if (answer == GTK_RESPONSE_YES) break;
        g_clear_pointer(&filename, g_free);
    }
    gtk_widget_destroy(dialog);
    return set_result(s, filename, G_MAXINT);
}

int mgs_show_error(const char *title, const char *message)
{
    if (!gtk_init_check(NULL, NULL)) return FALSE;
    GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
        GTK_BUTTONS_OK, "%s", message);
    gtk_window_set_title(GTK_WINDOW(dialog), title);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    return TRUE;
}

void mgs_set_title(Surface *s, const char *title)
{
    gtk_window_set_title(GTK_WINDOW(s->window), title);
}

int mgs_open_external(Surface *s, const char *url)
{
    if (!*url) return FALSE;
    char *scheme = g_uri_parse_scheme(url);
    char *uri = NULL;
    if (!scheme) {
        char *absolute = g_canonicalize_filename(url, NULL);
        uri = g_filename_to_uri(absolute, NULL, NULL);
        g_free(absolute);
    }
    gboolean opened = (scheme || uri) && gtk_show_uri_on_window(GTK_WINDOW(s->window),
        scheme ? url : uri, GDK_CURRENT_TIME, NULL);
    g_free(uri);
    g_free(scheme);
    return opened;
}

AppIndicator *mg_tray_indicator_new(const char *id);
void mg_tray_indicator_enable_activation(AppIndicator *indicator,
                                         void (*callback)(gpointer), gpointer data);
gboolean mg_tray_indicator_is_available(AppIndicator *indicator);

static void tray_restore(gpointer data)
{
    enqueue(data, (SurfaceEvent){ .kind = TRAY_RESTORE });
}

static void tray_menu_activated(GtkMenuItem *item, Surface *s)
{
    int kind = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(item), "minigui-tray-event"));
    enqueue(s, (SurfaceEvent){ .kind = kind });
}

static GtkWidget *tray_menu_append(Surface *s, const char *label, int kind)
{
    GtkWidget *item = gtk_menu_item_new_with_label(label);
    g_object_set_data(G_OBJECT(item), "minigui-tray-event", GINT_TO_POINTER(kind));
    g_signal_connect(item, "activate", G_CALLBACK(tray_menu_activated), s);
    gtk_menu_shell_append(GTK_MENU_SHELL(s->tray_menu), item);
    gtk_widget_show(item);
    return item;
}

static void tray_menu_clear(Surface *s)
{
    s->tray_restore_item = NULL;
    GList *items = gtk_container_get_children(GTK_CONTAINER(s->tray_menu));
    for (GList *item = items; item; item = item->next) {
        g_signal_handlers_disconnect_by_data(item->data, s);
        gtk_widget_destroy(item->data);
    }
    g_list_free(items);
}

static void surface_tray_connection_changed(AppIndicator *indicator, gboolean connected, Surface *s)
{
    if (!connected && !gtk_widget_get_visible(s->window))
        gtk_window_present(GTK_WINDOW(s->window));
}

int mgs_enable_tray(Surface *s, const char *title, const char *restore_label, const char *exit_label)
{
    if (!s->tray) {
        static guint64 next_id;
        char id[64];
        g_snprintf(id, sizeof id, "minigui-surface-%" G_GUINT64_FORMAT, ++next_id);
        s->tray = mg_tray_indicator_new(id);
        s->tray_menu = g_object_ref_sink(gtk_menu_new());
        app_indicator_set_title(s->tray, title);
        app_indicator_set_menu(s->tray, GTK_MENU(s->tray_menu));
        mg_tray_indicator_enable_activation(s->tray, tray_restore, s);
        g_signal_connect(s->tray, "connection-changed", G_CALLBACK(surface_tray_connection_changed), s);
    } else {
        tray_menu_clear(s);
    }
    s->tray_restore_item = tray_menu_append(s, restore_label, TRAY_RESTORE);
    tray_menu_append(s, exit_label, TRAY_EXIT);
    app_indicator_set_status(s->tray, APP_INDICATOR_STATUS_ACTIVE);
    return TRUE;
}

int mgs_tray_background(Surface *s)
{
    return !gtk_widget_get_visible(s->window) ||
           (gdk_window_get_state(gtk_widget_get_window(s->window)) & GDK_WINDOW_STATE_ICONIFIED) != 0;
}

int mgs_set_tray_background(Surface *s, int hidden)
{
    if (hidden) {
        if (!s->tray || !mg_tray_indicator_is_available(s->tray))
            return FALSE;
        gtk_widget_hide(s->window);
    } else {
        gtk_window_deiconify(GTK_WINDOW(s->window));
        gtk_window_present(GTK_WINDOW(s->window));
        gtk_widget_grab_focus(s->area);
    }
    return TRUE;
}

static const char notifications_name[] = "org.freedesktop.Notifications";
static const char notifications_path[] = "/org/freedesktop/Notifications";

static void notification_event(GDBusConnection *bus, const char *sender, const char *path,
                               const char *interface, const char *signal, GVariant *values,
                               gpointer data)
{
    Surface *s = data;
    guint id;
    if (!strcmp(signal, "ActionInvoked") && g_variant_is_of_type(values, G_VARIANT_TYPE("(us)"))) {
        const char *action;
        g_variant_get(values, "(u&s)", &id, &action);
        if (id == s->notification_id && !strcmp(action, "default"))
            tray_restore(s);
    } else if (!strcmp(signal, "NotificationClosed") &&
               g_variant_is_of_type(values, G_VARIANT_TYPE("(uu)"))) {
        guint reason;
        g_variant_get(values, "(uu)", &id, &reason);
        if (id == s->notification_id)
            s->notification_id = 0;
    }
}

int mgs_tray_balloon(Surface *s, const char *title, const char *body, const char *severity, int duration)
{
    if (!s->tray)
        return FALSE;
    if (!s->notification_bus)
        s->notification_bus = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    if (!s->notification_bus)
        return FALSE;
    if (!s->notification_subscription)
        s->notification_subscription = g_dbus_connection_signal_subscribe(s->notification_bus,
            notifications_name, notifications_name, NULL, notifications_path, NULL,
            G_DBUS_SIGNAL_FLAGS_NONE, notification_event, s, NULL);
    const char *icon = "dialog-information";
    guint8 urgency = 1;
    if (!strcmp(severity, "warning"))
        icon = "dialog-warning";
    else if (!strcmp(severity, "error")) {
        icon = "dialog-error";
        urgency = 2;
    }
    const char *app_title = app_indicator_get_title(s->tray);
    const char *actions[] = { "default", gtk_menu_item_get_label(GTK_MENU_ITEM(s->tray_restore_item)), NULL };
    GVariant *capabilities = g_dbus_connection_call_sync(s->notification_bus,
        notifications_name, notifications_path, notifications_name, "GetCapabilities",
        NULL, G_VARIANT_TYPE("(as)"), G_DBUS_CALL_FLAGS_NONE, 1000, NULL, NULL);
    if (!capabilities)
        return FALSE;
    const char **supported;
    g_variant_get(capabilities, "(^a&s)", &supported);
    char *message = g_strv_contains(supported, "body-markup") ? g_markup_escape_text(body, -1) : g_strdup(body);
    g_free(supported);
    g_variant_unref(capabilities);
    GVariantBuilder hints;
    g_variant_builder_init(&hints, G_VARIANT_TYPE_VARDICT);
    g_variant_builder_add(&hints, "{sv}", "urgency", g_variant_new_byte(urgency));
    GVariant *reply = g_dbus_connection_call_sync(s->notification_bus,
        notifications_name, notifications_path, notifications_name,
        "Notify", g_variant_new("(susss@as@a{sv}i)", app_title ? app_title : "MiniGui", s->notification_id,
            icon, title, message, g_variant_new_strv(actions, -1), g_variant_builder_end(&hints), MAX(1, duration)),
        G_VARIANT_TYPE("(u)"), G_DBUS_CALL_FLAGS_NONE, 1000, NULL, NULL);
    g_free(message);
    if (!reply)
        return FALSE;
    g_variant_get(reply, "(u)", &s->notification_id);
    g_variant_unref(reply);
    return TRUE;
}

static void close_tray(Surface *s)
{
    if (!s->tray)
        return;
    g_signal_handlers_disconnect_by_data(s->tray, s);
    mg_tray_indicator_enable_activation(s->tray, NULL, NULL);
    app_indicator_set_status(s->tray, APP_INDICATOR_STATUS_PASSIVE);
    tray_menu_clear(s);
    gtk_widget_destroy(s->tray_menu);
    g_clear_object(&s->tray_menu);
    g_clear_object(&s->tray);
    if (s->notification_subscription)
        g_dbus_connection_signal_unsubscribe(s->notification_bus, s->notification_subscription);
    if (s->notification_id) {
        GVariant *reply = g_dbus_connection_call_sync(s->notification_bus, notifications_name,
            notifications_path, notifications_name, "CloseNotification",
            g_variant_new("(u)", s->notification_id), NULL, G_DBUS_CALL_FLAGS_NO_AUTO_START,
            1000, NULL, NULL);
        g_clear_pointer(&reply, g_variant_unref);
    }
    g_clear_object(&s->notification_bus);
}
