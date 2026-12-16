// SPDX-License-Identifier: Apache-2.0
// Native signal/model tests complement MiniLang's public-API smoke test.
#include "../../native/linux/minigui_gtk.c"
#include <assert.h>
static void drain(void) {
  for (int i = 0; i < 200 && mg_poll(0); ++i) {
  }
}
static void expect_event(int expected_kind, int64_t id) {
  for (int kind; (kind = mg_poll(0));) {
    if (kind == expected_kind && mg_event(0) == id)
      return;
  }
  fprintf(stderr, "Expected event %d on control %lld\n", expected_kind,
          (long long)id);
  assert(0);
}
static uint32_t pixel(cairo_surface_t *image, int x, int y) {
  cairo_surface_flush(image);
  const unsigned char *data = cairo_image_surface_get_data(image);
  const uint32_t *row =
      (const uint32_t *)(data + y * cairo_image_surface_get_stride(image));
  return row[x] & 0xffffff;
}

static void test_tool_window(void) {
  Node *tool = mg_create("Window", NULL, 97, "Tool", 73, 91, 140, 80);
  assert(mg_property(tool, "toolWindow", "", 1));
  GtkWindow *window = GTK_WINDOW(tool->widget);
  assert(!gtk_window_get_decorated(window));
  assert(gtk_window_get_skip_taskbar_hint(window));
  assert(gtk_window_get_type_hint(window) == GDK_WINDOW_TYPE_HINT_UTILITY);
  mg_show(tool, 1);
  drain();
  int x, y;
  gtk_window_get_position(window, &x, &y);
  assert(x == 73 && y == 91);
  assert(mg_property(tool, "clientWidth", "", 0) == 140);
  assert(mg_property(tool, "clientHeight", "", 0) == 80);
  mg_destroy(tool);
  drain();
}

static void test_native_styles(Node *window) {
  Node *label = mg_create("Label", window, 91, "", 10, 10, 40, 30);
  assert(mg_property(label, "fontSpec", "Sans", 13700));
  assert(mg_property(label, "foreground", "#12cd78", 0));
  assert(mg_property(label, "background", "#fafafa", 0));
  GtkStyleContext *context = gtk_widget_get_style_context(label->widget);
  PangoFontDescription *font = NULL;
  gtk_style_context_get(context, GTK_STATE_FLAG_NORMAL, "font", &font, NULL);
  assert(pango_font_description_get_weight(font) == PANGO_WEIGHT_BOLD);
  pango_font_description_free(font);
  assert(mg_property(label, "fontSpec", "Sans", 12600));
  gtk_style_context_get(context, GTK_STATE_FLAG_NORMAL, "font", &font, NULL);
  assert(pango_font_description_get_weight(font) == PANGO_WEIGHT_SEMIBOLD);
  pango_font_description_free(font);
  GdkRGBA actual, expected;
  gtk_style_context_get_color(context, GTK_STATE_FLAG_NORMAL, &actual);
  gdk_rgba_parse(&expected, "#12cd78");
  assert(gdk_rgba_equal(&actual, &expected));

  GtkAllocation allocation = {0, 0, 40, 30};
  gtk_widget_size_allocate(label->widget, &allocation);
  cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_RGB24, 40, 30);
  cairo_t *cr = cairo_create(surface);
  assert(mg_property(label, "border", "#123456", 2));
  gtk_widget_draw(label->widget, cr);
  assert(pixel(surface, 0, 0) == 0x123456);
  assert(pixel(surface, 38, 28) == 0x123456);
  assert(pixel(surface, 20, 15) != 0x123456);
  assert(mg_property(label, "border", "#abcdef", 1));
  gtk_widget_draw(label->widget, cr);
  assert(pixel(surface, 0, 0) == 0xabcdef);
  assert(mg_property(label, "border", "", 0));
  cairo_set_source_rgb(cr, 1, 1, 1);
  cairo_paint(cr);
  gtk_widget_draw(label->widget, cr);
  assert(pixel(surface, 0, 0) != 0xabcdef);
  cairo_destroy(cr);
  cairo_surface_destroy(surface);
  mg_destroy(label);
}

