// SPDX-License-Identifier: Apache-2.0
// GTK owns widgets. Nodes and queued events belong to an application lifetime.
#include "../image_layout.h"
#include "minigui_host.h"
#include "minigui_rtf.h"
#include "minigui_rtf_history.h"
#include <gmodule.h>
#include <gtk/gtk.h>
#ifdef GDK_WINDOWING_X11
#include <gdk/gdkx.h>
#endif
#include <gtksourceview/gtksource.h>
#include <libayatana-appindicator/app-indicator.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <webkit2/webkit2.h>

typedef struct {
  GtkWidget *(*create)(void);
  WebKitSettings *(*get_settings)(WebKitWebView *);
  const char *(*get_uri)(WebKitWebView *);
  void (*load_uri)(WebKitWebView *, const char *);
  void (*load_html)(WebKitWebView *, const char *, const char *);
} WebKitApi;

static WebKitApi webkit;

// Keep WebKit and its transitive dependencies off the ordinary window startup
// path. Once used, WebKit must remain loaded for its registered GTK types.
static gboolean load_webkit(void) {
  if (webkit.create)
    return TRUE;
  GModule *module = g_module_open("libwebkit2gtk-4.1.so.0",
                                  G_MODULE_BIND_LAZY | G_MODULE_BIND_LOCAL);
  if (!module) {
    g_warning("MiniGui WebView needs WebKitGTK 4.1: %s", g_module_error());
    return FALSE;
  }
  WebKitApi api;
  if (!g_module_symbol(module, "webkit_web_view_new", (gpointer *)&api.create) ||
      !g_module_symbol(module, "webkit_web_view_get_settings", (gpointer *)&api.get_settings) ||
      !g_module_symbol(module, "webkit_web_view_get_uri", (gpointer *)&api.get_uri) ||
      !g_module_symbol(module, "webkit_web_view_load_uri", (gpointer *)&api.load_uri) ||
      !g_module_symbol(module, "webkit_web_view_load_html", (gpointer *)&api.load_html)) {
    g_warning("MiniGui WebView could not load WebKitGTK 4.1: %s", g_module_error());
    g_module_close(module);
    return FALSE;
  }
  webkit = api;
  g_module_make_resident(module);
  g_module_close(module);
  return TRUE;
}

// MiniGui supplies pixel bounds. GTK's natural size must not enlarge a control.
typedef struct {
  GtkFixed parent;
  gboolean scrollable;
  gboolean physical;
  gboolean focus_order_dirty;
} MiniGuiFixed;
typedef struct {
  GtkFixedClass parent;
} MiniGuiFixedClass;
G_DEFINE_TYPE(MiniGuiFixed, minigui_fixed, GTK_TYPE_FIXED)
static void update_focus_chain(GtkWidget *parent);
static void fixed_extent(GtkWidget *widget, gint *minimum, gint *natural,
                         gboolean horizontal) {
  int extent = 1;
  if (((MiniGuiFixed *)widget)->scrollable) {
    int scale = ((MiniGuiFixed *)widget)->physical ? gtk_widget_get_scale_factor(widget) : 1;
    GList *children = gtk_container_get_children(GTK_CONTAINER(widget));
    for (GList *p = children; p; p = p->next) {
      GtkWidget *child = p->data;
      GtkAllocation *bounds = g_object_get_data(G_OBJECT(child), "minigui-bounds");
      if (bounds && gtk_widget_get_visible(child)) {
        int64_t end = horizontal ? (int64_t)bounds->x + bounds->width
                                 : (int64_t)bounds->y + bounds->height;
        // The Windows viewer leaves eight pixels beyond the last child.
        extent = MAX(extent, MIN(end + MAX(1, 8 / scale), G_MAXINT));
      }
    }
    g_list_free(children);
  }
  *minimum = *natural = extent;
}
static void fixed_width(GtkWidget *widget, gint *minimum, gint *natural) {
  fixed_extent(widget, minimum, natural, TRUE);
}
static void fixed_height(GtkWidget *widget, gint *minimum, gint *natural) {
  fixed_extent(widget, minimum, natural, FALSE);
}
static void fixed_allocate(GtkWidget *widget, GtkAllocation *allocation) {
  gtk_widget_set_allocation(widget, allocation);
  GList *children = gtk_container_get_children(GTK_CONTAINER(widget));
  for (GList *p = children; p; p = p->next) {
    GtkWidget *child = p->data;
    if (!gtk_widget_get_visible(child))
      continue;
    GtkAllocation *bounds = g_object_get_data(G_OBJECT(child), "minigui-bounds");
    if (!bounds)
      continue;
    GtkAllocation area = *bounds;
    area.x += allocation->x;
    area.y += allocation->y;
    gtk_widget_size_allocate(child, &area);
  }
  g_list_free(children);
  gtk_widget_set_clip(widget, allocation);
}
static gboolean fixed_focus(GtkWidget *widget, GtkDirectionType direction) {
  MiniGuiFixed *fixed = (MiniGuiFixed *)widget;
  if (fixed->focus_order_dirty) {
    update_focus_chain(widget);
    fixed->focus_order_dirty = FALSE;
  }
  return GTK_WIDGET_CLASS(minigui_fixed_parent_class)->focus(widget, direction);
}
static void minigui_fixed_class_init(MiniGuiFixedClass *klass) {
  GtkWidgetClass *widget = GTK_WIDGET_CLASS(klass);
  widget->get_preferred_width = fixed_width;
  widget->get_preferred_height = fixed_height;
  widget->size_allocate = fixed_allocate;
  widget->focus = fixed_focus;
}
static void minigui_fixed_init(MiniGuiFixed *self) {}
static GtkWidget *fixed_new(gboolean scrollable) {
  MiniGuiFixed *fixed = g_object_new(minigui_fixed_get_type(), NULL);
  fixed->scrollable = scrollable;
  return GTK_WIDGET(fixed);
}

static int insert_tab(GtkNotebook *notebook, const char *text, int index) {
  GtkWidget *page = fixed_new(FALSE);
  int actual = gtk_notebook_insert_page(notebook, page, gtk_label_new(text), index);
  gtk_widget_show_all(page);
  return actual;
}

typedef struct Canvas Canvas;
typedef struct DockMove DockMove;
static void free_canvas(Canvas *canvas);
static void cancel_dock_move(Node *node);
struct Node {
  GtkWidget *widget, *host, *mount;
  gboolean center_dialogs_on_screen;
  GtkWidget *empty_radio;
  GtkWidget *image, *image_label;
  cairo_surface_t *image_pixels;
  MiniGuiImageStretch image_stretch;
  int web_status;
  GtkAllocation bounds, physical_bounds;
  GtkListStore *store;
  GtkTreeStore *tree;
  GtkTreeIter *ancestors;
  GArray *tree_items;
  int64_t first_tree_item;
  AppIndicator *tray;
  char *kind, *cache, *filter;
  Canvas *canvas;
  Node *parent, *scope;
  DockMove *dock_move;
  GQueue surface_events;
  GtkWidget *context_owner;
  gulong context_handler, scale_handler;
  int64_t id;
  int64_t scroll_position[2], scroll_step, page_step;
  int scroll_axes;
  gboolean scroll_pending;
  GdkRGBA border_color;
  int border_width;
  gulong border_handler;
  double minimum, maximum;
  double drag_base, drag_value;
  int64_t text_limit, text_units;
  guint code_edit_depth;
  gboolean code_text_changed;
  int time_field, time_digit;
  int columns, muted, editable, alive, tab_index, ancestor_count, menu_count;
};
typedef struct {
  int64_t id, type, value, extra;
  char *text;
} Event;
static GPtrArray *nodes;
static GQueue queue = G_QUEUE_INIT;
static gboolean ordinary_active;
static guint surface_roots;
static Event *current;
static Node *current_root;
static char *dialog_result;
static GtkCssProvider *reference_style;
static gboolean light_reference = TRUE;

