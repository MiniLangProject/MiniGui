/* SPDX-License-Identifier: Apache-2.0 */
#include <gtk/gtk-a11y.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

enum { ENABLED = 1, FOCUSABLE = 2, INVOKABLE = 4 };
enum { INVOKE = 1, FOCUS = 2 };
enum { MAX_NODES = 8192, MAX_REQUESTS = 256 };

typedef struct {
    int id, parent, index, x, y, width, height;
    unsigned flags;
    AtkRole role;
    char *name, *description, *stable_id;
    int previous_parent, previous_index;
    unsigned previous_flags;
    gboolean placement_changed, relocated;
} AccessibleItem;

typedef struct {
    GtkDrawingArea parent;
    GHashTable *nodes;
    GHashTable *pending_by_id;
    GPtrArray *pending;
    GQueue requests;
    int root, focused, pending_focus;
} MiniGuiCanvas;

typedef struct { GtkDrawingAreaClass parent; } MiniGuiCanvasClass;
typedef struct { GtkWidgetAccessible parent; } MiniGuiCanvasAccessible;
typedef struct { GtkWidgetAccessibleClass parent; } MiniGuiCanvasAccessibleClass;

typedef struct {
    AtkObject parent;
    MiniGuiCanvas *canvas;
    GArray *children;
    int id, parent_id, index;
    int x, y, width, height;
    unsigned flags;
} AccessibleNode;

typedef struct { AtkObjectClass parent; } AccessibleNodeClass;
typedef struct { int32_t id, action; } AccessibleRequest;

static void init_component(AtkComponentIface *iface);
static void init_action(AtkActionIface *iface);
static void init_canvas_component(AtkComponentIface *iface);

G_DEFINE_TYPE(MiniGuiCanvas, minigui_canvas, GTK_TYPE_DRAWING_AREA)
G_DEFINE_TYPE_WITH_CODE(MiniGuiCanvasAccessible, minigui_canvas_accessible, GTK_TYPE_WIDGET_ACCESSIBLE,
    G_IMPLEMENT_INTERFACE(ATK_TYPE_COMPONENT, init_canvas_component))
G_DEFINE_TYPE_WITH_CODE(AccessibleNode, accessible_node, ATK_TYPE_OBJECT,
    G_IMPLEMENT_INTERFACE(ATK_TYPE_COMPONENT, init_component)
    G_IMPLEMENT_INTERFACE(ATK_TYPE_ACTION, init_action))

/* Accessed through the owning GTK main context, including AT-SPI requests. */
static AccessibleNode *find_node(MiniGuiCanvas *canvas, int id)
{
    return canvas && canvas->nodes ? g_hash_table_lookup(canvas->nodes, GINT_TO_POINTER(id)) : NULL;
}

static AtkObject *parent_object(MiniGuiCanvas *canvas, int parent_id)
{
    if (!canvas) return NULL;
    return parent_id ? ATK_OBJECT(find_node(canvas, parent_id)) :
        gtk_widget_get_accessible(GTK_WIDGET(canvas));
}

static AtkObject *node_parent(AtkObject *object)
{
    AccessibleNode *node = (AccessibleNode *)object;
    return parent_object(node->canvas, node->parent_id);
}

static gint node_index(AtkObject *object)
{
    AccessibleNode *node = (AccessibleNode *)object;
    return node->canvas ? node->index : -1;
}

static gint node_count(AtkObject *object)
{
    AccessibleNode *node = (AccessibleNode *)object;
    return node->canvas ? (int)node->children->len : 0;
}

static AtkObject *node_child(AtkObject *object, gint index)
{
    AccessibleNode *node = (AccessibleNode *)object;
    if (index < 0 || index >= node_count(object)) return NULL;
    AccessibleNode *child = find_node(node->canvas, g_array_index(node->children, int, index));
    return child ? g_object_ref(ATK_OBJECT(child)) : NULL;
}

static gboolean showing(AccessibleNode *node)
{
    return node->canvas && node->width > 0 && node->height > 0 &&
        gtk_widget_get_mapped(GTK_WIDGET(node->canvas));
}