static void test_canvas(void) {
  Node *canvas = mg_create("DrawingCanvas", NULL, 20, "", 0, 0, 32, 32);
  GtkAllocation allocation = {0, 0, 32, 32};
  gtk_widget_show(canvas->widget);
  gtk_widget_size_allocate(canvas->widget, &allocation);
  cairo_surface_t *image =
      cairo_image_surface_create(CAIRO_FORMAT_RGB24, 32, 32);
  cairo_t *cr = cairo_create(image);

  // These are GDI LineTo pixels for horizontal-major, descending, vertical-
  // major and clipped lines. Coordinates truncate before rasterization.
  mg_draw(canvas, 1, 2.9, 2.9, 8.9, 5.9, "#112233", "");
  mg_draw(canvas, 1, 8, 9, 2, 6, "#112233", "");
  mg_draw(canvas, 1, 11, 2, 14, 8, "#112233", "");
  mg_draw(canvas, 1, -4, 15, 4, 11, "#112233", "");
  static const int expected[][2] = {
      {2, 2}, {3, 2}, {4, 3}, {5, 3}, {6, 4}, {7, 4},
      {8, 9}, {7, 8}, {6, 8}, {5, 7}, {4, 7}, {3, 6},
      {11, 2}, {11, 3}, {12, 4}, {12, 5}, {13, 6}, {13, 7},
      {0, 13}, {1, 12}, {2, 12}, {3, 11}};
  uint32_t reference[32][32];
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x)
      reference[y][x] = 0xffffff;
  for (size_t i = 0; i < G_N_ELEMENTS(expected); ++i)
    reference[expected[i][1]][expected[i][0]] = 0x112233;

  // FillRect normalizes negative extents and takes the low 24 color bits.
  mg_draw(canvas, 2, 20.9, 6.9, -3.9, -3.9, "#aa1265fb", "");
  for (int y = 3; y < 6; ++y)
    for (int x = 17; x < 20; ++x)
      reference[y][x] = 0x1265fb;
  draw(canvas->widget, cr, canvas);
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x)
      assert(pixel(image, x, y) == reference[y][x]);

  cairo_surface_t *cache = canvas->canvas->surface;
  assert(cache);
  mg_draw(canvas, 3, 0, 16, 0, 0, "#111111", "Text");
  draw(canvas->widget, cr, canvas);
  assert(canvas->canvas->surface == cache);
  assert(pixel(image, 2, 2) == 0x112233);
  gboolean ink = FALSE;
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      if (y < 16)
        assert(pixel(image, x, y) == reference[y][x]);
      else if (pixel(image, x, y) != 0xffffff)
        ink = TRUE;
    }
  assert(ink);

  mg_draw(canvas, 0, 0, 0, 0, 0, "", "");
  mg_draw(canvas, 2, 30, 30, 1, 1, "#ff0000", "");
  draw(canvas->widget, cr, canvas);
  assert(pixel(image, 2, 2) == 0xffffff);
  assert(pixel(image, 30, 30) == 0xff0000);
  cairo_destroy(cr);
  cairo_surface_destroy(image);
  mg_destroy(canvas);
  assert(!canvas->canvas);
}
static void test_time_and_text(Node *window) {
  Node *group = mg_create("GroupBox", window, 60, "Before", 20, 20, 180, 90);
  assert(!strcmp(mg_get_text(group), "Before"));
  mg_text(group, "After 🚀");
  assert(!strcmp(mg_get_text(group), "After 🚀"));

  const char *entries[] = {"TextBox", "SearchBox", "PasswordBox"};
  for (size_t i = 0; i < G_N_ELEMENTS(entries); i++) {
    Node *entry = mg_create(entries[i], window, 110 + i, "A", 20, 120, 180, 30);
    GtkEditable *editable = GTK_EDITABLE(entry->widget);
    int position = 1;
    assert(mg_property(entry, "maxLength", "", 4));
    gtk_editable_insert_text(editable, "🚀BC", -1, &position);
    assert(!strcmp(mg_get_text(entry), "A🚀B"));

    gtk_editable_delete_text(editable, 1, 2);
    position = 2;
    gtk_editable_insert_text(editable, "🚀X", -1, &position);
    assert(!strcmp(mg_get_text(entry), "AB🚀"));

    assert(mg_property(entry, "maxLength", "", 2));
    assert(!strcmp(mg_get_text(entry), "AB🚀"));
    mg_text(entry, "Programmatic 🚀");
    assert(!strcmp(mg_get_text(entry), "Programmatic 🚀"));
    position = gtk_entry_get_text_length(GTK_ENTRY(editable));
    gtk_editable_insert_text(editable, "!", -1, &position);
    assert(!strcmp(mg_get_text(entry), "Programmatic 🚀"));
    assert(mg_property(entry, "maxLength", "", 0));
    gtk_editable_insert_text(editable, "!", -1, &position);
    assert(!strcmp(mg_get_text(entry), "Programmatic 🚀!"));
    mg_destroy(entry);
  }

  const char *kinds[] = {"TextArea", "RichTextBox", "CodeEditor"};
  for (size_t i = 0; i < G_N_ELEMENTS(kinds); i++) {
    Node *area = mg_create(kinds[i], window, 61 + i, "A", 20, 120, 180, 90);
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(area->widget));
    GtkTextIter end;
    assert(mg_property(area, "maxLength", "", 4));
    gtk_text_buffer_get_end_iter(buffer, &end);
    gtk_text_buffer_insert(buffer, &end, "🚀BC", -1);
    assert(!strcmp(mg_get_text(area), "A🚀B"));
    if (i == 1) {
      GtkSourceBuffer *history = GTK_SOURCE_BUFFER(buffer);
      GdkEventKey key = {.state = GDK_CONTROL_MASK, .keyval = GDK_KEY_z};
      assert(gtk_source_buffer_can_undo(history));
      assert(rich_text_undo_key(area->widget, &key, area));
      assert(!strcmp(mg_get_text(area), "A"));
      assert(gtk_source_buffer_can_redo(history));
      key.keyval = GDK_KEY_y;
      assert(rich_text_undo_key(area->widget, &key, area));
      assert(!strcmp(mg_get_text(area), "A🚀B"));
    }
    GtkTextIter start;
    gtk_text_buffer_get_iter_at_offset(buffer, &start, 1);
    GtkTextIter after_rocket = start;
    gtk_text_iter_forward_char(&after_rocket);
    gtk_text_buffer_delete(buffer, &start, &after_rocket);
    gtk_text_buffer_get_end_iter(buffer, &end);
    gtk_text_buffer_insert(buffer, &end, "🚀X", -1);
    assert(!strcmp(mg_get_text(area), "AB🚀"));
    mg_text(area, "Windows setter can exceed the user edit limit");
    assert(!strcmp(mg_get_text(area), "Windows setter can exceed the user edit limit"));
    assert(mg_property(area, "maxLength", "", 0));
    gtk_text_buffer_get_end_iter(buffer, &end);
    gtk_text_buffer_insert(buffer, &end, ".", -1);
    assert(g_str_has_suffix(mg_get_text(area), "limit."));
    mg_text(area, "A\r\nB");
    assert(!strcmp(mg_get_text(area), "A\r\nB"));
    assert(gtk_text_buffer_get_char_count(buffer) == 3);
    assert(mg_property(area, "maxLength", "", 5));
    gtk_text_buffer_get_end_iter(buffer, &end);
    gtk_text_buffer_insert(buffer, &end, "🚀C", -1);
    assert(!strcmp(mg_get_text(area), i == 0 ? "A\r\nB" : "A\r\nB🚀"));
    if (i == 1) {
      mg_text(area, "A🚀B");
      assert(mg_format(area, 3, 4, "#123456", 1, 0));
      GtkTextIter character;
      gtk_text_buffer_get_iter_at_offset(buffer, &character, 1);
      assert(gtk_text_iter_get_tags(&character) == NULL);
      gtk_text_iter_forward_char(&character);
      GSList *tags = gtk_text_iter_get_tags(&character);
      assert(tags);
      GtkTextTag *tag = tags->data;
      g_slist_free(tags);
      gtk_text_buffer_get_iter_at_offset(buffer, &start, 1);
      gtk_text_buffer_get_end_iter(buffer, &end);
      gtk_text_buffer_apply_tag(buffer, tag, &start, &end);
      assert(gtk_text_iter_has_tag(&start, tag));
      gtk_source_buffer_undo(GTK_SOURCE_BUFFER(buffer));
      gtk_text_buffer_get_iter_at_offset(buffer, &start, 1);
      gtk_text_buffer_get_iter_at_offset(buffer, &character, 2);
      assert(!gtk_text_iter_has_tag(&start, tag) && gtk_text_iter_has_tag(&character, tag));
      gtk_source_buffer_redo(GTK_SOURCE_BUFFER(buffer));
      assert(gtk_text_iter_has_tag(&start, tag) && gtk_text_iter_has_tag(&character, tag));
      gtk_text_buffer_remove_tag(buffer, tag, &start, &character);
      gtk_source_buffer_undo(GTK_SOURCE_BUFFER(buffer));
      assert(gtk_text_iter_has_tag(&start, tag) && gtk_text_iter_has_tag(&character, tag));
    }
    mg_destroy(area);
  }
  mg_destroy(group);

  Node *time = mg_create("TimePicker", window, 64, "12:59:58", 20, 40, 120, 26);
  assert(GTK_IS_SPIN_BUTTON(time->widget));
  assert(!strcmp(mg_get_text(time), "12:59:58"));
  assert(!mg_property(time, "pickerText", "25:01:02", 0));
  assert(!strcmp(mg_get_text(time), "12:59:58"));
  assert(mg_property(time, "pickerText", "23:59:02", 0));
  assert(!strcmp(mg_get_text(time), "23:59:02"));
  drain();
  GdkEventKey press = {.keyval = GDK_KEY_Up};
  assert(time_key(time->widget, &press, time));
  expect_event(2, 64);
  assert(!strcmp(mg_event_text(), "00:59:02"));
  press.keyval = GDK_KEY_Right;
  assert(time_key(time->widget, &press, time));
  press.keyval = GDK_KEY_Up;
  assert(time_key(time->widget, &press, time));
  expect_event(2, 64);
  assert(!strcmp(mg_event_text(), "00:00:02"));
  assert(mg_property(time, "pickerText", "10:59:02", 0));
  gtk_spin_button_spin(GTK_SPIN_BUTTON(time->widget), GTK_SPIN_STEP_FORWARD, 0);
  expect_event(2, 64);
  assert(!strcmp(mg_event_text(), "10:00:02"));
  mg_destroy(time);
  drain();

  Node *date = mg_create("DateTimePicker", window, 65, "2024-02-29 12:34:56",
                         20, 40, 180, 26);
  assert(!strcmp(mg_get_text(date), "2024-02-29 12:34:56"));
  gtk_entry_set_text(GTK_ENTRY(date->widget), "2025-02-29 12:34:56");
  assert(!strcmp(mg_get_text(date), "2024-02-29 12:34:56"));
  gtk_entry_set_text(GTK_ENTRY(date->widget), "2025-02-28 01:02:03");
  expect_event(2, 65);
  assert(!strcmp(mg_event_text(), "2025-02-28 01:02:03"));
  assert(mg_property(date, "pickerText", "2026-03-19 20:39:05", 0));
  assert(!strcmp(mg_get_text(date), "2026-03-19 20:39:05"));
  assert(!mg_property(date, "pickerText", "2026-03-19 24:00:00", 0));
  assert(!strcmp(mg_get_text(date), "2026-03-19 20:39:05"));
  assert(mg_property(date, "pickerText", "2024-12-31 20:39:05", 0));
  gtk_editable_select_region(GTK_EDITABLE(date->widget), 5, 7);
  assert(date_key(date->widget, &press, date));
  expect_event(2, 65);
  assert(!strcmp(mg_event_text(), "2024-01-31 20:39:05"));
  press.keyval = GDK_KEY_Right;
  assert(date_key(date->widget, &press, date));
  press.keyval = GDK_KEY_Up;
  assert(date_key(date->widget, &press, date));
  expect_event(2, 65);
  assert(!strcmp(mg_event_text(), "2024-01-01 20:39:05"));
  mg_destroy(date);
  drain();

  Node *calendar = mg_create("Calendar", window, 66, "2024-02-29",
                             20, 70, 220, 180);
  assert(!strcmp(mg_get_text(calendar), "2024-02-29"));
  assert(mg_property(calendar, "pickerText", "2026-03-19", 0));
  assert(!strcmp(mg_get_text(calendar), "2026-03-19"));
  assert(!mg_property(calendar, "pickerText", "2026-02-29", 0));
  gtk_calendar_select_day(GTK_CALENDAR(calendar->widget), 20);
  expect_event(2, 66);
  assert(!strcmp(mg_event_text(), "2026-03-20"));
  press.keyval = GDK_KEY_Return;
  assert(submit_calendar(calendar->widget, &press, calendar));
  expect_event(11, 66);
  assert(!strcmp(mg_event_text(), "2026-03-20"));
  mg_destroy(calendar);
  drain();
}

