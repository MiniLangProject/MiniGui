/* SPDX-License-Identifier: Apache-2.0 */
#include "minigui_host.h"
#include <string.h>

#ifdef GDK_WINDOWING_WAYLAND
#include <gdk/gdkwayland.h>
#endif

typedef struct {
    GtkWidget *grip, *target;
    int32_t drop[2];
    gboolean dropped;
} DockDrag;

static const char drag_key[] = "minigui-dock-grip";
static const char destination_key[] = "minigui-dock-destination";
static const GtkTargetEntry dock_target = { "application/x-minigui-dock-pane", GTK_TARGET_SAME_APP, 0 };

GtkWidget *mgs_accessibility_widget(void *surface);

static gboolean is_wayland(GtkWidget *window)
{
#ifdef GDK_WINDOWING_WAYLAND
    return GDK_IS_WAYLAND_DISPLAY(gtk_widget_get_display(window));
#else
    return FALSE;
#endif
}

static void release_drag(gpointer data)
{
    DockDrag *drag = data;
    if (drag->target) g_object_remove_weak_pointer(G_OBJECT(drag->target), (gpointer *)&drag->target);
    g_free(drag);
}

static void send_drag_data(GtkWidget *grip, GdkDragContext *context, GtkSelectionData *selection,
                           guint info, guint time, gpointer unused)
{
    const guchar marker = 1;
    gtk_selection_data_set(selection, gtk_selection_data_get_target(selection), 8, &marker, sizeof(marker));
}

static DockDrag *source_for(GtkWidget *target, GdkDragContext *context)
{
    GtkWidget *grip = gtk_drag_get_source_widget(context);
    if (!grip) return NULL;
    GtkWidget *floating = gtk_widget_get_toplevel(grip);
    DockDrag *drag = g_object_get_data(G_OBJECT(floating), drag_key);
    return drag && drag->grip == grip && drag->target == target ? drag : NULL;
}

static gboolean client_point(GtkWidget *target, GtkWidget *canvas, int x, int y, int32_t result[2])
{
    int client_x, client_y;
    if (!gtk_widget_get_mapped(canvas) ||
        !gtk_widget_translate_coordinates(target, canvas, x, y, &client_x, &client_y) ||
        client_x < 0 || client_y < 0 || client_x >= gtk_widget_get_allocated_width(canvas) ||
        client_y >= gtk_widget_get_allocated_height(canvas)) return FALSE;
    int scale = gtk_widget_get_scale_factor(canvas);
    result[0] = client_x * scale;
    result[1] = client_y * scale;
    return TRUE;
}

static gboolean request_drop(GtkWidget *target, GdkDragContext *context, gint x, gint y,
                             guint time, GtkWidget *canvas)
{
    GdkAtom type = gtk_drag_dest_find_target(target, context, NULL);
    int32_t point[2];
    if (type == GDK_NONE || !source_for(target, context) || !client_point(target, canvas, x, y, point)) {
        gtk_drag_finish(context, FALSE, FALSE, time);
        return TRUE;
    }
    gtk_drag_get_data(target, context, type, time);
    return TRUE;
}

static void receive_drop(GtkWidget *target, GdkDragContext *context, gint x, gint y,
                         GtkSelectionData *selection, guint info, guint time, GtkWidget *canvas)
{
    DockDrag *drag = source_for(target, context);
    const guchar *data = gtk_selection_data_get_data(selection);
    gboolean accepted = drag && data && gtk_selection_data_get_length(selection) == 1 &&
        *data == 1 && client_point(target, canvas, x, y, drag->drop);
    if (accepted) drag->dropped = TRUE;
    gtk_drag_finish(context, accepted, FALSE, time);
}

int mgs_dock_grip(Node *floating)
{
    GtkWidget *window = mg_dock_window(floating);
    if (!window) return -1;
    if (!is_wayland(window)) return 0;
    if (g_object_get_data(G_OBJECT(window), drag_key)) return 1;
    if (gtk_widget_get_realized(window)) return -1;

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), gtk_window_get_title(GTK_WINDOW(window)));
    DockDrag *drag = g_new0(DockDrag, 1);
    drag->grip = gtk_button_new_with_label("Drag to dock");
    gtk_widget_set_name(drag->grip, "minigui-dock-grip");
    gtk_header_bar_pack_start(GTK_HEADER_BAR(header), drag->grip);
    gtk_window_set_titlebar(GTK_WINDOW(window), header);
    gtk_drag_source_set(drag->grip, GDK_BUTTON1_MASK, &dock_target, 1, GDK_ACTION_MOVE);
    g_signal_connect(drag->grip, "drag-data-get", G_CALLBACK(send_drag_data), NULL);
    g_object_set_data_full(G_OBJECT(window), drag_key, drag, release_drag);
    gtk_widget_show_all(header);
    return 1;
}

int mgs_dock_poll(Node *floating, void *surface, void *packet)
{
    if (!surface || !packet) return 0;
    GtkWidget *canvas = mgs_accessibility_widget(surface);
    GtkWidget *window = mg_dock_window(floating);
    if (!window || !canvas) return 0;
    DockDrag *drag = g_object_get_data(G_OBJECT(window), drag_key);
    GtkWidget *target = gtk_widget_get_toplevel(canvas);
    if (!drag || target != mg_dock_window_owner(floating)) return 0;
    if (!drag->target) {
        drag->target = target;
        g_object_add_weak_pointer(G_OBJECT(target), (gpointer *)&drag->target);
    }
    if (!g_object_get_data(G_OBJECT(target), destination_key)) {
        gtk_drag_dest_set(target, GTK_DEST_DEFAULT_MOTION, &dock_target, 1, GDK_ACTION_MOVE);
        g_signal_connect_object(target, "drag-drop", G_CALLBACK(request_drop), canvas, 0);
        g_signal_connect_object(target, "drag-data-received", G_CALLBACK(receive_drop), canvas, 0);
        g_object_set_data(G_OBJECT(target), destination_key, GINT_TO_POINTER(TRUE));
    }
    if (!drag->dropped) return 0;
    memcpy(packet, drag->drop, sizeof(drag->drop));
    drag->dropped = FALSE;
    return 1;
}