static void apply_reference_style(GtkWidget *widget, const char *role) {
  GtkStyleContext *context = gtk_widget_get_style_context(widget);
  // Preserve the contrast of dark desktop themes.
  if (!strcmp(role, "minigui-window")) {
    GdkRGBA foreground;
    gtk_style_context_get_color(context, GTK_STATE_FLAG_NORMAL, &foreground);
    light_reference = foreground.red + foreground.green + foreground.blue <= 1.5;
  }
  if (!light_reference && strcmp(role, "minigui-spin") != 0 &&
      strcmp(role, "minigui-combo") != 0)
    return;
  if (!reference_style) {
    reference_style = gtk_css_provider_new();
    gtk_css_provider_load_from_data(reference_style,
        "window.background.minigui-window { background: #f0f0f0; }"
        ".minigui-label, .minigui-button, .minigui-entry {"
        "  color: #000; font-size: 13px; font-weight: bold;"
        "  font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        "button.minigui-button, entry.minigui-entry {"
        "  background-image: none; box-shadow: none; border-radius: 0;"
        "}"
        ".minigui-button { background-color: #f0f0f0;"
        "  border: 1px solid; border-color: #fff #696969 #696969 #fff;"
        "  box-shadow: inset -1px -1px #a0a0a0;"
        "}"
        ".minigui-button:active { border-color: #696969 #fff #fff #696969;"
        "  box-shadow: none; background-color: #e4e4e4;"
        "}"
        ".minigui-button:focus { outline: 1px dotted currentColor;"
        "  outline-offset: -4px;"
        "}"
        ".minigui-entry { background-color: #fff; border: 1px solid #646464;"
        "  padding-left: 2px; padding-right: 2px; font-weight: normal;"
        "}"
        ".minigui-entry:focus { border-color: #0067c0; }"
        ".minigui-button:disabled, .minigui-entry:disabled, .minigui-label:disabled {"
        "  color: #6d6d6d;"
        "}"
        ".minigui-entry:disabled { background-color: #f0f0f0; }"
        "notebook.minigui-tabs, notebook.minigui-tabs > stack,"
        "notebook.minigui-tabs > header {"
        "  background: #f0f0f0; border: 0; box-shadow: none; padding: 0;"
        "}"
        "notebook.minigui-tabs > header { min-height: 30px; }"
        "notebook.minigui-tabs > header > tabs > tab {"
        "  background: #f0f0f0; border-radius: 0; min-height: 22px;"
        "  border: 1px solid; border-color: #fff #696969 #696969 #fff;"
        "  padding: 0 6px; margin: 0; box-shadow: none;"
        "  color: #000; font-size: 13px; font-weight: bold;"
        "  font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        "notebook.minigui-tabs > header > tabs > tab:checked {"
        "  border-bottom-color: #f0f0f0; outline: 1px dotted currentColor;"
        "  outline-offset: -3px;"
        "}"
        "scrolledwindow.minigui-textarea { border: 1px solid #646464; }"
        "textview.minigui-textarea {"
        "  background: #fff; color: #000; font-size: 13px; font-weight: bold;"
        "  font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        "textview.minigui-textarea.minigui-readonly,"
        "textview.minigui-textarea.minigui-readonly > text,"
        "entry.minigui-entry.minigui-readonly { background: #f0f0f0; }"
        "combobox.minigui-combo button.combo,"
        "combobox.minigui-combo entry.combo {"
        "  min-width: 0; min-height: 0; padding: 0 3px;"
        "}"
        "combobox.minigui-combo.minigui-light button.combo,"
        "combobox.minigui-combo.minigui-light entry.combo {"
        "  border: 1px solid #646464; border-radius: 0; box-shadow: none;"
        "  background: #fff; color: #000; font-size: 13px;"
        "  font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        "combobox.minigui-combo arrow { min-width: 12px; min-height: 9px; }"
        "scrolledwindow.minigui-grid { border: 1px solid #646464; }"
        "treeview.minigui-table {"
        "  background: #fff; color: #000; font-size: 12px;"
        "  font-family: 'Segoe UI', 'Liberation Sans', sans-serif;"
        "  -GtkTreeView-horizontal-separator: 0;"
        "  -GtkTreeView-vertical-separator: 0;"
        "}"
        "treeview.minigui-table header button {"
        "  color: #000; background: #f0f0f0; box-shadow: none;"
        "  border-radius: 0; border: 1px solid;"
        "  border-color: #fff #696969 #696969 #fff;"
        "  box-shadow: inset -1px -1px #a0a0a0;"
        "  min-height: 17px; min-width: 0; padding: 0 4px;"
        "  font: inherit;"
        "}"
        "treeview.minigui-table header button:active {"
        "  background: #e4e4e4; border-color: #696969 #fff #fff #696969;"
        "  box-shadow: none;"
        "}"
        "treeview.minigui-table.view:selected { color: #fff; background: #0078d7; }"
        "treeview.minigui-table.view:selected:not(:focus) {"
        "  color: #000; background: #fff;"
        "}"
        "treeview.minigui-table.minigui-list {"
        "  font-size: 13px; font-weight: bold;"
        "  font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        "treeview.minigui-table.minigui-list.view:selected:not(:focus) {"
        "  color: #fff; background: #0078d7;"
        "}"
        "scrolledwindow.minigui-grid scrollbar {"
        "  background: #f0f0f0; border: 0;"
        "}"
        "scrolledwindow.minigui-grid scrollbar.horizontal { min-height: 15px; }"
        "scrolledwindow.minigui-grid scrollbar.vertical { min-width: 15px; }"
        "scrolledwindow.minigui-grid scrollbar slider {"
        "  border: 0; background: #858585; border-radius: 0;"
        "  min-width: 2px; min-height: 2px; margin: 6px;"
        "}"
        "frame.minigui-group > border { border: 1px solid #a0a0a0; border-radius: 0; }"
        "frame.minigui-group > label { color: #000; font-weight: bold; }"
        ".minigui-calendar-frame { background: #fff; border: 1px solid #646464; }"
        "calendar.minigui-calendar {"
        "  background: #fff; color: #000; border: 0; padding: 0;"
        "  font-size: 11px; font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        "calendar.minigui-calendar.header { background: #99b4d1; font-weight: bold; }"
        "calendar.minigui-calendar.highlight { color: #3a6090; }"
        ".minigui-choice {"
        "  color: #000; font-size: 13px; font-weight: bold;"
        "  font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        ".minigui-choice check, .minigui-choice radio {"
        "  min-width: 10px; min-height: 10px; color: #000; background: #fff;"
        "  border: 1px solid #a0a0a0; box-shadow: none;"
        "}"
        ".minigui-choice check { border-radius: 0; }"
        ".minigui-action-bar { background: #f0f0f0; }"
        ".minigui-action-bar button, .minigui-action-bar label {"
        "  color: #000; font-size: 13px; font-weight: bold;"
        "  font-family: System, 'Liberation Sans', sans-serif;"
        "}"
        ".minigui-action-bar button {"
        "  min-width: 0; min-height: 0; padding: 1px 7px 0; margin: 0;"
        "  border: 0; border-radius: 0; outline: 0; background: transparent;"
        "  box-shadow: none; text-shadow: none;"
        "}"
        ".minigui-action-bar button:disabled, .minigui-action-bar button:disabled label { color: #6d6d6d; }"
        "spinbutton.minigui-spin, spinbutton.minigui-spin > entry,"
        "spinbutton.minigui-spin > button {"
        "  min-width: 0; min-height: 0; padding: 0 2px; margin: 0;"
        "}",
        -1, NULL);
    gtk_style_context_add_provider_for_screen(gtk_widget_get_screen(widget),
        GTK_STYLE_PROVIDER(reference_style), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION - 1);
  }
  gtk_style_context_add_class(context, role);
  if (light_reference)
    gtk_style_context_add_class(context, "minigui-light");
}
static GRegex *minilang_tokens;
static gboolean is(Node *n, const char *kind) {
  return n && !strcmp(n->kind, kind);
}
static int coordinate_scale(Node *n, GtkWidget *widget) {
  return n->scope ? gtk_widget_get_scale_factor(widget) : 1;
}
static gint compare_tabs(gconstpointer a, gconstpointer b) {
  const Node *left = g_object_get_data(G_OBJECT(a), "minigui-node");
  const Node *right = g_object_get_data(G_OBJECT(b), "minigui-node");
  if (left->tab_index != right->tab_index)
    return left->tab_index < right->tab_index ? -1 : 1;
  return (left->id > right->id) - (left->id < right->id);
}
static void update_focus_chain(GtkWidget *parent) {
  GList *children = gtk_container_get_children(GTK_CONTAINER(parent));
  children = g_list_sort(children, compare_tabs);
  G_GNUC_BEGIN_IGNORE_DEPRECATIONS
  gtk_container_set_focus_chain(GTK_CONTAINER(parent), children);
  G_GNUC_END_IGNORE_DEPRECATIONS
  g_list_free(children);
}
static GtkWidget *entry_widget(GtkWidget *widget) {
  if (GTK_IS_COMBO_BOX(widget) && gtk_combo_box_get_has_entry(GTK_COMBO_BOX(widget)))
    return gtk_bin_get_child(GTK_BIN(widget));
  return GTK_IS_ENTRY(widget) ? widget : NULL;
}
static int allocation_height(Node *n, int height) {
  if (is(n, "ComboBox") || is(n, "EditableComboBox")) {
    if (!g_object_get_data(G_OBJECT(n->widget), "minigui-themed-combo"))
      return 22;
  }
  return MAX(1, height);
}
void mg_clear(Node *n);
const char *mg_get_text(Node *n);
const char *mg_selected_text(Node *n);

static void push(Node *n, int type, int64_t value, int64_t extra,
                 const char *text) {
  if (!n || n->muted || !n->alive)
    return;
  GQueue *events = n->scope ? &n->scope->surface_events : &queue;
  // Preserve input transitions while folding repeated native size allocations.
  Event *tail = g_queue_peek_tail(events);
  if (tail && tail->id == n->id && tail->type == type &&
      type == 6) {
    tail->value = value;
    tail->extra = extra;
    g_free(tail->text);
    tail->text = g_strdup(text ? text : "");
    return;
  }
  Event *e = g_new0(Event, 1);
  *e = (Event){n->id, type, value, extra, g_strdup(text ? text : "")};
  g_queue_push_tail(events, e);
}
static void event_free(Event *e) {
  if (e) {
    g_free(e->text);
    g_free(e);
  }
}
static void clicked(GtkWidget *w, Node *n) { push(n, 1, 0, 0, ""); }
static gboolean image_clicked(GtkWidget *widget, GdkEventButton *event,
                              Node *n) {
  if (event->button != GDK_BUTTON_PRIMARY)
    return FALSE;
  clicked(widget, n);
  return TRUE;
}
static gboolean draw_image(GtkWidget *widget, cairo_t *cr, Node *n) {
  if (!n->image_pixels)
    return FALSE;
  int source_width = cairo_image_surface_get_width(n->image_pixels);
  int source_height = cairo_image_surface_get_height(n->image_pixels);
  int scale = coordinate_scale(n, widget);
  int width = gtk_widget_get_allocated_width(widget) * scale;
  int height = gtk_widget_get_allocated_height(widget) * scale;
  MiniGuiImageRect rect = minigui_image_rect(source_width, source_height,
                                            width, height, n->image_stretch);
  if (!rect.width || !rect.height)
    return FALSE;
  cairo_save(cr);
  cairo_scale(cr, 1.0 / scale, 1.0 / scale);
  cairo_rectangle(cr, 0, 0, width, height);
  cairo_clip(cr);
  cairo_translate(cr, rect.x, rect.y);
  cairo_scale(cr, (double)rect.width / source_width,
              (double)rect.height / source_height);
  cairo_set_source_surface(cr, n->image_pixels, 0, 0);
  cairo_pattern_set_filter(cairo_get_source(cr), CAIRO_FILTER_NEAREST);
  cairo_rectangle(cr, 0, 0, source_width, source_height);
  cairo_fill(cr);
  cairo_restore(cr);
  return FALSE;
}
static gboolean link_handled(GtkLinkButton *button, gpointer data) {
  // MiniGui delivers link activation to its callback. The application owns
  // navigation, as it does for the corresponding Win32 control.
  return TRUE;
}
static void changed(GtkWidget *w, Node *n) {
  if (n->muted || !n->alive)
    return;
  if (is(n, "EditableComboBox") && gtk_combo_box_get_active(GTK_COMBO_BOX(n->widget)) >= 0)
    return;
  if (!is(n, "PasswordBox"))
    push(n, 2, 0, 0, mg_get_text(n));
}
static void submitted(GtkWidget *w, Node *n) {
  if (!n->muted && n->alive)
    push(n, 11, 0, 0, is(n, "PasswordBox") ? "" : mg_get_text(n));
}
static const int time_increment[] = {3600, 60, 1};
static const int time_modulus[] = {24, 60, 60};

static int parse_time(const char *text) {
  if (strlen(text) != 8 || text[2] != ':' || text[5] != ':')
    return -1;
  int seconds = 0;
  for (int field = 0; field < 3; field++) {
    const char *part = text + field * 3;
    if (!g_ascii_isdigit(part[0]) || !g_ascii_isdigit(part[1]))
      return -1;
    int number = (part[0] - '0') * 10 + part[1] - '0';
    if (number >= time_modulus[field])
      return -1;
    seconds += number * time_increment[field];
  }
  return seconds;
}

static void format_time(char buffer[9], int seconds) {
  g_snprintf(buffer, 9, "%02d:%02d:%02d", seconds / 3600, seconds / 60 % 60,
             seconds % 60);
}
static gboolean picker_date_in_range(guint year, guint month, guint day) {
  // Match the native Windows month calendar's earliest selectable date.
  return year <= 9999 && year * 10000 + month * 100 + day >= 17520914;
}

static gboolean parse_date(const char *text, gboolean date_time, guint *year,
                           guint *month, guint *day) {
  if (strlen(text) != (date_time ? 19 : 10) || text[4] != '-' || text[7] != '-' ||
      (date_time && (text[10] != ' ' || parse_time(text + 11) < 0)))
    return FALSE;
  for (int i = 0; i < 10; ++i) {
    if (i != 4 && i != 7 && !g_ascii_isdigit(text[i]))
      return FALSE;
  }
  *year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 +
          (text[2] - '0') * 10 + text[3] - '0';
  *month = (text[5] - '0') * 10 + text[6] - '0';
  *day = (text[8] - '0') * 10 + text[9] - '0';
  return picker_date_in_range(*year, *month, *day) &&
         g_date_valid_dmy(*day, *month, *year);
}

static gboolean uses_date_entry(Node *n) {
  return is(n, "DatePicker") || is(n, "DateTimePicker");
}

static void configure_time(GtkSpinButton *spin, Node *n, int seconds) {
  int field = n->time_field;
  int step = time_increment[field], limit = time_modulus[field];
  int base = seconds - seconds / step % limit * step;
  // The range covers only the active field. Native spinner arrows and wheel
  // therefore wrap that segment without carrying into neighboring segments.
  gtk_adjustment_configure(gtk_spin_button_get_adjustment(spin), seconds,
                           base, base + (limit - 1) * step, step, step, 0);
}

static gboolean set_picker_text(Node *n, const char *text) {
  if (is(n, "TimePicker")) {
    int seconds = parse_time(text);
    if (seconds < 0)
      return FALSE;
    configure_time(GTK_SPIN_BUTTON(n->widget), n, seconds);
    return TRUE;
  }
  guint year, month, day;
  if (!parse_date(text, is(n, "DateTimePicker"), &year, &month, &day))
    return FALSE;
  if (GTK_IS_CALENDAR(n->widget)) {
    GtkCalendar *calendar = GTK_CALENDAR(n->widget);
    gtk_calendar_select_month(calendar, month - 1, year);
    gtk_calendar_select_day(calendar, day);
  } else {
    gtk_entry_set_text(GTK_ENTRY(n->widget), text);
  }
  return TRUE;
}

static void select_time_field(GtkSpinButton *spin, Node *n, int field) {
  if (n->time_field != field) {
    n->time_field = field;
    configure_time(spin, n, gtk_spin_button_get_value_as_int(spin));
  }
  gtk_editable_select_region(GTK_EDITABLE(spin), field * 3, field * 3 + 2);
}

static gboolean time_output(GtkSpinButton *spin, Node *n) {
  char text[9];
  format_time(text, gtk_spin_button_get_value_as_int(spin));
  if (strcmp(gtk_entry_get_text(GTK_ENTRY(spin)), text) != 0) {
    gtk_entry_set_text(GTK_ENTRY(spin), text);
    if (gtk_widget_has_focus(GTK_WIDGET(spin)))
      select_time_field(spin, n, n->time_field);
  }
  return TRUE;
}

static gint time_input(GtkSpinButton *spin, double *value, Node *n) {
  int parsed = parse_time(gtk_entry_get_text(GTK_ENTRY(spin)));
  if (parsed < 0)
    return GTK_INPUT_ERROR;
  *value = parsed;
  return TRUE;
}

static gboolean time_pointer(GtkWidget *widget, GdkEventButton *event, Node *n) {
  if (event->button != GDK_BUTTON_PRIMARY)
    return FALSE;
  GtkEntry *entry = GTK_ENTRY(widget);
  PangoLayout *layout = gtk_entry_get_layout(entry);
  gint x, y, index, trailing;
  gtk_entry_get_layout_offsets(entry, &x, &y);
  if (!pango_layout_xy_to_index(layout, (event->x - x) * PANGO_SCALE,
                                (event->y - y) * PANGO_SCALE, &index, &trailing))
    return FALSE;
  n->time_digit = -1;
  gtk_widget_grab_focus(widget);
  select_time_field(GTK_SPIN_BUTTON(widget), n, MIN(2, (index + trailing) / 3));
  return TRUE;
}

static gboolean time_key(GtkWidget *widget, GdkEventKey *event, Node *n) {
  if (event->state & gtk_accelerator_get_default_mod_mask())
    return FALSE;
  GtkSpinButton *spin = GTK_SPIN_BUTTON(widget);
  int field = n->time_field;
  int seconds = gtk_spin_button_get_value_as_int(spin);
  int step = time_increment[field], limit = time_modulus[field];
  int before = seconds / step % limit;
  guint key = event->keyval;
  if (key == GDK_KEY_Left || key == GDK_KEY_KP_Left ||
      key == GDK_KEY_Right || key == GDK_KEY_KP_Right) {
    int offset = (key == GDK_KEY_Left || key == GDK_KEY_KP_Left) ? 2 : 1;
    n->time_digit = -1;
    select_time_field(spin, n, (field + offset) % 3);
    return TRUE;
  }
  if (key >= GDK_KEY_KP_0 && key <= GDK_KEY_KP_9)
    key = GDK_KEY_0 + key - GDK_KEY_KP_0;
  if (key >= GDK_KEY_0 && key <= GDK_KEY_9) {
    int digit = key - GDK_KEY_0;
    int next = n->time_digit < 0 ? digit : n->time_digit * 10 + digit;
    if (next < limit) {
      gtk_spin_button_set_value(spin, seconds + (next - before) * step);
      if (n->time_digit < 0)
        n->time_digit = digit;
      else {
        n->time_digit = -1;
        select_time_field(spin, n, MIN(field + 1, 2));
      }
    } else {
      n->time_digit = -1;
    }
    return TRUE;
  }
  if (key == GDK_KEY_Up || key == GDK_KEY_KP_Up ||
      key == GDK_KEY_Down || key == GDK_KEY_KP_Down) {
    int offset = (key == GDK_KEY_Up || key == GDK_KEY_KP_Up) ? 1 : -1;
    int next = (before + offset + limit) % limit;
    n->time_digit = -1;
    gtk_spin_button_set_value(spin, seconds + (next - before) * step);
    return TRUE;
  }
  return FALSE;
}

static gboolean time_focus(GtkWidget *widget, GdkEventFocus *event, Node *n) {
  if (event->in)
    select_time_field(GTK_SPIN_BUTTON(widget), n, n->time_field);
  n->time_digit = -1;
  return FALSE;
}

static GtkWidget *time_picker_new(const char *text, Node *n) {
  GtkWidget *widget = gtk_spin_button_new_with_range(0, 86399, 3600);
  GtkSpinButton *spin = GTK_SPIN_BUTTON(widget);
  apply_reference_style(widget, "minigui-spin");
  gtk_spin_button_set_numeric(spin, FALSE);
  gtk_spin_button_set_wrap(spin, TRUE);
  gtk_spin_button_set_update_policy(spin, GTK_UPDATE_IF_VALID);
  gtk_entry_set_width_chars(GTK_ENTRY(spin), 8);
  n->time_digit = -1;
  g_signal_connect(spin, "output", G_CALLBACK(time_output), n);
  g_signal_connect(spin, "input", G_CALLBACK(time_input), n);
  int seconds = parse_time(text);
  if (seconds < 0) {
    GDateTime *now = g_date_time_new_now_local();
    seconds = g_date_time_get_hour(now) * 3600 +
              g_date_time_get_minute(now) * 60 + g_date_time_get_second(now);
    g_date_time_unref(now);
  }
  configure_time(spin, n, seconds);
  time_output(spin, n);
  g_signal_connect(spin, "value-changed", G_CALLBACK(changed), n);
  g_signal_connect(spin, "key-press-event", G_CALLBACK(time_key), n);
  g_signal_connect(spin, "button-press-event", G_CALLBACK(time_pointer), n);
  g_signal_connect_after(spin, "focus-in-event", G_CALLBACK(time_focus), n);
  g_signal_connect(spin, "focus-out-event", G_CALLBACK(time_focus), n);
  return widget;
}

static gboolean submit_multiline(GtkWidget *w, GdkEventKey *event, Node *n) {
  if ((event->state & gtk_accelerator_get_default_mod_mask()) == GDK_CONTROL_MASK &&
      (event->keyval == GDK_KEY_Return || event->keyval == GDK_KEY_KP_Enter)) {
    submitted(w, n);
    return TRUE;
  }
  return FALSE;
}
static gboolean submit_calendar(GtkWidget *w, GdkEventKey *event, Node *n) {
  if (event->keyval != GDK_KEY_Return && event->keyval != GDK_KEY_KP_Enter)
    return FALSE;
  submitted(w, n);
  return TRUE;
}
static void insert_number(GtkEditable *entry, const char *text, int length,
                          int *position, Node *n) {
  if (n->muted)
    return;
  for (int i = 0; i < length; i++) {
    if (!g_ascii_isdigit(text[i])) {
      g_signal_stop_emission_by_name(entry, "insert-text");
      return;
    }
  }
}
static void highlight_minilang(Node *n) {
  if (!is(n, "CodeEditor") || !n->filter || strcmp(n->filter, "minilang"))
    return;
  GtkTextBuffer *b = gtk_text_view_get_buffer(GTK_TEXT_VIEW(n->widget));
  GtkTextIter a, z;
  gtk_text_buffer_get_bounds(b, &a, &z);
  GtkTextTagTable *table = gtk_text_buffer_get_tag_table(b);
  GtkTextTag *kw = gtk_text_tag_table_lookup(table, "mg-keyword");
  if (!kw)
    kw = gtk_text_buffer_create_tag(b, "mg-keyword", "foreground", "#3750b9",
                                    NULL);
  GtkTextTag *comment = gtk_text_tag_table_lookup(table, "mg-comment");
  if (!comment)
    comment = gtk_text_buffer_create_tag(b, "mg-comment", "foreground",
                                         "#288241", NULL);
  GtkTextTag *string = gtk_text_tag_table_lookup(table, "mg-string");
  if (!string)
    string = gtk_text_buffer_create_tag(b, "mg-string", "foreground", "#a03c28",
                                        NULL);
  gtk_text_buffer_remove_tag(b, kw, &a, &z);
  gtk_text_buffer_remove_tag(b, comment, &a, &z);
  gtk_text_buffer_remove_tag(b, string, &a, &z);
  char *text = gtk_text_buffer_get_text(b, &a, &z, TRUE);
  if (!minilang_tokens)
    minilang_tokens =
        g_regex_new("\"(?:\\\\.|[^\"\\\\])*\"|//"
                    "[^\\n]*|\\b(?:function|end|if|then|else|for|each|"
                    "in|while|return|print|import|package|struct|static|"
                    "const|global|true|false|void|as|and|or|not)\\b",
                    G_REGEX_OPTIMIZE, 0, NULL);
  GMatchInfo *matches;
  g_regex_match(minilang_tokens, text, 0, &matches);
  GtkTextIter cursor = a;
  const char *position = text;
  while (g_match_info_matches(matches)) {
    int start, end;
    g_match_info_fetch_pos(matches, 0, &start, &end);
    gtk_text_iter_forward_chars(&cursor, g_utf8_pointer_to_offset(position, text + start));
    a = cursor;
    gtk_text_iter_forward_chars(&cursor, g_utf8_pointer_to_offset(text + start, text + end));
    z = cursor;
    position = text + end;
    gtk_text_buffer_apply_tag(b,
                              text[start] == '"'   ? string
                              : text[start] == '/' ? comment
                                                   : kw,
                              &a, &z);
    g_match_info_next(matches, NULL);
  }
  g_match_info_free(matches);
  g_free(text);
}
static void clear_minilang_highlight(GtkTextBuffer *buffer) {
  const char *names[] = {"mg-keyword", "mg-comment", "mg-string"};
  GtkTextTagTable *table = gtk_text_buffer_get_tag_table(buffer);
  GtkTextIter start, end;
  gtk_text_buffer_get_bounds(buffer, &start, &end);
  for (guint i = 0; i < G_N_ELEMENTS(names); ++i) {
    GtkTextTag *tag = gtk_text_tag_table_lookup(table, names[i]);
    if (tag)
      gtk_text_buffer_remove_tag(buffer, tag, &start, &end);
  }
}
static void buffer_changed(GtkTextBuffer *b, Node *n) {
  highlight_minilang(n);
  changed(NULL, n);
}
static void begin_code_edit(GtkTextBuffer *buffer, Node *n) {
  n->code_edit_depth++;
}
static void code_buffer_changed(GtkTextBuffer *buffer, Node *n) {
  if (n->code_edit_depth)
    n->code_text_changed = TRUE;
  else
    buffer_changed(buffer, n);
}
static void end_code_edit(GtkTextBuffer *buffer, Node *n) {
  if (--n->code_edit_depth == 0 && n->code_text_changed) {
    n->code_text_changed = FALSE;
    buffer_changed(buffer, n);
  }
}
static gboolean code_gutter_double_click(GtkWidget *widget, GdkEventButton *event, gpointer unused) {
  GtkTextView *view = GTK_TEXT_VIEW(widget);
  if (event->button != 1 || event->type != GDK_2BUTTON_PRESS ||
      event->window != gtk_text_view_get_window(view, GTK_TEXT_WINDOW_LEFT))
    return FALSE;
  GtkSourceGutter *gutter = gtk_source_view_get_gutter(GTK_SOURCE_VIEW(widget), GTK_TEXT_WINDOW_LEFT);
  if (!gtk_source_gutter_get_renderer_at_pos(gutter, (int)event->x, (int)event->y))
    return FALSE;
  GtkTextIter start, end;
  int y, top, height;
  gtk_text_view_window_to_buffer_coords(view, GTK_TEXT_WINDOW_LEFT, 0, (int)event->y, NULL, &y);
  gtk_text_view_get_line_at_y(view, &start, y, NULL);
  gtk_text_view_get_line_yrange(view, &start, &top, &height);
  if (y < top || y >= top + height)
    return FALSE;
  end = start;
  if (!gtk_text_iter_ends_line(&end))
    gtk_text_iter_forward_to_line_end(&end);
  gtk_text_buffer_select_range(gtk_text_view_get_buffer(view), &end, &start);
  return TRUE;
}
static gboolean rich_text_undo_key(GtkWidget *widget, GdkEventKey *event, Node *n) {
  if (!(event->state & GDK_CONTROL_MASK) || (event->state & GDK_MOD1_MASK) ||
      !gtk_text_view_get_editable(GTK_TEXT_VIEW(widget)))
    return FALSE;
  guint key = gdk_keyval_to_lower(event->keyval);
  if (key != GDK_KEY_z && key != GDK_KEY_y)
    return FALSE;
  GtkSourceBuffer *buffer = GTK_SOURCE_BUFFER(gtk_text_view_get_buffer(GTK_TEXT_VIEW(widget)));
  gboolean redo = key == GDK_KEY_y || (event->state & GDK_SHIFT_MASK);
  if (redo ? gtk_source_buffer_can_redo(buffer) : gtk_source_buffer_can_undo(buffer)) {
    g_object_set_data(G_OBJECT(buffer), "minigui-rtf-typing", NULL);
    mg_rtf_change_begin(n);
    if (redo)
      gtk_source_buffer_redo(buffer);
    else
      gtk_source_buffer_undo(buffer);
    mg_rtf_change_end(n, GTK_TEXT_BUFFER(buffer));
  }
  return TRUE;
}

static int utf16_units(const char *text, gboolean crlf) {
  if (text[0] == '\n' && crlf)
    return 2;
  return g_utf8_get_char(text) > 0xffff ? 2 : 1;
}

static int64_t text_buffer_units(GtkTextBuffer *buffer, const GtkTextIter *start,
                                  const GtkTextIter *end, gboolean crlf) {
  char *text = gtk_text_buffer_get_slice(buffer, start, end, TRUE);
  int64_t units = 0;
  for (const char *p = text; *p; p = g_utf8_next_char(p))
    units += utf16_units(p, crlf);
  g_free(text);
  return units;
}

static const char *limited_utf16_prefix(const char *text, const char *end,
                                        int64_t available, gboolean crlf,
                                        int64_t *units) {
  *units = 0;
  const char *p = text;
  for (; p < end; p = g_utf8_next_char(p)) {
    int next = utf16_units(p, crlf);
    if (next > available - *units)
      break;
    *units += next;
  }
  return p;
}

static void limit_buffer_insert(GtkTextBuffer *buffer, GtkTextIter *location,
                                const char *text, gint length, Node *n) {
  gboolean crlf = is(n, "TextArea");
  int64_t available = n->muted || !n->text_limit
                          ? G_MAXINT64
                          : MAX(0, n->text_limit - n->text_units);
  int64_t units;
  const char *end = text + length;
  const char *accepted = limited_utf16_prefix(text, end, available, crlf, &units);
  if (accepted == end) {
    n->text_units += units;
    return;
  }
  g_signal_stop_emission_by_name(buffer, "insert-text");
  if (accepted > text)
    gtk_text_buffer_insert(buffer, location, text, accepted - text);
}

static void limit_entry_insert(GtkEditable *editable, const char *text, gint length,
                               gint *position, Node *n) {
  if (n->muted || !n->text_limit)
    return;
  GtkEntry *entry = GTK_ENTRY(editable);
  int64_t available = n->text_limit - gtk_entry_get_text_length(entry);
  // GtkEntry counts characters. Supplementary characters occupy two UTF-16 units.
  for (const unsigned char *p = (const unsigned char *)gtk_entry_get_text(entry);
       available > 0 && *p; p++) {
    if (*p >= 0xf0)
      available--;
  }
  const char *end = text + (length < 0 ? strlen(text) : (size_t)length);
  int64_t units;
  const char *accepted = limited_utf16_prefix(text, end, MAX(0, available), FALSE, &units);
  if (accepted == end)
    return;
  g_signal_stop_emission_by_name(editable, "insert-text");
  if (accepted > text)
    gtk_editable_insert_text(editable, text, accepted - text, position);
}

static void limit_buffer_delete(GtkTextBuffer *buffer, GtkTextIter *start,
                                GtkTextIter *end, Node *n) {
  n->text_units -= text_buffer_units(buffer, start, end, is(n, "TextArea"));
}

static void count_buffer_picture(GtkTextBuffer *buffer, GtkTextIter *at,
                                 GdkPixbuf *pixbuf, Node *n) {
  n->text_units++;
}

static void set_multiline_text(GtkTextBuffer *buffer, const char *text, gboolean reset_history) {
  if (reset_history) {
    g_object_set_data(G_OBJECT(buffer), "minigui-rtf-typing", NULL);
    gtk_source_buffer_begin_not_undoable_action(GTK_SOURCE_BUFFER(buffer));
    mg_rtf_set_terminal_tag(buffer, NULL);
  }
  if (strstr(text, "\r\n")) {
    GString *normalized = g_string_sized_new(strlen(text));
    for (const char *p = text; *p; p++) {
      if (p[0] != '\r' || p[1] != '\n')
        g_string_append_c(normalized, p[0]);
    }
    gtk_text_buffer_set_text(buffer, normalized->str, normalized->len);
    g_string_free(normalized, TRUE);
  } else {
    gtk_text_buffer_set_text(buffer, text, -1);
  }
  if (reset_history)
    gtk_source_buffer_end_not_undoable_action(GTK_SOURCE_BUFFER(buffer));
}
static void selected(GtkComboBox *w, Node *n) {
  int index = gtk_combo_box_get_active(w);
  if (!n->muted && n->alive && (index >= 0 || !gtk_combo_box_get_has_entry(w)))
    push(n, 3, index, 0, mg_selected_text(n));
}
static void range_changed(GtkRange *w, Node *n) {
  push(n, 4, (int64_t)gtk_range_get_value(w), 0, "");
}
static GtkAdjustment *viewer_adjustment(GtkWidget *widget, int axis) {
  GtkScrolledWindow *viewer = GTK_SCROLLED_WINDOW(widget);
  return axis ? gtk_scrolled_window_get_vadjustment(viewer)
              : gtk_scrolled_window_get_hadjustment(viewer);
}
static int viewer_primary_axis(Node *n) {
  return (n->scroll_axes & 2) != 0;
}
static int viewer_axis(Node *n, GtkAdjustment *adjustment) {
  return adjustment == viewer_adjustment(n->widget, 1);
}
static int64_t viewer_limit(Node *n, int axis) {
  if (!(n->scroll_axes & (1 << axis)))
    return 0;
  int content_size, view_size;
  if (axis) {
    gtk_widget_get_preferred_height(n->host, &content_size, NULL);
    view_size = n->bounds.height;
  } else {
    gtk_widget_get_preferred_width(n->host, &content_size, NULL);
    view_size = n->bounds.width;
  }
  return (int64_t)MAX(0, content_size - view_size) * coordinate_scale(n, n->widget);
}
static void viewer_range_changed(GtkAdjustment *adjustment, Node *n) {
  int axis = viewer_axis(n, adjustment);
  double page = gtk_adjustment_get_page_size(adjustment);
  double scale = coordinate_scale(n, n->widget);
  double step = n->scroll_step / scale, page_step = n->page_step / scale;
  // Use the logical viewer size for the range, independent of GTK border or
  // scrollbar thickness. Keep GTK's actual viewport size for thumb geometry.
  double upper = gtk_adjustment_get_upper(adjustment);
  if (page > 0)
    upper = page + viewer_limit(n, axis) / scale;
  if (gtk_adjustment_get_upper(adjustment) != upper ||
      gtk_adjustment_get_step_increment(adjustment) != step ||
      gtk_adjustment_get_page_increment(adjustment) != page_step) {
    n->muted++;
    gtk_adjustment_configure(adjustment, gtk_adjustment_get_value(adjustment),
        gtk_adjustment_get_lower(adjustment), upper, step, page_step,
        page);
    n->muted--;
  }
  if (!n->scroll_pending || axis != viewer_primary_axis(n))
    n->scroll_position[axis] = llround(gtk_adjustment_get_value(adjustment) * scale);
}
static void viewer_scroll_changed(GtkAdjustment *adjustment, Node *n) {
  int axis = viewer_axis(n, adjustment);
  if (n->scroll_pending && axis == viewer_primary_axis(n))
    return;
  int64_t previous = n->scroll_position[axis];
  n->scroll_position[axis] = llround(gtk_adjustment_get_value(adjustment) *
                                    coordinate_scale(n, n->widget));
  if ((n->scroll_axes & (1 << axis)) && previous != n->scroll_position[axis])
    push(n, 4, n->scroll_position[axis], previous, "");
}
static void viewer_set_position(Node *n, int axis, int64_t value) {
  GtkAdjustment *adjustment = viewer_adjustment(n->widget, axis);
  double scale = coordinate_scale(n, n->widget);
  n->muted++;
  gtk_adjustment_set_value(adjustment, value / scale);
  n->scroll_position[axis] = llround(gtk_adjustment_get_value(adjustment) * scale);
  n->muted--;
}
static void viewer_allocated(GtkWidget *widget, GtkAllocation *allocation, Node *n) {
  if (!n->scroll_pending)
    return;
  n->scroll_pending = FALSE;
  int axis = viewer_primary_axis(n);
  viewer_set_position(n, axis, n->scroll_position[axis]);
}
static gboolean viewer_wheel(GtkWidget *widget, GdkEventScroll *event, Node *n) {
  int axis = viewer_primary_axis(n);
  if (event->direction == GDK_SCROLL_LEFT || event->direction == GDK_SCROLL_RIGHT)
    axis = 0;
  else if (event->direction != GDK_SCROLL_UP && event->direction != GDK_SCROLL_DOWN)
    return FALSE;
  if (!(n->scroll_axes & (1 << axis)))
    return FALSE;
  GtkAdjustment *adjustment = viewer_adjustment(widget, axis);
  double delta = (double)n->scroll_step / coordinate_scale(n, widget);
  if (event->direction == GDK_SCROLL_UP || event->direction == GDK_SCROLL_LEFT)
    delta = -delta;
  gtk_adjustment_set_value(adjustment, gtk_adjustment_get_value(adjustment) + delta);
  return TRUE;
}
static void toggle_changed(GtkToggleButton *w, Node *n) {
  push(n, 4, gtk_toggle_button_get_active(w), 0, "");
}
static gboolean close_request(GtkWidget *w, GdkEvent *e, Node *n) {
  push(n, 5, 0, 0, "");
  return TRUE;
}
static void destroyed(GtkWidget *w, Node *n) {
  n->alive = 0;
  g_clear_pointer(&n->dock_move, g_free);
  if (n->context_owner) {
    g_signal_handler_disconnect(n->context_owner, n->context_handler);
    g_object_remove_weak_pointer(G_OBJECT(n->context_owner),
                                 (gpointer *)&n->context_owner);
    n->context_owner = NULL;
  }
  if (n->scale_handler) {
    g_signal_handler_disconnect(w, n->scale_handler);
    n->scale_handler = 0;
  }
  g_clear_pointer(&n->image_pixels, cairo_surface_destroy);
  free_canvas(n->canvas);
  n->canvas = NULL;
}
static gboolean focus_event(GtkWidget *w, GdkEventFocus *e, Node *n) {
  if (!n->alive || n->muted)
    return FALSE;
  const char *text = !e->in && !is(n, "PasswordBox") && (GTK_IS_ENTRY(w) || GTK_IS_TEXT_VIEW(w) ||
                              GTK_IS_CALENDAR(w))
                         ? mg_get_text(n)
                         : "";
  push(n, e->in ? 7 : 8, 0, 0, text);
  return FALSE;
}
static void resized(GtkWidget *w, GtkAllocation *a, Node *n) {
  int scale = coordinate_scale(n, w);
  push(n, 6, (int64_t)a->width * scale, (int64_t)a->height * scale, "");
}
static gboolean context_popup(GtkWidget *w, GdkEventButton *event, Node *n) {
  if (event->button != 3 || !n->alive)
    return FALSE;
  gtk_menu_popup_at_pointer(GTK_MENU(n->widget), (GdkEvent *)event);
  return TRUE;
}
static void date_selected(GtkCalendar *calendar, Node *n) {
  if (!n->alive || n->muted)
    return;
  guint y, m, d;
  gtk_calendar_get_date(calendar, &y, &m, &d);
  if (!picker_date_in_range(y, m + 1, d))
    return;
  const char *old = mg_get_text(n);
  const char *time = is(n, "DateTimePicker") ? old + 10 : "";
  char text[20];
  g_snprintf(text, sizeof text, "%04u-%02u-%02u%s", y, m + 1, d, time);
  gtk_entry_set_text(GTK_ENTRY(n->widget), text);
}
static void calendar_changed(GtkCalendar *calendar, Node *n) {
  if (!n->alive || n->muted)
    return;
  guint year, month, day;
  gtk_calendar_get_date(calendar, &year, &month, &day);
  if (!picker_date_in_range(year, month + 1, day)) {
    n->muted++;
    if (year > 9999) {
      gtk_calendar_select_month(calendar, 11, 9999);
      gtk_calendar_select_day(calendar, 31);
    } else {
      gtk_calendar_select_month(calendar, 8, 1752);
      gtk_calendar_select_day(calendar, 14);
    }
    n->muted--;
  }
  changed(GTK_WIDGET(calendar), n);
}
static void date_entry_changed(GtkWidget *entry, Node *n) {
  const char *text = gtk_entry_get_text(GTK_ENTRY(entry));
  guint year, month, day;
  if (!parse_date(text, is(n, "DateTimePicker"), &year, &month, &day))
    return;
  if (g_strcmp0(text, g_object_get_data(G_OBJECT(entry), "minigui-date")) != 0) {
    g_object_set_data_full(G_OBJECT(entry), "minigui-date", g_strdup(text), g_free);
    changed(entry, n);
  }
}
static void restore_date_entry(GtkWidget *widget, Node *n) {
  const char *last = g_object_get_data(G_OBJECT(widget), "minigui-date");
  if (last && strcmp(last, gtk_entry_get_text(GTK_ENTRY(widget))) != 0)
    gtk_entry_set_text(GTK_ENTRY(widget), last);
}
static gboolean date_entry_blur(GtkWidget *widget, GdkEventFocus *event, Node *n) {
  restore_date_entry(widget, n);
  return FALSE;
}
static gboolean date_key(GtkWidget *widget, GdkEventKey *event, Node *n) {
  if (event->state & gtk_accelerator_get_default_mod_mask())
    return FALSE;
  guint key = event->keyval;
  gboolean left = key == GDK_KEY_Left || key == GDK_KEY_KP_Left;
  gboolean right = key == GDK_KEY_Right || key == GDK_KEY_KP_Right;
  gboolean up = key == GDK_KEY_Up || key == GDK_KEY_KP_Up;
  gboolean down = key == GDK_KEY_Down || key == GDK_KEY_KP_Down;
  if (!left && !right && !up && !down)
    return FALSE;

  const int starts[] = {0, 5, 8, 11, 14, 17};
  gboolean date_time = is(n, "DateTimePicker");
  int field_count = date_time ? 6 : 3;
  GtkEditable *entry = GTK_EDITABLE(widget);
  int position = gtk_editable_get_position(entry), selection_end;
  int selection_start;
  if (gtk_editable_get_selection_bounds(entry, &selection_start, &selection_end))
    position = selection_start;
  int field = 0;
  while (field < field_count - 1 && position >= starts[field + 1])
    field++;

  if (left || right) {
    restore_date_entry(widget, n);
    field = (field + (left ? field_count - 1 : 1)) % field_count;
  } else {
    const char *before = mg_get_text(n);
    guint year, month, day;
    if (!parse_date(before, date_time, &year, &month, &day))
      return FALSE;
    int step = up ? 1 : -1;
    int seconds = date_time ? parse_time(before + 11) : 0;
    if (field == 0) {
      year = CLAMP((int)year + step, 1752, 9999);
    } else if (field == 1) {
      month = ((int)month - 1 + step + 12) % 12 + 1;
    } else if (field == 2) {
      int days = g_date_get_days_in_month(month, year);
      day = ((int)day - 1 + step + days) % days + 1;
    } else {
      int time_field = field - 3;
      int unit = time_increment[time_field], limit = time_modulus[time_field];
      int component = seconds / unit % limit;
      seconds += ((component + step + limit) % limit - component) * unit;
    }
    day = MIN(day, g_date_get_days_in_month(month, year));
    if (!picker_date_in_range(year, month, day))
      return TRUE;
    char time[9], text[20];
    format_time(time, seconds);
    g_snprintf(text, sizeof text, "%04u-%02u-%02u%s%s", year, month, day,
               date_time ? " " : "", date_time ? time : "");
    gtk_entry_set_text(GTK_ENTRY(widget), text);
  }
  gtk_editable_select_region(entry, starts[field], starts[field] + (field ? 2 : 4));
  return TRUE;
}
static void date_popup(GtkEntry *entry, GtkEntryIconPosition icon,
                       GdkEvent *event, Node *n) {
  GtkWidget *popover = g_object_get_data(G_OBJECT(entry), "minigui-calendar");
  if (!popover) {
    popover = gtk_popover_new(GTK_WIDGET(entry));
    GtkWidget *calendar = gtk_calendar_new();
    gtk_container_add(GTK_CONTAINER(popover), calendar);
    g_signal_connect(calendar, "day-selected", G_CALLBACK(date_selected), n);
    g_object_set_data(G_OBJECT(entry), "minigui-calendar", popover);
  }
  GtkCalendar *calendar = GTK_CALENDAR(gtk_bin_get_child(GTK_BIN(popover)));
  guint year, month, day;
  if (parse_date(mg_get_text(n), is(n, "DateTimePicker"), &year, &month, &day)) {
    n->muted++;
    gtk_calendar_select_month(calendar, month - 1, year);
    gtk_calendar_select_day(calendar, day);
    n->muted--;
  }
  gtk_widget_show_all(popover);
  gtk_popover_popup(GTK_POPOVER(popover));
}
static void split_begin(GtkGestureDrag *gesture, double x, double y, Node *n) {
  n->drag_base = n->drag_value;
}
static void split_drag(GtkGestureDrag *gesture, double dx, double dy, Node *n) {
  const char *axis = g_object_get_data(G_OBJECT(n->widget), "minigui-axis");
  double offset = axis && !strcmp(axis, "vertical") ? dx : dy;
  n->drag_value = n->drag_base + offset * coordinate_scale(n, n->widget);
  push(n, 4, (int64_t)n->drag_value, 0, "");
}
static void page_changed(GtkNotebook *w, GtkWidget *p, guint index, Node *n) {
  push(n, 3, index, 0, gtk_notebook_get_tab_label_text(w, p));
}
static void menu_clicked(GtkWidget *w, Node *n) {
  push(n, 1, GPOINTER_TO_INT(g_object_get_data(G_OBJECT(w), "index")), 0,
       gtk_menu_item_get_label(GTK_MENU_ITEM(w)));
}
static gboolean is_action_bar(Node *n) {
  return is(n, "MenuBar") || is(n, "ToolBar");
}
static void action_clicked(GtkButton *button, Node *n) {
  push(n, 1, GPOINTER_TO_INT(g_object_get_data(G_OBJECT(button), "index")), 0,
       gtk_button_get_label(button));
}

typedef struct { AppIndicator parent; } MiniGuiTrayIndicator;
typedef struct { AppIndicatorClass parent; } MiniGuiTrayIndicatorClass;
G_DEFINE_TYPE(MiniGuiTrayIndicator, minigui_tray_indicator, APP_INDICATOR_TYPE)

static const char tray_default_icon[] = "application-x-executable";

typedef struct {
  void (*callback)(gpointer);
  gpointer data;
  gulong handler;
} TrayActivation;

static void tray_primary_activated(AppIndicator *indicator, gint x, gint y,
                                   gpointer unused) {
  TrayActivation *activation = g_object_get_data(G_OBJECT(indicator), "minigui-tray-activation");
  if (activation && app_indicator_get_status(indicator) != APP_INDICATOR_STATUS_PASSIVE)
    activation->callback(activation->data);
}

void mg_tray_indicator_enable_activation(AppIndicator *indicator,
                                         void (*callback)(gpointer), gpointer data) {
  TrayActivation *activation = g_object_get_data(G_OBJECT(indicator), "minigui-tray-activation");
  if (!callback) {
    if (activation && activation->handler)
      g_signal_handler_disconnect(indicator, activation->handler);
    g_object_set_data(G_OBJECT(indicator), "minigui-tray-activation", NULL);
    return;
  }
  if (!activation) {
    activation = g_new0(TrayActivation, 1);
    g_object_set_data_full(G_OBJECT(indicator), "minigui-tray-activation", activation, g_free);
    if (g_signal_lookup("activate", G_OBJECT_TYPE(indicator)))
      activation->handler = g_signal_connect(indicator, "activate",
                                             G_CALLBACK(tray_primary_activated), NULL);
  }
  activation->callback = callback;
  activation->data = data;
}

static void tray_fallback_activated(GtkStatusIcon *icon, AppIndicator *indicator) {
  if (app_indicator_get_status(indicator) == APP_INDICATOR_STATUS_PASSIVE)
    return;
  if (g_object_get_data(G_OBJECT(indicator), "minigui-tray-activation"))
    tray_primary_activated(indicator, 0, 0, NULL);
  else
    g_signal_emit_by_name(icon, "popup-menu", 1u, gtk_get_current_event_time());
}

static void weak_ref_free(gpointer data) {
  g_weak_ref_clear(data);
  g_free(data);
}

static GtkStatusIcon *tray_fallback(AppIndicator *indicator) {
  AppIndicatorClass *parent = APP_INDICATOR_CLASS(minigui_tray_indicator_parent_class);
  GtkStatusIcon *icon = parent->fallback(indicator);
  if (!icon)
    return NULL;
  // Keep the AppIndicator popup handler and replace its primary activation.
  guint activate = g_signal_lookup("activate", G_OBJECT_TYPE(icon));
  g_signal_handlers_disconnect_matched(icon, G_SIGNAL_MATCH_ID | G_SIGNAL_MATCH_DATA,
                                       activate, 0, NULL, NULL, indicator);
  g_signal_connect_object(icon, "activate", G_CALLBACK(tray_fallback_activated),
                          indicator, 0);
  GWeakRef *fallback = g_new(GWeakRef, 1);
  g_weak_ref_init(fallback, icon);
  g_object_set_data_full(G_OBJECT(indicator), "minigui-tray-fallback", fallback, weak_ref_free);
  return icon;
}

static void minigui_tray_indicator_class_init(MiniGuiTrayIndicatorClass *klass) {
  APP_INDICATOR_CLASS(klass)->fallback = tray_fallback;
}
static void minigui_tray_indicator_init(MiniGuiTrayIndicator *indicator) {}

static void tray_connection_changed(AppIndicator *indicator, gboolean connected,
                                    gpointer unused) {
  g_object_set_data(G_OBJECT(indicator), "minigui-tray-connected", GINT_TO_POINTER(connected));
}

AppIndicator *mg_tray_indicator_new(const char *id) {
  GType type = APP_INDICATOR_TYPE;
  GTypeQuery layout;
  g_type_query(type, &layout);
  // Ayatana 0.6 changes the AppIndicatorClass layout under the same SONAME.
  if (layout.class_size == sizeof(AppIndicatorClass) &&
      layout.instance_size == sizeof(AppIndicator))
    type = minigui_tray_indicator_get_type();
  AppIndicator *indicator = g_object_new(type, "id", id, "category", "ApplicationStatus",
                                         "icon-name", tray_default_icon, NULL);
  g_signal_connect(indicator, "connection-changed", G_CALLBACK(tray_connection_changed), NULL);
  return indicator;
}

gboolean mg_tray_indicator_is_available(AppIndicator *indicator) {
  if (g_object_get_data(G_OBJECT(indicator), "minigui-tray-connected"))
    return TRUE;
  GWeakRef *fallback = g_object_get_data(G_OBJECT(indicator), "minigui-tray-fallback");
  GtkStatusIcon *icon = fallback ? g_weak_ref_get(fallback) : NULL;
  if (!icon)
    return FALSE;
  G_GNUC_BEGIN_IGNORE_DEPRECATIONS
  gboolean embedded = gtk_status_icon_is_embedded(icon);
  G_GNUC_END_IGNORE_DEPRECATIONS
  g_object_unref(icon);
  return embedded;
}

static void legacy_tray_activated(gpointer node) {
  push(node, 1, -1, 0, "");
}

static void tree_selected(GtkTreeSelection *s, Node *n) {
  if (n->muted || !n->alive)
    return;
  GtkTreeModel *m;
  GtkTreeIter it;
  if (!gtk_tree_selection_get_selected(s, &m, &it)) {
    push(n, 3, -1, 0, "");
    return;
  }
  GtkTreePath *p = gtk_tree_model_get_path(m, &it);
  int *idx = gtk_tree_path_get_indices(p);
  push(n, 3, idx ? idx[0] : -1, 0, mg_selected_text(n));
  gtk_tree_path_free(p);
}
static void edited(GtkCellRendererText *r, char *path, char *text, Node *n) {
  int col = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(r), "column"));
  if (!n->editable || !n->store || col >= n->columns)
    return;

  GtkTreeModel *model = GTK_TREE_MODEL(n->store);
  GtkTreeIter it;
  if (!gtk_tree_model_get_iter_from_string(model, &it, path))
    return;

  char *previous = NULL;
  gtk_tree_model_get(model, &it, col, &previous, -1);
  gboolean changed = g_strcmp0(previous ? previous : "", text) != 0;
  g_free(previous);
  if (!changed)
    return;

  gtk_list_store_set(n->store, &it, col, text, -1);
  push(n, 9, atoi(path), col, text);
}
typedef struct {
  int op;
  int x, y, w, h;
  uint32_t color;
  char *text;
} Draw;
struct Canvas {
  GArray *commands;
  cairo_surface_t *surface;
  int width, height, scale;
  guint painted;
};
static void draw_free(gpointer command) { g_free(((Draw *)command)->text); }
static void clear_canvas_surface(Canvas *canvas) {
  if (canvas->surface)
    cairo_surface_destroy(canvas->surface);
  canvas->surface = NULL;
  canvas->painted = 0;
}
static void free_canvas(Canvas *canvas) {
  if (!canvas)
    return;
  clear_canvas_surface(canvas);
  g_array_free(canvas->commands, TRUE);
  g_free(canvas);
}
static void line_run(cairo_t *cr, gboolean steep, int64_t first, int64_t last,
                     int64_t minor) {
  double start = MIN(first, last), length = llabs(last - first) + 1;
  if (steep)
    cairo_rectangle(cr, minor, start, 1, length);
  else
    cairo_rectangle(cr, start, minor, length, 1);
}
static void draw_line(cairo_t *cr, const Draw *d, const double clip[4]) {
  int64_t dx = (int64_t)d->w - d->x, dy = (int64_t)d->h - d->y;
  gboolean steep = llabs(dy) > llabs(dx);
  int64_t major = steep ? d->y : d->x, minor = steep ? d->x : d->y;
  int64_t along = steep ? dy : dx, across = steep ? dx : dy;
  int64_t steps = llabs(along), rise = llabs(across);
  int64_t direction = along < 0 ? -1 : 1;
  int64_t side = across < 0 ? -1 : 1;
  int64_t low = floor(clip[steep]), high = ceil(clip[2 + steep]);
  int64_t first = MAX(0, direction < 0 ? major - high + 1 : low - major);
  int64_t end = MIN(steps, direction < 0 ? major - low + 1 : high - major);
  if (first >= end)
    return;
  if (!rise) {
    line_run(cr, steep, major + direction * first,
             major + direction * (end - 1), minor);
    cairo_fill(cr);
    return;
  }

  // Match GDI's one-pixel, endpoint-exclusive line. Halfway pixels use the
  // lower minor coordinate. Initialize the error at the first visible step.
  uint64_t advance = (uint64_t)first * rise;
  int64_t offset = advance / steps;
  int64_t error = (int64_t)(advance % steps) * 2 - steps - (side > 0);
  if (error >= 0) {
    ++offset;
    error -= 2 * steps;
  }
  minor += side * offset;
  int64_t run = major + direction * first, position = run;
  for (int64_t step = first + 1; step < end; ++step) {
    position += direction;
    error += 2 * rise;
    if (error >= 0) {
      line_run(cr, steep, run, position - direction, minor);
      run = position;
      minor += side;
      error -= 2 * steps;
    }
  }
  line_run(cr, steep, run, position, minor);
  cairo_fill(cr);
}
static void paint_canvas(Canvas *canvas, cairo_t *cr, guint start) {
  if (!start) {
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);
  }
  if (!canvas)
    return;
  double clip[4];
  cairo_clip_extents(cr, &clip[0], &clip[1], &clip[2], &clip[3]);
  PangoLayout *layout = NULL;
  for (guint i = start; i < canvas->commands->len; ++i) {
    const Draw *d = &g_array_index(canvas->commands, Draw, i);
    cairo_set_source_rgb(cr, ((d->color >> 16) & 255) / 255.0,
                         ((d->color >> 8) & 255) / 255.0,
                         (d->color & 255) / 255.0);
    switch (d->op) {
    case 1:
      draw_line(cr, d, clip);
      break;
    case 2: {
      double right = (double)d->x + d->w, bottom = (double)d->y + d->h;
      cairo_rectangle(cr, MIN((double)d->x, right), MIN((double)d->y, bottom),
                      fabs((double)d->w), fabs((double)d->h));
      cairo_fill(cr);
      break;
    }
    case 3:
      if (!layout) {
        layout = pango_cairo_create_layout(cr);
        PangoFontDescription *font = pango_font_description_new();
        pango_font_description_set_family(
            font, "System, Arial, Liberation Sans, Sans");
        pango_font_description_set_weight(font, PANGO_WEIGHT_BOLD);
        pango_font_description_set_absolute_size(font, 13 * PANGO_SCALE);
        pango_layout_set_font_description(layout, font);
        pango_font_description_free(font);
        pango_layout_set_single_paragraph_mode(layout, TRUE);
      }
      pango_layout_set_text(layout, d->text, -1);
      cairo_move_to(cr, d->x, d->y);
      pango_cairo_show_layout(cr, layout);
      break;
    }
  }
  if (layout)
    g_object_unref(layout);
}
static void paint_control_canvas(Node *n, cairo_t *cr, guint start) {
  int scale = coordinate_scale(n, n->widget);
  cairo_save(cr);
  cairo_scale(cr, 1.0 / scale, 1.0 / scale);
  paint_canvas(n->canvas, cr, start);
  cairo_restore(cr);
}
static gboolean draw(GtkWidget *w, cairo_t *cr, Node *n) {
  Canvas *canvas = n->canvas;
  int width = gtk_widget_get_allocated_width(w);
  int height = gtk_widget_get_allocated_height(w);
  int scale = gtk_widget_get_scale_factor(w);
  int64_t pixels_wide = (int64_t)width * scale;
  int64_t pixels_high = (int64_t)height * scale;
  // Bound the cache size and render unusually large surfaces directly.
  const int64_t max_pixels = 16 * 1024 * 1024;
  if (!canvas || !canvas->commands->len || pixels_wide <= 0 ||
      pixels_high <= 0 || pixels_high > max_pixels / pixels_wide) {
    if (canvas)
      clear_canvas_surface(canvas);
    paint_control_canvas(n, cr, 0);
    return FALSE;
  }
  if (canvas->width != width || canvas->height != height ||
      canvas->scale != scale) {
    clear_canvas_surface(canvas);
    canvas->width = width;
    canvas->height = height;
    canvas->scale = scale;
  }
  if (!canvas->surface) {
    cairo_surface_t *surface = cairo_image_surface_create(
        CAIRO_FORMAT_RGB24, pixels_wide, pixels_high);
    if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS) {
      cairo_surface_destroy(surface);
      paint_control_canvas(n, cr, 0);
      return FALSE;
    }
    cairo_surface_set_device_scale(surface, scale, scale);
    canvas->surface = surface;
  }
  if (canvas->painted < canvas->commands->len) {
    cairo_t *cache = cairo_create(canvas->surface);
    paint_control_canvas(n, cache, canvas->painted);
    cairo_destroy(cache);
    canvas->painted = canvas->commands->len;
  }
  cairo_set_source_surface(cr, canvas->surface, 0, 0);
  cairo_paint(cr);
  return FALSE;
}
static GtkWidget *scrolled(GtkWidget *child) {
  GtkWidget *w = gtk_scrolled_window_new(NULL, NULL);
  gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(w), GTK_POLICY_AUTOMATIC,
                                 GTK_POLICY_AUTOMATIC);
  gtk_container_add(GTK_CONTAINER(w), child);
  return w;
}
static gboolean init_widgets(void) {
  if (nodes)
    return TRUE;
  if (!gtk_init_check(NULL, NULL))
    return FALSE;
  nodes = g_ptr_array_new();
  return TRUE;
}
int64_t mg_init(void) {
  if (!init_widgets())
    return 0;
  ordinary_active = TRUE;
  return 1;
}
static Node *new_node(const char *kind, Node *parent, Node *scope, int64_t id) {
  Node *n = g_new0(Node, 1);
  n->kind = g_strdup(kind);
  n->id = id;
  n->parent = parent;
  n->scope = scope;
  n->alive = 1;
  n->tab_index = G_MAXINT;
  n->maximum = 100;
  return n;
}
static void surface_scale_changed(GtkWidget *widget, GParamSpec *spec, Node *root);
Node *mg_attach_surface(GtkWidget *window, GtkOverlay *overlay, int64_t id) {
  if (!GTK_IS_WINDOW(window) || !GTK_IS_OVERLAY(overlay) ||
      gtk_widget_get_toplevel(GTK_WIDGET(overlay)) != window || !init_widgets())
    return NULL;
  Node *n = new_node("Window", NULL, NULL, id);
  n->scope = n;
  n->widget = window;
  n->host = n->mount = fixed_new(FALSE);
  apply_reference_style(window, "minigui-window");
  gtk_widget_set_halign(n->host, GTK_ALIGN_FILL);
  gtk_widget_set_valign(n->host, GTK_ALIGN_FILL);
  gtk_overlay_add_overlay(overlay, n->mount);
  // The overlay input window is transparent. Native descendants with input
  // windows still receive events while empty space reaches the drawing area.
  gtk_overlay_set_overlay_pass_through(overlay, n->mount, TRUE);
  g_signal_connect(n->mount, "destroy", G_CALLBACK(destroyed), n);
  g_signal_connect(n->mount, "size-allocate", G_CALLBACK(resized), n);
  n->scale_handler = g_signal_connect(n->mount, "notify::scale-factor",
                                       G_CALLBACK(surface_scale_changed), n);
  surface_roots++;
  g_ptr_array_add(nodes, n);
  gtk_widget_show(n->mount);
  return n;
}
static GtkAllocation logical_bounds(Node *n, GtkAllocation bounds, GtkWidget *monitor) {
  bounds.width = MAX(1, bounds.width);
  bounds.height = is(n, "Window") ? MAX(1, bounds.height) : allocation_height(n, bounds.height);
  int scale = coordinate_scale(n, monitor);
  if (scale == 1)
    return bounds;
  int x = (int)floor((double)bounds.x / scale);
  int y = (int)floor((double)bounds.y / scale);
  int right = (int)floor(((double)bounds.x + bounds.width) / scale);
  int bottom = (int)floor(((double)bounds.y + bounds.height) / scale);
  return (GtkAllocation){x, y, MAX(1, right - x), MAX(1, bottom - y)};
}
Node *mg_create_scoped(Node *root, const char *kind, Node *parent, int64_t id,
                       const char *text, int64_t x, int64_t y, int64_t width, int64_t height) {
  if (parent && !parent->alive)
    return NULL;
  Node *scope = parent ? parent->scope : root;
  if ((root && (scope != root || root->scope != root)) || (scope && !scope->alive))
    return NULL;
  if (!init_widgets())
    return NULL;
  if (!scope)
    ordinary_active = TRUE;
  Node *n = new_node(kind, parent, scope, id);
  n->physical_bounds = (GtkAllocation){x, y, width, height};
  GtkWidget *w = NULL;
  if (is(n, "Window")) {
    w = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    apply_reference_style(w, "minigui-window");
    gtk_window_set_title(GTK_WINDOW(w), text);
    if (scope) {
      n->bounds = logical_bounds(n, n->physical_bounds, scope->widget);
      gtk_window_set_default_size(GTK_WINDOW(w), n->bounds.width, n->bounds.height);
      gtk_window_move(GTK_WINDOW(w), n->bounds.x, n->bounds.y);
      n->scale_handler = g_signal_connect(w, "notify::scale-factor",
                                           G_CALLBACK(surface_scale_changed), scope);
    } else {
      gtk_window_set_default_size(GTK_WINDOW(w), width, height);
      gtk_window_move(GTK_WINDOW(w), x, y);
    }
    n->host = fixed_new(FALSE);
    gtk_container_add(GTK_CONTAINER(w), n->host);
    g_signal_connect(w, "delete-event", G_CALLBACK(close_request), n);
    g_signal_connect(n->host, "size-allocate", G_CALLBACK(resized), n);
  } else if (is(n, "Panel") || is(n, "ScrollViewer") || is(n, "GroupBox")) {
    n->host = fixed_new(is(n, "ScrollViewer"));
    w = n->host;
    if (is(n, "GroupBox")) {
      w = gtk_frame_new(text);
      apply_reference_style(w, "minigui-group");
      n->mount = gtk_overlay_new();
      gtk_container_add(GTK_CONTAINER(n->mount), w);
      gtk_overlay_add_overlay(GTK_OVERLAY(n->mount), n->host);
    } else if (is(n, "ScrollViewer")) {
      w = scrolled(n->host);
      ((MiniGuiFixed *)n->host)->physical = scope != NULL;
      n->scroll_axes = 3;
      n->scroll_step = 1;
      n->page_step = 10;
      for (int axis = 0; axis < 2; axis++) {
        GtkAdjustment *adjustment = viewer_adjustment(w, axis);
        g_signal_connect(adjustment, "changed", G_CALLBACK(viewer_range_changed), n);
        g_signal_connect(adjustment, "value-changed", G_CALLBACK(viewer_scroll_changed), n);
      }
      g_signal_connect_after(w, "size-allocate", G_CALLBACK(viewer_allocated), n);
      g_signal_connect(w, "scroll-event", G_CALLBACK(viewer_wheel), n);
    }
  } else if (is(n, "Label") || is(n, "StatusBar")) {
    w = gtk_label_new(text);
    gtk_label_set_xalign(GTK_LABEL(w), 0);
    if (is(n, "Label")) {
      apply_reference_style(w, "minigui-label");
      gtk_label_set_yalign(GTK_LABEL(w), 0);
    }
  } else if (is(n, "Button") || is(n, "FilePicker") || is(n, "FolderPicker") ||
             is(n, "ColorPicker")) {
    w = gtk_button_new_with_label(text);
    apply_reference_style(w, "minigui-button");
    g_signal_connect(w, "clicked", G_CALLBACK(clicked), n);
  } else if (is(n, "CheckBox") || is(n, "ToggleSwitch") ||
             is(n, "RadioButton")) {
    if (is(n, "RadioButton")) {
      // A hidden group member represents Win32's all-unchecked state.
      if (parent) {
        n->empty_radio = g_object_get_data(G_OBJECT(parent->widget), "minigui-empty-radio");
        if (!n->empty_radio) {
          n->empty_radio = g_object_ref_sink(gtk_radio_button_new(NULL));
          g_object_set_data_full(G_OBJECT(parent->widget), "minigui-empty-radio",
                                 n->empty_radio, g_object_unref);
        }
      }
      w = gtk_radio_button_new_with_label_from_widget(
          n->empty_radio ? GTK_RADIO_BUTTON(n->empty_radio) : NULL, text);
    } else
      w = gtk_check_button_new_with_label(text);
    apply_reference_style(w, "minigui-choice");
    g_signal_connect(w, "clicked", G_CALLBACK(clicked), n);
    g_signal_connect(w, "toggled", G_CALLBACK(toggle_changed), n);
  } else if (is(n, "TextArea") || is(n, "RichTextBox") || is(n, "CodeEditor")) {
    w = is(n, "CodeEditor") ? gtk_source_view_new() : gtk_text_view_new();
    gtk_text_view_set_accepts_tab(GTK_TEXT_VIEW(w), is(n, "CodeEditor"));
    if (is(n, "CodeEditor")) {
      gtk_source_view_set_show_line_numbers(GTK_SOURCE_VIEW(w), TRUE);
      gtk_source_view_set_auto_indent(GTK_SOURCE_VIEW(w), TRUE);
      gtk_text_view_set_monospace(GTK_TEXT_VIEW(w), TRUE);
      g_signal_connect(w, "button-press-event", G_CALLBACK(code_gutter_double_click), NULL);
    }
    if (is(n, "RichTextBox")) {
      GtkSourceBuffer *history = gtk_source_buffer_new(NULL);
      gtk_source_buffer_set_max_undo_levels(history, 100);
      mg_rtf_history_install(history);
      gtk_text_view_set_buffer(GTK_TEXT_VIEW(w), GTK_TEXT_BUFFER(history));
      g_object_unref(history);
      mg_rtf_install(GTK_TEXT_VIEW(w), n);
      g_signal_connect(w, "key-press-event", G_CALLBACK(rich_text_undo_key), n);
    }
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(w));
    set_multiline_text(buffer, text, is(n, "RichTextBox"));
    if (is(n, "CodeEditor")) {
      // GtkSourceView inserts the newline and indentation within one user action.
      g_signal_connect(buffer, "begin-user-action", G_CALLBACK(begin_code_edit), n);
      g_signal_connect(buffer, "changed", G_CALLBACK(code_buffer_changed), n);
      g_signal_connect_after(buffer, "end-user-action", G_CALLBACK(end_code_edit), n);
      g_signal_connect(buffer, "undo", G_CALLBACK(begin_code_edit), n);
      g_signal_connect_after(buffer, "undo", G_CALLBACK(end_code_edit), n);
      g_signal_connect(buffer, "redo", G_CALLBACK(begin_code_edit), n);
      g_signal_connect_after(buffer, "redo", G_CALLBACK(end_code_edit), n);
    } else {
      g_signal_connect(buffer, "changed", G_CALLBACK(buffer_changed), n);
    }
    g_signal_connect(w, "key-press-event", G_CALLBACK(submit_multiline), n);
    n->mount = scrolled(w);
    if (is(n, "TextArea")) {
      apply_reference_style(w, "minigui-textarea");
      apply_reference_style(n->mount, "minigui-textarea");
      gtk_scrolled_window_set_overlay_scrolling(GTK_SCROLLED_WINDOW(n->mount), FALSE);
      gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(n->mount),
                                     GTK_POLICY_NEVER, GTK_POLICY_ALWAYS);
    }
  } else if (is(n, "TimePicker")) {
    w = time_picker_new(text, n);
  } else if (is(n, "SpinBox")) {
    w = gtk_spin_button_new_with_range(0, 100, 1);
    apply_reference_style(w, "minigui-spin");
    gtk_spin_button_set_numeric(GTK_SPIN_BUTTON(w), TRUE);
  } else if (is(n, "ComboBox") || is(n, "EditableComboBox")) {
    w = is(n, "EditableComboBox") ? gtk_combo_box_text_new_with_entry()
                                  : gtk_combo_box_text_new();
    apply_reference_style(w, "minigui-combo");
    g_signal_connect(w, "changed", G_CALLBACK(selected), n);
  } else if (is(n, "Slider") || is(n, "ScrollBar")) {
    w = is(n, "Slider")
            ? gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1)
            : gtk_scrollbar_new(GTK_ORIENTATION_VERTICAL, NULL);
    g_signal_connect(w, "value-changed", G_CALLBACK(range_changed), n);
  } else if (is(n, "ProgressBar"))
    w = gtk_progress_bar_new();
  else if (is(n, "TabControl")) {
    w = gtk_notebook_new();
    apply_reference_style(w, "minigui-tabs");
    g_signal_connect(w, "switch-page", G_CALLBACK(page_changed), n);
  } else if (is(n, "TreeView") || is(n, "ListView") || is(n, "DataGrid") ||
             is(n, "PropertyGrid") || is(n, "ListBox")) {
    w = gtk_tree_view_new();
    apply_reference_style(w, "minigui-table");
    GtkStyleContext *tree_style = gtk_widget_get_style_context(w);
    if (is(n, "ListBox"))
      gtk_style_context_add_class(tree_style, "minigui-list");
    g_signal_connect(gtk_tree_view_get_selection(GTK_TREE_VIEW(w)), "changed",
                     G_CALLBACK(tree_selected), n);
    n->mount = scrolled(w);
    apply_reference_style(n->mount, "minigui-grid");
    if (is(n, "ListBox"))
      gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(n->mount),
                                     GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    if (gtk_style_context_has_class(tree_style, "minigui-light")) {
      gtk_scrolled_window_set_overlay_scrolling(GTK_SCROLLED_WINDOW(n->mount),
                                                FALSE);
      if (is(n, "TreeView"))
        gtk_tree_view_set_enable_tree_lines(GTK_TREE_VIEW(w), TRUE);
    }
  } else if (is_action_bar(n)) {
    w = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    apply_reference_style(w, "minigui-action-bar");
  } else if (is(n, "ContextMenu") || is(n, "TrayIcon")) {
    w = gtk_menu_new();
    if (is(n, "TrayIcon")) {
      char name[64];
      g_snprintf(name, sizeof name, "minigui-%lld", (long long)id);
      n->tray = mg_tray_indicator_new(name);
      app_indicator_set_title(n->tray, text);
      app_indicator_set_menu(n->tray, GTK_MENU(w));
      app_indicator_set_status(n->tray, APP_INDICATOR_STATUS_ACTIVE);
    }
  } else if (is(n, "Calendar")) {
    w = gtk_calendar_new();
    if (light_reference) {
      n->mount = gtk_event_box_new();
      apply_reference_style(n->mount, "minigui-calendar-frame");
      apply_reference_style(w, "minigui-calendar");
      gtk_widget_set_halign(w, GTK_ALIGN_CENTER);
      gtk_widget_set_size_request(w, 162, -1);
      gtk_container_add(GTK_CONTAINER(n->mount), w);
    }
    guint year, month, day;
    if (parse_date(text, FALSE, &year, &month, &day)) {
      gtk_calendar_select_month(GTK_CALENDAR(w), month - 1, year);
      gtk_calendar_select_day(GTK_CALENDAR(w), day);
    }
    g_signal_connect(w, "day-selected", G_CALLBACK(calendar_changed), n);
    g_signal_connect(w, "key-press-event", G_CALLBACK(submit_calendar), n);
  } else if (is(n, "Image")) {
    w = gtk_event_box_new();
    gtk_event_box_set_visible_window(GTK_EVENT_BOX(w), FALSE);
    gtk_event_box_set_above_child(GTK_EVENT_BOX(w), TRUE);
    gtk_widget_add_events(w, GDK_BUTTON_RELEASE_MASK);
    g_signal_connect(w, "button-release-event", G_CALLBACK(image_clicked), n);
    GtkWidget *stack = gtk_stack_new();
    n->image = gtk_drawing_area_new();
    g_signal_connect(n->image, "draw", G_CALLBACK(draw_image), n);
    n->image_label = gtk_label_new(text);
    apply_reference_style(n->image_label, "minigui-label");
    gtk_label_set_xalign(GTK_LABEL(n->image_label), 0);
    gtk_stack_add_named(GTK_STACK(stack), n->image_label, "label");
    gtk_stack_add_named(GTK_STACK(stack), n->image, "image");
    gtk_container_add(GTK_CONTAINER(w), stack);
    gtk_widget_show_all(stack);
  } else if (is(n, "Splitter")) {
    w = gtk_event_box_new();
    gtk_container_add(GTK_CONTAINER(w),
                      gtk_separator_new(GTK_ORIENTATION_HORIZONTAL));
    GtkGesture *drag = gtk_gesture_drag_new(w);
    g_signal_connect(drag, "drag-begin", G_CALLBACK(split_begin), n);
    g_signal_connect(drag, "drag-update", G_CALLBACK(split_drag), n);
    g_signal_connect(drag, "drag-end", G_CALLBACK(split_drag), n);
  } else if (is(n, "Separator"))
    w = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
  else if (is(n, "LinkLabel")) {
    w = gtk_link_button_new_with_label("about:blank", text);
    g_signal_connect(w, "clicked", G_CALLBACK(clicked), n);
    g_signal_connect(w, "activate-link", G_CALLBACK(link_handled), NULL);
  } else if (is(n, "WebView")) {
    if (load_webkit()) {
      w = webkit.create();
      if (w)
        g_object_set(webkit.get_settings((WebKitWebView *)w), "sans-serif-font-family", "Arial", NULL);
    }
    n->web_status = w ? 1 : -1;
    if (!w)
      w = gtk_drawing_area_new();
  } else if (is(n, "DrawingCanvas") || is(n, "Chart")) {
    w = gtk_drawing_area_new();
    g_signal_connect(w, "draw", G_CALLBACK(draw), n);
  } else {
    w = gtk_entry_new();
    apply_reference_style(w, "minigui-entry");
    gtk_entry_set_text(GTK_ENTRY(w), text);
    if (uses_date_entry(n)) {
      gtk_entry_set_icon_from_icon_name(GTK_ENTRY(w), GTK_ENTRY_ICON_SECONDARY,
                                        "x-office-calendar");
      gtk_entry_set_placeholder_text(GTK_ENTRY(w), is(n, "DatePicker")
                                                       ? "YYYY-MM-DD"
                                                       : "YYYY-MM-DD HH:MM:SS");
      g_signal_connect(w, "icon-press", G_CALLBACK(date_popup), n);
      guint year, month, day;
      if (!parse_date(text, is(n, "DateTimePicker"), &year, &month, &day)) {
        GDateTime *now = g_date_time_new_now_local();
        char *formatted = g_date_time_format(now, is(n, "DateTimePicker")
                                                     ? "%Y-%m-%d %H:%M:%S"
                                                     : "%Y-%m-%d");
        gtk_entry_set_text(GTK_ENTRY(w), formatted);
        g_free(formatted);
        g_date_time_unref(now);
      }
      g_object_set_data_full(G_OBJECT(w), "minigui-date",
                             g_strdup(gtk_entry_get_text(GTK_ENTRY(w))), g_free);
      g_signal_connect(w, "changed", G_CALLBACK(date_entry_changed), n);
      g_signal_connect(w, "activate", G_CALLBACK(restore_date_entry), n);
      g_signal_connect(w, "focus-out-event", G_CALLBACK(date_entry_blur), n);
      g_signal_connect(w, "key-press-event", G_CALLBACK(date_key), n);
    }
    if (is(n, "PasswordBox"))
      gtk_entry_set_visibility(GTK_ENTRY(w), FALSE);
    if (is(n, "NumberBox")) {
      gtk_entry_set_input_purpose(GTK_ENTRY(w), GTK_INPUT_PURPOSE_DIGITS);
      g_signal_connect(w, "insert-text", G_CALLBACK(insert_number), n);
    }
  }
  n->widget = w;
  if (!n->mount)
    n->mount = w;
  g_signal_connect(w, "destroy", G_CALLBACK(destroyed), n);
  GtkWidget *entry = entry_widget(w);
  GtkWidget *focus = entry ? entry : w;
  if (entry) {
    gtk_entry_set_activates_default(GTK_ENTRY(entry), TRUE);
    if (!is(n, "TimePicker") && !uses_date_entry(n))
      g_signal_connect(entry, "changed", G_CALLBACK(changed), n);
    g_signal_connect_after(entry, "activate", G_CALLBACK(submitted), n);
  }
  g_signal_connect(focus, "focus-in-event", G_CALLBACK(focus_event), n);
  g_signal_connect(focus, "focus-out-event", G_CALLBACK(focus_event), n);
  if (parent && is(parent, "TabControl")) {
    GtkNotebook *notebook = GTK_NOTEBOOK(parent->widget);
    for (int i = 0; i < gtk_notebook_get_n_pages(notebook); ++i) {
      GtkWidget *page = gtk_notebook_get_nth_page(notebook, i);
      if (!g_object_get_data(G_OBJECT(page), "minigui-tab-content")) {
        parent->host = page;
        g_object_set_data(G_OBJECT(page), "minigui-tab-content", GINT_TO_POINTER(1));
        break;
      }
    }
    x = 0;
    y = 0;
  }
  if (parent && parent->host && !is(n, "ContextMenu") && !is(n, "TrayIcon")) {
    n->physical_bounds.x = x;
    n->physical_bounds.y = y;
    n->bounds = logical_bounds(n, n->physical_bounds, parent->host);
    g_object_set_data(G_OBJECT(n->mount), "minigui-bounds", &n->bounds);
    g_object_set_data(G_OBJECT(n->mount), "minigui-node", n);
    gtk_fixed_put(GTK_FIXED(parent->host), n->mount, n->bounds.x, n->bounds.y);
    ((MiniGuiFixed *)parent->host)->focus_order_dirty = TRUE;
    gtk_widget_show_all(n->mount);
  }
  if (is(n, "ContextMenu") && parent) {
    gtk_widget_add_events(parent->widget, GDK_BUTTON_PRESS_MASK);
    n->context_owner = parent->widget;
    g_object_add_weak_pointer(G_OBJECT(n->context_owner), (gpointer *)&n->context_owner);
    n->context_handler = g_signal_connect(parent->widget, "button-press-event",
                                          G_CALLBACK(context_popup), n);
  }
  g_ptr_array_add(nodes, n);
  return n;
}