static void test_geometry(Node *window) {
  Node *panel = mg_create("Panel", window, 40, "", 25, 30, 140, 90);
  Node *label = mg_create("Label", panel, 41, "Long text that exceeds the allocation",
                          7, 9, 40, 20);
  GtkAllocation client;
  gtk_widget_get_allocation(window->host, &client);
  gtk_widget_size_allocate(window->host, &client);

  GtkRequisition minimum;
  gtk_widget_get_preferred_size(label->widget, &minimum, NULL);
  assert(minimum.width > 40);
  assert(gtk_widget_get_allocated_width(label->widget) == 40);
  assert(gtk_widget_get_allocated_height(label->widget) == 20);
  gint x, y;
  assert(gtk_widget_translate_coordinates(label->widget, window->host, 0, 0,
                                          &x, &y));
  assert(x == 32 && y == 39);

  mg_bounds(label, 10, 11, 50, 23);
  gtk_widget_size_allocate(window->host, &client);
  assert(gtk_widget_get_allocated_width(label->widget) == 50);
  assert(gtk_widget_get_allocated_height(label->widget) == 23);
  assert(gtk_widget_translate_coordinates(label->widget, window->host, 0, 0,
                                          &x, &y));
  assert(x == 35 && y == 41);
  mg_destroy(panel);

  Node *scroll = mg_create("ScrollViewer", window, 42, "", 20, 20, 100, 100);
  assert(mg_property(scroll, "scrollAxes", "", 2));
  GtkPolicyType horizontal, vertical;
  gtk_scrolled_window_get_policy(GTK_SCROLLED_WINDOW(scroll->mount),
                                 &horizontal, &vertical);
  assert(horizontal == GTK_POLICY_NEVER && vertical == GTK_POLICY_AUTOMATIC);
  mg_create("Label", scroll, 43, "Below the viewport", 0, 180, 90, 20);
  assert(mg_value(scroll, 17, 1) == 17);
  gtk_widget_size_allocate(window->host, &client);
  GtkAdjustment *adjustment =
      gtk_scrolled_window_get_vadjustment(GTK_SCROLLED_WINDOW(scroll->mount));
  assert(gtk_adjustment_get_upper(adjustment) -
         gtk_adjustment_get_page_size(adjustment) == 108);
  assert(gtk_adjustment_get_value(adjustment) == 17);
  assert(mg_value(scroll, 1000, 1) == 108);
  assert(mg_value(scroll, 28, 1) == 28);
  gtk_adjustment_set_value(adjustment, 34);
  expect_event(4, 42);
  assert(mg_event(1) == 34 && mg_event(2) == 28);
  assert(mg_value(scroll, 0, 0) == 34);
  assert(mg_property(scroll, "smallStep", "", 4));
  assert(mg_property(scroll, "largeStep", "", 18));
  assert(gtk_adjustment_get_step_increment(adjustment) == 4);
  assert(gtk_adjustment_get_page_increment(adjustment) == 18);
  GdkEventScroll wheel = {.type = GDK_SCROLL, .direction = GDK_SCROLL_DOWN};
  gboolean handled = FALSE;
  g_signal_emit_by_name(scroll->widget, "scroll-event", &wheel, &handled);
  assert(handled);
  expect_event(4, 42);
  assert(mg_event(1) == 38 && mg_event(2) == 34);
  mg_destroy(scroll);

  Node *horizontal_viewer = mg_create("ScrollViewer", window, 45, "", 20, 20, 100, 100);
  assert(mg_property(horizontal_viewer, "scrollAxes", "", 1));
  mg_create("Label", horizontal_viewer, 46, "Right of the viewport", 180, 0, 90, 20);
  gtk_widget_size_allocate(window->host, &client);
  GtkAdjustment *horizontal_adjustment =
      gtk_scrolled_window_get_hadjustment(GTK_SCROLLED_WINDOW(horizontal_viewer->widget));
  assert(mg_value(horizontal_viewer, 17, 1) == 17);
  assert(gtk_adjustment_get_value(horizontal_adjustment) == 17);
  assert(mg_value(horizontal_viewer, 1000, 1) == 178);
  assert(mg_value(horizontal_viewer, 17, 1) == 17);
  gtk_adjustment_set_value(horizontal_adjustment, 22);
  expect_event(4, 45);
  assert(mg_event(1) == 22 && mg_event(2) == 17);
  assert(mg_value(horizontal_viewer, 0, 0) == 22);
  mg_destroy(horizontal_viewer);

  Node *slider = mg_create("Slider", window, 44, "", 20, 20, 160, 45);
  mg_range(slider, 0, 100, 4);
  assert(mg_property(slider, "largeStep", "", 18));
  mg_range(slider, 10, 100, 5);
  GtkAdjustment *range = gtk_range_get_adjustment(GTK_RANGE(slider->widget));
  assert(gtk_adjustment_get_step_increment(range) == 5);
  assert(gtk_adjustment_get_page_increment(range) == 18);
  mg_destroy(slider);
}
static gboolean respond_to_color_dialog(gpointer response) {
  GList *windows = gtk_window_list_toplevels();
  for (GList *p = windows; p; p = p->next) {
    if (GTK_IS_COLOR_CHOOSER_DIALOG(p->data)) {
      gtk_dialog_response(GTK_DIALOG(p->data), GPOINTER_TO_INT(response));
      break;
    }
  }
  g_list_free(windows);
  return G_SOURCE_REMOVE;
}

