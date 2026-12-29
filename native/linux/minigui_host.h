/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MINIGUI_HOST_H
#define MINIGUI_HOST_H

#include <gtk/gtk.h>
#include <stdint.h>

typedef struct Node Node;

void mg_monitor_center(GdkMonitor *monitor, int width, int height, int *x, int *y);
Node *mg_attach_surface(GtkWidget *window, GtkOverlay *overlay, int64_t id);
void mg_release_surface(Node *root);
int64_t mg_poll_surface(Node *root, int64_t wait);
Node *mg_create_scoped(Node *root, const char *kind, Node *parent, int64_t id,
                       const char *text, int64_t x, int64_t y, int64_t width, int64_t height);
GtkWidget *mg_dock_window(Node *window);
GtkWidget *mg_dock_window_owner(Node *window);
int32_t mg_dock_poll_x11(Node *floating, int32_t result[6]);

#endif