Node *mg_create(const char *kind, Node *parent, int64_t id, const char *text,
                int64_t x, int64_t y, int64_t width, int64_t height) {
  return mg_create_scoped(NULL, kind, parent, id, text, x, y, width, height);
}
int64_t mg_alive(Node *n) { return n && n->alive; }
GtkTextView *mg_rtf_view(Node *n) {
  if (!nodes || !n || !g_ptr_array_find(nodes, n, NULL) || !mg_alive(n) || !is(n, "RichTextBox"))
    return NULL;
  return GTK_TEXT_VIEW(n->widget);
}
void mg_rtf_change_begin(Node *n) {
  n->muted++;
}
void mg_rtf_change_end(Node *n, GtkTextBuffer *buffer) {
  n->muted--;
  gtk_widget_queue_draw(n->widget);
  buffer_changed(buffer, n);
}
GtkWidget *mg_dock_window(Node *n) {
  if (!mg_alive(n) || !n->scope || n->scope == n || !mg_alive(n->scope) ||
      !is(n, "Window") || !GTK_IS_WINDOW(n->widget))
    return NULL;
  return n->widget;
}
GtkWidget *mg_dock_window_owner(Node *n) {
  return mg_dock_window(n) ? n->scope->widget : NULL;
}
static GtkWidget *canvas_after_focus_loss(Node *n) {
  Node *root = n->scope;
  if (!root || root == n || !root->alive || root->muted ||
      gtk_widget_get_toplevel(n->mount) != root->widget)
    return NULL;
  GtkWidget *focused = gtk_window_get_focus(GTK_WINDOW(root->widget));
  if (!focused || (focused != n->mount && !gtk_widget_is_ancestor(focused, n->mount)))
    return NULL;
  GtkWidget *overlay = gtk_widget_get_parent(root->mount);
  return GTK_IS_OVERLAY(overlay) ? gtk_bin_get_child(GTK_BIN(overlay)) : NULL;
}
static void restore_canvas_focus(Node *n, GtkWidget *canvas) {
  if (!canvas)
    return;
  GtkWidget *focused = gtk_window_get_focus(GTK_WINDOW(n->scope->widget));
  if (!focused || !gtk_widget_get_mapped(focused))
    gtk_widget_grab_focus(canvas);
}
void mg_show(Node *n, int64_t show) {
  if (!mg_alive(n))
    return;
  if (n->tray) {
    app_indicator_set_status(n->tray, show ? APP_INDICATOR_STATUS_ACTIVE
                                           : APP_INDICATOR_STATUS_PASSIVE);
    return;
  }
  GtkWidget *target = n->scope == n ? n->widget : n->mount;
  GtkWidget *canvas = show ? NULL : canvas_after_focus_loss(n);
  gtk_widget_set_no_show_all(target, !show);
  if (show)
    gtk_widget_show_all(target);
  else {
    cancel_dock_move(n);
    gtk_widget_hide(target);
  }
  restore_canvas_focus(n, canvas);
}
void mg_destroy(Node *n) {
  if (mg_alive(n)) {
    if (n->tray)
      app_indicator_set_status(n->tray, APP_INDICATOR_STATUS_PASSIVE);
    if (n->scope == n) {
      gtk_window_close(GTK_WINDOW(n->widget));
    } else {
      GtkWidget *canvas = canvas_after_focus_loss(n);
      gtk_widget_destroy(n->mount);
      restore_canvas_focus(n, canvas);
    }
  }
}
static void place_child(Node *n, GtkAllocation next) {
  if (n->bounds.x == next.x && n->bounds.y == next.y &&
      n->bounds.width == next.width && n->bounds.height == next.height)
    return;
  n->bounds = next;
  GtkWidget *parent = gtk_widget_get_parent(n->mount);
  if (GTK_IS_FIXED(parent)) {
    gtk_fixed_move(GTK_FIXED(parent), n->mount, next.x, next.y);
    gtk_widget_queue_resize(parent);
  }
}
static void surface_scale_changed(GtkWidget *widget, GParamSpec *spec, Node *root) {
  if (!root->alive)
    return;
  for (guint i = 0; i < nodes->len; i++) {
    Node *n = g_ptr_array_index(nodes, i);
    if (n->scope != root || !n->alive || is(n, "Window"))
      continue;
    place_child(n, logical_bounds(n, n->physical_bounds, n->mount));
  }
}
void mg_bounds(Node *n, double x, double y, double w, double h) {
  if (g_getenv("MINIGUI_TRACE_LAYOUT"))
    g_printerr("%s %.1f %.1f %.1f %.1f\n", n->kind, x, y, w, h);
  if (!mg_alive(n))
    return;
  n->physical_bounds = (GtkAllocation){x, y, w, h};
  GtkAllocation next = logical_bounds(n, n->physical_bounds, n->mount);
  if (is(n, "Window")) {
    cancel_dock_move(n);
    gtk_window_move(GTK_WINDOW(n->widget), next.x, next.y);
    gtk_window_resize(GTK_WINDOW(n->widget), next.width, next.height);
  } else {
    place_child(n, next);
  }
}
void mg_text(Node *n, const char *s) {
  if (!mg_alive(n))
    return;
  n->muted++;
  GtkWidget *entry = entry_widget(n->widget);
  if (n->image_label)
    gtk_label_set_text(GTK_LABEL(n->image_label), s);
  else if (is_action_bar(n)) {
    mg_clear(n);
    if (*s) {
      GtkWidget *label = gtk_label_new(s);
      gtk_widget_set_valign(label, GTK_ALIGN_START);
      gtk_box_pack_start(GTK_BOX(n->widget), label, FALSE, FALSE, 0);
      gtk_widget_show(label);
    }
  } else if (is(n, "TimePicker") || uses_date_entry(n) || GTK_IS_CALENDAR(n->widget))
    set_picker_text(n, s);
  else if (entry)
    gtk_entry_set_text(GTK_ENTRY(entry), s);
  else if (GTK_IS_TEXT_VIEW(n->widget)) {
    gboolean rich = is(n, "RichTextBox");
    set_multiline_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(n->widget)), s, rich);
    if (rich) gtk_widget_queue_draw(n->widget);
  } else if (GTK_IS_LABEL(n->widget))
    gtk_label_set_text(GTK_LABEL(n->widget), s);
  else if (GTK_IS_BUTTON(n->widget))
    gtk_button_set_label(GTK_BUTTON(n->widget), s);
  else if (GTK_IS_WINDOW(n->widget))
    gtk_window_set_title(GTK_WINDOW(n->widget), s);
  else if (GTK_IS_FRAME(n->widget))
    gtk_frame_set_label(GTK_FRAME(n->widget), s);
  n->muted--;
}
const char *mg_get_text(Node *n) {
  if (!mg_alive(n))
    return "";
  g_free(n->cache);
  n->cache = NULL;
  if (n->image_label)
    return gtk_label_get_text(GTK_LABEL(n->image_label));
  if (is_action_bar(n)) {
    GList *children = gtk_container_get_children(GTK_CONTAINER(n->widget));
    GString *text = g_string_new(NULL);
    if (n->menu_count > 0) {
      const char *separator = is(n, "ToolBar") ? "  |  " : "    ";
      const char *prefix = "  ";
      for (GList *item = children; item; item = item->next) {
        if (!GTK_IS_BUTTON(item->data))
          continue;
        g_string_append(text, prefix);
        g_string_append(text, gtk_button_get_label(GTK_BUTTON(item->data)));
        prefix = separator;
      }
    } else if (children) {
      g_string_append(text, gtk_label_get_text(GTK_LABEL(children->data)));
    }
    g_list_free(children);
    n->cache = g_string_free(text, FALSE);
    return n->cache;
  }
  if (uses_date_entry(n))
    return g_object_get_data(G_OBJECT(n->widget), "minigui-date");
  if (is(n, "TimePicker")) {
    char text[9];
    format_time(text, gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(n->widget)));
    n->cache = g_strdup(text);
    return n->cache;
  }
  GtkWidget *entry = entry_widget(n->widget);
  if (entry)
    return gtk_entry_get_text(GTK_ENTRY(entry));
  if (GTK_IS_TEXT_VIEW(n->widget)) {
    GtkTextIter a, b;
    GtkTextBuffer *t = gtk_text_view_get_buffer(GTK_TEXT_VIEW(n->widget));
    gtk_text_buffer_get_bounds(t, &a, &b);
    n->cache = is(n, "RichTextBox") ? mg_rtf_plain_text(&a, &b, TRUE)
                                    : gtk_text_buffer_get_text(t, &a, &b, TRUE);
    if (strchr(n->cache, '\n')) {
      GString *normalized = g_string_sized_new(strlen(n->cache));
      for (const char *p = n->cache; *p; p++) {
        if (*p == '\n' && (p == n->cache || p[-1] != '\r'))
          g_string_append_c(normalized, '\r');
        g_string_append_c(normalized, *p);
      }
      g_free(n->cache);
      n->cache = g_string_free(normalized, FALSE);
    }
    return n->cache;
  }
  if (GTK_IS_TREE_VIEW(n->widget)) {
    GtkTreeModel *m;
    GtkTreeIter it;
    if (gtk_tree_selection_get_selected(
            gtk_tree_view_get_selection(GTK_TREE_VIEW(n->widget)), &m, &it)) {
      gtk_tree_model_get(m, &it, 0, &n->cache, -1);
      return n->cache;
    }
    return "";
  }
  if (GTK_IS_LABEL(n->widget))
    return gtk_label_get_text(GTK_LABEL(n->widget));
  if (GTK_IS_FRAME(n->widget)) {
    const char *label = gtk_frame_get_label(GTK_FRAME(n->widget));
    return label ? label : "";
  }
  if (GTK_IS_BUTTON(n->widget))
    return gtk_button_get_label(GTK_BUTTON(n->widget));
  if (GTK_IS_CALENDAR(n->widget)) {
    guint y, m, d;
    gtk_calendar_get_date(GTK_CALENDAR(n->widget), &y, &m, &d);
    n->cache = g_strdup_printf("%04u-%02u-%02u", y, m + 1, d);
    return n->cache;
  }
  if (is(n, "WebView")) {
    if (n->web_status != 1)
      return "";
    const char *uri = webkit.get_uri((WebKitWebView *)n->widget);
    return uri ? uri : "";
  }
  if (GTK_IS_WINDOW(n->widget)) {
    const char *title = gtk_window_get_title(GTK_WINDOW(n->widget));
    return title ? title : "";
  }
  return "";
}
const char *mg_selected_text(Node *n) {
  if (!mg_alive(n))
    return "";
  g_clear_pointer(&n->cache, g_free);
  if (GTK_IS_COMBO_BOX_TEXT(n->widget)) {
    GtkComboBox *combo = GTK_COMBO_BOX(n->widget);
    GtkTreeIter iter;
    if (gtk_combo_box_get_active_iter(combo, &iter))
      gtk_tree_model_get(gtk_combo_box_get_model(combo), &iter, 0, &n->cache, -1);
  } else if (GTK_IS_NOTEBOOK(n->widget)) {
    GtkNotebook *notebook = GTK_NOTEBOOK(n->widget);
    GtkWidget *page = gtk_notebook_get_nth_page(notebook, gtk_notebook_get_current_page(notebook));
    if (page)
      n->cache = g_strdup(gtk_notebook_get_tab_label_text(notebook, page));
  } else if (GTK_IS_TREE_VIEW(n->widget)) {
    GtkTreeModel *model;
    GtkTreeIter iter;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(n->widget));
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
      if (gtk_tree_model_get_n_columns(model) == 1) {
        gtk_tree_model_get(model, &iter, 0, &n->cache, -1);
      } else {
        GString *row = g_string_new(NULL);
        for (int col = 0; col < gtk_tree_model_get_n_columns(model); col++) {
          char *cell = NULL;
          gtk_tree_model_get(model, &iter, col, &cell, -1);
          if (col)
            g_string_append_c(row, '\t');
          g_string_append(row, cell ? cell : "");
          g_free(cell);
        }
        n->cache = g_string_free(row, FALSE);
      }
    }
  }
  return n->cache ? n->cache : "";
}
static GtkCellRenderer *create_text_cell(Node *n) {
  GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
  if (gtk_style_context_has_class(gtk_widget_get_style_context(n->widget),
                                  "minigui-light"))
    g_object_set(renderer, "xpad", is(n, "ListBox") ? 2 : 4, "ypad", 0,
                 "single-paragraph-mode", TRUE, NULL);
  return renderer;
}
void mg_columns(Node *n, const char *columns) {
  if (!mg_alive(n) || !GTK_IS_TREE_VIEW(n->widget))
    return;
  n->muted++;
  char **names = g_strsplit(columns, "\t", -1);
  n->columns = MAX(1, (int)g_strv_length(names));
  GType *types = g_new(GType, n->columns);
  for (int i = 0; i < n->columns; i++)
    types[i] = G_TYPE_STRING;
  if (n->store)
    g_object_unref(n->store);
  n->store = gtk_list_store_newv(n->columns, types);
  g_free(types);
  gtk_tree_view_set_model(GTK_TREE_VIEW(n->widget), GTK_TREE_MODEL(n->store));
  GList *cols = gtk_tree_view_get_columns(GTK_TREE_VIEW(n->widget));
  for (GList *p = cols; p; p = p->next)
    gtk_tree_view_remove_column(GTK_TREE_VIEW(n->widget), p->data);
  g_list_free(cols);
  for (int i = 0; i < n->columns; i++) {
    GtkCellRenderer *r = create_text_cell(n);
    g_object_set(r, "editable",
                 n->editable && (!is(n, "PropertyGrid") || i > 0), NULL);
    g_object_set_data(G_OBJECT(r), "column", GINT_TO_POINTER(i));
    g_signal_connect(r, "edited", G_CALLBACK(edited), n);
    GtkTreeViewColumn *c = gtk_tree_view_column_new_with_attributes(
        names[i] ? names[i] : "", r, "text", i, NULL);
    gtk_tree_view_column_set_resizable(c, TRUE);
    gtk_tree_view_append_column(GTK_TREE_VIEW(n->widget), c);
  }
  gboolean headers_visible = !is(n, "ListBox") && !is(n, "TreeView");
  gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(n->widget), headers_visible);
  if (headers_visible && gtk_style_context_has_class(
                            gtk_widget_get_style_context(n->widget), "minigui-light")) {
    GtkTreeViewColumn *spacer = gtk_tree_view_column_new();
    gtk_tree_view_column_set_expand(spacer, TRUE);
    gtk_tree_view_append_column(GTK_TREE_VIEW(n->widget), spacer);
  }
  g_strfreev(names);
  n->muted--;
}
void mg_clear(Node *n) {
  if (!mg_alive(n))
    return;
  n->muted++;
  n->menu_count = 0;
  if (n->store)
    gtk_list_store_clear(n->store);
  if (n->tree) {
    gtk_tree_store_clear(n->tree);
    n->ancestor_count = 0;
    if (n->tree_items) {
      n->first_tree_item += n->tree_items->len;
      g_array_set_size(n->tree_items, 0);
    }
  }
  if (GTK_IS_COMBO_BOX_TEXT(n->widget))
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(n->widget));
  if (GTK_IS_MENU_SHELL(n->widget) || is_action_bar(n)) {
    GList *children = gtk_container_get_children(GTK_CONTAINER(n->widget));
    for (GList *item = children; item; item = item->next)
      gtk_widget_destroy(GTK_WIDGET(item->data));
    g_list_free(children);
  }
  n->muted--;
}
static void ensure_tree(Node *n) {
  if (n->tree)
    return;
  n->ancestors = g_new(GtkTreeIter, 128);
  n->tree = gtk_tree_store_new(1, G_TYPE_STRING);
  gtk_tree_view_set_model(GTK_TREE_VIEW(n->widget), GTK_TREE_MODEL(n->tree));
  GtkCellRenderer *renderer = create_text_cell(n);
  gtk_tree_view_append_column(
      GTK_TREE_VIEW(n->widget),
      gtk_tree_view_column_new_with_attributes("", renderer, "text", 0, NULL));
  gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(n->widget), FALSE);
}