static void test_image_stretch(Node *image) {
  cairo_surface_t *source = cairo_image_surface_create(CAIRO_FORMAT_RGB24, 4, 2);
  uint32_t colors[] = {0xff0000, 0x00ff00, 0x0000ff, 0x000000};
  unsigned char *data = cairo_image_surface_get_data(source);
  for (int y = 0; y < 2; ++y)
    memcpy(data + y * cairo_image_surface_get_stride(source), colors, sizeof colors);
  cairo_surface_mark_dirty(source);
  image->image_pixels = source;

  GtkAllocation allocation = {0, 0, 6, 6};
  gtk_widget_size_allocate(image->image, &allocation);
  cairo_surface_t *result = cairo_image_surface_create(CAIRO_FORMAT_RGB24, 6, 6);
  cairo_t *cr = cairo_create(result);
  const uint32_t outer[] = {0xffffff, 0xff0000, 0xffffff, 0x00ff00};
  const uint32_t left[] = {0xffffff, 0xff0000, 0xff0000, 0x00ff00};
  const uint32_t right[] = {0xffffff, 0x000000, 0x000000, 0x0000ff};
  for (int mode = MINIGUI_IMAGE_NONE; mode <= MINIGUI_IMAGE_UNIFORM_TO_FILL; ++mode) {
    assert(mg_property(image, "imageStretch", "", mode));
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);
    draw_image(image->image, cr, image);
    assert(pixel(result, 0, 0) == outer[mode]);
    assert(pixel(result, 0, 2) == left[mode]);
    assert(pixel(result, 5, 2) == right[mode]);
    assert(pixel(result, 1, 2) != 0xffffff);
  }
  cairo_destroy(cr);
  cairo_surface_destroy(result);
}