static AtkStateSet *node_states(AtkObject *object)
{
    AccessibleNode *node = (AccessibleNode *)object;
    AtkStateSet *states = atk_state_set_new();
    if (!node->canvas) {
        atk_state_set_add_state(states, ATK_STATE_DEFUNCT);
        return states;
    }
    if (node->flags & ENABLED) {
        atk_state_set_add_state(states, ATK_STATE_ENABLED);
        atk_state_set_add_state(states, ATK_STATE_SENSITIVE);
    }
    if (node->flags & FOCUSABLE) atk_state_set_add_state(states, ATK_STATE_FOCUSABLE);
    if (gtk_widget_get_visible(GTK_WIDGET(node->canvas))) atk_state_set_add_state(states, ATK_STATE_VISIBLE);
    if (showing(node)) atk_state_set_add_state(states, ATK_STATE_SHOWING);
    if (node->canvas->focused == node->id && gtk_widget_has_focus(GTK_WIDGET(node->canvas)))
        atk_state_set_add_state(states, ATK_STATE_FOCUSED);
    return states;
}

static void node_finalize(GObject *object)
{
    AccessibleNode *node = (AccessibleNode *)object;
    g_array_unref(node->children);
    G_OBJECT_CLASS(accessible_node_parent_class)->finalize(object);
}

static void accessible_node_class_init(AccessibleNodeClass *klass)
{
    G_OBJECT_CLASS(klass)->finalize = node_finalize;
    AtkObjectClass *object = ATK_OBJECT_CLASS(klass);
    object->get_parent = node_parent;
    object->get_index_in_parent = node_index;
    object->get_n_children = node_count;
    object->ref_child = node_child;
    object->ref_state_set = node_states;
}

static void accessible_node_init(AccessibleNode *node)
{
    node->children = g_array_new(FALSE, FALSE, sizeof(int));
}

static void node_extents(AtkComponent *component, gint *x, gint *y, gint *width, gint *height, AtkCoordType coord)
{
    AccessibleNode *node = (AccessibleNode *)component;
    *x = *y = G_MININT;
    *width = *height = 0;
    if (!node->canvas) return;
    GtkWidget *canvas = GTK_WIDGET(node->canvas);
    int scale = gtk_widget_get_scale_factor(canvas);
    int64_t left = (int64_t)floor((double)node->x / scale), top = (int64_t)floor((double)node->y / scale);
    *width = node->width > 0 ? (int)((int64_t)ceil(((double)node->x + node->width) / scale) - left) : 0;
    *height = node->height > 0 ? (int)((int64_t)ceil(((double)node->y + node->height) / scale) - top) : 0;
    if (coord == ATK_XY_PARENT) {
        AccessibleNode *parent = find_node(node->canvas, node->parent_id);
        *x = (int)CLAMP(left - (parent ? (int)floor((double)parent->x / scale) : 0), G_MININT, G_MAXINT);
        *y = (int)CLAMP(top - (parent ? (int)floor((double)parent->y / scale) : 0), G_MININT, G_MAXINT);
    } else if (gtk_widget_get_mapped(canvas)) {
        int origin_x, origin_y, unused_width, unused_height;
        atk_component_get_extents(ATK_COMPONENT(gtk_widget_get_accessible(canvas)), &origin_x, &origin_y,
            &unused_width, &unused_height, coord);
        if (origin_x != G_MININT) *x = (int)CLAMP(origin_x + left, G_MININT, G_MAXINT);
        if (origin_y != G_MININT) *y = (int)CLAMP(origin_y + top, G_MININT, G_MAXINT);
    }
}

static gboolean node_contains(AtkComponent *component, gint x, gint y, AtkCoordType coord)
{
    int left, top, width, height;
    node_extents(component, &left, &top, &width, &height, coord);
    return left != G_MININT && top != G_MININT && x >= left && y >= top &&
        (int64_t)x < (int64_t)left + width && (int64_t)y < (int64_t)top + height;
}

static AtkObject *hit_children(AtkObject *object, gint x, gint y, AtkCoordType coord)
{
    for (int i = atk_object_get_n_accessible_children(object) - 1; i >= 0; i--) {
        AtkObject *child = atk_object_ref_accessible_child(object, i);
        if (!child) continue;
        if (node_contains(ATK_COMPONENT(child), x, y, coord)) {
            int child_x = x, child_y = y;
            if (coord == ATK_XY_PARENT) {
                int left, top, width, height;
                node_extents(ATK_COMPONENT(child), &left, &top, &width, &height, coord);
                child_x -= left;
                child_y -= top;
            }
            AtkObject *descendant = hit_children(child, child_x, child_y, coord);
            if (!descendant) return child;
            g_object_unref(child);
            return descendant;
        }
        g_object_unref(child);
    }
    return NULL;
}

static AtkObject *node_hit(AtkComponent *component, gint x, gint y, AtkCoordType coord)
{
    return hit_children(ATK_OBJECT(component), x, y, coord);
}

static void init_canvas_component(AtkComponentIface *iface)
{
    iface->ref_accessible_at_point = node_hit;
}