int64_t mg_add_tree_item(Node *n, const char *text, int64_t parent_item) {
  if (!mg_alive(n) || !is(n, "TreeView"))
    return 0;
  ensure_tree(n);
  if (!n->tree_items) {
    n->tree_items = g_array_new(FALSE, FALSE, sizeof(GtkTreeIter));
    n->first_tree_item = 1;
  }
  GtkTreeIter *parent = NULL;
  if (parent_item != 0) {
    if (parent_item < n->first_tree_item ||
        parent_item - n->first_tree_item >= n->tree_items->len)
      return 0;
    parent = &g_array_index(n->tree_items, GtkTreeIter, parent_item - n->first_tree_item);
  }
  GtkTreeIter inserted;
  gtk_tree_store_insert_with_values(n->tree, &inserted, parent, -1, 0, text, -1);
  g_array_append_val(n->tree_items, inserted);
  return n->first_tree_item + n->tree_items->len - 1;
}

int64_t mg_add(Node *n, const char *row) {
  if (!mg_alive(n))
    return -1;
  n->muted++;
  int64_t index = -1;
  if (GTK_IS_COMBO_BOX_TEXT(n->widget)) {
    GtkTreeModel *model = gtk_combo_box_get_model(GTK_COMBO_BOX(n->widget));
    index = gtk_tree_model_iter_n_children(model, NULL);
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(n->widget), row);
  } else if (is(n, "TreeView")) {
    ensure_tree(n);
    int depth = 0;
    while (row[0] == ' ' && row[1] == ' ' && depth < 127) {
      depth++;
      row += 2;
    }
    if (depth > n->ancestor_count)
      depth = 0;
    GtkTreeIter it;
    gtk_tree_store_append(n->tree, &it,
                          depth ? &n->ancestors[depth - 1] : NULL);
    gtk_tree_store_set(n->tree, &it, 0, row, -1);
    n->ancestors[depth] = it;
    n->ancestor_count = depth + 1;
  } else if (GTK_IS_TREE_VIEW(n->widget)) {
    if (!n->store)
      mg_columns(n, "");
    index = gtk_tree_model_iter_n_children(GTK_TREE_MODEL(n->store), NULL);
    char **fields = g_strsplit(row, "\t", -1);
    int count = g_strv_length(fields);
    GtkTreeIter it;
    gtk_list_store_append(n->store, &it);
    for (int c = 0; c < n->columns; c++)
      gtk_list_store_set(n->store, &it, c, c < count ? fields[c] : "", -1);
    g_strfreev(fields);
  } else if (GTK_IS_NOTEBOOK(n->widget)) {
    index = insert_tab(GTK_NOTEBOOK(n->widget), row, -1);
  } else if (is_action_bar(n)) {
    if (n->menu_count == 0)
      mg_clear(n);
    index = n->menu_count++;
    GtkBox *bar = GTK_BOX(n->widget);
    if (index && is(n, "ToolBar")) {
      GtkWidget *separator = gtk_label_new("|");
      gtk_widget_set_valign(separator, GTK_ALIGN_START);
      gtk_box_pack_start(bar, separator, FALSE, FALSE, 0);
      gtk_widget_show(separator);
    }
    GtkWidget *button = gtk_button_new_with_label(row);
    gtk_widget_set_can_focus(button, FALSE);
    gtk_widget_set_valign(gtk_bin_get_child(GTK_BIN(button)), GTK_ALIGN_START);
    g_object_set_data(G_OBJECT(button), "index", GINT_TO_POINTER(index));
    g_signal_connect(button, "clicked", G_CALLBACK(action_clicked), n);
    gtk_box_pack_start(bar, button, FALSE, FALSE, 0);
    gtk_widget_show_all(button);
  } else if (GTK_IS_MENU_SHELL(n->widget)) {
    GtkWidget *item = gtk_menu_item_new_with_label(row);
    index = n->menu_count++;
    g_object_set_data(G_OBJECT(item), "index",
                      GINT_TO_POINTER(index));
    g_signal_connect(item, "activate", G_CALLBACK(menu_clicked), n);
    gtk_menu_shell_append(GTK_MENU_SHELL(n->widget), item);
    gtk_widget_show(item);
  }
  n->muted--;
  return index;
}
int64_t mg_selection(Node *n, int64_t value, int64_t set) {
  if (!mg_alive(n))
    return -1;
  if (set) {
    n->muted++;
    if (GTK_IS_COMBO_BOX(n->widget))
      gtk_combo_box_set_active(GTK_COMBO_BOX(n->widget), value);
    else if (GTK_IS_NOTEBOOK(n->widget))
      gtk_notebook_set_current_page(GTK_NOTEBOOK(n->widget), value);
    else if (GTK_IS_TREE_VIEW(n->widget)) {
      GtkTreeSelection *s =
          gtk_tree_view_get_selection(GTK_TREE_VIEW(n->widget));
      gtk_tree_selection_unselect_all(s);
      GtkTreeModel *model = gtk_tree_view_get_model(GTK_TREE_VIEW(n->widget));
      if (value >= 0 && value <= G_MAXINT && model) {
        GtkTreePath *p = gtk_tree_path_new_from_indices((int)value, -1);
        GtkTreeIter iter;
        if (gtk_tree_model_get_iter(model, &iter, p))
          gtk_tree_view_set_cursor(GTK_TREE_VIEW(n->widget), p, NULL, FALSE);
        gtk_tree_path_free(p);
      }
    }
    n->muted--;
  }
  if (GTK_IS_COMBO_BOX(n->widget))
    return gtk_combo_box_get_active(GTK_COMBO_BOX(n->widget));
  if (GTK_IS_NOTEBOOK(n->widget))
    return gtk_notebook_get_current_page(GTK_NOTEBOOK(n->widget));
  if (GTK_IS_TREE_VIEW(n->widget)) {
    GtkTreeIter it;
    GtkTreeModel *m;
    if (gtk_tree_selection_get_selected(
            gtk_tree_view_get_selection(GTK_TREE_VIEW(n->widget)), &m, &it)) {
      GtkTreePath *p = gtk_tree_model_get_path(m, &it);
      int result = gtk_tree_path_get_indices(p)[0];
      gtk_tree_path_free(p);
      return result;
    }
  }
  return -1;
}
static void set_progress_value(Node *n, double value) {
  double span = n->maximum - n->minimum;
  double fraction = span > 0 ? CLAMP((value - n->minimum) / span, 0, 1) : 0;
  gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(n->widget), fraction);
}
static double progress_value(Node *n) {
  return n->minimum + gtk_progress_bar_get_fraction(GTK_PROGRESS_BAR(n->widget)) *
                          (n->maximum - n->minimum);
}
int64_t mg_value(Node *n, int64_t value, int64_t set) {
  if (!mg_alive(n))
    return 0;
  if (is(n, "ScrollViewer")) {
    if (!n->scroll_axes)
      return 0;
    int axis = viewer_primary_axis(n);
    if (set) {
      GtkAdjustment *adjustment = viewer_adjustment(n->widget, axis);
      double page = gtk_adjustment_get_page_size(adjustment);
      value = CLAMP(value, 0, viewer_limit(n, axis));
      if (page > 0 && value <= (gtk_adjustment_get_upper(adjustment) - page) *
                               coordinate_scale(n, n->widget)) {
        n->scroll_pending = FALSE;
        viewer_set_position(n, axis, value);
      } else {
        n->scroll_position[axis] = value;
        n->scroll_pending = TRUE;
      }
    }
    return n->scroll_position[axis];
  }
  if (set) {
    n->muted++;
    if (is(n, "NumberBox")) {
      char number[32];
      g_snprintf(number, sizeof number, "%" G_GINT64_FORMAT,
                 (gint64)CLAMP(value, n->minimum, n->maximum));
      gtk_entry_set_text(GTK_ENTRY(n->widget), number);
    } else if (n->empty_radio && !value &&
               gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(n->widget)))
      gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(n->empty_radio), TRUE);
    else if (GTK_IS_TOGGLE_BUTTON(n->widget))
      gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(n->widget), value != 0);
    else if (GTK_IS_RANGE(n->widget))
      gtk_range_set_value(GTK_RANGE(n->widget), value);
    else if (is(n, "SpinBox"))
      gtk_spin_button_set_value(GTK_SPIN_BUTTON(n->widget), value);
    else if (GTK_IS_PROGRESS_BAR(n->widget))
      set_progress_value(n, value);
    n->muted--;
  }
  if (is(n, "NumberBox"))
    return g_ascii_strtoll(gtk_entry_get_text(GTK_ENTRY(n->widget)), NULL, 10);
  if (GTK_IS_TOGGLE_BUTTON(n->widget))
    return gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(n->widget));
  if (GTK_IS_RANGE(n->widget))
    return gtk_range_get_value(GTK_RANGE(n->widget));
  if (is(n, "SpinBox"))
    return gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(n->widget));
  if (GTK_IS_PROGRESS_BAR(n->widget))
    return llround(progress_value(n));
  return 0;
}
void mg_range(Node *n, int64_t min, int64_t max, int64_t step) {
  if (!mg_alive(n))
    return;
  gboolean progress = GTK_IS_PROGRESS_BAR(n->widget);
  double previous_value = progress ? progress_value(n) : 0;
  if (max < min)
    max = min;
  n->minimum = min;
  n->maximum = max;
  if (step < 1)
    step = 1;
  n->muted++;
  if (GTK_IS_RANGE(n->widget)) {
    gtk_range_set_range(GTK_RANGE(n->widget), min, max);
    gtk_range_set_increments(GTK_RANGE(n->widget), step,
                             n->page_step > 0 ? n->page_step : 10.0 * step);
  }
  if (is(n, "SpinBox")) {
    gtk_spin_button_set_range(GTK_SPIN_BUTTON(n->widget), min, max);
    gtk_spin_button_set_increments(GTK_SPIN_BUTTON(n->widget), step, step * 10);
  }
  if (progress)
    set_progress_value(n, previous_value);
  n->muted--;
}
static gboolean draw_control_border(GtkWidget *widget, cairo_t *cr, Node *n) {
  int width = gtk_widget_get_allocated_width(widget);
  int height = gtk_widget_get_allocated_height(widget);
  int limit = MIN(width, height);
  int edge = MIN(n->border_width, limit / 2 + limit % 2);
  cairo_save(cr);
  gdk_cairo_set_source_rgba(cr, &n->border_color);
  cairo_rectangle(cr, 0, 0, width, edge);
  cairo_rectangle(cr, 0, height - edge, width, edge);
  int interior = height - edge - edge;
  if (interior > 0) {
    cairo_rectangle(cr, 0, edge, edge, interior);
    cairo_rectangle(cr, width - edge, edge, edge, interior);
  }
  cairo_fill(cr);
  cairo_restore(cr);
  return FALSE;
}