static void test_table_edits(Node *window) {
  Node *grid = mg_create("DataGrid", window, 115, "", 200, 80, 240, 90);
  mg_columns(grid, "Key\tValue");
  mg_add(grid, "Name\tAda");
  assert(mg_property(grid, "editable", "", 1));
  GtkTreeViewColumn *column = gtk_tree_view_get_column(GTK_TREE_VIEW(grid->widget), 1);
  GList *cells = gtk_cell_layout_get_cells(GTK_CELL_LAYOUT(column));
  GtkCellRenderer *cell = cells->data;
  g_list_free(cells);
  drain();

  g_signal_emit_by_name(cell, "edited", "0", "Ada");
  for (int kind; (kind = mg_poll(0));)
    assert(kind != 9 || mg_event(0) != grid->id);

  g_signal_emit_by_name(cell, "edited", "0", "Grace");
  expect_event(9, grid->id);
  assert(mg_event(1) == 0 && mg_event(2) == 1);
  assert(!strcmp(mg_event_text(), "Grace"));
  assert(!strcmp(mg_cell(grid, 0, 1, "", 0), "Grace"));
  for (int kind; (kind = mg_poll(0));)
    assert(kind != 9 || mg_event(0) != grid->id);
  mg_destroy(grid);
}

static void test_rich_text_clipboard_actions(Node *window) {
  Node *source = mg_create("RichTextBox", window, 106, "Bold", 0, 0, 120, 60);
  Node *destination = mg_create("RichTextBox", window, 107, "", 130, 0, 120, 60);
  GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(source->widget));
  GtkTextIter start, end;
  gtk_text_buffer_get_bounds(buffer, &start, &end);
  GtkTextTag *bold = gtk_text_buffer_create_tag(buffer, NULL, "weight", PANGO_WEIGHT_BOLD, NULL);
  gtk_text_buffer_apply_tag(buffer, bold, &start, &end);
  gtk_text_buffer_select_range(buffer, &start, &end);
  drain();

  g_signal_emit_by_name(source->widget, "copy-clipboard");
  assert(!strcmp(mg_get_text(source), "Bold"));
  GtkClipboard *clipboard = gtk_widget_get_clipboard(source->widget, GDK_SELECTION_CLIPBOARD);
  assert(gtk_clipboard_wait_is_target_available(clipboard, gdk_atom_intern_static_string("text/rtf")));
  g_signal_emit_by_name(destination->widget, "paste-clipboard");
  assert(!strcmp(mg_get_text(destination), "Bold"));
  GtkTextBuffer *pasted = gtk_text_view_get_buffer(GTK_TEXT_VIEW(destination->widget));
  gtk_text_buffer_get_start_iter(pasted, &start);
  MgRtfStyle style = mg_rtf_style_at(pasted, &start);
  assert(style.effects & MG_RTF_BOLD);
  g_free((char *)style.font);

  g_signal_emit_by_name(source->widget, "cut-clipboard");
  assert(!strcmp(mg_get_text(source), ""));
  g_signal_emit_by_name(source->widget, "paste-clipboard");
  assert(!strcmp(mg_get_text(source), "Bold"));
  gtk_text_buffer_get_start_iter(buffer, &start);
  style = mg_rtf_style_at(buffer, &start);
  assert(style.effects & MG_RTF_BOLD);
  g_free((char *)style.font);

  gtk_clipboard_set_text(clipboard, " plain", -1);
  gtk_text_view_set_editable(GTK_TEXT_VIEW(source->widget), FALSE);
  g_signal_emit_by_name(source->widget, "paste-clipboard");
  assert(!strcmp(mg_get_text(source), "Bold"));
  gtk_text_view_set_editable(GTK_TEXT_VIEW(source->widget), TRUE);
  g_signal_emit_by_name(source->widget, "paste-clipboard");
  assert(!strcmp(mg_get_text(source), "Bold plain"));
  gtk_clipboard_clear(clipboard);
  mg_destroy(destination);
  mg_destroy(source);
}