static gboolean request(AccessibleNode *node, int action, unsigned flag)
{
    if (!node->canvas || !(node->flags & ENABLED) || !(node->flags & flag) ||
        g_queue_get_length(&node->canvas->requests) >= MAX_REQUESTS) return FALSE;
    AccessibleRequest *message = g_new(AccessibleRequest, 1);
    *message = (AccessibleRequest){ node->id, action };
    g_queue_push_tail(&node->canvas->requests, message);
    return TRUE;
}

static gboolean grab_node_focus(AtkComponent *component)
{
    return request((AccessibleNode *)component, FOCUS, FOCUSABLE);
}

static void init_component(AtkComponentIface *iface)
{
    iface->get_extents = node_extents;
    iface->contains = node_contains;
    iface->ref_accessible_at_point = node_hit;
    iface->grab_focus = grab_node_focus;
}

static gboolean perform_action(AtkAction *action, int index)
{
    return index == 0 && request((AccessibleNode *)action, INVOKE, INVOKABLE);
}

static int action_count(AtkAction *action)
{
    AccessibleNode *node = (AccessibleNode *)action;
    return node->canvas && (node->flags & INVOKABLE) ? 1 : 0;
}

static const char *action_name(AtkAction *action, int index)
{
    return index == 0 && action_count(action) ? "invoke" : NULL;
}

static void init_action(AtkActionIface *iface)
{
    iface->do_action = perform_action;
    iface->get_n_actions = action_count;
    iface->get_name = action_name;
    iface->get_localized_name = action_name;
}

static gint canvas_count(AtkObject *object)
{
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)gtk_accessible_get_widget(GTK_ACCESSIBLE(object));
    return canvas && canvas->root ? 1 : 0;
}

static AtkObject *canvas_child(AtkObject *object, gint index)
{
    if (index != 0 || canvas_count(object) == 0) return NULL;
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)gtk_accessible_get_widget(GTK_ACCESSIBLE(object));
    AccessibleNode *root = find_node(canvas, canvas->root);
    return root ? g_object_ref(ATK_OBJECT(root)) : NULL;
}

static void minigui_canvas_accessible_class_init(MiniGuiCanvasAccessibleClass *klass)
{
    AtkObjectClass *object = ATK_OBJECT_CLASS(klass);
    object->get_n_children = canvas_count;
    object->ref_child = canvas_child;
}

static void minigui_canvas_accessible_init(MiniGuiCanvasAccessible *accessible)
{
    (void)accessible;
}

static void free_item(gpointer data)
{
    AccessibleItem *item = data;
    g_free(item->name);
    g_free(item->description);
    g_free(item->stable_id);
    g_free(item);
}

static void invalidate_node(AccessibleNode *node)
{
    node->canvas = NULL;
    atk_object_notify_state_change(ATK_OBJECT(node), ATK_STATE_DEFUNCT, TRUE);
}

static void destroy_canvas(GtkWidget *widget)
{
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)widget;
    if (canvas->nodes) {
        GHashTableIter iter;
        gpointer value;
        canvas->root = canvas->focused = 0;
        g_hash_table_iter_init(&iter, canvas->nodes);
        while (g_hash_table_iter_next(&iter, NULL, &value)) invalidate_node(value);
        g_clear_pointer(&canvas->nodes, g_hash_table_unref);
        g_clear_pointer(&canvas->pending, g_ptr_array_unref);
        g_clear_pointer(&canvas->pending_by_id, g_hash_table_unref);
        while (!g_queue_is_empty(&canvas->requests)) g_free(g_queue_pop_head(&canvas->requests));
    }
    GTK_WIDGET_CLASS(minigui_canvas_parent_class)->destroy(widget);
}

static gboolean canvas_focus(GtkWidget *widget, GdkEventFocus *event, gpointer unused)
{
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)widget;
    AccessibleNode *node = find_node(canvas, canvas->focused);
    if (node) atk_object_notify_state_change(ATK_OBJECT(node), ATK_STATE_FOCUSED, event->in);
    return FALSE;
}

static void minigui_canvas_class_init(MiniGuiCanvasClass *klass)
{
    GtkWidgetClass *widget = GTK_WIDGET_CLASS(klass);
    widget->destroy = destroy_canvas;
    gtk_widget_class_set_accessible_type(widget, minigui_canvas_accessible_get_type());
    gtk_widget_class_set_accessible_role(widget, ATK_ROLE_DRAWING_AREA);
}