static gboolean set_control_border(Node *n, const char *color, int64_t width) {
  if (width < 0 || width > G_MAXINT)
    return FALSE;
  if (!width) {
    if (n->border_handler)
      g_signal_handler_disconnect(n->mount, n->border_handler);
    n->border_handler = 0;
  } else {
    GdkRGBA parsed;
    if (!gdk_rgba_parse(&parsed, color))
      return FALSE;
    n->border_color = parsed;
    if (!n->border_handler)
      n->border_handler = g_signal_connect_after(
          n->mount, "draw", G_CALLBACK(draw_control_border), n);
  }
  n->border_width = width;
  gtk_widget_queue_draw(n->mount);
  return TRUE;
}

static gboolean set_control_css(GtkWidget *widget, const char *slot,
                                 const char *text) {
  GtkCssProvider *css = gtk_css_provider_new();
  GError *error = NULL;
  gtk_css_provider_load_from_data(css, text, -1, &error);
  if (error) {
    g_error_free(error);
    g_object_unref(css);
    return FALSE;
  }
  GtkStyleContext *context = gtk_widget_get_style_context(widget);
  if (slot) {
    GtkCssProvider *previous = g_object_get_data(G_OBJECT(context), slot);
    if (previous)
      gtk_style_context_remove_provider(context, GTK_STYLE_PROVIDER(previous));
  }
  gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(css),
                                 GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
  if (slot)
    g_object_set_data_full(G_OBJECT(context), slot, css, g_object_unref);
  else
    g_object_unref(css);
  return TRUE;
}