static void test_image_tray_and_color(Node *window) {
  Node *image = mg_create("Image", window, 75, "Placeholder", 5, 5, 120, 20);
  assert(!strcmp(mg_get_text(image), "Placeholder"));
  mg_text(image, "Replacement");
  assert(!strcmp(mg_get_text(image), "Replacement"));
  GdkEventButton event = {.type = GDK_BUTTON_RELEASE, .button = GDK_BUTTON_PRIMARY};
  gboolean handled = FALSE;
  g_signal_emit_by_name(image->widget, "button-release-event", &event, &handled);
  assert(handled);
  expect_event(1, 75);
  test_image_stretch(image);
  mg_destroy(image);

  Node *tray = mg_create("TrayIcon", window, 76, "Regression", 0, 0, 1, 1);
  AppIndicatorClass *indicator_class = APP_INDICATOR_GET_CLASS(tray->tray);
  GtkStatusIcon *fallback = NULL;
  if (G_OBJECT_TYPE(tray->tray) != APP_INDICATOR_TYPE) {
    fallback = indicator_class->fallback(tray->tray);
    guint popup = g_signal_lookup("popup-menu", G_OBJECT_TYPE(fallback));
    assert(g_signal_handler_find(fallback, G_SIGNAL_MATCH_ID | G_SIGNAL_MATCH_DATA,
                                 popup, 0, NULL, NULL, tray->tray));
  }
  guint activation = g_signal_lookup("activate", G_OBJECT_TYPE(tray->tray));
  assert(fallback || activation);
  assert(mg_property(tray, "trayActivation", "", 1));
  assert(mg_property(tray, "trayActivation", "", 1));
  drain();
  if (fallback) {
    g_signal_emit_by_name(fallback, "activate");
    expect_event(1, 76);
    assert(mg_event(1) == -1 && !*mg_event_text());
  }
  if (activation) {
    g_signal_emit_by_name(tray->tray, "activate", 0, 0);
    expect_event(1, 76);
    assert(mg_event(1) == -1 && !*mg_event_text());
    assert(g_queue_is_empty(&queue));
  }
  mg_show(tray, FALSE);
  assert(mg_property(tray, "icon", "dialog-information", 0));
  if (fallback)
    g_signal_emit_by_name(fallback, "activate");
  if (activation)
    g_signal_emit_by_name(tray->tray, "activate", 0, 0);
  assert(g_queue_is_empty(&queue));
  mg_show(tray, TRUE);
  assert(!strcmp(app_indicator_get_icon(tray->tray), "dialog-information"));
  assert(mg_property(tray, "icon", "", 0));
  assert(!strcmp(app_indicator_get_icon(tray->tray), tray_default_icon));
  if (fallback)
    indicator_class->unfallback(tray->tray, fallback);
  assert(mg_property(tray, "items", "Old\nStale", 0));
  assert(mg_property(tray, "items", "New", 0));
  GList *items = gtk_container_get_children(GTK_CONTAINER(tray->widget));
  assert(g_list_length(items) == 1);
  gtk_menu_item_activate(GTK_MENU_ITEM(items->data));
  expect_event(1, 76);
  assert(mg_event(1) == 0 && !strcmp(mg_event_text(), "New"));
  g_list_free(items);
  assert(mg_property(tray, "items", "", 0));
  assert(gtk_container_get_children(GTK_CONTAINER(tray->widget)) == NULL);
  mg_destroy(tray);

  g_idle_add(respond_to_color_dialog, GINT_TO_POINTER(GTK_RESPONSE_CANCEL));
  assert(!strcmp(mg_dialog(window, 3, "Cancel color", "#12cd78"), "#12cd78"));
  g_idle_add(respond_to_color_dialog, GINT_TO_POINTER(GTK_RESPONSE_OK));
  assert(!strcmp(mg_dialog(window, 3, "Accept color", "#12cd78"), "#12CD78"));
}

static gboolean activate_scoped_button(gpointer control) {
  Node *button = control;
  gtk_button_clicked(GTK_BUTTON(button->widget));
  return G_SOURCE_REMOVE;
}

static void test_scoped_modal(void) {
  GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  GtkWidget *overlay = gtk_overlay_new();
  GtkWidget *canvas = gtk_drawing_area_new();
  gtk_widget_set_can_focus(canvas, TRUE);
  gtk_container_add(GTK_CONTAINER(window), overlay);
  gtk_container_add(GTK_CONTAINER(overlay), canvas);
  Node *surface = mg_attach_surface(window, GTK_OVERLAY(overlay), 410);
  assert(surface);
  Node *hosted = mg_create("Button", surface, 413, "Surface action", 10, 10, 85, 30);
  assert(hosted);
  gtk_widget_show_all(window);
  gtk_widget_grab_focus(hosted->widget);
  assert(gtk_window_get_focus(GTK_WINDOW(window)) == hosted->widget);
  mg_show(hosted, 0);
  assert(gtk_window_get_focus(GTK_WINDOW(window)) == canvas);
  mg_show(hosted, 1);
  gtk_widget_grab_focus(hosted->widget);
  mg_destroy(hosted);
  assert(gtk_window_get_focus(GTK_WINDOW(window)) == canvas);

  Node *dialog = mg_create_scoped(surface, "Window", NULL, 411, "Dialog",
                                  60, 60, 220, 100);
  assert(dialog);
  Node *button = mg_create("Button", dialog, 412, "OK", 10, 10, 80, 30);
  assert(button);
  mg_modal(dialog, surface, 1);
  assert(gtk_window_get_modal(GTK_WINDOW(dialog->widget)));
  assert(gtk_window_get_transient_for(GTK_WINDOW(dialog->widget)) == GTK_WINDOW(window));
  mg_show(dialog, 1);
  for (int i = 0; i < 32 && mg_poll_surface(surface, 0); i++) {}

  // A hosted modal waits on the scoped loop, even when GTK originally had
  // nothing queued for this surface.
  g_idle_add(activate_scoped_button, button);
  gboolean activated = FALSE;
  for (int i = 0; i < 32 && !activated; i++) {
    int kind = mg_poll_surface(surface, i == 0);
    activated = kind == 1 && mg_event(0) == 412;
  }
  assert(activated);
  for (int kind; (kind = mg_poll(0));)
    assert(kind != 1 || mg_event(0) != 412);
  mg_release_surface(surface);
  assert(gtk_widget_get_mapped(window));
  gtk_widget_destroy(window);
}

