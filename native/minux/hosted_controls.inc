// Copyright 2026 Nils Kopal. SPDX-License-Identifier: Apache-2.0
// Included by minigui_minux.cpp to share its retained controls, event IDs,
// modal stack and application lifetime with the plain desktop backend.
static Node *popup;
static int pointerX, pointerY;
struct Bounds {
    int x, y, w, h;
    bool contains(int a, int b) const { return a >= x && b >= y && a < x + w && b < y + h; }
};

static unsigned parseColor(const char *s, unsigned fallback) {
    if (!s || *s != '#' || strlen(s) != 7)
        return fallback;
    unsigned rgb = 0;
    for (++s; *s; s++) {
        int digit = *s >= '0' && *s <= '9' ? *s - '0' : (*s | 32) - 'a' + 10;
        if (digit < 0 || digit > 15)
            return fallback;
        rgb = (rgb << 4) + digit;
    }
    return rgb;
}
static int hostProperty(Node *n, const char *key, const char *value, int number) {
    if (!strcmp(key, "foreground"))
        n->fg = parseColor(value, n->fg);
    else if (!strcmp(key, "background"))
        n->bg = parseColor(value, n->bg);
    else if (!strcmp(key, "border")) {
        n->border = parseColor(value, n->border);
        n->borderWidth = number;
    } else if (!strcmp(key, "fontSpec")) {
        n->size = number / 1000;
        n->weight = number % 1000;
    } else if (!strcmp(key, "wrapText"))
        n->wrap = number;
    else if (!strcmp(key, "palette") && number >= 0 && number < 9)
        n->palette[number] = parseColor(value, n->palette[number]);
    else if (!strcmp(key, "focus"))
        focusNode = n;
    else if (!strcmp(key, "default") && n->parent)
        n->parent->defaultButton = n;
    else
        return 0;
    return 1;
}
static bool panel(Node *n) { return n != window && (n->type == -1 || n->type == GuiWidgetDialog); }
// Dialogs share this one surface. Keep requested dimensions where possible.
// For an oversized dialog transform both edges with the same mapping for
// painting, dropdown placement and pointer hit testing.
static void fitAxis(int &offset, int &length, int dialog, int viewport) {
    if (dialog <= viewport) {
        offset += (viewport - dialog) / 2;
        return;
    }
    const int margin = viewport > 24 ? 6 : 0;
    const int extent = viewport - 2 * margin;
    int start = (int)((int64_t)offset * extent / dialog);
    int end = (int)(((int64_t)offset + length) * extent / dialog);
    offset = margin + start;
    length = end - start;
}
static Bounds bounds(Node *n, int w, int h) {
    Bounds r = {0, 0, n->width, n->height};
    for (Node *p = n; p && p != window; p = p->parent) {
        if (panel(p)) {
            if (popup == p) {
                r.x += pointerX + p->width <= w ? pointerX : (w > p->width ? w - p->width : 0);
                r.y += pointerY + p->height <= h ? pointerY : (h > p->height ? h - p->height : 0);
                break;
            }
            fitAxis(r.x, r.w, p->width, w);
            fitAxis(r.y, r.h, p->height, h);
            break;
        }
        r.x += p->x;
        r.y += p->y;
    }
    return r;
}
static bool interactive(Node *n) {
    return n->enabled && visible(n) && (!modal_node || descendant(n, modal_node)) &&
           (n->type == GuiWidgetButton || n->type == GuiWidgetTextBox || n->type == GuiWidgetDropdown ||
            n->type == GuiWidgetListView || n->type == GuiWidgetCheckbox);
}
static void borderBox(void *s, Bounds r, unsigned bg, unsigned edge, int radius = 0) {
    hostBox(s, r.x, r.y, r.w, r.h, edge, radius);
    hostBox(s, r.x + 1, r.y + 1, r.w - 2, r.h - 2, bg, radius ? radius - 1 : 0);
}
static void wrapped(void *s, Bounds r, Node *n) {
    // Retain explicit newlines in messages, especially verification prompts.
    const char *p = n->text;
    int lineHeight = n->size + 4;
    char line[1024];
    while (*p && r.h >= lineHeight) {
        int len = 0, space = 0;
        while (p[len] && p[len] != '\n' && len < 1023) {
            if (p[len] == ' ')
                space = len;
            do {
                line[len] = p[len];
                ++len;
            } while ((p[len] & 192) == 128 && len < 1023);
            line[len] = 0;
            if (hostWidth(line, n->size, n->weight) > r.w) {
                if (space)
                    len = space;
                break;
            }
        }
        line[len] = 0;
        hostText(s, r.x, r.y, r.w, lineHeight, line, n->fg, n->size, n->weight);
        p += len;
        if (*p == '\n' || *p == ' ')
            ++p;
        r.y += lineHeight;
        r.h -= lineHeight;
    }
}
static void paintRows(void *s, Node *n, Bounds r) {
    borderBox(s, r, n->bg, n->border);
    for (int i = n->first, y = r.y + 1; i < n->count && y + 22 <= r.y + r.h; i++, y += 22) {
        if (i == n->selected)
            hostBox(s, r.x + 1, y, r.w - 2, 22, 0x243f5e);
        int size = n->size;
        while (size > 11 && hostWidth(n->rows[i], size, n->weight) > r.w - 12)
            --size;
        hostText(s, r.x + 6, y, r.w - 12, 22, n->rows[i], n->fg, size, n->weight);
    }
}
static Bounds dropdown(Node *n, int w, int h) {
    Bounds r = bounds(n, w, h);
    int height = 2 + (n->count < 10 ? n->count : 10) * 22;
    r.y += r.y + r.h + height <= h ? r.h : -height;
    r.h = height;
    return r;
}
static void paintField(void *s, Node *n, Bounds r) {
    borderBox(s, r, n->bg, focusNode == n ? 0x4884ef : n->border);
    if (strcmp(n->kind, "PasswordBox") && (n->readonly || !strcmp(n->kind, "TextArea"))) {
        wrapped(s, {r.x + 5, r.y + 4, r.w - 10, r.h - 5}, n);
        return;
    }
    char display[sizeof(n->text)];
    int len = strlen(n->text);
    if (!strcmp(n->kind, "PasswordBox")) {
        memset(display, '*', len);
        display[len] = 0;
    } else
        memcpy(display, n->text, len + 1);
    int cursor = n->cursor > len ? len : n->cursor;
    char end = display[cursor];
    display[cursor] = 0;
    int start = 0, dx = hostWidth(display, n->size, n->weight);
    while (start < cursor && dx > r.w - 16) {
        do {
            ++start;
        } while ((display[start] & 192) == 128);
        dx = hostWidth(display + start, n->size, n->weight);
    }
    display[cursor] = end;
    hostText(s, r.x + 7, r.y, r.w - 14, r.h, display + start, n->fg, n->size, n->weight);
    if (focusNode == n)
        hostBox(s, r.x + 7 + dx, r.y + 6, 1, r.h - 12, n->fg);
}
bool hostDirty() { return window && dirty; }
void hostPaint(void *s, int w, int h) {
    dirty = 0;
    for (size_t i = 0; i < count; ++i) {
        Node *n = nodes[i];
        if (n == window || !visible(n))
            continue;
        Bounds r = bounds(n, w, h);
        if (panel(n)) {
            hostBox(s, r.x - 3, r.y - 2, r.w + 6, r.h + 6, 0x101318, 4);
            borderBox(s, r, n->bg, n->border);
            if (n->type == GuiWidgetDialog)
                hostText(s, r.x + 18, r.y + 10, r.w - 36, 28, n->text, n->fg, 18, 600);
        } else if (n->type == GuiWidgetButton) {
            unsigned *p = n->palette;
            int idx = !n->enabled ? 6 : pressedNode == n ? 3 : hoverNode == n ? 2 : 1;
            borderBox(s, r, p[idx], focusNode == n ? 0x5597ff : p[n->enabled ? 4 : 7], 5);
            hostText(s, r.x + 3, r.y, r.w - 6, r.h, n->text, p[n->enabled ? 5 : 8], n->size, n->weight, true);
        } else if (n->type == GuiWidgetTextBox)
            paintField(s, n, r);
        else if (n->type == GuiWidgetListView)
            paintRows(s, n, r);
        else if (n->type == GuiWidgetDropdown) {
            borderBox(s, r, n->bg, focusNode == n ? 0x4884ef : n->border);
            if (n->selected >= 0 && n->selected < n->count)
                hostText(s, r.x + 7, r.y, r.w - 32, r.h, n->rows[n->selected], n->fg, n->size, n->weight);
            int x = r.x + r.w - 15, y = r.y + r.h / 2;
            hostLine(s, x - 4, y - 2, x, y + 2, n->fg);
            hostLine(s, x, y + 2, x + 4, y - 2, n->fg);
        } else if (n->type == GuiWidgetLabel) {
            hostBox(s, r.x, r.y, r.w, r.h, n->bg);
            if (n->wrap && r.h >= 2 * (n->size + 4))
                wrapped(s, r, n);
            else
                hostText(s, r.x, r.y, r.w, r.h, n->text, n->fg, n->size, n->weight);
        } else if (n->type == GuiWidgetCheckbox) {
            borderBox(s, {r.x, r.y + 4, 16, 16}, n->value ? 0x2f6fe4 : n->bg, n->border);
            hostText(s, r.x + 22, r.y, r.w - 22, r.h, n->text, n->fg, n->size, n->weight);
        }
        for (int j = 0; j < n->ops; ++j) {
            DrawOp &d = n->drawing[j];
            if (d.op == 1)
                hostLine(s, r.x + d.x, r.y + d.y, r.x + d.w, r.y + d.h, d.color);
            if (d.op == 2)
                hostBox(s, r.x + d.x, r.y + d.y, d.w, d.h, d.color);
            if (d.op == 3)
                hostText(s, r.x + d.x, r.y + d.y, r.w - d.x, 18, d.text, d.color, 14, 400);
        }
    }
    if (comboNode && visible(comboNode))
        paintRows(s, comboNode, dropdown(comboNode, w, h));
}
static bool pushEvent(Node *n, int type, int value = 0) {
    event_id = n->id;
    event_type = type;
    event_value = value;
    event_extra = 0;
    event_text[0] = 0;
    dirty = 1;
    return true;
}
static void selectFocus(bool reverse) {
    size_t i = 0;
    while (i < count && nodes[i] != focusNode)
        ++i;
    if (i == count)
        i = reverse ? 0 : count - 1;
    for (size_t j = 0; j < count; ++j) {
        i = (i + (reverse ? count - 1 : 1)) % count;
        if (interactive(nodes[i]) && !nodes[i]->readonly) {
            focusNode = nodes[i];
            dirty = 1;
            return;
        }
    }
}
static bool selectRow(Node *n, int i) {
    if (i < 0 || i >= n->count)
        return true;
    n->selected = i;
    int rows = n->type == GuiWidgetDropdown ? 10 : (n->height - 2) / 22;
    if (i < n->first)
        n->first = i;
    else if (rows > 0 && i >= n->first + rows)
        n->first = i - rows + 1;
    return pushEvent(n, 3, i);
}
static bool editKey(Node *n, int key, int mod, int ch) {
    if (n->readonly)
        return true;
    int len = strlen(n->text);
    int &at = n->cursor;
    if (at > len)
        at = len;
    int prev = at, next = at;
    if (prev > 0) {
        do {
            --prev;
        } while ((n->text[prev] & 192) == 128);
    }
    if (next < len) {
        do {
            ++next;
        } while ((n->text[next] & 192) == 128);
    }
    if (ch >= 32 && ch <= 126 && len + 1 < (int)sizeof(n->text)) {
        memmove(n->text + at + 1, n->text + at, len - at + 1);
        n->text[at++] = ch;
    } else if (!ch && ((key == 8 && at > 0) || (key == 46 && at < len))) {
        int a = key == 8 ? prev : at, b = key == 8 ? at : next;
        memmove(n->text + a, n->text + b, len - b + 1);
        memset(n->text + len - (b - a), 0, b - a + 1);
        at = a;
    } else if ((mod & 2) && (key == 'u' || key == 'U')) {
        memset(n->text, 0, sizeof(n->text));
        at = 0;
    } else {
        if (!ch && key == 37)
            at = prev;
        if (!ch && key == 39)
            at = next;
        if (!ch && key == 36)
            at = 0;
        if (!ch && key == 35)
            at = len;
        dirty = 1;
        return true;
    }
    return pushEvent(n, 2);
}
static bool handleKey(int *p) {
    int key = p[0], ch = p[4];
    Node *f = focusNode;
    if (f && !interactive(f))
        f = focusNode = 0;
    if (!modal_node && !f)
        return false;
    if (!ch && key == 27) {
        if (comboNode) {
            comboNode = 0;
            dirty = 1;
            return true;
        }
        if (modal_node)
            return pushEvent(modal_node, 5);
    }
    if (popup && !ch && (key == 38 || key == 40)) {
        selectFocus(key == 38);
        return true;
    }
    if (!ch && key == 9 && modal_node) {
        comboNode = 0;
        selectFocus(p[3] & 1);
        return true;
    }
    if (!ch && key == 13) {
        if (comboNode) {
            comboNode = 0;
            dirty = 1;
            return true;
        }
        if (f && f->type == GuiWidgetButton)
            return pushEvent(f, 1);
        if (modal_node && modal_node->defaultButton && interactive(modal_node->defaultButton))
            return pushEvent(modal_node->defaultButton, 1);
        return modal_node;
    }
    if (f && f->type == GuiWidgetTextBox)
        return editKey(f, key, p[3], ch);
    if (f && f->type == GuiWidgetButton && ch == ' ')
        return pushEvent(f, 1);
    if (f && !ch && (key == 38 || key == 40) &&
        (f->type == GuiWidgetDropdown || f->type == GuiWidgetListView))
        return selectRow(f, f->selected + (key == 38 ? -1 : 1));
    return modal_node;
}
bool hostInput(int kind, int *p, int w, int h) {
    if (!window)
        return false;
    if (kind == 1 && modal_node)
        return pushEvent(modal_node, 5);
    if (kind == 3) {
        window->width = p[1];
        window->height = p[2];
        dirty = 1;
        return false;
    }
    if (kind == 10)
        return handleKey(p);
    if (kind < 6 || kind > 8)
        return false;
    int x = p[1], y = p[2];
    if (!popup) {
        pointerX = x;
        pointerY = y;
    } else if (kind == 6 && !bounds(popup, w, h).contains(x, y)) {
        return pushEvent(popup, 5);
    }
    if (comboNode) {
        Bounds r = dropdown(comboNode, w, h);
        if (kind == 6) {
            Node *n = comboNode;
            comboNode = 0;
            dirty = 1;
            if (r.contains(x, y))
                return selectRow(n, n->first + (y - r.y) / 22);
        }
        return true;
    }
    Node *hit = 0;
    for (size_t i = count; i > 0; --i) {
        Node *n = nodes[i - 1];
        if (!visible(n) || !bounds(n, w, h).contains(x, y))
            continue;
        if (interactive(n)) {
            hit = n;
            break;
        }
        if (panel(n))
            break;
    }
    if (hoverNode != hit) {
        hoverNode = hit;
        dirty = 1;
    }
    if (kind == 6) {
        pressedNode = hit;
        if (hit && hit->parent != window)
            focusNode = hit;
        else
            focusNode = 0;
        dirty = 1;
        if (hit && hit->type == GuiWidgetListView)
            return selectRow(hit, hit->first + (y - bounds(hit, w, h).y) / 22);
    } else if (kind == 7) {
        Node *down = pressedNode;
        pressedNode = 0;
        if (down)
            dirty = 1;
        if (down && hit == down) {
            if (hit->type == GuiWidgetButton)
                return pushEvent(hit, 1);
            if (hit->type == GuiWidgetDropdown)
                comboNode = hit;
            if (hit->type == GuiWidgetCheckbox) {
                hit->value = !hit->value;
                return pushEvent(hit, 4, hit->value);
            }
        }
    }
    return hit || modal_node;
}
static int hostPoll(int wait) {
    // Owner-drawn content polls the pipe itself. A modal loop instead owns
    // both acknowledgement processing and all input until the dialog ends.
    while (!event_type && modal_node) {
        if (dirty && !hostRefresh()) {
            pushEvent(modal_node, 5);
            break;
        }
        int packet[5] = {};
        int k = hostRead(packet);
        if (k < 0) {
            pushEvent(modal_node, 5);
            break;
        }
        if (k > 0)
            hostInput(k, packet, window->width, window->height);
        memset(packet, 0, sizeof(packet));
        if (!wait)
            break;
        if (!k)
            usleep(8000);
    }
    int type = event_type;
    event_type = 0;
    return type;
}