static gboolean set_control_font(GtkWidget *widget, const char *family,
                                  int64_t spec) {
  if (spec < 1000 || spec > 32767900)
    return FALSE;
  GString *css = g_string_new("* { font-family: \"");
  if (!family || !*family)
    family = "Segoe UI";
  for (const char *p = family; *p; p++) {
    unsigned char ch = *p;
    if (ch < 32)
      g_string_append_printf(css, "\\%02x ", ch);
    else {
      if (ch == '\\' || ch == '"')
        g_string_append_c(css, '\\');
      g_string_append_c(css, ch);
    }
  }
  g_string_append_printf(css,
      "\", sans-serif; font-size: %dpx; font-weight: %d; }",
      (int)(spec / 1000), (int)(spec % 1000));
  gboolean accepted = set_control_css(widget, "minigui-font-style", css->str);
  g_string_free(css, TRUE);
  return accepted;
}

int64_t mg_property(Node *n, const char *key, const char *text, int64_t value) {
  if (!mg_alive(n))
    return 0;
  if (!strcmp(key, "centerDialogsOnScreen")) {
    n->center_dialogs_on_screen = value != 0;
    return 1;
  }
  if (!strcmp(key, "toolWindow") && is(n, "Window")) {
    GtkWindow *window = GTK_WINDOW(n->widget);
    gtk_window_set_decorated(window, !value);
    gtk_window_set_skip_taskbar_hint(window, value != 0);
    gtk_window_set_type_hint(window, value ? GDK_WINDOW_TYPE_HINT_UTILITY
                                           : GDK_WINDOW_TYPE_HINT_NORMAL);
    return 1;
  }
  if (!strcmp(key, "insertTab") && GTK_IS_NOTEBOOK(n->widget)) {
    if (value < 0 || value > G_MAXINT)
      return 0;
    n->muted++;
    int index = insert_tab(GTK_NOTEBOOK(n->widget), text, value);
    n->muted--;
    return index >= 0;
  }
  if (!strcmp(key, "editableState") && GTK_IS_TREE_VIEW(n->widget))
    return n->editable;
  if (is(n, "Window") && gtk_widget_get_mapped(n->host)) {
    int scale = coordinate_scale(n, n->host);
    if (!strcmp(key, "clientWidth"))
      return (int64_t)gtk_widget_get_allocated_width(n->host) * scale;
    if (!strcmp(key, "clientHeight"))
      return (int64_t)gtk_widget_get_allocated_height(n->host) * scale;
  }
  if (is(n, "ScrollViewer") && !strcmp(key, "scrollAxes")) {
    GtkScrolledWindow *scroll = GTK_SCROLLED_WINDOW(n->mount);
    n->scroll_axes = value & 3;
    gtk_scrolled_window_set_overlay_scrolling(scroll, FALSE);
    gtk_scrolled_window_set_shadow_type(scroll, GTK_SHADOW_IN);
    gtk_scrolled_window_set_policy(scroll,
        (value & 1) ? GTK_POLICY_AUTOMATIC : GTK_POLICY_NEVER,
        (value & 2) ? GTK_POLICY_AUTOMATIC : GTK_POLICY_NEVER);
    return 1;
  }
  if (!strcmp(key, "pickerText") &&
      (is(n, "TimePicker") || uses_date_entry(n) || GTK_IS_CALENDAR(n->widget))) {
    n->muted++;
    gboolean accepted = set_picker_text(n, text);
    n->muted--;
    return accepted;
  }
  if (!strcmp(key, "wrapText") && GTK_IS_LABEL(n->widget)) {
    gtk_label_set_line_wrap(GTK_LABEL(n->widget), value != 0);
    gtk_label_set_line_wrap_mode(GTK_LABEL(n->widget), PANGO_WRAP_WORD_CHAR);
    return 1;
  }
  if (!strcmp(key, "enabled"))
    gtk_widget_set_sensitive(n->scope == n ? n->widget : n->mount, value);
  else if (!strcmp(key, "tooltip"))
    gtk_widget_set_tooltip_text(n->widget, text);
  else if (!strcmp(key, "focus")) {
    GtkWidget *entry = entry_widget(n->widget);
    GtkWidget *target = entry ? entry : n->widget;
    gtk_widget_grab_focus(target);
    GtkWidget *top = gtk_widget_get_toplevel(target);
    GtkWidget *focused = GTK_IS_WINDOW(top)
                             ? gtk_window_get_focus(GTK_WINDOW(top))
                             : NULL;
    return focused &&
           (focused == target || gtk_widget_is_ancestor(focused, target));
  }
  else if (!strcmp(key, "readOnly")) {
    GtkStyleContext *context = gtk_widget_get_style_context(n->widget);
    if (value)
      gtk_style_context_add_class(context, "minigui-readonly");
    else
      gtk_style_context_remove_class(context, "minigui-readonly");
    if (GTK_IS_TEXT_VIEW(n->widget))
      gtk_text_view_set_editable(GTK_TEXT_VIEW(n->widget), !value);
    else if (entry_widget(n->widget))
      gtk_editable_set_editable(GTK_EDITABLE(entry_widget(n->widget)), !value);
  } else if (!strcmp(key, "placeholder") && entry_widget(n->widget))
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_widget(n->widget)), text);
  else if (!strcmp(key, "maxLength") && GTK_IS_TEXT_VIEW(n->widget)) {
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(n->widget));
    if (!g_signal_handler_find(buffer, G_SIGNAL_MATCH_FUNC, 0, 0, NULL,
                               limit_buffer_insert, NULL)) {
      GtkTextIter start, end;
      gtk_text_buffer_get_bounds(buffer, &start, &end);
      n->text_units = text_buffer_units(buffer, &start, &end, is(n, "TextArea"));
      g_signal_connect(buffer, "insert-text", G_CALLBACK(limit_buffer_insert), n);
      g_signal_connect(buffer, "delete-range", G_CALLBACK(limit_buffer_delete), n);
      g_signal_connect_after(buffer, "insert-pixbuf", G_CALLBACK(count_buffer_picture), n);
    }
    n->text_limit = MAX(0, value);
  } else if (!strcmp(key, "maxLength") && entry_widget(n->widget)) {
    GtkWidget *entry = entry_widget(n->widget);
    if (!g_signal_handler_find(entry, G_SIGNAL_MATCH_FUNC, 0, 0, NULL,
                               limit_entry_insert, NULL))
      g_signal_connect(entry, "insert-text", G_CALLBACK(limit_entry_insert), n);
    n->text_limit = MAX(0, value);
  } else if (!strcmp(key, "orientation") && is(n, "Splitter")) {
    g_object_set_data_full(G_OBJECT(n->widget), "minigui-axis", g_strdup(text),
                           g_free);
  } else if (!strcmp(key, "orientation") && GTK_IS_ORIENTABLE(n->widget))
    gtk_orientable_set_orientation(GTK_ORIENTABLE(n->widget),
                                   !strcmp(text, "vertical")
                                       ? GTK_ORIENTATION_VERTICAL
                                       : GTK_ORIENTATION_HORIZONTAL);
  else if (!strcmp(key, "source") && n->image) {
    gboolean empty = !text || !*text;
    GdkPixbuf *pixbuf = empty ? NULL : gdk_pixbuf_new_from_file(text, NULL);
    g_clear_pointer(&n->image_pixels, cairo_surface_destroy);
    if (pixbuf) {
      n->image_pixels = gdk_cairo_surface_create_from_pixbuf(pixbuf, 1, NULL);
      if (cairo_surface_status(n->image_pixels) != CAIRO_STATUS_SUCCESS)
        g_clear_pointer(&n->image_pixels, cairo_surface_destroy);
      g_object_unref(pixbuf);
    }
    gtk_stack_set_visible_child(GTK_STACK(gtk_widget_get_parent(n->image)),
                                n->image_pixels ? n->image : n->image_label);
    gtk_widget_queue_draw(n->image);
    return n->image_pixels || empty;
  } else if (!strcmp(key, "imageStretch") && n->image) {
    n->image_stretch = (MiniGuiImageStretch)value;
    gtk_widget_queue_draw(n->image);
    return 1;
  } else if (!strcmp(key, "icon") && n->tray) {
    app_indicator_set_icon_full(n->tray, *text ? text : tray_default_icon, text);
  } else if (!strcmp(key, "trayActivation") && n->tray) {
    mg_tray_indicator_enable_activation(n->tray, legacy_tray_activated, n);
  } else if (!strcmp(key, "language") && GTK_SOURCE_IS_VIEW(n->widget)) {
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(n->widget));
    if (n->filter && !strcmp(n->filter, "minilang") && strcmp(text, "minilang"))
      clear_minilang_highlight(buffer);
    g_free(n->filter);
    n->filter = g_strdup(text);
    GtkSourceLanguage *lang = *text ? gtk_source_language_manager_get_language(
        gtk_source_language_manager_get_default(), text) : NULL;
    gtk_source_buffer_set_language(GTK_SOURCE_BUFFER(buffer), lang);
    highlight_minilang(n);
  } else if (!strcmp(key, "url")) {
    if (is(n, "WebView")) {
      if (n->web_status != 1)
        return 0;
      webkit.load_uri((WebKitWebView *)n->widget, text);
    } else if (GTK_IS_LINK_BUTTON(n->widget))
      gtk_link_button_set_uri(GTK_LINK_BUTTON(n->widget), text);
  } else if (!strcmp(key, "html") && is(n, "WebView")) {
    if (n->web_status != 1)
      return 0;
    webkit.load_html((WebKitWebView *)n->widget, text, "about:blank");
  } else if (!strcmp(key, "editable") && GTK_IS_TREE_VIEW(n->widget)) {
    n->editable = value;
    GList *cols = gtk_tree_view_get_columns(GTK_TREE_VIEW(n->widget));
    int i = 0;
    for (GList *p = cols; p; p = p->next, i++) {
      GList *cells = gtk_cell_layout_get_cells(GTK_CELL_LAYOUT(p->data));
      for (GList *q = cells; q; q = q->next)
        g_object_set(q->data, "editable",
                     value && (!is(n, "PropertyGrid") || i > 0), NULL);
      g_list_free(cells);
    }
    g_list_free(cols);
  } else if (!strcmp(key, "items") && n->tray) {
    mg_clear(n);
    char **items = g_strsplit(text, "\n", -1);
    for (int i = 0; items[i] && (items[i + 1] || *items[i]); i++)
      mg_add(n, items[i]);
    g_strfreev(items);
  } else if (!strcmp(key, "status") && is(n, "WebView"))
    return n->web_status;
  else if (!strcmp(key, "tabIndex")) {
    if (value < 0 || value > G_MAXINT)
      return 0;
    n->tab_index = (int)value;
    GtkWidget *mount_parent = gtk_widget_get_parent(n->mount);
    if (GTK_IS_FIXED(mount_parent))
      ((MiniGuiFixed *)mount_parent)->focus_order_dirty = TRUE;
  } else if (!strcmp(key, "columnWidth") && GTK_IS_TREE_VIEW(n->widget)) {
    int index = atoi(text);
    GtkTreeViewColumn *col = NULL;
    if (index >= 0 && index < n->columns)
      col = gtk_tree_view_get_column(GTK_TREE_VIEW(n->widget), index);
    if (!col)
      return 0;
    gtk_tree_view_column_set_sizing(col, GTK_TREE_VIEW_COLUMN_FIXED);
    gtk_tree_view_column_set_fixed_width(col, MAX(value / coordinate_scale(n, n->widget), 1));
  } else if (!strcmp(key, "smallStep") && is(n, "ScrollViewer")) {
    n->scroll_step = value;
    for (int axis = 0; axis < 2; axis++)
      viewer_range_changed(viewer_adjustment(n->widget, axis), n);
  } else if (!strcmp(key, "largeStep") && is(n, "ScrollViewer")) {
    n->page_step = value;
    for (int axis = 0; axis < 2; axis++)
      viewer_range_changed(viewer_adjustment(n->widget, axis), n);
  } else if (!strcmp(key, "largeStep") && GTK_IS_RANGE(n->widget)) {
    n->page_step = value;
    gtk_adjustment_set_page_increment(
        gtk_range_get_adjustment(GTK_RANGE(n->widget)), value);
  } else if (!strcmp(key, "border"))
    return set_control_border(n, text, value);
  else if (!strcmp(key, "fontSpec"))
    return set_control_font(n->widget, text, value);
  else if (!strcmp(key, "foreground") || !strcmp(key, "background")) {
    gboolean foreground = !strcmp(key, "foreground");
    const char *name = foreground ? "color" : "background-color";
    const char *slot = foreground ? "minigui-foreground-style" :
                                    "minigui-background-style";
    char *css = g_strdup_printf("* { %s: %s; }", name, text);
    gboolean accepted = set_control_css(n->widget, slot, css);
    g_free(css);
    return accepted;
  } else if (!strcmp(key, "comboCss") && GTK_IS_COMBO_BOX(n->widget)) {
    GtkWidget *child = gtk_bin_get_child(GTK_BIN(n->widget));
    g_object_set_data(G_OBJECT(n->widget), "minigui-themed-combo", GINT_TO_POINTER(1));
    n->bounds.height = MAX(1, value / coordinate_scale(n, n->widget));
    gtk_widget_queue_resize(n->mount);
    if (child) set_control_css(child, "minigui-combo-style", text);
    return set_control_css(n->widget, "minigui-combo-style", text);
  } else if (!strcmp(key, "css"))
    return set_control_css(n->widget, NULL, text);
  else
    return 0;
  return 1;
}
void mg_draw(Node *n, int64_t op, double x, double y, double w, double h,
             const char *color, const char *text) {
  if (!mg_alive(n) || (!is(n, "DrawingCanvas") && !is(n, "Chart")))
    return;
  if (!n->canvas) {
    n->canvas = g_new0(Canvas, 1);
    n->canvas->commands = g_array_new(FALSE, FALSE, sizeof(Draw));
    g_array_set_clear_func(n->canvas->commands, draw_free);
  }
  if (!op) {
    g_array_set_size(n->canvas->commands, 0);
    n->canvas->painted = 0;
  } else {
    if (!isfinite(x) || !isfinite(y) || !isfinite(w) || !isfinite(h))
      return;
    Draw d = {op, CLAMP(x, G_MININT, G_MAXINT), CLAMP(y, G_MININT, G_MAXINT),
              CLAMP(w, G_MININT, G_MAXINT), CLAMP(h, G_MININT, G_MAXINT),
              color && color[0] == '#' ? g_ascii_strtoull(color + 1, NULL, 16) : 0,
              op == 3 ? g_strdup(text ? text : "") : NULL};
    g_array_append_val(n->canvas->commands, d);
  }
  gtk_widget_queue_draw(n->widget);
}
static int64_t poll_events(GQueue *events, Node *root, int64_t wait) {
  event_free(current);
  current = NULL;
  current_root = NULL;
  if (g_queue_is_empty(events))
    g_main_context_iteration(NULL, wait != 0);
  for (int i = 0; i < 64 && g_queue_is_empty(events) &&
                      g_main_context_pending(NULL); i++)
    g_main_context_iteration(NULL, FALSE);
  current = g_queue_pop_head(events);
  current_root = root;
  return current ? current->type : 0;
}
int64_t mg_poll(int64_t wait) {
  return poll_events(&queue, NULL, wait);
}
int64_t mg_poll_surface(Node *root, int64_t wait) {
  if (!root || root->scope != root || !root->alive)
    return 0;
  return poll_events(&root->surface_events, root, wait);
}
int64_t mg_event(int64_t field) {
  if (!current)
    return 0;
  if (field == 0)
    return current->id;
  if (field == 1)
    return current->value;
  return current->extra;
}
const char *mg_event_text(void) { return current ? current->text : ""; }