int main(void) {
  assert(mg_init());
  test_scoped_modal();
  test_canvas();
  Node *window = mg_create("Window", NULL, 1, "Backend test", 0, 0, 640, 480);
  Node *button = mg_create("Button", window, 2, "Click", 10, 10, 100, 30);
  Node *entry = mg_create("TextBox", window, 3, "before", 10, 50, 180, 30);
  Node *tree = mg_create("TreeView", window, 4, "", 10, 100, 200, 150);
  mg_add(tree, "Root");
  mg_add(tree, "  Child");
  GtkTreeIter root;
  assert(gtk_tree_model_get_iter_first(GTK_TREE_MODEL(tree->tree), &root));
  assert(gtk_tree_model_iter_n_children(GTK_TREE_MODEL(tree->tree), &root) ==
         1);
  Node *grid = mg_create("DataGrid", window, 5, "", 220, 100, 250, 150);
  mg_columns(grid, "Name\tValue");
  mg_add(grid, "Alpha\t1");
  mg_add(grid, "Beta\t2");
  assert(!strcmp(mg_cell(grid, 1, 1, "", 0), "2"));
  mg_cell(grid, 1, 1, "3", 1);
  assert(!strcmp(mg_cell(grid, 1, 1, "", 0), "3"));
  Node *tabs = mg_create("TabControl", window, 6, "", 10, 270, 400, 180);
  mg_add(tabs, "First");
  mg_add(tabs, "Second");
  Node *first = mg_create("Panel", tabs, 7, "", 0, 0, 380, 130);
  Node *second = mg_create("Panel", tabs, 8, "", 0, 0, 380, 130);
  assert(gtk_widget_get_parent(first->mount) !=
         gtk_widget_get_parent(second->mount));
  mg_bounds(first, 0, 0, 370, 120);
  assert(gtk_widget_get_parent(first->mount) ==
         gtk_notebook_get_nth_page(GTK_NOTEBOOK(tabs->widget), 0));
  mg_show(window, 1);
  drain();
  test_tool_window();
  test_native_styles(window);
  test_image_tray_and_color(window);
  test_rich_text_clipboard_actions(window);
  test_table_edits(window);
  drain();
  test_geometry(window);
  test_time_and_text(window);
  Node *progress = mg_create("ProgressBar", window, 11, "", 430, 10, 100, 20);
  mg_range(progress, 20, 220, 1);
  mg_value(progress, 120, 1);
  assert(gtk_progress_bar_get_fraction(GTK_PROGRESS_BAR(progress->widget)) ==
         0.5);
  assert(mg_value(progress, 0, 0) == 120);
  Node *split = mg_create("Splitter", window, 12, "", 420, 40, 5, 100);
  g_object_set_data(G_OBJECT(split->widget), "minigui-axis", "vertical");
  split_begin(NULL, 0, 0, split);
  split_drag(NULL, 20, 0, split);
  split_begin(NULL, 0, 0, split);
  split_drag(NULL, 5, 0, split);
  expect_event(4, 12);
  assert(mg_event(1) == 20);
  expect_event(4, 12);
  assert(mg_event(1) == 25);
  drain();
  gtk_button_clicked(GTK_BUTTON(button->widget));
  expect_event(1, 2);
  drain();
  Node *check = mg_create("CheckBox", window, 13, "Check", 430, 150, 100, 25);
  gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check->widget), TRUE);
  int saw_value = 0;
  for (int kind; (kind = mg_poll(0));)
    if (kind == 4 && mg_event(0) == 13 && mg_event(1) == 1)
      saw_value = 1;
  assert(saw_value && mg_value(check, 0, 0) == 1);
  Node *menu = mg_create("ContextMenu", window, 14, "", 0, 0, 1, 1);
  mg_add(menu, "Old");
  mg_clear(menu);
  mg_add(menu, "New");
  GList *items = gtk_container_get_children(GTK_CONTAINER(menu->widget));
  assert(g_list_length(items) == 1);
  assert(!strcmp(gtk_menu_item_get_label(GTK_MENU_ITEM(items->data)), "New"));
  g_list_free(items);
  gtk_entry_set_text(GTK_ENTRY(entry->widget), "after");
  gtk_entry_set_text(GTK_ENTRY(entry->widget), "again");
  g_signal_emit_by_name(entry->widget, "activate");
  gtk_entry_set_text(GTK_ENTRY(entry->widget), "later 🚀");
  expect_event(2, 3);
  assert(!strcmp(mg_event_text(), "after"));
  expect_event(2, 3);
  assert(!strcmp(mg_event_text(), "again"));
  expect_event(11, 3);
  assert(!strcmp(mg_event_text(), "again"));
  expect_event(2, 3);
  assert(!strcmp(mg_event_text(), "later 🚀"));
  assert(!strcmp(mg_get_text(entry), "later 🚀"));
  mg_text(entry, "updated");
  for (int kind; (kind = mg_poll(0));)
    assert(kind != 2 || mg_event(0) != 3);
  assert(mg_property(entry, "tabIndex", "", 2));
  assert(mg_property(button, "tabIndex", "", 1));
  Node *editable = mg_create("EditableComboBox", window, 15, "", 430, 200, 150, 25);
  gdk_window_focus(gtk_widget_get_window(window->widget), GDK_CURRENT_TIME);
  gdk_display_sync(gdk_display_get_default());
  drain();
  gtk_widget_grab_focus(button->widget);
  assert(gtk_widget_child_focus(window->host, GTK_DIR_TAB_FORWARD));
  assert(gtk_window_get_focus(GTK_WINDOW(window->widget)) == entry->widget);
  assert(gtk_widget_child_focus(window->host, GTK_DIR_TAB_BACKWARD));
  assert(gtk_window_get_focus(GTK_WINDOW(window->widget)) == button->widget);
  GList *focus_chain = NULL;
  G_GNUC_BEGIN_IGNORE_DEPRECATIONS
  assert(gtk_container_get_focus_chain(GTK_CONTAINER(window->host), &focus_chain));
  G_GNUC_END_IGNORE_DEPRECATIONS
  assert(g_list_nth_data(focus_chain, 0) == button->mount);
  assert(g_list_nth_data(focus_chain, 1) == entry->mount);
  assert(g_list_find(focus_chain, editable->mount));
  g_list_free(focus_chain);
  mg_add(editable, "first");
  mg_add(editable, "second");
  assert(GTK_IS_ENTRY(entry_widget(editable->widget)));
  assert(mg_property(editable, "focus", "", 0));
  assert(gtk_window_get_focus(GTK_WINDOW(window->widget)) == entry_widget(editable->widget));
  drain();
  gtk_combo_box_set_active(GTK_COMBO_BOX(editable->widget), 0);
  gtk_combo_box_set_active(GTK_COMBO_BOX(editable->widget), 1);
  int selections = 0;
  for (int kind; (kind = mg_poll(0));) {
    if (mg_event(0) != 15)
      continue;
    assert(kind != 2);
    if (kind == 3) {
      assert(selections < 2 && mg_event(1) == selections);
      assert(!strcmp(mg_event_text(), selections ? "second" : "first"));
      selections++;
    }
  }
  assert(selections == 2);
  assert(!strcmp(mg_selected_text(editable), "second"));
  int edit_end = 6;
  gtk_editable_insert_text(GTK_EDITABLE(entry_widget(editable->widget)), "!", 1, &edit_end);
  expect_event(2, 15);
  assert(!strcmp(mg_event_text(), "second!"));
  mg_text(editable, "typed");
  assert(!strcmp(mg_get_text(editable), "typed"));
  Node *number = mg_create("NumberBox", window, 16, "5", 430, 230, 120, 25);
  assert(GTK_IS_ENTRY(number->widget) && !GTK_IS_SPIN_BUTTON(number->widget));
  mg_range(number, 0, 100, 1);
  assert(mg_value(number, 200, 1) == 100);
  int insertion = 3;
  gtk_editable_insert_text(GTK_EDITABLE(number->widget), "x", 1, &insertion);
  assert(!strcmp(mg_get_text(number), "100"));
  Node *spin = mg_create("SpinBox", window, 92, "", 430, 260, 120, 25);
  mg_range(spin, 0, 100, 3);
  mg_value(spin, 5, 1);
  drain();
  int spin_start = 0;
  gtk_editable_insert_text(GTK_EDITABLE(spin->widget), "1", 1, &spin_start);
  g_signal_emit_by_name(spin->widget, "change-value", GTK_SCROLL_STEP_UP);
  int edits = 0;
  for (int kind; (kind = mg_poll(0));) {
    if (mg_event(0) != 92)
      continue;
    assert(kind != 4);
    if (kind == 2) {
      assert(edits < 2);
      assert(!strcmp(mg_event_text(), edits ? "18" : "15"));
      edits++;
    }
  }
  assert(edits == 2 && !strcmp(mg_get_text(spin), "18"));
  GtkTreePath *root_path = gtk_tree_path_new_from_indices(0, -1);
  assert(!gtk_tree_view_row_expanded(GTK_TREE_VIEW(tree->widget), root_path));
  gtk_tree_view_expand_row(GTK_TREE_VIEW(tree->widget), root_path, FALSE);
  gtk_tree_path_free(root_path);
  GtkTreePath *path = gtk_tree_path_new_from_string("0:0");
  gtk_tree_selection_select_path(
      gtk_tree_view_get_selection(GTK_TREE_VIEW(tree->widget)), path);
  gtk_tree_path_free(path);
  expect_event(3, 4);
  assert(mg_event(1) == 0 && mg_selection(tree, 0, 0) == 0);
  assert(!strcmp(mg_event_text(), "Child"));
  assert(!strcmp(mg_get_text(tree), "Child"));
  assert(mg_selection(tree, 0, 1) == 0);
  assert(!strcmp(mg_get_text(tree), "Root"));
  for (int kind; (kind = mg_poll(0));)
    assert(kind != 3 || mg_event(0) != 4);
  mg_show(button, 0);
  mg_show(window, 1);
  assert(!gtk_widget_get_visible(button->widget));
  GtkAllocation allocation;
  gtk_widget_get_allocation(window->widget, &allocation);
  assert(allocation.width < 1000 && allocation.height < 1000);
  mg_shutdown();
  assert(mg_init());
  window = mg_create("Window", NULL, 10, "Second application", 0, 0, 200, 100);
  assert(mg_alive(window));
  mg_shutdown();
  puts("PASS: GTK signals, tree hierarchy, table edits, notebook parenting, "
       "visibility, disposal");
  return 0;
}
