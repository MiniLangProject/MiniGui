// Copyright 2026 Nils Kopal. SPDX-License-Identifier: Apache-2.0
// One owner-drawn MinUX desktop window. Only the UI thread touches this state.
// The compositor receives pixels, never the application's control values.
#include <common/interface_font_coverage.h>
#include <common/interface_font_coverage_18.h>
#include <common/interface_font_coverage_20.h>
#include <common/windows_keyboard_envelope.h>
#include <common/windows_paint_protocol.h>
#include "hosted.h"
#include "minux_font.h"
#include <errno.h>
#include <poll.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

namespace {
struct Rect {
    int left, top, right, bottom;
};
struct Surface {
    int w, h;
    Rect clip;
    unsigned *pixels, *composite;
    unsigned version, pending;
    bool dirty, failed, resized;
    char title[128], line[1024], input[4096];
    size_t used, at, count;
    MinuxPaintSharedRequest shared;
};
Surface *active;
int minInt(int a, int b) { return a < b ? a : b; }
int maxInt(int a, int b) { return a > b ? a : b; }
int edge(int start, int span) {
    long long value = (long long)start + span;
    return value > 4096 ? 4096 : value < 0 ? 0 : (int)value;
}
Rect inside(Rect r, int x, int y, int w, int h) {
    return {maxInt(r.left, x), maxInt(r.top, y), minInt(r.right, edge(x, w)), minInt(r.bottom, edge(y, h))};
}
bool resize(Surface *s, int w, int h) {
    if (w < 1 || h < 1 || w > 4096 || h > 4096 || w * h > MinuxPaintMemoryMaxBytes / 4)
        return false;
    if (s->w == w && s->h == h)
        return true;
    unsigned *next = (unsigned *)calloc((size_t)w * h, 4);
    if (!next)
        return false;
    free(s->composite);
    s->composite = nullptr;
    free(s->pixels);
    s->pixels = next;
    s->w = w;
    s->h = h;
    s->clip = {0, 0, w, h};
    s->dirty = false;
    return true;
}
void title(Surface *s, const char *label) {
    unsigned i = 0;
    for (; label && label[i] && i + 1 < sizeof(s->title); ++i)
        s->title[i] = (unsigned char)label[i] < 32 ? ' ' : label[i];
    s->title[i] = 0;
}
bool writeAll(const void *src, size_t n) {
    const char *p = (const char *)src;
    while (n) {
        ssize_t sent = write(1, p, n);
        if (sent < 0 && errno == EINTR)
            continue;
        if (sent <= 0)
            return false;
        p += sent;
        n -= sent;
    }
    return true;
}
bool release(Surface *s) {
    if (!s->shared.address)
        return true;
    // The release ioctl rejects a nonzero byte count or producer PID.
    MinuxPaintSharedRequest r = {};
    r.version = MinuxPaintSharedVersion;
    r.operation = MinuxPaintSharedRelease;
    r.address = s->shared.address;
    r.capability = s->shared.capability;
    if (ioctl(1, MinuxPaintSharedIoctl, &r) < 0)
        return false;
    s->shared = {};
    return true;
}
// Never reuse a shared raster before its matching ACK. Coalesce pending
// repaints in the private backbuffer, including while a window is covered.
bool flush(Surface *s) {
    if (s->failed)
        return false;
    if (!s->dirty || s->pending)
        return true;
    unsigned n = s->w * s->h * 4, revision = ++s->version;
    if (!revision)
        return false;
    const char *advertised = getenv("MINUX_DESKTOP_SHARED_PAINT");
    if (s->shared.bytes < n && advertised && !strcmp(advertised, "1")) {
        if (!release(s))
            return false;
        MinuxPaintSharedRequest r = {};
        r.version = MinuxPaintSharedVersion;
        r.operation = MinuxPaintSharedCreate;
        r.bytes = n;
        if (ioctl(1, MinuxPaintSharedIoctl, &r) == 0 && r.address && r.capability && r.bytes >= n)
            s->shared = r;
    }
    char header[144], scene[1024];
    int len;
    unsigned *frame;
    if (s->shared.address)
        frame = (unsigned *)(::uintptr_t)s->shared.address;
    else {
        if (!s->composite)
            s->composite = (unsigned *)malloc(n);
        if (!s->composite)
            return false;
        frame = s->composite;
    }
    memcpy(frame, s->pixels, n);
    unsigned *original = s->pixels;
    Rect saved = s->clip;
    s->clip = {0, 0, s->w, s->h};
    s->pixels = frame;
    hostPaint(s, s->w, s->h);
    s->pixels = original;
    s->clip = saved;
    if (s->shared.address) {
        __atomic_thread_fence(__ATOMIC_RELEASE);
        len =
            snprintf(header, sizeof(header), "PAINTSHMV1 1 %u %u %u 0 %u %u %u\n", revision, s->w, s->h,
                     s->shared.bytes, (unsigned)(s->shared.capability >> 32), (unsigned)s->shared.capability);
    } else {
        len = snprintf(header, sizeof(header), "PAINTMEMV1 1 %u %u %u %u\n", revision, s->w, s->h, n);
    }
    // A blank label under the paint surface is the desktop hit target.
    int bytes =
        snprintf(scene, sizeof(scene),
                 "BEGIN\nWINDOWGEN 1\nTITLE %s\nSTATUS \nCOLUMNS 80\nROWSVISIBLE 24\n"
                 "CLIENTWIDTH %d\nCLIENTHEIGHT %d\nROWS 0\nWIDGETS 2\nITEMS 0\n"
                 "WBEGIN\nID 2\nTYPE 1\nFLAGS 1\nRECT 0 0 %d %d\nVALUE 0\nVALUE1 0\n"
                 "ITEMSTART 0\nITEMCOUNT 0\nTEXT \nDETAIL \nWEND\n"
                 "WBEGIN\nID 1\nTYPE 22\nFLAGS 1\nRECT 0 0 %d %d\nVALUE 0\nVALUE1 %u\n"
                 "ITEMSTART 0\nITEMCOUNT 0\nTEXT %s\nDETAIL PAINTACKV1 1 0 1 %u 0\nWEND\nEND\n",
                 s->title, s->w, s->h, s->w, s->h, s->w, s->h, revision, MinuxPaintMemoryToken, revision);
    if (len <= 0 || (size_t)len >= sizeof(header) || bytes <= 0 || (size_t)bytes >= sizeof(scene) ||
        !writeAll(header, len) || (!s->shared.address && !writeAll(frame, n)) || !writeAll(scene, bytes))
        return false;
    s->pending = revision;
    s->dirty = false;
    return true;
}
unsigned rgba(unsigned rgb) {
    return 0xff000000U | ((rgb & 255U) << 16) | (rgb & 0xff00U) | ((rgb >> 16) & 255U);
}
unsigned *row(Surface *s, int y) { return s->pixels + (s->h - 1 - y) * s->w; }
void dot(Surface *s, int x, int y, unsigned color) {
    Rect b = s->clip;
    if (x >= b.left && y >= b.top && x < b.right && y < b.bottom)
        row(s, y)[x] = color;
}
int fontWidth(int size) { return size >= 20 ? 10 : size >= 18 ? 9 : 8; }
int glyph(const unsigned char *&p) {
    int c = *p++;
    if (c < 128)
        return c;
    while ((*p & 0xc0) == 0x80)
        ++p;
    return '?';
}
const UiGlyph &lookup(const unsigned char *&p, int size, bool bold) {
    unsigned cp = *p++;
    int more = cp < 128 ? 0 : cp < 192 ? -1 : cp < 224 ? 1 : cp < 240 ? 2 : 3;
    if (more > 0)
        cp &= (1u << (6 - more)) - 1u;
    while (more > 0 && (*p & 192) == 128) {
        cp = (cp << 6) | (*p++ & 63);
        --more;
    }
    if (more)
        cp = '?';
    constexpr int n = sizeof(codes) / sizeof(codes[0]);
    int i = 0;
    if (cp >= 32 && cp <= 126)
        i = cp - 32;
    else {
        for (i = 95; i < n && codes[i] != cp; ++i) {
        }
        if (i == n)
            i = '?' - 32;
    }
    return glyphs[((maxInt(11, minInt(20, size)) - 11) * 2 + bold) * n + i];
}
int labelWidth(const char *text, int size, bool bold = false, bool fixed = false) {
    const unsigned char *p = (const unsigned char *)text;
    int n = 0;
    while (*p && n < 10485760) {
        if (fixed) {
            glyph(p);
            n += fontWidth(size);
        } else
            n += lookup(p, size, bold).advance;
    }
    return n;
}
void draw(Surface *s, int left, int top, const char *text, unsigned rgb, int size, bool bold,
          bool fixed = false) {
    using namespace MinUX::common;
    int w = fontWidth(size), h = w * 2;
    const unsigned char *data = w == 10  ? INTERFACE_FONT_COVERAGE_10X20
                                : w == 9 ? INTERFACE_FONT_COVERAGE_9X18
                                         : INTERFACE_FONT_COVERAGE_8X16;
    const unsigned char *p = (const unsigned char *)text;
    const unsigned fg = rgba(rgb);
    Rect c = s->clip;
    if (top >= c.bottom || top < -128 || left < -10485760)
        return;
    while (*p && left < c.right) {
        int x = left, y = top;
        const unsigned char *g;
        if (fixed) {
            int ch = glyph(p);
            left += w;
            if (ch <= 32)
                continue;
            g = data + ch * w * h;
        } else {
            const UiGlyph &character = lookup(p, size, bold);
            w = character.w;
            h = character.h;
            x += character.x;
            y += maxInt(11, minInt(20, size)) + character.y;
            g = coverage + character.offset;
            left += character.advance;
        }
        if (x + w >= c.left) {
            for (int j = maxInt(0, c.top - y); j < h && y + j < c.bottom; ++j) {
                unsigned *dest = row(s, y + j);
                for (int i = maxInt(0, c.left - x); i < w && x + i < c.right; ++i) {
                    unsigned a = g[j * w + i];
                    if (fixed && bold && i)
                        a = maxInt(a, g[j * w + i - 1]);
                    if (!a)
                        continue;
                    unsigned bg = dest[x + i], v = 0xff000000;
                    for (int k = 0; k < 24; k += 8)
                        v |= ((((fg >> k) & 255) * a + ((bg >> k) & 255) * (255 - a)) / 255) << k;
                    dest[x + i] = v;
                }
            }
        }
    }
}
int event(Surface *s, const char *line, int *out) {
    MinuxPaintAckV1 ack;
    if (minuxPaintAckParse(line, &ack)) {
        if (ack.generation == 1 && ack.windowLow == 1 && !ack.windowHigh && ack.version == s->pending) {
            s->pending = 0;
            if ((ack.status && ack.status != 1400) || !flush(s))
                return -1;
        }
        return 0;
    }
    if (!strcmp(line, "CLOSEV1 1") || !strcmp(line, "CLOSE"))
        return 1;
    MinuxWindowsKeyboardV1 keys;
    const char *cmd;
    if (minuxWindowsInputParse(line, &keys, &cmd) && keys.generation == 1)
        line = cmd;
    int x = 0, y = 0;
    if (sscanf(line, "RESIZE %d %d", &x, &y) == 2) {
        if (x == s->w && y == s->h)
            return 0;
        return resize(s, x, y) ? 3 : -1;
    }
    int type = 0;
    if (sscanf(line, "MOUSEDOWN 2 %d %d", &x, &y) == 2)
        type = 6;
    else if (sscanf(line, "MOUSEUP 2 %d %d", &x, &y) == 2)
        type = 7;
    else if (sscanf(line, "MOUSEMOVE 2 %d %d", &x, &y) == 2)
        type = 8;
    if (type) {
        out[0] = 1;
        out[1] = x;
        out[2] = y;
        return type;
    }
    if ((sscanf(line, "KEYV1 1 %d %d", &x, &y) == 2 || sscanf(line, "SHORTCUT %d %d", &x, &y) == 2 ||
         sscanf(line, "KEY %d", &x) == 1) &&
        x > 0 && x <= 255) {
        out[0] = x == 10 ? 13 : x;
        out[3] = y;
        // GUI_KEY_UP through GUI_KEY_PAGE_DOWN use MinUX codes 0x80..0x88.
        static const int navigation[] = {38, 40, 37, 39, 46, 36, 35, 33, 34};
        if (x >= 0x80 && x <= 0x88)
            out[0] = navigation[x - 0x80];
        else if (x >= 32 && x <= 126 && !(y & 6))
            out[4] = x;
        return 10;
    }
    return 0;
}
} // namespace
extern "C" {
void *mgs_create(const char *label, int w, int h) {
    if (active || isatty(0) || isatty(1))
        return nullptr;
    Surface *s = (Surface *)calloc(1, sizeof(Surface));
    if (!s || !resize(s, w, h)) {
        free(s);
        return nullptr;
    }
    title(s, label);
    return active = s;
}
void mgs_close(Surface *s) {
    if (!s || s != active)
        return;
    release(s);
    free(s->composite);
    free(s->pixels);
    memset(s, 0, sizeof(*s));
    free(s);
    active = nullptr;
}
void mgs_set_title(Surface *s, const char *label) { title(s, label); }
int mgs_present(Surface *s) {
    s->dirty = true;
    if (!flush(s))
        s->failed = true;
    return !s->failed;
}
static int readPacket(Surface *s, int *out) {
    memset(out, 0, 20);
    for (int i = 0; i < 8192 && !s->failed; ++i) {
        if (s->at == s->count) {
            struct pollfd fd = {0, POLLIN, 0};
            int ready = poll(&fd, 1, 0);
            if (!ready || (ready < 0 && errno == EINTR))
                return 0;
            if (ready < 0)
                return -1;
            ssize_t n = read(0, s->input, sizeof(s->input));
            if (n <= 0)
                return -1;
            s->at = 0;
            s->count = n;
        }
        char c = s->input[s->at];
        s->input[s->at++] = 0;
        if (c == '\n') {
            s->line[s->used] = 0;
            int k = event(s, s->line, out);
            memset(s->line, 0, s->used);
            s->used = 0;
            if (k == 3) {
                out[1] = s->w;
                out[2] = s->h;
            }
            if (k)
                return k;
        } else if (c != '\r') {
            if (s->used + 1 >= sizeof(s->line))
                return -1;
            s->line[s->used++] = c;
        }
    }
    return s->failed ? -1 : 0;
}
int mgs_shape(Surface *s, int kind, int x, int y, int w, int h, int radius, unsigned color) {
    unsigned fill = rgba(color);
    if (kind == 2) {
        if (x < -65536 || y < -65536 || w < -65536 || h < -65536 || x > 65536 || y > 65536 || w > 65536 ||
            h > 65536)
            return 0;
        int dx = abs(w - x), dy = -abs(h - y), sx = x < w ? 1 : -1, sy = y < h ? 1 : -1, err = dx + dy;
        while (true) {
            dot(s, x, y, fill);
            if (x == w && y == h)
                break;
            int twice = err * 2;
            if (twice >= dy) {
                err += dy;
                x += sx;
            }
            if (twice <= dx) {
                err += dx;
                y += sy;
            }
        }
        return 1;
    }
    Rect b = kind ? inside(s->clip, x, y, w, h) : Rect{0, 0, s->w, s->h};
    if (b.left >= b.right || b.top >= b.bottom)
        return 1;
    if (kind && (w > 65536 || h > 65536))
        return 0;
    int r = maxInt(0, minInt(radius, minInt(w, h) / 2));
    for (int j = b.top; j < b.bottom; ++j) {
        unsigned *dest = row(s, j);
        for (int i = b.left; i < b.right; ++i) {
            if (kind == 3 && r) {
                int dx = maxInt(0, r - 1 - minInt(i - x, x + w - i - 1)),
                    dy = maxInt(0, r - 1 - minInt(j - y, y + h - j - 1));
                if (dx * dx + dy * dy >= r * r)
                    continue;
            } else if (kind == 4) {
                double dx = (2.0 * (i - x) + 1 - w) / w, dy = (2.0 * (j - y) + 1 - h) / h;
                if (dx * dx + dy * dy > 1)
                    continue;
            }
            dest[i] = fill;
        }
    }
    return 1;
}
int mgs_clip(Surface *s, int x, int y, int w, int h, int reset) {
    Rect all = {0, 0, s->w, s->h};
    s->clip = reset ? all : inside(all, x, y, w, h);
    return 1;
}
int mgs_poll(Surface *s, int *out) {
    if (hostDirty() && !mgs_present(s))
        return -1;
    if (s->resized) {
        s->resized = false;
        out[1] = s->w;
        out[2] = s->h;
        return 3;
    }
    int k = readPacket(s, out);
    if (k > 0 && hostInput(k, out, s->w, s->h)) {
        memset(out, 0, 20);
        return 4;
    }
    return k;
}
int mgs_font_text(Surface *s, int x, int y, const char *text, unsigned color, int size, int bold, int paint,
                  int fixed) {
    if (paint)
        draw(s, x, y, text, color, size, bold, fixed);
    return labelWidth(text, size, bold, fixed);
}
int mgs_text_box(Surface *s, int x, int y, int w, int h, const char *text, unsigned color, int size,
                 int weight, int center) {
    Rect saved = s->clip;
    s->clip = inside(saved, x, y, w, h);
    if (s->clip.left < s->clip.right && s->clip.top < s->clip.bottom && w <= 65536 && h <= 65536)
        draw(s, x + (center ? (w - labelWidth(text, size, weight >= 600)) / 2 : 0),
             y + h / 2 - maxInt(11, minInt(20, size)) * 2 / 3, text, color, size, weight >= 600);
    s->clip = saved;
    return 1;
}
}
void *hostSurface() { return active; }
int hostRead(int *packet) {
    int kind = readPacket(active, packet);
    if (kind == 3)
        active->resized = true;
    return kind;
}
bool hostRefresh() { return mgs_present(active); }
void hostBox(void *s, int x, int y, int w, int h, unsigned color, int r) {
    mgs_shape((Surface *)s, r ? 3 : 1, x, y, w, h, r, color);
}
void hostLine(void *s, int x, int y, int a, int b, unsigned color) {
    mgs_shape((Surface *)s, 2, x, y, a, b, 0, color);
}
int hostWidth(const char *text, int size, int weight) { return labelWidth(text, size, weight >= 600); }
void hostText(void *s, int x, int y, int w, int h, const char *label, unsigned color, int size, int weight,
              bool center) {
    mgs_text_box((Surface *)s, x, y, w, h, label, color, size, weight, center);
}