// MiniGui filter strings are "Label|pattern;pattern|Label|pattern" pairs.
static void add_file_filters(GtkFileChooser *chooser, const char *text) {
  if (!text || !*text)
    return;
  gchar **parts = g_strsplit(text, "|", -1);
  for (int i = 0; parts[i] && parts[i + 1]; i += 2) {
    GtkFileFilter *filter = gtk_file_filter_new();
    gtk_file_filter_set_name(filter, parts[i]);
    gchar **patterns = g_strsplit(parts[i + 1], ";", -1);
    for (int j = 0; patterns[j]; j++) {
      const char *pattern = g_strstrip(patterns[j]);
      gtk_file_filter_add_pattern(filter, !strcmp(pattern, "*.*") ? "*" : pattern);
    }
    g_strfreev(patterns);
    gtk_file_chooser_add_filter(chooser, filter);
  }
  g_strfreev(parts);
}

// Windows appends the default extension when the selected name has none.
static char *with_default_extension(const char *path, const char *extension) {
  if (!path || !*path || !extension || !*extension)
    return g_strdup(path ? path : "");
  char *name = g_path_get_basename(path);
  gboolean suffixed = strchr(name, '.') != NULL;
  g_free(name);
  return suffixed ? g_strdup(path) : g_strdup_printf("%s.%s", path, extension);
}

void mg_monitor_center(GdkMonitor *monitor, int width, int height, int *x, int *y) {
  GdkRectangle screen, work;
  gdk_monitor_get_geometry(monitor, &screen);
  gdk_monitor_get_workarea(monitor, &work);
  *x = CLAMP(screen.x + (screen.width - width) / 2,
             work.x, work.x + MAX(0, work.width - width));
  *y = CLAMP(screen.y + (screen.height - height) / 2,
             work.y, work.y + MAX(0, work.height - height));
}

// GTK sizes and monitor rectangles both use logical pixels. Position once
// after allocation, leaving later moves by the user alone. Compositors
// that do not allow explicit placement can use the transient parent hint.
static void center_mapped_window(GtkWidget *widget, gpointer unused) {
  (void)unused;
  g_signal_handlers_disconnect_by_func(widget, G_CALLBACK(center_mapped_window), NULL);
  GtkWindow *window = GTK_WINDOW(widget);
  GtkWindow *owner = gtk_window_get_transient_for(window);
  GdkDisplay *display = gtk_widget_get_display(widget);
  GdkMonitor *monitor = NULL;
  if (owner && gtk_widget_get_window(GTK_WIDGET(owner))) {
    monitor = gdk_display_get_monitor_at_window(display, gtk_widget_get_window(GTK_WIDGET(owner)));
  } else {
    GdkSeat *seat = gdk_display_get_default_seat(display);
    GdkDevice *pointer = seat ? gdk_seat_get_pointer(seat) : NULL;
    if (pointer) {
      int x, y;
      gdk_device_get_position(pointer, NULL, &x, &y);
      monitor = gdk_display_get_monitor_at_point(display, x, y);
    }
  }
  if (!monitor) monitor = gdk_display_get_monitor_at_window(display, gtk_widget_get_window(widget));
  if (!monitor) return;
  int width, height, x, y;
  gtk_window_get_size(window, &width, &height);
  mg_monitor_center(monitor, width, height, &x, &y);
  gtk_window_move(window, x, y);
}

static void mg_center_on_map(GtkWindow *window) {
  if (gtk_widget_get_mapped(GTK_WIDGET(window))) {
    center_mapped_window(GTK_WIDGET(window), NULL);
    return;
  }
  gtk_window_set_position(window, gtk_window_get_transient_for(window)
                                      ? GTK_WIN_POS_CENTER_ON_PARENT : GTK_WIN_POS_CENTER);
  g_signal_handlers_disconnect_by_func(window, G_CALLBACK(center_mapped_window), NULL);
  g_signal_connect_after(window, "map", G_CALLBACK(center_mapped_window), NULL);
}

void mg_center_on_screen(Node *window, Node *owner) {
  if (!mg_alive(window) || !GTK_IS_WINDOW(window->widget)) return;
  GtkWindow *target = GTK_WINDOW(window->widget);
  if (owner != window && mg_alive(owner) && GTK_IS_WINDOW(owner->widget))
    gtk_window_set_transient_for(target, GTK_WINDOW(owner->widget));
  mg_center_on_map(target);
}

static int run_dialog(Node *parent, GtkWidget *dialog) {
  if (!parent || parent->center_dialogs_on_screen)
    mg_center_on_map(GTK_WINDOW(dialog));
  return gtk_dialog_run(GTK_DIALOG(dialog));
}

