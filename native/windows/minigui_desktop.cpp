// SPDX-License-Identifier: Apache-2.0
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <oleauto.h>
#include <uiautomation.h>
#include <richedit.h>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#define API extern "C" __declspec(dllexport)

namespace {
constexpr UINT_PTR automationSubclass = 0x4D474149;
constexpr UINT actionMessage = WM_APP + 0x195;
constexpr size_t maxRtf = 16 * 1024 * 1024;
struct Node {
    int id, parent, role;
    std::wstring name, description, automationId;
    RECT bounds;
    unsigned flags;
};
struct Tree {
    std::mutex lock;
    HWND hwnd;
    std::vector<Node> live, pending;
    std::deque<std::pair<int, int>> actions;
    int focused = 0, pendingFocus = 0;
    explicit Tree(HWND window) : hwnd(window) {}
};
using TreePtr = std::shared_ptr<Tree>;

const Node* lookup(const Tree& tree, int id) {
    for (const auto& node : tree.live) if (node.id == id) return &node;
    return nullptr;
}

bool hostHasFocus(HWND hwnd) {
    GUITHREADINFO info{};
    info.cbSize = sizeof(info);
    return GetGUIThreadInfo(GetWindowThreadProcessId(hwnd, nullptr), &info) && info.hwndFocus == hwnd;
}

class Provider final : public IRawElementProviderSimple, public IRawElementProviderFragment, public IRawElementProviderFragmentRoot,
                       public IInvokeProvider {
    volatile LONG refs_ = 1;
    TreePtr tree_;
    int id_;

    HRESULT fragment(int id, IRawElementProviderFragment** out) {
        *out = id ? static_cast<IRawElementProviderFragment*>(new (std::nothrow) Provider(tree_, id)) : nullptr;
        return id && !*out ? E_OUTOFMEMORY : S_OK;
    }
    HRESULT request(int action) {
        std::lock_guard<std::mutex> guard(tree_->lock);
        const auto* node = lookup(*tree_, id_);
        if (!tree_->hwnd || !node) return UIA_E_ELEMENTNOTAVAILABLE;
        if (!(node->flags & 1)) return UIA_E_ELEMENTNOTENABLED;
        if (!(node->flags & (action == 1 ? 4 : 2))) return UIA_E_INVALIDOPERATION;
        return PostMessageW(tree_->hwnd, actionMessage, id_, action) ? S_OK : E_FAIL;
    }

public:
    Provider(TreePtr tree, int id) : tree_(std::move(tree)), id_(id) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        *out = nullptr;
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IRawElementProviderSimple))
            *out = static_cast<IRawElementProviderSimple*>(this);
        else if (iid == __uuidof(IRawElementProviderFragment))
            *out = static_cast<IRawElementProviderFragment*>(this);
        else if (iid == __uuidof(IRawElementProviderFragmentRoot) && id_ == 1)
            *out = static_cast<IRawElementProviderFragmentRoot*>(this);
        else if (iid == __uuidof(IInvokeProvider))
            *out = static_cast<IInvokeProvider*>(this);
        else return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const auto remaining = InterlockedDecrement(&refs_);
        if (!remaining) delete this;
        return remaining;
    }
    HRESULT STDMETHODCALLTYPE get_ProviderOptions(ProviderOptions* out) override {
        *out = ProviderOptions_ServerSideProvider;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPatternProvider(PATTERNID pattern, IUnknown** out) override {
        *out = nullptr;
        std::lock_guard<std::mutex> guard(tree_->lock);
        const auto* node = lookup(*tree_, id_);
        if (!node) return UIA_E_ELEMENTNOTAVAILABLE;
        if (pattern == UIA_InvokePatternId && (node->flags & 4)) {
            *out = static_cast<IInvokeProvider*>(this);
            AddRef();
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyValue(PROPERTYID property, VARIANT* out) override {
        VariantInit(out);
        std::lock_guard<std::mutex> guard(tree_->lock);
        const auto* node = lookup(*tree_, id_);
        if (!node) return UIA_E_ELEMENTNOTAVAILABLE;
        if (property == UIA_NamePropertyId || property == UIA_HelpTextPropertyId ||
            property == UIA_AutomationIdPropertyId) {
            const auto* string = property == UIA_NamePropertyId ? node->name.c_str() :
                property == UIA_HelpTextPropertyId ? node->description.c_str() : node->automationId.c_str();
            out->vt = VT_BSTR;
            out->bstrVal = SysAllocString(string);
            return out->bstrVal ? S_OK : E_OUTOFMEMORY;
        }
        if (property == UIA_ControlTypePropertyId) {
            out->vt = VT_I4;
            out->lVal = node->role;
        } else if (property == UIA_IsEnabledPropertyId || property == UIA_IsKeyboardFocusablePropertyId ||
                   property == UIA_HasKeyboardFocusPropertyId || property == UIA_IsControlElementPropertyId ||
                   property == UIA_IsContentElementPropertyId || property == UIA_IsOffscreenPropertyId) {
            bool value = true;
            if (property == UIA_IsEnabledPropertyId) value = (node->flags & 1) != 0;
            if (property == UIA_IsKeyboardFocusablePropertyId) value = (node->flags & 2) != 0;
            if (property == UIA_HasKeyboardFocusPropertyId) value = tree_->focused == id_ && hostHasFocus(tree_->hwnd);
            if (property == UIA_IsOffscreenPropertyId) value = !IsWindowVisible(tree_->hwnd) || IsRectEmpty(&node->bounds);
            out->vt = VT_BOOL;
            out->boolVal = value ? VARIANT_TRUE : VARIANT_FALSE;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_HostRawElementProvider(IRawElementProviderSimple** out) override {
        *out = nullptr;
        HWND host;
        {
            std::lock_guard<std::mutex> guard(tree_->lock);
            host = tree_->hwnd;
        }
        return id_ == 1 && host ? UiaHostProviderFromHwnd(host, out) : S_OK;
    }
    HRESULT STDMETHODCALLTYPE Navigate(NavigateDirection dir, IRawElementProviderFragment** out) override {
        *out = nullptr;
        std::lock_guard<std::mutex> guard(tree_->lock);
        const auto* node = lookup(*tree_, id_);
        if (!node) return UIA_E_ELEMENTNOTAVAILABLE;
        int target = 0;
        if (dir == NavigateDirection_Parent) target = node->parent;
        if (dir == NavigateDirection_FirstChild || dir == NavigateDirection_LastChild) {
            for (const auto& other : tree_->live) {
                if (other.parent != id_) continue;
                target = other.id;
                if (dir == NavigateDirection_FirstChild) break;
            }
        }
        if (dir == NavigateDirection_NextSibling || dir == NavigateDirection_PreviousSibling) {
            int previous = 0;
            bool found = false;
            for (const auto& other : tree_->live) {
                if (other.parent != node->parent) continue;
                if (found) { target = other.id; break; }
                if (other.id == id_) {
                    if (dir == NavigateDirection_PreviousSibling) { target = previous; break; }
                    found = true;
                }
                previous = other.id;
            }
        }
        return fragment(target, out);
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeId(SAFEARRAY** out) override {
        *out = nullptr;
        if (id_ == 1) return S_OK;
        SAFEARRAY* array = SafeArrayCreateVector(VT_I4, 0, 2);
        if (!array) return E_OUTOFMEMORY;
        LONG index = 0, token = UiaAppendRuntimeId;
        HRESULT status = SafeArrayPutElement(array, &index, &token);
        index = 1; token = id_;
        if (SUCCEEDED(status)) status = SafeArrayPutElement(array, &index, &token);
        if (FAILED(status)) { SafeArrayDestroy(array); return status; }
        *out = array;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_BoundingRectangle(UiaRect* out) override {
        *out = {};
        std::lock_guard<std::mutex> guard(tree_->lock);
        const auto* node = lookup(*tree_, id_);
        if (!tree_->hwnd || !node) return UIA_E_ELEMENTNOTAVAILABLE;
        POINT origin{node->bounds.left, node->bounds.top};
        if (!ClientToScreen(tree_->hwnd, &origin)) return E_FAIL;
        *out = {double(origin.x), double(origin.y), double(node->bounds.right - node->bounds.left),
                double(node->bounds.bottom - node->bounds.top)};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetEmbeddedFragmentRoots(SAFEARRAY** out) override { *out = nullptr; return S_OK; }
    HRESULT STDMETHODCALLTYPE SetFocus() override { return request(2); }
    HRESULT STDMETHODCALLTYPE get_FragmentRoot(IRawElementProviderFragmentRoot** out) override {
        *out = new (std::nothrow) Provider(tree_, 1);
        return *out ? S_OK : E_OUTOFMEMORY;
    }
    HRESULT STDMETHODCALLTYPE ElementProviderFromPoint(double x, double y, IRawElementProviderFragment** out) override {
        std::lock_guard<std::mutex> guard(tree_->lock);
        *out = nullptr;
        if (!tree_->hwnd) return UIA_E_ELEMENTNOTAVAILABLE;
        POINT point{LONG(x), LONG(y)};
        if (!ScreenToClient(tree_->hwnd, &point)) return E_FAIL;
        for (auto node = tree_->live.rbegin(); node != tree_->live.rend(); ++node)
            if (PtInRect(&node->bounds, point)) return fragment(node->id, out);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFocus(IRawElementProviderFragment** out) override {
        std::lock_guard<std::mutex> guard(tree_->lock);
        return fragment(tree_->focused, out);
    }
    HRESULT STDMETHODCALLTYPE Invoke() override { return request(1); }
};

LRESULT CALLBACK automationProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam,
                                UINT_PTR id, DWORD_PTR data) {
    auto* owner = reinterpret_cast<TreePtr*>(data);
    auto tree = *owner;
    if (msg == WM_GETOBJECT && static_cast<LONG>(lparam) == UiaRootObjectId) {
        auto* provider = new (std::nothrow) Provider(tree, 1);
        if (!provider) return 0;
        const LRESULT result = UiaReturnRawElementProvider(hwnd, wparam, lparam, provider);
        provider->Release();
        return result;
    }
    if (msg == actionMessage) {
        try {
            std::lock_guard<std::mutex> guard(tree->lock);
            if (tree->actions.size() < 256) tree->actions.emplace_back(int(wparam), int(lparam));
        } catch (...) { return 0; }
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, automationProc, id);
        {
            std::lock_guard<std::mutex> guard(tree->lock);
            tree->hwnd = nullptr;
            tree->live.clear();
            tree->actions.clear();
        }
        UiaReturnRawElementProvider(hwnd, 0, 0, nullptr);
        delete owner;
    }
    return DefSubclassProc(hwnd, msg, wparam, lparam);
}

TreePtr treeFor(HWND hwnd, bool create = false) {
    DWORD_PTR data = 0;
    if (GetWindowSubclass(hwnd, automationProc, automationSubclass, &data))
        return *reinterpret_cast<TreePtr*>(data);
    if (!create) return {};
    auto tree = std::make_shared<Tree>(hwnd);
    auto owner = std::make_unique<TreePtr>(tree);
    if (!SetWindowSubclass(hwnd, automationProc, automationSubclass, reinterpret_cast<DWORD_PTR>(owner.get())))
        return {};
    owner.release();
    return tree;
}
}

API int mg_uia_begin(HWND hwnd, int focused) {
    try {
        auto tree = treeFor(hwnd, true);
        if (!tree) return 0;
        tree->pending.clear();
        tree->pendingFocus = focused;
        return 1;
    } catch (...) { return 0; }
}

API int mg_uia_add(HWND hwnd, int id, int parent, int role, const wchar_t* name,
                   const wchar_t* description, const wchar_t* automationId, int x, int y, int width, int height, unsigned flags) {
    try {
        auto tree = treeFor(hwnd);
        if (!tree || tree->pending.size() >= 8192) return 0;
        tree->pending.push_back({id, parent, role, name, description, automationId, {x, y, x + width, y + height}, flags});
        return 1;
    } catch (...) { return 0; }
}

API int mg_uia_commit(HWND hwnd) {
    auto tree = treeFor(hwnd);
    if (!tree || tree->pending.empty()) return 0;
    int previousFocus;
    bool structureChanged;
    int focus;
    {
        std::lock_guard<std::mutex> guard(tree->lock);
        previousFocus = tree->focused;
        structureChanged = tree->live.size() != tree->pending.size() ||
            !std::equal(tree->live.begin(), tree->live.end(), tree->pending.begin(),
                [](const Node& first, const Node& second) {
                    return first.id == second.id && first.parent == second.parent;
                });
        tree->pending.swap(tree->live);
        tree->focused = lookup(*tree, tree->pendingFocus) ? tree->pendingFocus : 0;
        focus = tree->focused;
    }
    if (UiaClientsAreListening()) {
        if (structureChanged) {
            auto* root = new (std::nothrow) Provider(tree, 1);
            if (root) { UiaRaiseStructureChangedEvent(root, StructureChangeType_ChildrenInvalidated, nullptr, 0); root->Release(); }
        }
        if (focus && focus != previousFocus) {
            auto* selected = new (std::nothrow) Provider(tree, focus);
            if (selected) { UiaRaiseAutomationEvent(selected, UIA_AutomationFocusChangedEventId); selected->Release(); }
        }
    }
    return 1;
}

API int mg_uia_poll(HWND hwnd, int* result) {
    auto tree = treeFor(hwnd);
    if (!tree) return 0;
    std::lock_guard<std::mutex> guard(tree->lock);
    if (tree->actions.empty()) return 0;
    const auto action = tree->actions.front();
    tree->actions.pop_front();
    result[0] = action.first;
    result[1] = action.second;
    return 1;
}

namespace {
bool richEdit(HWND hwnd) {
    wchar_t kind[32]{};
    return GetClassNameW(hwnd, kind, 32) && wcscmp(kind, MSFTEDIT_CLASS) == 0;
}
struct Stream {
    const unsigned char* input = nullptr;
    size_t size = 0, offset = 0;
    std::vector<unsigned char> output;
};
DWORD CALLBACK readRtf(DWORD_PTR cookie, LPBYTE buffer, LONG count, LONG* received) {
    auto& stream = *reinterpret_cast<Stream*>(cookie);
    const auto size = std::min<size_t>(count, stream.size - stream.offset);
    if (size) std::memcpy(buffer, stream.input + stream.offset, size);
    stream.offset += size;
    *received = LONG(size);
    return 0;
}
DWORD CALLBACK writeRtf(DWORD_PTR cookie, LPBYTE data, LONG length, LONG* written) {
    auto& stream = *reinterpret_cast<Stream*>(cookie);
    try {
        if (length < 0 || size_t(length) > maxRtf - stream.output.size()) return ERROR_FILE_TOO_LARGE;
        stream.output.insert(stream.output.end(), data, data + length);
        *written = length;
        return 0;
    } catch (...) { return ERROR_OUTOFMEMORY; }
}
bool exportRtf(HWND hwnd, Stream& stream, bool selection) {
    EDITSTREAM edit{reinterpret_cast<DWORD_PTR>(&stream), 0, writeRtf};
    SendMessageW(hwnd, EM_STREAMOUT, SF_RTF | (selection ? SFF_SELECTION : 0), LPARAM(&edit));
    return edit.dwError == 0;
}
bool importRtf(HWND hwnd, const unsigned char* data, size_t size, bool selection) {
    Stream stream{data, size};
    EDITSTREAM edit{reinterpret_cast<DWORD_PTR>(&stream), 0, readRtf};
    SendMessageW(hwnd, EM_STREAMIN, SF_RTF | (selection ? SFF_SELECTION : 0), LPARAM(&edit));
    return edit.dwError == 0;
}
}

API int mg_rtf_load(HWND hwnd, const unsigned char* bytes, int size, bool selection) {
    if (!richEdit(hwnd) || !bytes || size < 6 || size_t(size) > maxRtf ||
        std::memcmp(bytes, "{\\rtf", 5) != 0) return 0;
    Stream before;
    if (!exportRtf(hwnd, before, false)) return 0;
    CHARRANGE range{};
    SendMessageW(hwnd, EM_EXGETSEL, 0, LPARAM(&range));
    if (importRtf(hwnd, bytes, size, selection != 0)) return 1;
    importRtf(hwnd, before.output.data(), before.output.size(), false);
    SendMessageW(hwnd, EM_EXSETSEL, 0, LPARAM(&range));
    return 0;
}

API int mg_rtf_save(HWND hwnd, unsigned char* buffer, int capacity, bool selection) {
    if (!richEdit(hwnd) || capacity < 0) return -1;
    Stream stream;
    if (!exportRtf(hwnd, stream, selection != 0)) return -1;
    if (buffer && stream.output.size() <= size_t(capacity))
        std::memcpy(buffer, stream.output.data(), stream.output.size());
    return int(stream.output.size());
}

API int mg_rtf_selection(HWND hwnd, int* positions, int write) {
    if (!richEdit(hwnd)) return 0;
    CHARRANGE range{};
    if (write) {
        range = {positions[0], positions[1]};
        SendMessageW(hwnd, EM_EXSETSEL, 0, LPARAM(&range));
    } else {
        SendMessageW(hwnd, EM_EXGETSEL, 0, LPARAM(&range));
        positions[0] = range.cpMin;
        positions[1] = range.cpMax;
    }
    return 1;
}

// Negative values preserve a style attribute. Colors are 0xRRGGBB.
API int mg_rtf_character(HWND hwnd, const wchar_t* name, int twips, int foreground,
                        int background, int mask, int effects) {
    if (!richEdit(hwnd)) return 0;
    CHARFORMAT2W format{};
    format.cbSize = sizeof(format);
    if (*name) {
        format.dwMask |= CFM_FACE;
        lstrcpynW(format.szFaceName, name, LF_FACESIZE);
    }
    if (twips > 0) { format.dwMask |= CFM_SIZE; format.yHeight = twips; }
    auto color = [](int rgb) { return RGB((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255); };
    if (foreground >= 0) { format.dwMask |= CFM_COLOR; format.crTextColor = color(foreground); }
    if (background >= 0) { format.dwMask |= CFM_BACKCOLOR; format.crBackColor = color(background); }
    constexpr DWORD options[] = {CFM_BOLD, CFM_ITALIC, CFM_UNDERLINE, CFM_STRIKEOUT};
    for (unsigned index = 0; index < 4; ++index) {
        if (mask & (1 << index)) format.dwMask |= options[index];
        if (effects & (1 << index)) format.dwEffects |= options[index];
    }
    return SendMessageW(hwnd, EM_SETCHARFORMAT, SCF_SELECTION, LPARAM(&format)) != 0;
}

API int mg_rtf_paragraph(HWND hwnd, int alignment, int indent, int hanging, int spacing, int numbering) {
    if (!richEdit(hwnd)) return 0;
    PARAFORMAT2 format{};
    format.cbSize = sizeof(format);
    if (alignment > 0) { format.dwMask |= PFM_ALIGNMENT; format.wAlignment = WORD(alignment); }
    if (indent >= 0) { format.dwMask |= PFM_STARTINDENT; format.dxStartIndent = indent; }
    if (hanging >= 0) { format.dwMask |= PFM_OFFSET; format.dxOffset = hanging; }
    if (spacing >= 0) { format.dwMask |= PFM_SPACEAFTER; format.dySpaceAfter = spacing; }
    if (numbering >= 0) { format.dwMask |= PFM_NUMBERING; format.wNumbering = WORD(numbering); }
    return SendMessageW(hwnd, EM_SETPARAFORMAT, 0, LPARAM(&format)) != 0;
}

API int mg_rtf_edit(HWND hwnd, int action, const wchar_t* text) {
    if (!richEdit(hwnd)) return 0;
    switch (action) {
    case 1: SendMessageW(hwnd, EM_REPLACESEL, TRUE, LPARAM(text)); return 1;
    case 2: return SendMessageW(hwnd, EM_UNDO, 0, 0) != 0;
    case 3: return SendMessageW(hwnd, EM_REDO, 0, 0) != 0;
    case 4: SendMessageW(hwnd, WM_CUT, 0, 0); return 1;
    case 5: SendMessageW(hwnd, WM_COPY, 0, 0); return 1;
    case 6: SendMessageW(hwnd, WM_PASTE, 0, 0); return 1;
    default: return 0;
    }
}

namespace {
constexpr UINT_PTR dockSubclass = 0x4D47444B;
struct DockDrag { bool moved = false; bool dropped = false; POINT cursor{}; RECT frame{}; };
LRESULT CALLBACK dockProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam, UINT_PTR id, DWORD_PTR data) {
    auto* drag = reinterpret_cast<DockDrag*>(data);
    if (msg == WM_ENTERSIZEMOVE) drag->moved = false;
    if (msg == WM_MOVING) drag->moved = true;
    if (msg == WM_EXITSIZEMOVE && drag->moved) {
        drag->moved = false;
        drag->dropped = GetCursorPos(&drag->cursor) && GetWindowRect(hwnd, &drag->frame);
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, dockProc, id);
        delete drag;
    }
    return DefSubclassProc(hwnd, msg, wparam, lparam);
}
}

API int mg_dock_watch(HWND window) {
    DWORD_PTR data = 0;
    if (GetWindowSubclass(window, dockProc, dockSubclass, &data)) return 1;
    auto drag = std::unique_ptr<DockDrag>(new (std::nothrow) DockDrag{});
    if (!drag || !SetWindowSubclass(window, dockProc, dockSubclass, reinterpret_cast<DWORD_PTR>(drag.get()))) return 0;
    drag.release();
    return 1;
}

API int mg_dock_poll(HWND floating, HWND surface, int* result) {
    DWORD_PTR data = 0;
    if (!GetWindowSubclass(floating, dockProc, dockSubclass, &data)) return 0;
    auto& drag = *reinterpret_cast<DockDrag*>(data);
    if (!drag.dropped) return 0;
    drag.dropped = false;
    POINT pointer = drag.cursor;
    if (!ScreenToClient(surface, &pointer)) return 0;
    result[0] = pointer.x;
    result[1] = pointer.y;
    result[2] = drag.frame.left;
    result[3] = drag.frame.top;
    result[4] = drag.frame.right - drag.frame.left;
    result[5] = drag.frame.bottom - drag.frame.top;
    return 1;
}