// Same tab-delimited command id, check state and label as the GTK backend.
extern "C" int64_t mg_choose_menu(void *owner, const char *items) {
    if (!hostSurface() || !valid(owner) || !items || !*items)
        return 0;
    const int base = 0x7ffe0000;
    int ids[64], rows = 0, top = 5, result = 0;
    Node *menu = (Node *)mg_create("Dialog", owner, base, "", 0, 0, 320, 10);
    if (!menu)
        return 0;
    popup = menu;
    bool ok = true;
    while (*items && rows < 64) {
        char *end;
        long id = strtol(items, &end, 10);
        if (id < 0 || id > INT32_MAX || end == items || *end != '\t' || !end[1] || end[2] != '\t') {
            ok = false;
            break;
        }
        bool checked = end[1] == '1';
        const char *label = end + 3;
        const char *stop = strchr(label, '\n');
        size_t length = stop ? (size_t)(stop - label) : strlen(label);
        items = label + length + !!stop;
        if (!id) {
            top += 6;
            continue;
        }
        char caption[1024] = {};
        if (length > sizeof(caption) - 5) {
            ok = false;
            break;
        }
        if (checked)
            strcpy(caption, "[x] ");
        memcpy(caption + strlen(caption), label, length);
        if (!mg_create("Button", menu, base + 1 + rows, caption, 5, top, 310, 30)) {
            ok = false;
            break;
        }
        ids[rows++] = id;
        top += 31;
    }
    menu->height = top + 4;
    mg_modal(menu, owner, 1);
    while (ok && rows && !*items) {
        int type = mg_poll(1);
        if (!type || type == 5)
            break;
        if (type == 1 && event_id > base && event_id <= base + rows) {
            result = ids[event_id - base - 1];
            break;
        }
    }
    mg_modal(menu, owner, 0);
    popup = nullptr;
    mg_destroy(menu);
    return result;
}