static void minigui_canvas_init(MiniGuiCanvas *canvas)
{
    g_signal_connect(canvas, "focus-in-event", G_CALLBACK(canvas_focus), NULL);
    g_signal_connect(canvas, "focus-out-event", G_CALLBACK(canvas_focus), NULL);
}

GtkWidget *mg_accessible_canvas_new(void)
{
    return g_object_new(minigui_canvas_get_type(), NULL);
}

static AtkRole element_role(const char *role)
{
    const struct { const char *name; AtkRole role; } roles[] = {
        { "button", ATK_ROLE_PUSH_BUTTON }, { "checkbox", ATK_ROLE_CHECK_BOX }, { "edit", ATK_ROLE_ENTRY },
        { "listItem", ATK_ROLE_LIST_ITEM }, { "list", ATK_ROLE_LIST }, { "tab", ATK_ROLE_PAGE_TAB_LIST },
        { "tabItem", ATK_ROLE_PAGE_TAB }, { "text", ATK_ROLE_LABEL }, { "tree", ATK_ROLE_TREE },
        { "treeItem", ATK_ROLE_TREE_ITEM }
    };
    for (gsize i = 0; i < G_N_ELEMENTS(roles); i++) if (!strcmp(role, roles[i].name)) return roles[i].role;
    return ATK_ROLE_PANEL;
}

/* The surface owns the GTK widget, so objects retained by clients become defunct when it closes. */
GtkWidget *mgs_accessibility_widget(void *surface);

int mgs_atk_begin(void *surface, int focused)
{
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)mgs_accessibility_widget(surface);
    if (!canvas->nodes) {
        canvas->nodes = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, g_object_unref);
        canvas->pending = g_ptr_array_new_with_free_func(free_item);
        canvas->pending_by_id = g_hash_table_new(g_direct_hash, g_direct_equal);
    }
    g_hash_table_remove_all(canvas->pending_by_id);
    g_ptr_array_set_size(canvas->pending, 0);
    canvas->pending_focus = focused;
    return TRUE;
}

int mgs_atk_add(void *surface, int id, int parent, const char *role, const char *name, const char *description,
                const char *stable_id, int x, int y, int width, int height, unsigned flags)
{
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)mgs_accessibility_widget(surface);
    if (!canvas->pending || canvas->pending->len >= MAX_NODES || id <= 0 ||
        g_hash_table_contains(canvas->pending_by_id, GINT_TO_POINTER(id)) ||
        (!parent && canvas->pending->len) ||
        (parent && !g_hash_table_contains(canvas->pending_by_id, GINT_TO_POINTER(parent)))) return FALSE;
    AccessibleItem *item = g_new0(AccessibleItem, 1);
    *item = (AccessibleItem){ .id = id, .parent = parent, .x = x, .y = y, .width = width, .height = height,
        .flags = flags, .role = element_role(role), .name = g_strdup(name), .description = g_strdup(description),
        .stable_id = g_strdup(stable_id), .previous_index = -1 };
    g_ptr_array_add(canvas->pending, item);
    g_hash_table_insert(canvas->pending_by_id, GINT_TO_POINTER(id), item);
    return TRUE;
}

static void publish_node(MiniGuiCanvas *canvas, AccessibleNode *node, AccessibleItem *item)
{
    node->canvas = canvas;
    node->id = item->id;
    node->parent_id = item->parent;
    node->index = item->index;
    node->x = item->x;
    node->y = item->y;
    node->width = item->width;
    node->height = item->height;
    node->flags = item->flags;
    AtkObject *object = ATK_OBJECT(node);
    const char *name = atk_object_get_name(object);
    const char *description = atk_object_get_description(object);
    if (g_strcmp0(name, item->name) != 0) atk_object_set_name(object, item->name);
    if (g_strcmp0(description, item->description) != 0) atk_object_set_description(object, item->description);
    if (atk_object_get_role(object) != item->role) atk_object_set_role(object, item->role);
    if (g_strcmp0(atk_object_get_accessible_id(object), item->stable_id) != 0)
        atk_object_set_accessible_id(object, item->stable_id);
}

static AtkObject *previous_parent(MiniGuiCanvas *canvas, GHashTable *previous, int id)
{
    if (id == 0) return gtk_widget_get_accessible(GTK_WIDGET(canvas));
    return ATK_OBJECT(g_hash_table_lookup(previous, GINT_TO_POINTER(id)));
}