// Suggests a file, folder or name without changing the process working
// directory and reports cancellation as an empty string.
const char *mg_file_dialog(Node *parent, int64_t save, const char *title,
                           const char *filter, const char *initial_path,
                           const char *extension) {
  GtkWindow *owner = parent && GTK_IS_WINDOW(parent->widget)
                         ? GTK_WINDOW(parent->widget)
                         : NULL;
  g_free(dialog_result);
  dialog_result = NULL;
  GtkWidget *d = gtk_file_chooser_dialog_new(
      title && *title ? title : (save ? "Save file" : "Open file"), owner,
      save ? GTK_FILE_CHOOSER_ACTION_SAVE : GTK_FILE_CHOOSER_ACTION_OPEN,
      "Cancel", GTK_RESPONSE_CANCEL, save ? "Save" : "Open",
      GTK_RESPONSE_ACCEPT, NULL);
  GtkFileChooser *chooser = GTK_FILE_CHOOSER(d);
  if (save)
    gtk_file_chooser_set_do_overwrite_confirmation(chooser, TRUE);
  if (initial_path && *initial_path) {
    char *absolute = g_canonicalize_filename(initial_path, NULL);
    if (g_file_test(absolute, G_FILE_TEST_IS_DIR)) {
      gtk_file_chooser_set_current_folder(chooser, absolute);
    } else if (save) {
      char *directory = g_path_get_dirname(absolute);
      char *name = g_path_get_basename(absolute);
      gtk_file_chooser_set_current_folder(chooser, directory);
      gtk_file_chooser_set_current_name(chooser, name);
      g_free(directory);
      g_free(name);
    } else {
      gtk_file_chooser_set_filename(chooser, absolute);
    }
    g_free(absolute);
  }
  add_file_filters(chooser, filter);
  if (run_dialog(parent, d) == GTK_RESPONSE_ACCEPT) {
    char *selected = gtk_file_chooser_get_filename(chooser);
    dialog_result = save ? with_default_extension(selected, extension)
                         : g_strdup(selected);
    g_free(selected);
  }
  gtk_widget_destroy(d);
  return dialog_result ? dialog_result : "";
}

const char *mg_dialog(Node *parent, int64_t kind, const char *title,
                      const char *text) {
  GtkWindow *owner = parent && GTK_IS_WINDOW(parent->widget)
                         ? GTK_WINDOW(parent->widget)
                         : NULL;
  GtkWidget *d;
  g_free(dialog_result);
  dialog_result = NULL;
  if (kind <= 2) {
    GtkFileChooserAction action = kind == 1 ? GTK_FILE_CHOOSER_ACTION_SAVE
                                  : kind == 2
                                      ? GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER
                                      : GTK_FILE_CHOOSER_ACTION_OPEN;
    d = gtk_file_chooser_dialog_new(title, owner, action, "Cancel",
                                    GTK_RESPONSE_CANCEL, "Select",
                                    GTK_RESPONSE_ACCEPT, NULL);
    if (kind == 1)
      gtk_file_chooser_set_do_overwrite_confirmation(GTK_FILE_CHOOSER(d), TRUE);
    if (kind != 2)
      add_file_filters(GTK_FILE_CHOOSER(d), text);
    if (run_dialog(parent, d) == GTK_RESPONSE_ACCEPT)
      dialog_result = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(d));
  } else if (kind == 3) {
    d = gtk_color_chooser_dialog_new(title, owner);
    GtkColorChooser *chooser = GTK_COLOR_CHOOSER(d);
    GdkRGBA initial = {0, 0, 0, 1};
    if (text && *text)
      gdk_rgba_parse(&initial, text);
    gtk_color_chooser_set_use_alpha(chooser, FALSE);
    gtk_color_chooser_set_rgba(chooser, &initial);
    if (run_dialog(parent, d) == GTK_RESPONSE_OK) {
      GdkRGBA c;
      gtk_color_chooser_get_rgba(chooser, &c);
      dialog_result =
          g_strdup_printf("#%02X%02X%02X", (unsigned)lround(c.red * 255),
                          (unsigned)lround(c.green * 255),
                          (unsigned)lround(c.blue * 255));
    } else
      dialog_result = g_strdup(text ? text : "");
  } else {
    d = gtk_message_dialog_new(owner, GTK_DIALOG_MODAL, GTK_MESSAGE_INFO,
                               kind == 5 ? GTK_BUTTONS_YES_NO : GTK_BUTTONS_OK,
                               "%s", text);
    gtk_window_set_title(GTK_WINDOW(d), title);
    dialog_result = g_strdup(
        run_dialog(parent, d) == GTK_RESPONSE_YES ? "yes" : "ok");
  }
  gtk_widget_destroy(d);
  return dialog_result ? dialog_result : "";
}
static void release_nodes(Node *root) {
  // Destroy every widget before freeing callback data. GTK can destroy a
  // descendant or emit a signal on another widget synchronously.
  for (guint i = 0; i < nodes->len; i++) {
    Node *n = g_ptr_array_index(nodes, i);
    if (n->scope == root)
      n->muted++;
  }
  for (guint i = 0; i < nodes->len; i++) {
    Node *n = g_ptr_array_index(nodes, i);
    if (n->scope != root)
      continue;
    if (n == root) {
      if (n->alive)
        gtk_widget_destroy(n->mount);
    } else {
      mg_destroy(n);
    }
    if (n->tray) {
      mg_tray_indicator_enable_activation(n->tray, NULL, NULL);
      g_object_unref(n->tray);
    }
  }
  GQueue *events = root ? &root->surface_events : &queue;
  while (!g_queue_is_empty(events))
    event_free(g_queue_pop_head(events));
  if (current_root == root) {
    g_clear_pointer(&current, event_free);
    current_root = NULL;
  }
  for (guint i = nodes->len; i > 0; i--) {
    Node *n = g_ptr_array_index(nodes, i - 1);
    if (n->scope != root)
      continue;
    if (n->store)
      g_object_unref(n->store);
    if (n->tree)
      g_object_unref(n->tree);
    g_free(n->kind);
    g_free(n->cache);
    g_free(n->filter);
    g_free(n->ancestors);
    if (n->tree_items)
      g_array_unref(n->tree_items);
    free_canvas(n->canvas);
    g_free(n);
    g_ptr_array_remove_index(nodes, i - 1);
  }
}
static void release_backend_if_unused(void) {
  if (ordinary_active || surface_roots)
    return;
  g_ptr_array_free(nodes, TRUE);
  nodes = NULL;
  g_clear_pointer(&dialog_result, g_free);
  if (reference_style) {
    gtk_style_context_remove_provider_for_screen(gdk_screen_get_default(),
                                                 GTK_STYLE_PROVIDER(reference_style));
    g_clear_object(&reference_style);
  }
  g_clear_pointer(&minilang_tokens, g_regex_unref);
}
void mg_release_surface(Node *root) {
  if (!nodes || !root || root->scope != root)
    return;
  release_nodes(root);
  surface_roots--;
  release_backend_if_unused();
}
void mg_shutdown(void) {
  if (!nodes || !ordinary_active)
    return;
  release_nodes(NULL);
  ordinary_active = FALSE;
  release_backend_if_unused();
}

void mg_rtf_iter_at_utf16(GtkTextBuffer *buffer, int64_t offset, GtkTextIter *iter) {
  gtk_text_buffer_get_start_iter(buffer, iter);
  if (offset == -1) {
    gtk_text_buffer_get_end_iter(buffer, iter);
    return;
  }
  while (offset > 0 && !gtk_text_iter_is_end(iter)) {
    gunichar character = gtk_text_iter_get_char(iter);
    int units = character > 0xffff ? 2 : 1;
    if (offset < units)
      break;
    offset -= units;
    gtk_text_iter_forward_char(iter);
  }
}

int64_t mg_format(Node *n, int64_t start, int64_t end, const char *color,
                  int64_t bold, int64_t italic) {
  if (!mg_alive(n) || !GTK_IS_TEXT_VIEW(n->widget) || start < 0 || end < start)
    return 0;
  GtkTextBuffer *b = gtk_text_view_get_buffer(GTK_TEXT_VIEW(n->widget));
  GtkTextIter a, z;
  mg_rtf_iter_at_utf16(b, start, &a);
  mg_rtf_iter_at_utf16(b, end, &z);
  GtkTextTag *tag = gtk_text_buffer_create_tag(
      b, NULL, "foreground", color, "weight",
      bold ? PANGO_WEIGHT_BOLD : PANGO_WEIGHT_NORMAL, "style",
      italic ? PANGO_STYLE_ITALIC : PANGO_STYLE_NORMAL, NULL);
  gtk_text_buffer_apply_tag(b, tag, &a, &z);
  return 1;
}
const char *mg_cell(Node *n, int64_t row, int64_t column, const char *text,
                    int64_t set) {
  if (!mg_alive(n) || !n->store || row < 0 || column < 0 ||
      column >= n->columns)
    return "";
  GtkTreeIter it;
  if (!gtk_tree_model_iter_nth_child(GTK_TREE_MODEL(n->store), &it, NULL, row))
    return "";
  if (set)
    gtk_list_store_set(n->store, &it, (int)column, text, -1);
  g_free(n->cache);
  gtk_tree_model_get(GTK_TREE_MODEL(n->store), &it, (int)column, &n->cache, -1);
  return n->cache ? n->cache : "";
}

int64_t mg_message(Node *owner, const char *title, const char *message,
                   const char *buttons, const char *icon) {
  GtkMessageType type = !strcmp(icon, "error")      ? GTK_MESSAGE_ERROR
                        : !strcmp(icon, "warning")  ? GTK_MESSAGE_WARNING
                        : !strcmp(icon, "question") ? GTK_MESSAGE_QUESTION
                                                    : GTK_MESSAGE_INFO;
  GtkWidget *dialog = gtk_message_dialog_new(
      owner ? GTK_WINDOW(owner->widget) : NULL, GTK_DIALOG_MODAL, type,
      GTK_BUTTONS_NONE, "%s", message);
  gtk_window_set_title(GTK_WINDOW(dialog), title);
  if (!strcmp(buttons, "yesNo") || !strcmp(buttons, "yesNoCancel")) {
    gtk_dialog_add_button(GTK_DIALOG(dialog), "Yes", 6);
    gtk_dialog_add_button(GTK_DIALOG(dialog), "No", 7);
    if (!strcmp(buttons, "yesNoCancel"))
      gtk_dialog_add_button(GTK_DIALOG(dialog), "Cancel", 2);
  } else if (!strcmp(buttons, "retryCancel") ||
             !strcmp(buttons, "abortRetryIgnore")) {
    if (!strcmp(buttons, "abortRetryIgnore"))
      gtk_dialog_add_button(GTK_DIALOG(dialog), "Abort", 3);
    gtk_dialog_add_button(GTK_DIALOG(dialog), "Retry", 4);
    gtk_dialog_add_button(GTK_DIALOG(dialog),
                          !strcmp(buttons, "retryCancel") ? "Cancel" : "Ignore",
                          !strcmp(buttons, "retryCancel") ? 2 : 5);
  } else {
    gtk_dialog_add_button(GTK_DIALOG(dialog), "OK", 1);
    if (!strcmp(buttons, "okCancel"))
      gtk_dialog_add_button(GTK_DIALOG(dialog), "Cancel", 2);
  }
  int result = run_dialog(owner, dialog);
  gtk_widget_destroy(dialog);
  return result > 0 ? result : 2;
}
typedef struct {
  GMainLoop *loop;
  int choice;
} PopupChoice;

static void popup_activate(GtkWidget *item, PopupChoice *popup) {
  popup->choice = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(item), "minigui-choice"));
  g_main_loop_quit(popup->loop);
}

static void popup_finished(GtkWidget *menu, PopupChoice *popup) {
  g_main_loop_quit(popup->loop);
}

int64_t mg_choose_menu(Node *owner, const char *items) {
  if (!mg_alive(owner))
    return 0;
  GtkWidget *menu = gtk_menu_new();
  PopupChoice popup = { g_main_loop_new(NULL, FALSE), 0 };
  char **rows = g_strsplit(items, "\n", -1);
  for (char **row = rows; *row && **row; ++row) {
    char **fields = g_strsplit(*row, "\t", 3);
    if (g_strv_length(fields) == 3) {
      int id = atoi(fields[0]);
      gboolean checked = fields[1][0] == '1';
      GtkWidget *item;
      if (!id) {
        item = gtk_separator_menu_item_new();
      } else if (checked) {
        item = gtk_check_menu_item_new_with_label(fields[2]);
        gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), TRUE);
      } else {
        item = gtk_menu_item_new_with_label(fields[2]);
      }
      gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
      if (id) {
        g_object_set_data(G_OBJECT(item), "minigui-choice", GINT_TO_POINTER(id));
        g_signal_connect(item, "activate", G_CALLBACK(popup_activate), &popup);
      }
    }
    g_strfreev(fields);
  }
  g_strfreev(rows);
  gtk_menu_attach_to_widget(GTK_MENU(menu), owner->widget, NULL);
  g_signal_connect(menu, "selection-done", G_CALLBACK(popup_finished), &popup);
  g_signal_connect(menu, "deactivate", G_CALLBACK(popup_finished), &popup);
  gtk_widget_show_all(menu);
  GdkWindow *client = gtk_widget_get_window(owner->widget);
  GdkSeat *seat = gdk_display_get_default_seat(gtk_widget_get_display(owner->widget));
  GdkDevice *pointer = gdk_seat_get_pointer(seat);
  gint x = 0, y = 0;
  gdk_window_get_device_position(client, pointer, &x, &y, NULL);
  GdkRectangle anchor = { x, y, 1, 1 };
  GdkEvent *trigger = gdk_event_new(GDK_BUTTON_RELEASE);
  trigger->button.window = g_object_ref(client);
  trigger->button.button = 3;
  trigger->button.time = GDK_CURRENT_TIME;
  gdk_event_set_device(trigger, pointer);
  gtk_menu_popup_at_rect(GTK_MENU(menu), client, &anchor, GDK_GRAVITY_SOUTH_EAST,
                         GDK_GRAVITY_NORTH_WEST, trigger);
  gdk_event_free(trigger);
  if (gtk_widget_get_mapped(menu))
    g_main_loop_run(popup.loop);
  gtk_widget_destroy(menu);
  g_main_loop_unref(popup.loop);
  return popup.choice;
}

static gboolean modal_key(GtkWidget *widget, GdkEventKey *event, Node *window) {
  if (event->keyval != GDK_KEY_Escape)
    return FALSE;
  push(window, 5, 0, 0, "");
  return TRUE;
}

void mg_dialog_default(Node *window, Node *button) {
  if (!mg_alive(window) || !mg_alive(button))
    return;
  gtk_widget_set_can_default(button->widget, TRUE);
  gtk_window_set_default(GTK_WINDOW(window->widget), button->widget);
}

void mg_modal(Node *window, Node *owner, int64_t enabled) {
  if (!mg_alive(window))
    return;
  if (owner && owner != window && mg_alive(owner)) {
    gtk_window_set_transient_for(GTK_WINDOW(window->widget),
                                 GTK_WINDOW(owner->widget));
    if (enabled)
      gtk_window_set_position(GTK_WINDOW(window->widget), GTK_WIN_POS_CENTER_ON_PARENT);
  }
  gtk_window_set_modal(GTK_WINDOW(window->widget), enabled != 0);
  g_signal_handlers_disconnect_by_func(window->widget, G_CALLBACK(modal_key), window);
  if (enabled)
    g_signal_connect(window->widget, "key-press-event", G_CALLBACK(modal_key), window);
}

#ifdef GDK_WINDOWING_X11
typedef struct {
  int x, y;
  GdkRectangle client, frame;
  gboolean down;
} DockSample;

struct DockMove {
  DockSample last, start;
  gboolean caption, moved, suppressed;
};

static void cancel_dock_move(Node *node) {
  if (node->dock_move) {
    node->dock_move->caption = FALSE;
    node->dock_move->moved = FALSE;
    node->dock_move->suppressed = TRUE;
  }
}

static gboolean sample_dock_pointer(GdkWindow *client, int scale, DockSample *sample) {
  GdkDisplay *display = gdk_window_get_display(client);
  GdkSeat *seat = gdk_display_get_default_seat(display);
  GdkDevice *pointer = seat ? gdk_seat_get_pointer(seat) : NULL;
  GdkWindow *root = gdk_screen_get_root_window(gdk_window_get_screen(client));
  if (!pointer)
    return FALSE;
  double x = NAN, y = NAN;
  GdkModifierType buttons = 0;
  gdk_window_get_device_position_double(root, pointer, &x, &y, &buttons);
  if (!isfinite(x) || !isfinite(y))
    return FALSE;
  sample->x = (int)lround(x * scale);
  sample->y = (int)lround(y * scale);
  sample->down = (buttons & GDK_BUTTON1_MASK) != 0;
  return TRUE;
}

static gboolean sample_dock_frame(GdkWindow *client, int scale, DockSample *sample) {
  if (!gdk_window_get_origin(client, &sample->client.x, &sample->client.y))
    return FALSE;
  sample->client.x *= scale;
  sample->client.y *= scale;
  sample->client.width = gdk_window_get_width(client) * scale;
  sample->client.height = gdk_window_get_height(client) * scale;
  gdk_window_get_frame_extents(client, &sample->frame);
  sample->frame.x *= scale;
  sample->frame.y *= scale;
  sample->frame.width *= scale;
  sample->frame.height *= scale;
  return TRUE;
}

static gboolean over_dock_caption(const DockSample *sample) {
  int band = sample->client.y - sample->frame.y;
  int edge = CLAMP(band / 5, 1, 8);
  return band > 2 && sample->y >= sample->frame.y + edge &&
      sample->y < sample->client.y &&
      sample->x >= sample->frame.x + edge &&
      sample->x < sample->frame.x + sample->frame.width - edge;
}

static gboolean dock_position_changed(const DockSample *start, const DockSample *now) {
  return start->client.x != now->client.x || start->client.y != now->client.y;
}

static gboolean follows_dock_pointer(const DockSample *start, const DockSample *now) {
  int64_t dx = (int64_t)now->x - start->x, dy = (int64_t)now->y - start->y;
  int64_t wx = (int64_t)now->client.x - start->client.x;
  int64_t wy = (int64_t)now->client.y - start->client.y;
  int64_t motion = llabs(dx) + llabs(dy);
  return motion >= 4 && llabs(wx) + llabs(wy) >= 4 &&
      llabs(dx - wx) + llabs(dy - wy) <= MAX(8, motion / 2);
}

// Server-side X11 title bars are owned by the window manager. Sample its
// visible frame and the physical primary-button state even during the grab.
// Track only a same-size move that starts on this pane's own caption.
int32_t mg_dock_poll_x11(Node *floating, int32_t result[6]) {
  GtkWidget *widget = mg_dock_window(floating);
  if (!widget || !result || !GDK_IS_X11_DISPLAY(gtk_widget_get_display(widget)))
    return -1;
  if (!gtk_widget_get_mapped(widget))
    return 0;
  GdkWindow *client = gtk_widget_get_window(widget);
  if (!client)
    return 0;
  DockSample sample;
  int scale = gdk_window_get_scale_factor(client);
  if (!sample_dock_pointer(client, scale, &sample))
    return 0;
  DockMove *move = floating->dock_move;
  if (move && !sample.down && !move->last.down &&
      sample.x == move->last.x && sample.y == move->last.y) {
    move->suppressed = FALSE;
    return 0;
  }
  if (!sample_dock_frame(client, scale, &sample))
    return 0;
  if (!move) {
    floating->dock_move = g_new0(DockMove, 1);
    floating->dock_move->last = sample;
    return 0;
  }
  if (sample.down && !move->last.down && !move->suppressed) {
    move->caption = over_dock_caption(&sample);
    move->start = sample;
    if (move->caption && over_dock_caption(&move->last) &&
        dock_position_changed(&move->last, &sample))
      move->start = move->last;
  }
  if (sample.down && move->caption && !move->moved) {
    if (sample.client.width != move->start.client.width ||
        sample.client.height != move->start.client.height)
      move->caption = FALSE;
    else
      move->moved = follows_dock_pointer(&move->start, &sample);
  }
  gboolean dropped = !sample.down && move->last.down && move->moved &&
      dock_position_changed(&move->start, &sample);
  if (!sample.down) {
    move->caption = FALSE;
    move->moved = FALSE;
    move->suppressed = FALSE;
  }
  move->last = sample;
  if (!dropped)
    return 0;
  result[0] = sample.x;
  result[1] = sample.y;
  result[2] = sample.frame.x;
  result[3] = sample.frame.y;
  result[4] = sample.client.width;
  result[5] = sample.client.height;
  return 1;
}
#else
static void cancel_dock_move(Node *node) {}
int32_t mg_dock_poll_x11(Node *floating, int32_t result[6]) {
  return -1;
}
#endif