int mgs_atk_commit(void *surface)
{
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)mgs_accessibility_widget(surface);
    if (!canvas->pending || canvas->pending->len == 0) return FALSE;
    GHashTable *previous = canvas->nodes;
    AccessibleNode *previous_focus = find_node(canvas, canvas->focused);
    canvas->nodes = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, g_object_unref);
    for (guint i = 0; i < canvas->pending->len; i++) {
        AccessibleItem *item = g_ptr_array_index(canvas->pending, i);
        AccessibleNode *node = g_hash_table_lookup(previous, GINT_TO_POINTER(item->id));
        if (node) {
            g_object_ref(node);
            item->previous_parent = node->parent_id;
            item->previous_index = node->index;
            item->previous_flags = node->flags;
            item->placement_changed = node->x != item->x || node->y != item->y ||
                node->width != item->width || node->height != item->height;
        } else {
            node = g_object_new(accessible_node_get_type(), NULL);
            atk_object_initialize(ATK_OBJECT(node), NULL);
        }
        g_object_freeze_notify(G_OBJECT(node));
        g_array_set_size(node->children, 0);
        AccessibleNode *parent = find_node(canvas, item->parent);
        if (parent) {
            item->index = parent->children->len;
            g_array_append_val(parent->children, item->id);
        } else {
            canvas->root = item->id;
        }
        item->relocated = item->previous_parent != item->parent || item->previous_index != item->index;
        publish_node(canvas, node, item);
        g_hash_table_insert(canvas->nodes, GINT_TO_POINTER(item->id), node);
    }
    AccessibleNode *focus = find_node(canvas, canvas->pending_focus);
    canvas->focused = focus ? focus->id : 0;
    if (focus != previous_focus && gtk_widget_has_focus(GTK_WIDGET(canvas))) {
        if (previous_focus) atk_object_notify_state_change(ATK_OBJECT(previous_focus), ATK_STATE_FOCUSED, FALSE);
        if (focus) atk_object_notify_state_change(ATK_OBJECT(focus), ATK_STATE_FOCUSED, TRUE);
    }

    GHashTableIter iter;
    gpointer value;
    g_hash_table_iter_init(&iter, previous);
    while (g_hash_table_iter_next(&iter, NULL, &value)) {
        AccessibleNode *node = value;
        if (find_node(canvas, node->id)) continue;
        AtkObject *parent = previous_parent(canvas, previous, node->parent_id);
        if (parent) g_signal_emit_by_name(parent, "children-changed::remove", node->index, node);
        invalidate_node(node);
    }
    for (guint i = 0; i < canvas->pending->len; i++) {
        AccessibleItem *item = g_ptr_array_index(canvas->pending, i);
        AtkObject *node = ATK_OBJECT(find_node(canvas, item->id));
        if (item->relocated) {
            if (item->previous_index >= 0) {
                AtkObject *parent = previous_parent(canvas, previous, item->previous_parent);
                if (parent) g_signal_emit_by_name(parent, "children-changed::remove", item->previous_index, node);
            }
            AtkObject *parent = atk_object_get_parent(node);
            if (parent) g_signal_emit_by_name(parent, "children-changed::add", item->index, node);
        }
        unsigned changed = item->flags ^ item->previous_flags;
        if (item->previous_index >= 0 && (changed & ENABLED)) {
            atk_object_notify_state_change(node, ATK_STATE_ENABLED, (item->flags & ENABLED) != 0);
            atk_object_notify_state_change(node, ATK_STATE_SENSITIVE, (item->flags & ENABLED) != 0);
        }
        if (item->previous_index >= 0 && (changed & FOCUSABLE))
            atk_object_notify_state_change(node, ATK_STATE_FOCUSABLE, (item->flags & FOCUSABLE) != 0);
        if (item->placement_changed) {
            AtkRectangle bounds;
            node_extents(ATK_COMPONENT(node), &bounds.x, &bounds.y, &bounds.width, &bounds.height, ATK_XY_SCREEN);
            g_signal_emit_by_name(node, "bounds-changed", &bounds);
        }
        g_object_thaw_notify(G_OBJECT(node));
    }
    g_hash_table_unref(previous);
    g_hash_table_remove_all(canvas->pending_by_id);
    g_ptr_array_set_size(canvas->pending, 0);
    return TRUE;
}

int mgs_atk_poll(void *surface, void *output)
{
    MiniGuiCanvas *canvas = (MiniGuiCanvas *)mgs_accessibility_widget(surface);
    AccessibleRequest *request_data = g_queue_pop_head(&canvas->requests);
    if (!request_data) return FALSE;
    memcpy(output, request_data, sizeof(*request_data));
    g_free(request_data);
    return TRUE;
}

void mgs_atk_focus(void *surface)
{
    gtk_widget_grab_focus(mgs_accessibility_widget(surface));
}
