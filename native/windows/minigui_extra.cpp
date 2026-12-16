// SPDX-License-Identifier: Apache-2.0
// Additional native controls. Their HWNDs are ordinary MiniGui child windows.
#define NOMINMAX
#include "../image_layout.h"
#include "minigui_code_highlight.h"
#include "minigui_json_highlight.h"
#include <WebView2.h>
#include <algorithm>
#include <climits>
#include <commctrl.h>
#include <memory>
#include <new>
#include <richedit.h>
#include <richole.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>
#include <tom.h>
#include <vector>
#include <wincodec.h>
#include <windows.h>
#include <wrl.h>
using Microsoft::WRL::Callback;
using Microsoft::WRL::ComPtr;
#define API extern "C" __declspec(dllexport)
static const UINT TrayMessage = WM_APP + 48;
struct Draw {
  int op, x, y, w, h;
  COLORREF color;
  std::wstring text;
};
struct State {
  HWND hwnd{};
  std::wstring kind, pending;
  bool html{}, alive{true}, highlighting{}, syntaxColored{}, jsonErrors{}, sourceEmphasis{};
  std::wstring language;
  NOTIFYICONDATAW tray{};
  HICON ownedTrayIcon{};
  bool trayVisible{};
  HMENU menu{};
  HFONT font{};
  HFONT lineNumberFont{}, lineNumberBaseFont{};
  int gutterWidth{}, gutterDigits{}, gutterPadding{}, gutterHeight{};
  HBITMAP image{};
  SIZE imageSize{};
  MiniGuiImageStretch imageStretch{MINIGUI_IMAGE_NONE};
  ComPtr<ICoreWebView2Controller> controller;
  ComPtr<ICoreWebView2> web;
  std::vector<Draw> drawing;
  HRESULT status{E_PENDING};
};
static std::vector<std::shared_ptr<State>> states;
static std::wstring wide(const char *s) {
  if (!s)
    return {};
  int count = MultiByteToWideChar(CP_UTF8, 0, s, -1, nullptr, 0);
  std::wstring w(count, 0);
  MultiByteToWideChar(CP_UTF8, 0, s, -1, w.data(), count);
  if (!w.empty())
    w.pop_back();
  return w;
}
static COLORREF color(const char *s) {
  unsigned v = 0;
  if (s && *s == '#')
    sscanf_s(s + 1, "%x", &v);
  return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}
static std::shared_ptr<State> find(HWND hwnd) {
  for (auto &s : states)
    if (s->hwnd == hwnd && s->alive)
      return s;
  return {};
}
static bool setTrayVisible(State &s, bool visible) {
  if (s.trayVisible == visible)
    return true;
  if (!Shell_NotifyIconW(visible ? NIM_ADD : NIM_DELETE, &s.tray))
    return false;
  s.trayVisible = visible;
  return true;
}
static void bounds(State &s) {
  if (s.controller) {
    RECT r;
    GetClientRect(s.hwnd, &r);
    s.controller->put_Bounds(r);
  }
}
static HBITMAP loadImage(const std::wstring &path, SIZE &dimensions) {
  HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  if (FAILED(init) && init != RPC_E_CHANGED_MODE)
    return nullptr;
  auto decode = [&]() -> HBITMAP {
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> converter;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) ||
        FAILED(factory->CreateDecoderFromFilename(path.c_str(), nullptr,
                                                   GENERIC_READ, WICDecodeMetadataCacheOnDemand,
                                                   &decoder)) ||
        FAILED(decoder->GetFrame(0, &frame)) ||
        FAILED(factory->CreateFormatConverter(&converter)) ||
        FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom)))
      return nullptr;
    UINT width = 0, height = 0;
    if (FAILED(converter->GetSize(&width, &height)) || !width || !height ||
        width > INT_MAX || height > INT_MAX ||
        (uint64_t)width * height * 4 > UINT_MAX)
      return nullptr;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -(LONG)height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void *pixels = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
    UINT stride = width * 4;
    if (!bitmap)
      return nullptr;
    if (FAILED(converter->CopyPixels(nullptr, stride, stride * height,
                                     (BYTE *)pixels))) {
      DeleteObject(bitmap);
      return nullptr;
    }
    dimensions = {(LONG)width, (LONG)height};
    return bitmap;
  };
  HBITMAP bitmap = decode();
  if (SUCCEEDED(init))
    CoUninitialize();
  return bitmap;
}

static void paintImage(const State &s, HDC dc, const RECT &invalid) {
  auto brush = (HBRUSH)SendMessageW(GetParent(s.hwnd), WM_CTLCOLORSTATIC,
                                   (WPARAM)dc, (LPARAM)s.hwnd);
  FillRect(dc, &invalid, brush ? brush : GetSysColorBrush(COLOR_BTNFACE));
  RECT client{};
  GetClientRect(s.hwnd, &client);
  if (s.image) {
    MiniGuiImageRect rect = minigui_image_rect(
        s.imageSize.cx, s.imageSize.cy, client.right, client.bottom, s.imageStretch);
    if (!rect.width || !rect.height)
      return;
    HDC image = CreateCompatibleDC(dc);
    if (image) {
      HGDIOBJ previous = SelectObject(image, s.image);
      BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
      AlphaBlend(dc, rect.x, rect.y, rect.width, rect.height, image, 0, 0,
                 s.imageSize.cx, s.imageSize.cy, blend);
      SelectObject(image, previous);
      DeleteDC(image);
    }
    return;
  }
  int length = GetWindowTextLengthW(s.hwnd);
  std::wstring label(length + 1, 0);
  GetWindowTextW(s.hwnd, label.data(), length + 1);
  HGDIOBJ font = GetPropW(s.hwnd, L"MiniGuiOwnedFont");
  HGDIOBJ previous = SelectObject(dc, font ? font : GetStockObject(SYSTEM_FONT));
  SetBkMode(dc, TRANSPARENT);
  DrawTextW(dc, label.c_str(), length, &client,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
  SelectObject(dc, previous);
}
static LRESULT CALLBACK hostProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  auto s = find(hwnd);
  if (s) {
    if (s->kind == L"Image") {
      if (msg == WM_LBUTTONUP && IsWindowEnabled(hwnd)) {
        SendMessageW(GetParent(hwnd), WM_COMMAND,
                     MAKEWPARAM(GetDlgCtrlID(hwnd), BN_CLICKED), (LPARAM)hwnd);
        return 0;
      }
      if (msg == WM_SETTEXT) {
        LRESULT result = DefWindowProcW(hwnd, msg, wp, lp);
        InvalidateRect(hwnd, nullptr, FALSE);
        return result;
      }
    }
    if (msg == WM_SIZE)
      bounds(*s);
    if (msg == WM_PAINT) {
      PAINTSTRUCT ps;
      HDC dc = BeginPaint(hwnd, &ps);
      if (s->kind == L"Image") {
        paintImage(*s, dc, ps.rcPaint);
        EndPaint(hwnd, &ps);
        return 0;
      }
      FillRect(dc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
      SetBkMode(dc, TRANSPARENT);
      for (auto &d : s->drawing) {
        HPEN pen = CreatePen(PS_SOLID, 1, d.color);
        HGDIOBJ old = SelectObject(dc, pen);
        SetTextColor(dc, d.color);
        if (d.op == 1) {
          MoveToEx(dc, d.x, d.y, nullptr);
          LineTo(dc, d.w, d.h);
        }
        if (d.op == 2) {
          RECT r{d.x, d.y, d.x + d.w, d.y + d.h};
          HBRUSH b = CreateSolidBrush(d.color);
          FillRect(dc, &r, b);
          DeleteObject(b);
        }
        if (d.op == 3)
          TextOutW(dc, d.x, d.y, d.text.c_str(), (int)d.text.size());
        SelectObject(dc, old);
        DeleteObject(pen);
      }
      EndPaint(hwnd, &ps);
      return 0;
    }
    if (msg == TrayMessage) {
      if (!s->trayVisible)
        return 0;
      if (lp == WM_LBUTTONUP) {
        RemovePropW(hwnd, L"MiniGuiTraySelection");
        SendMessageW(GetParent(hwnd), WM_COMMAND,
                     MAKEWPARAM(GetDlgCtrlID(hwnd), BN_CLICKED), (LPARAM)hwnd);
      }
      if (lp == WM_RBUTTONUP && s->menu) {
        POINT p;
        GetCursorPos(&p);
        SetForegroundWindow(GetAncestor(hwnd, GA_ROOT));
        UINT chosen = TrackPopupMenu(s->menu, TPM_RETURNCMD | TPM_NONOTIFY, p.x,
                                     p.y, 0, hwnd, nullptr);
        if (chosen) {
          SetPropW(hwnd, L"MiniGuiTraySelection", (HANDLE)(INT_PTR)chosen);
          SendMessageW(GetParent(hwnd), WM_COMMAND,
                       MAKEWPARAM(GetDlgCtrlID(hwnd), BN_CLICKED),
                       (LPARAM)hwnd);
        }
      }
      return 0;
    }
    if (msg == WM_NCDESTROY) {
      s->alive = false;
      if (s->tray.cbSize) {
        setTrayVisible(*s, false);
        RemovePropW(hwnd, L"MiniGuiTraySelection");
        if (s->ownedTrayIcon)
          DestroyIcon(s->ownedTrayIcon);
      }
      if (s->controller)
        s->controller->Close();
      s->controller.Reset();
      s->web.Reset();
      if (s->menu)
        DestroyMenu(s->menu);
      if (s->font)
        DeleteObject(s->font);
      if (s->image)
        DeleteObject(s->image);
      states.erase(std::remove(states.begin(), states.end(), s), states.end());
    }
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}
static ComPtr<ITextDocument> editorDocument(HWND hwnd) {
  ComPtr<IRichEditOle> rich;
  ComPtr<ITextDocument> document;
  if (SendMessageW(hwnd, EM_GETOLEINTERFACE, 0,
                   reinterpret_cast<LPARAM>(rich.GetAddressOf())))
    rich.As(&document);
  return document;
}

static void sizeCodeGutter(State &editor) {
  HWND hwnd = editor.hwnd;
  HFONT font = reinterpret_cast<HFONT>(SendMessageW(hwnd, WM_GETFONT, 0, 0));
  if (!font)
    font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
  int rows = static_cast<int>(SendMessageW(hwnd, EM_GETLINECOUNT, 0, 0));
  int digits = 2;
  for (int extra = rows / 100; extra > 0; extra /= 10)
    ++digits;
  if (font == editor.lineNumberBaseFont && digits == editor.gutterDigits)
    return;

  if (font != editor.lineNumberBaseFont) {
    if (editor.lineNumberFont)
      DeleteObject(editor.lineNumberFont);
    LOGFONTW weight{};
    editor.lineNumberFont = nullptr;
    if (GetObjectW(font, sizeof weight, &weight)) {
      weight.lfWeight = FW_BOLD;
      editor.lineNumberFont = CreateFontIndirectW(&weight);
    }
    editor.lineNumberBaseFont = font;
  }
  HDC dc = GetDC(hwnd);
  if (!dc)
    return;
  HFONT old = static_cast<HFONT>(SelectObject(dc, editor.lineNumberFont ? editor.lineNumberFont : font));
  SIZE size{};
  TEXTMETRICW metrics{};
  std::wstring sample(digits, L'8');
  GetTextExtentPoint32W(dc, sample.c_str(), digits, &size);
  GetTextMetricsW(dc, &metrics);
  SelectObject(dc, old);
  ReleaseDC(hwnd, dc);
  editor.gutterDigits = digits;
  editor.gutterPadding = std::max(2L, (metrics.tmHeight + 2) / 4);
  editor.gutterHeight = metrics.tmHeight;
  editor.gutterWidth = size.cx + 2 * editor.gutterPadding;
  SendMessageW(hwnd, EM_SETMARGINS, EC_LEFTMARGIN, editor.gutterWidth + 1);
}

static POINTL codePosition(HWND hwnd, LONG offset) {
  POINTL position{LONG_MIN, LONG_MIN};
  SendMessageW(hwnd, EM_POSFROMCHAR, reinterpret_cast<WPARAM>(&position), offset);
  return position;
}

static void redrawCodeGutter(const State &editor) {
  RECT dirty;
  if (editor.gutterWidth && GetClientRect(editor.hwnd, &dirty)) {
    dirty.right = std::min(dirty.right, static_cast<LONG>(editor.gutterWidth));
    InvalidateRect(editor.hwnd, &dirty, FALSE);
  }
}

static void paintCodeGutter(const State &editor, HDC dc) {
  HWND hwnd = editor.hwnd;
  RECT gutter;
  if (!GetClientRect(hwnd, &gutter) || editor.gutterWidth <= 0 || !editor.gutterHeight)
    return;
  gutter.right = std::min(gutter.right, static_cast<LONG>(editor.gutterWidth));
  if (gutter.right <= 0)
    return;
  FillRect(dc, &gutter, GetSysColorBrush(COLOR_3DFACE));

  auto document = editorDocument(hwnd);
  if (!document)
    return;
  LRESULT row = SendMessageW(hwnd, EM_GETFIRSTVISIBLELINE, 0, 0);
  LONG visible = static_cast<LONG>(SendMessageW(hwnd, EM_LINEINDEX, row, 0));
  ComPtr<ITextRange> range;
  LONG line, storyLength, offset;
  if (visible < 0 || FAILED(document->Range(visible, visible, &range)) ||
      FAILED(range->StartOf(tomParagraph, tomMove, nullptr)) ||
      FAILED(range->GetIndex(tomParagraph, &line)) ||
      FAILED(range->GetStoryLength(&storyLength)) ||
      FAILED(range->GetStart(&offset)))
    return;
  // The number belongs to the first display row of a logical line.
  if (offset < visible) {
    if (FAILED(range->Move(tomParagraph, 1, nullptr)) ||
        FAILED(range->GetStart(&offset)) || offset <= visible)
      return;
    ++line;
  }

  LONG caret = -1;
  ComPtr<ITextSelection> selection;
  if (SUCCEEDED(document->GetSelection(&selection))) {
    LONG flags = 0;
    selection->GetFlags(&flags);
    if (flags & tomSelStartActive)
      selection->GetStart(&caret);
    else
      selection->GetEnd(&caret);
    caret = std::min(caret, storyLength - 1);
  }
  int saved = SaveDC(dc);
  if (!saved)
    return;
  IntersectClipRect(dc, gutter.left, gutter.top, gutter.right, gutter.bottom);
  SetBkMode(dc, TRANSPARENT);
  SetTextColor(dc, GetSysColor(COLOR_WINDOWTEXT));
  while (offset < storyLength) {
    POINTL position = codePosition(hwnd, offset);
    if (position.y == LONG_MIN || position.y >= gutter.bottom)
      break;
    LONG next;
    if (FAILED(range->Move(tomParagraph, 1, nullptr)) ||
        FAILED(range->GetStart(&next)) || next <= offset)
      next = storyLength;
    if (position.y + editor.gutterHeight > gutter.top) {
      bool current = caret >= offset && caret < next;
      HFONT font = current && editor.lineNumberFont ? editor.lineNumberFont : editor.lineNumberBaseFont;
      SelectObject(dc, font);
      RECT cell{gutter.left, position.y, gutter.right - editor.gutterPadding,
                position.y + editor.gutterHeight};
      std::wstring number = std::to_wstring(line);
      DrawTextW(dc, number.c_str(), static_cast<int>(number.size()), &cell,
                DT_SINGLELINE | DT_TOP | DT_RIGHT | DT_NOPREFIX);
    }
    offset = next;
    ++line;
  }
  RestoreDC(dc, saved);
}

static void highlight(const std::shared_ptr<State> &s) {
  if (!s || (s->language.empty() && !s->syntaxColored) || s->highlighting)
    return;
  HWND h = s->hwnd;
  auto document = editorDocument(h);
  ComPtr<ITextRange> range;
  LONG storyLength;
  if (!document || FAILED(document->Range(0, 0, &range)) ||
      FAILED(range->GetStoryLength(&storyLength)) || storyLength < 1)
    return;
  // Read Rich Edit's logical offsets, including one unit per paragraph break.
  LONG length = storyLength - 1;
  BSTR raw = nullptr;
  if (!s->language.empty() && length &&
      (FAILED(range->SetRange(0, length)) || FAILED(range->GetText(&raw)) || !raw))
    return;
  std::unique_ptr<OLECHAR, decltype(&SysFreeString)> owned(raw, SysFreeString);
  std::wstring_view text(raw ? raw : L"", SysStringLen(raw));
  s->highlighting = true;
  // Syntax coloring must leave the user's edit at the top of the undo stack.
  bool suspended = SUCCEEDED(document->Undo(tomSuspend, nullptr));
  LONG freezeCount = 0;
  bool frozen = SUCCEEDED(document->Freeze(&freezeCount));
  auto fontAt = [&](LONG start, LONG end) {
    ComPtr<ITextFont> font;
    if (SUCCEEDED(range->SetRange(start, end)))
      range->GetFont(&font);
    return font;
  };
  auto paint = [&](LONG start, LONG end, LONG color) {
    if (auto font = fontAt(start, end))
      font->SetForeColor(color);
  };
  bool sourceLanguage = s->language == L"python" || s->language == L"c" || s->language == L"cpp";
  paint(0, length, s->language.empty() || s->language == L"json" || sourceLanguage
                       ? tomAutoColor : RGB(32, 32, 32));
  if (sourceLanguage || s->sourceEmphasis) {
    LOGFONTW baseFont{};
    auto handle = reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0));
    bool bold = handle && GetObjectW(handle, sizeof(baseFont), &baseFont) &&
                baseFont.lfWeight >= FW_BOLD;
    if (auto font = fontAt(0, length))
      font->SetBold(bold ? tomTrue : tomFalse);
    s->sourceEmphasis = sourceLanguage;
  }
  if (s->jsonErrors) {
    if (auto font = fontAt(0, length))
      font->SetBackColor(tomAutoColor);
    s->jsonErrors = false;
  }
  if (s->language == L"json") {
    // Match the constant and escape colors in GtkSourceView's Classic scheme.
    minigui::highlightJson(text, [&](size_t start, size_t end, minigui::JsonColor kind) {
      auto font = fontAt(static_cast<LONG>(start), static_cast<LONG>(end));
      if (!font)
        return;
      if (kind == minigui::JsonColor::Error) {
        s->jsonErrors |= SUCCEEDED(font->SetBackColor(RGB(255, 0, 0)));
      } else {
        font->SetForeColor(kind == minigui::JsonColor::Escape ? RGB(106, 90, 205) : RGB(255, 0, 255));
      }
    });
  } else if (sourceLanguage) {
    auto language = s->language == L"python" ? minigui::CodeLanguage::Python
                  : s->language == L"c" ? minigui::CodeLanguage::C : minigui::CodeLanguage::Cpp;
    minigui::highlightSource(text, language, [&](size_t start, size_t end, minigui::CodeColor kind) {
      static const LONG classic[] = {tomAutoColor, RGB(0, 0, 255), RGB(255, 0, 255),
                                      RGB(106, 90, 205), RGB(0, 138, 140), RGB(165, 42, 42),
                                      RGB(46, 139, 87), RGB(160, 32, 240)};
      auto font = fontAt(static_cast<LONG>(start), static_cast<LONG>(end));
      if (!font)
        return;
      font->SetForeColor(classic[static_cast<size_t>(kind)]);
      if (kind == minigui::CodeColor::Keyword || kind == minigui::CodeColor::Type)
        font->SetBold(tomTrue);
    });
  } else if (!s->language.empty()) {
    const std::wstring keywords =
        L" function end if then else for each in while return print import "
        L"package struct static const global true false void class def pass from "
        L"as and or not switch case break continue ";
    for (size_t i = 0; i < text.size();) {
      size_t begin = i;
      if (text[i] == L'"' || text[i] == L'\'') {
        wchar_t q = text[i++];
        while (i < text.size()) {
          if (text[i] == L'\\') {
            i = std::min(i + 2, text.size());
            continue;
          }
          if (text[i++] == q)
            break;
        }
        paint(static_cast<LONG>(begin), static_cast<LONG>(i), RGB(160, 60, 40));
      } else if (text[i] == L'#' ||
                 (i + 1 < text.size() && text[i] == L'/' && text[i + 1] == L'/')) {
        while (i < text.size() && text[i] != L'\n' && text[i] != L'\r')
          ++i;
        paint(static_cast<LONG>(begin), static_cast<LONG>(i), RGB(40, 130, 65));
      } else if (iswalpha(text[i]) || text[i] == L'_') {
        while (i < text.size() && (iswalnum(text[i]) || text[i] == L'_'))
          ++i;
        if (keywords.find(L" " + std::wstring(text.substr(begin, i - begin)) + L" ") !=
            std::wstring::npos)
          paint(static_cast<LONG>(begin), static_cast<LONG>(i), RGB(55, 80, 185));
      } else {
        ++i;
      }
    }
  }
  if (suspended)
    document->Undo(tomResume, nullptr);
  if (frozen)
    document->Unfreeze(&freezeCount);
  InvalidateRect(h, nullptr, FALSE);
  s->syntaxColored = !s->language.empty();
  s->highlighting = false;
}
static LRESULT CALLBACK fontProc(HWND h, UINT m, WPARAM w, LPARAM l,
                                 UINT_PTR id, DWORD_PTR) {
  if (m == WM_NCDESTROY) {
    HANDLE f = RemovePropW(h, L"MiniGuiOwnedFont");
    if (f)
      DeleteObject(f);
    RemoveWindowSubclass(h, fontProc, id);
  }
  return DefSubclassProc(h, m, w, l);
}

static bool setControlFont(HWND hwnd, const std::wstring &family, int size,
                           int weight) {
  if (!IsWindow(hwnd))
    return false;
  HFONT font =
      CreateFontW(-size, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                  0, 0, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                  family.empty() ? L"Segoe UI" : family.c_str());
  if (!font)
    return false;
  HANDLE previous = GetPropW(hwnd, L"MiniGuiOwnedFont");
  if (!SetWindowSubclass(hwnd, fontProc, 2, 0) ||
      !SetPropW(hwnd, L"MiniGuiOwnedFont", font)) {
    if (!previous)
      RemoveWindowSubclass(hwnd, fontProc, 2);
    DeleteObject(font);
    return false;
  }
  SendMessageW(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
  if (previous)
    DeleteObject(previous);
  return true;
}

struct ControlBorder {
  HBRUSH brush;
  int width;
};

static void paintControlBorder(HWND hwnd, HDC dc, const ControlBorder &border) {
  RECT rect{};
  if (!GetClientRect(hwnd, &rect) || rect.right <= 0 || rect.bottom <= 0)
    return;
  LONG width = std::min<LONG>(
      border.width, (std::min(rect.right, rect.bottom) + 1) / 2);
  RECT edges[] = {{0, 0, rect.right, width},
                  {0, rect.bottom - width, rect.right, rect.bottom},
                  {0, width, width, rect.bottom - width},
                  {rect.right - width, width, rect.right, rect.bottom - width}};
  for (const RECT &edge : edges)
    FillRect(dc, &edge, border.brush);
}

static LRESULT CALLBACK borderProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                   UINT_PTR id, DWORD_PTR data) {
  if (msg == WM_NCDESTROY) {
    auto border = reinterpret_cast<ControlBorder *>(data);
    RemoveWindowSubclass(hwnd, borderProc, id);
    DeleteObject(border->brush);
    delete border;
    return DefSubclassProc(hwnd, msg, wp, lp);
  }
  LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
  if (msg != WM_PAINT && msg != WM_PRINTCLIENT &&
      !(msg == WM_PRINT && (lp & PRF_CLIENT)))
    return result;
  // The default procedure may have invoked application code that replaces the
  // border or destroys the control. Query the current state after painting.
  DWORD_PTR current = 0;
  if (!GetWindowSubclass(hwnd, borderProc, id, &current))
    return result;
  HDC dc = msg == WM_PAINT ? GetDC(hwnd) : reinterpret_cast<HDC>(wp);
  if (dc)
    paintControlBorder(hwnd, dc, *reinterpret_cast<ControlBorder *>(current));
  if (dc && msg == WM_PAINT)
    ReleaseDC(hwnd, dc);
  return result;
}

static bool setControlBorder(HWND hwnd, const char *hex, int width) {
  if (!IsWindow(hwnd))
    return false;
  DWORD_PTR data = 0;
  GetWindowSubclass(hwnd, borderProc, 3, &data);
  auto border = reinterpret_cast<ControlBorder *>(data);
  if (!width) {
    if (border) {
      if (!RemoveWindowSubclass(hwnd, borderProc, 3))
        return false;
      DeleteObject(border->brush);
      delete border;
    }
  } else {
    HBRUSH brush = CreateSolidBrush(color(hex));
    if (!brush)
      return false;
    if (!border) {
      border = new (std::nothrow) ControlBorder{brush, width};
      if (!border || !SetWindowSubclass(hwnd, borderProc, 3, (DWORD_PTR)border)) {
        delete border;
        DeleteObject(brush);
        return false;
      }
    } else {
      DeleteObject(border->brush);
      *border = {brush, width};
    }
  }
  InvalidateRect(hwnd, nullptr, TRUE);
  return true;
}

struct EditorSelection {
  ComPtr<ITextDocument> document;
  LONG start, end, length;
  bool backwards;
};

static bool readEditorSelection(HWND hwnd, EditorSelection &edit) {
  edit.document = editorDocument(hwnd);
  ComPtr<ITextSelection> selection;
  LONG flags, storyLength;
  if (!edit.document ||
      FAILED(edit.document->GetSelection(&selection)) ||
      FAILED(selection->GetStart(&edit.start)) || FAILED(selection->GetEnd(&edit.end)) ||
      FAILED(selection->GetFlags(&flags)) ||
      FAILED(selection->GetStoryLength(&storyLength)) || storyLength < 1)
    return false;
  // TOM includes Rich Edit's implicit final paragraph marker in the story.
  edit.length = storyLength - 1;
  edit.start = std::min(edit.start, edit.length);
  edit.end = std::min(edit.end, edit.length);
  edit.backwards = (flags & tomSelStartActive) != 0;
  return true;
}

static bool insertIndentedLine(HWND hwnd) {
  EditorSelection edit;
  if (!readEditorSelection(hwnd, edit))
    return false;
  LONG caret = edit.backwards ? edit.start : edit.end;
  LONG paragraph;
  ComPtr<ITextRange> prefix;
  if (FAILED(edit.document->Range(caret, caret, &prefix)) ||
      FAILED(prefix->StartOf(tomParagraph, tomMove, nullptr)) ||
      FAILED(prefix->GetStart(&paragraph)) || paragraph >= caret)
    return false;

  LRESULT available = SendMessageW(hwnd, EM_GETLIMITTEXT, 0, 0) - edit.length + (edit.end - edit.start);
  if (available <= 1)
    return false;

  // Match GtkSourceView's leading whitespace up to the active selection end.
  VARIANT spaces{};
  spaces.vt = VT_BSTR;
  spaces.bstrVal = SysAllocString(L" \t\v\f\u00a0\u1680\u2000\u2001\u2002\u2003"
                                L"\u2004\u2005\u2006\u2007\u2008\u2009\u200a\u202f\u205f\u3000");
  if (!spaces.bstrVal)
    return false;
  LONG count = static_cast<LONG>(std::min<LRESULT>(caret - paragraph, available - 1));
  LONG copied = 0;
  HRESULT result = prefix->MoveEndWhile(&spaces, count, &copied);
  VariantClear(&spaces);
  if (FAILED(result) || !copied)
    return false;
  BSTR raw = nullptr;
  if (FAILED(prefix->GetText(&raw)) || !raw)
    return false;
  std::unique_ptr<OLECHAR, decltype(&SysFreeString)> indent(raw, SysFreeString);
  std::wstring insertion(1, L'\r');
  insertion.append(indent.get(), SysStringLen(indent.get()));
  SendMessageW(hwnd, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(insertion.c_str()));
  return true;
}

struct IndentEdit {
  LONG position, removed, tabs, spaces;
};

static constexpr LONG CodeTabWidth = 8;

static LONG moveSelectionMark(LONG mark, LONG position, LONG removed, LONG inserted) {
  if (mark < position)
    return mark;
  return std::max(position, mark - removed) + inserted;
}

static std::vector<IndentEdit> lineIndentEdits(const wchar_t *text, LONG length, bool outdent) {
  std::vector<IndentEdit> edits;
  LONG line = 0;
  while (line < length) {
    LONG end = line;
    while (end < length && text[end] != L'\r')
      ++end;
    LONG position = line;
    if (!outdent) {
      while (position < end && text[position] == L'\t')
        ++position;
    }
    LONG spaces = 0;
    while (spaces < CodeTabWidth && position + spaces < end && text[position + spaces] == L' ')
      ++spaces;
    if (outdent) {
      LONG remove = spaces;
      if (spaces < CodeTabWidth && position + spaces < end && text[position + spaces] == L'\t')
        ++remove;
      if (remove)
        edits.push_back({position, remove, 0, 0});
    } else if (line != end) {
      // Replacing a full tab stop of spaces with a tab leaves the same column.
      edits.push_back({position, spaces, 1 + spaces / CodeTabWidth, spaces % CodeTabWidth});
    }
    if (end == length)
      break;
    line = end + 1;
  }
  return edits;
}

static void applyIndentEdits(HWND hwnd, EditorSelection &edit, ITextRange *range, LONG first,
                             const std::vector<IndentEdit> &edits) {
  if (edits.empty() || FAILED(edit.document->BeginEditCollection()))
    return;
  LONG frozen = 0;
  bool redrawDeferred = SUCCEEDED(edit.document->Freeze(&frozen));
  LRESULT mask = SendMessageW(hwnd, EM_GETEVENTMASK, 0, 0);
  SendMessageW(hwnd, EM_SETEVENTMASK, 0, mask & ~ENM_CHANGE);
  const LRESULT limit = SendMessageW(hwnd, EM_GETLIMITTEXT, 0, 0);
  LONG offset = 0;
  bool changed = false;
  for (const IndentEdit &line : edits) {
    LONG at = first + line.position + offset;
    LONG room = static_cast<LONG>(std::clamp<LRESULT>(
        limit - edit.length + line.removed, 0, line.tabs + line.spaces));
    if (!room && !line.removed)
      continue;
    wchar_t replacement[CodeTabWidth + 1]{};
    std::fill_n(replacement, std::min(room, line.tabs), L'\t');
    std::fill(replacement + std::min(room, line.tabs), replacement + room, L' ');
    std::unique_ptr<OLECHAR, decltype(&SysFreeString)> text(
        SysAllocStringLen(replacement, room), SysFreeString);
    if (!text || FAILED(range->SetRange(at, at + line.removed)) ||
        FAILED(range->SetText(text.get())))
      break;
    edit.start = moveSelectionMark(edit.start, at, line.removed, room);
    edit.end = moveSelectionMark(edit.end, at, line.removed, room);
    edit.length += room - line.removed;
    offset += room - line.removed;
    changed = true;
  }
  if (changed) {
    SendMessageW(hwnd, EM_SETSEL, edit.backwards ? edit.end : edit.start,
                 edit.backwards ? edit.start : edit.end);
  }
  edit.document->EndEditCollection();
  if (redrawDeferred)
    edit.document->Unfreeze(&frozen);
  SendMessageW(hwnd, EM_SETEVENTMASK, 0, mask);
  if (changed) {
    SendMessageW(hwnd, EM_SCROLLCARET, 0, 0);
    if (mask & ENM_CHANGE) {
      SendMessageW(GetParent(hwnd), WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(hwnd), EN_CHANGE),
                   reinterpret_cast<LPARAM>(hwnd));
    }
  }
}

static void editTab(HWND hwnd, bool outdent) {
  EditorSelection edit;
  if (!readEditorSelection(hwnd, edit))
    return;
  ComPtr<ITextRange> range;
  LONG first, last, stop;
  if (FAILED(edit.document->Range(edit.start, edit.start, &range)) ||
      FAILED(range->StartOf(tomParagraph, tomMove, nullptr)) ||
      FAILED(range->GetStart(&first)) ||
      FAILED(range->SetRange(edit.end, edit.end)) ||
      FAILED(range->StartOf(tomParagraph, tomMove, nullptr)) ||
      FAILED(range->GetStart(&last)))
    return;
  stop = last;
  if (first == last || edit.end != last) {
    // At a paragraph boundary, TOM can resolve the end to the previous line.
    LONG inside = std::max(edit.end, std::min(last + 1, edit.length));
    if (FAILED(range->SetRange(inside, inside)) ||
        FAILED(range->EndOf(tomParagraph, tomMove, nullptr)) ||
        FAILED(range->GetEnd(&stop)))
      return;
    stop = std::min(stop, edit.length);
  }
  LONG lastContent = stop;
  if (stop > last) {
    LONG tail;
    if (FAILED(range->SetRange(stop - 1, stop - 1)) || FAILED(range->GetChar(&tail)))
      return;
    if (tail == L'\r')
      --lastContent;
  }
  bool wholeLine = edit.start == first && edit.end == lastContent && edit.start != edit.end;
  if (!outdent && first == last && !wholeLine) {
    LRESULT available = SendMessageW(hwnd, EM_GETLIMITTEXT, 0, 0) - edit.length + (edit.end - edit.start);
    if (available > 0 || edit.start != edit.end)
      SendMessageW(hwnd, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(available > 0 ? L"\t" : L""));
    return;
  }
  BSTR raw = nullptr;
  if (first >= stop || FAILED(range->SetRange(first, stop)) ||
      FAILED(range->GetText(&raw)) || !raw)
    return;
  std::unique_ptr<OLECHAR, decltype(&SysFreeString)> text(raw, SysFreeString);
  auto edits = lineIndentEdits(text.get(), static_cast<LONG>(SysStringLen(text.get())), outdent);
  applyIndentEdits(hwnd, edit, range.Get(), first, edits);
}

static bool clickCodeGutter(const State &editor, UINT message, WPARAM buttons, LPARAM point) {
  HWND hwnd = editor.hwnd;
  LONG x = static_cast<short>(LOWORD(point));
  LONG y = static_cast<short>(HIWORD(point));
  if (x < 0 || x >= editor.gutterWidth)
    return false;
  RECT area{};
  SendMessageW(hwnd, EM_GETRECT, 0, reinterpret_cast<LPARAM>(&area));
  POINTL hit{area.left, y};
  LONG offset = static_cast<LONG>(SendMessageW(hwnd, EM_CHARFROMPOS, 0, reinterpret_cast<LPARAM>(&hit)));
  EditorSelection edit;
  if (offset < 0 || !readEditorSelection(hwnd, edit))
    return true;
  ComPtr<ITextRange> range;
  LONG first, end;
  offset = std::min(offset, edit.length);
  if (FAILED(edit.document->Range(offset, offset, &range)) ||
      FAILED(range->StartOf(tomParagraph, tomMove, nullptr)) ||
      FAILED(range->GetStart(&first)))
    return true;
  LONG inside = std::max(offset, std::min(first + 1, edit.length));
  if (FAILED(range->SetRange(inside, inside)) ||
      FAILED(range->EndOf(tomParagraph, tomMove, nullptr)) || FAILED(range->GetEnd(&end)))
    return true;
  end = std::min(end, edit.length);
  if (end > first) {
    LONG last;
    if (SUCCEEDED(range->SetRange(end - 1, end - 1)) &&
        SUCCEEDED(range->GetChar(&last)) && last == L'\r')
      --end;
  }
  POINTL top = codePosition(hwnd, first);
  POINTL bottom = codePosition(hwnd, end);
  if (y < top.y || y >= bottom.y + editor.gutterHeight)
    return true;

  LONG anchor = first, caret = first;
  if (message == WM_LBUTTONDBLCLK || (buttons & MK_CONTROL)) {
    caret = end;
  } else if (buttons & MK_SHIFT) {
    if (edit.start < first) {
      anchor = end;
      caret = edit.start;
    } else {
      caret = std::max(edit.end, end);
    }
  }
  SetFocus(hwnd);
  if (editor.alive)
    SendMessageW(hwnd, EM_SETSEL, anchor, caret);
  return true;
}

static LRESULT CALLBACK richProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                 UINT_PTR id, DWORD_PTR data) {
  if (msg == WM_PAINT || msg == WM_PRINTCLIENT) {
    auto editor = find(hwnd);
    if (editor && editor->kind == L"CodeEditor") {
      sizeCodeGutter(*editor);
      LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
      if (editor->alive) {
        HDC dc = msg == WM_PAINT ? GetDC(hwnd) : reinterpret_cast<HDC>(wp);
        if (dc) {
          paintCodeGutter(*editor, dc);
          if (msg == WM_PAINT)
            ReleaseDC(hwnd, dc);
        }
      }
      return result;
    }
  }
  if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
    auto editor = find(hwnd);
    if (editor && editor->kind == L"CodeEditor" && clickCodeGutter(*editor, msg, wp, lp))
      return 0;
  }
  if (msg == WM_CHAR || msg == WM_PASTE || msg == WM_SETTEXT || msg == WM_CUT ||
      msg == WM_CLEAR || msg == WM_UNDO || msg == EM_UNDO || msg == EM_REDO ||
      msg == EM_REPLACESEL || (msg == WM_KEYDOWN && wp == VK_DELETE)) {
    auto editor = find(hwnd);
    if (editor && !editor->language.empty() && !editor->highlighting)
      SetTimer(hwnd, 42, 100, nullptr);
  }
  // Rich Edit inserts the default line break on key-down.
  if (msg == WM_KEYDOWN && wp == VK_RETURN &&
      !(GetKeyState(VK_SHIFT) & 0x8000) && !(GetKeyState(VK_CONTROL) & 0x8000) &&
      !(GetWindowLongPtrW(hwnd, GWL_STYLE) & ES_READONLY)) {
    auto state = find(hwnd);
    if (state && state->kind == L"CodeEditor" && insertIndentedLine(hwnd)) {
      if (state->alive) {
        SendMessageW(hwnd, EM_SCROLLCARET, 0, 0);
        if (!state->language.empty())
          SetTimer(hwnd, 42, 100, nullptr);
      }
      return 0;
    }
  }
  if (msg == WM_TIMER && wp == 42) {
    KillTimer(hwnd, 42);
    highlight(find(hwnd));
    return 0;
  }
  if ((msg == WM_KEYDOWN && wp == VK_TAB) || (msg == WM_CHAR && wp == L'\t')) {
    auto state = find(hwnd);
    if (state && state->kind == L"CodeEditor") {
      if (msg == WM_KEYDOWN && !(GetWindowLongPtrW(hwnd, GWL_STYLE) & ES_READONLY) &&
          !(GetKeyState(VK_CONTROL) & 0x8000) && !(GetKeyState(VK_MENU) & 0x8000)) {
        editTab(hwnd, (GetKeyState(VK_SHIFT) & 0x8000) != 0);
      }
      return 0;
    }
  }
  if (msg == WM_KEYDOWN && wp == VK_TAB) {
    SendMessageW(hwnd, EM_REPLACESEL, TRUE, (LPARAM)L"  ");
    return 0;
  }
  if (msg == WM_NCDESTROY) {
    auto s = find(hwnd);
    if (s) {
      s->alive = false;
      if (s->font)
        DeleteObject(s->font);
      if (s->lineNumberFont)
        DeleteObject(s->lineNumberFont);
      states.erase(std::remove(states.begin(), states.end(), s), states.end());
    }
    RemoveWindowSubclass(hwnd, richProc, id);
  }
  LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
  if (msg == WM_KEYDOWN || msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK ||
      (msg == WM_MOUSEMOVE && (wp & MK_LBUTTON)) || msg == EM_SETSEL || msg == EM_EXSETSEL) {
    auto editor = find(hwnd);
    if (editor && editor->kind == L"CodeEditor" && !editor->highlighting)
      redrawCodeGutter(*editor);
  }
  return result;
}
API HWND mx_create(const char *kind, HWND parent, int64_t id, const char *text,
                   int64_t x, int64_t y, int64_t width, int64_t height) {
  static HMODULE rich = LoadLibraryW(L"Msftedit.dll");
  (void)rich;
  static bool registered = []() {
    WNDCLASSW wc{};
    wc.lpfnWndProc = hostProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"MiniGuiExtra";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    return RegisterClassW(&wc) != 0;
  }();
  (void)registered;
  auto s = std::make_shared<State>();
  s->kind = wide(kind);
  bool edit = s->kind == L"RichTextBox" || s->kind == L"CodeEditor";
  DWORD style = WS_CHILD | WS_VISIBLE | WS_TABSTOP;
  if (!edit && s->kind != L"WebView")
    style &= ~WS_TABSTOP;
  if (edit)
    style |=
        ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL | WS_HSCROLL;
  HWND hwnd = CreateWindowExW(
      edit ? WS_EX_CLIENTEDGE : 0, edit ? MSFTEDIT_CLASS : L"MiniGuiExtra",
      wide(text).c_str(), style, (int)x, (int)y, (int)width, (int)height,
      parent, (HMENU)(INT_PTR)id, GetModuleHandleW(nullptr), nullptr);
  if (!hwnd)
    return nullptr;
  s->hwnd = hwnd;
  states.push_back(s);
  if (edit) {
    SendMessageW(hwnd, EM_SETEVENTMASK, 0, ENM_CHANGE);
    SetWindowSubclass(hwnd, richProc, 1, 0);
    if (s->kind == L"CodeEditor") {
      s->font = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY,
                            FIXED_PITCH, L"Consolas");
      SendMessageW(hwnd, WM_SETFONT, (WPARAM)s->font, TRUE);
      sizeCodeGutter(*s);
    }
  }
  if (s->kind == L"TrayIcon") {
    s->tray.cbSize = sizeof(s->tray);
    s->tray.hWnd = hwnd;
    s->tray.uID = 1;
    s->tray.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    s->tray.uCallbackMessage = TrayMessage;
    s->tray.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcsncpy_s(s->tray.szTip, wide(text).c_str(), _TRUNCATE);
    setTrayVisible(*s, true);
    ShowWindow(hwnd, SW_HIDE);
  }
  if (s->kind == L"WebView") {
    HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(init) && init != RPC_E_CHANGED_MODE) {
      s->status = init;
      return hwnd;
    }
    wchar_t local[MAX_PATH];
    SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, local);
    std::wstring folder = std::wstring(local) + L"\\MiniGui\\WebView2";
    s->status = CreateCoreWebView2EnvironmentWithOptions(
        nullptr, folder.c_str(), nullptr,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [s](HRESULT hr, ICoreWebView2Environment *env) -> HRESULT {
              if (!s->alive)
                return S_OK;
              if (FAILED(hr) || !env) {
                s->status = FAILED(hr) ? hr : E_FAIL;
                return S_OK;
              }
              HRESULT createController = env->CreateCoreWebView2Controller(
                  s->hwnd,
                  Callback<
                      ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                      [s](HRESULT hr,
                          ICoreWebView2Controller *controller) -> HRESULT {
                        if (!s->alive) {
                          if (controller)
                            controller->Close();
                          return S_OK;
                        }
                        s->status = FAILED(hr) || controller ? hr : E_FAIL;
                        if (FAILED(s->status))
                          return S_OK;
                        s->controller = controller;
                        s->status = controller->get_CoreWebView2(&s->web);
                        if (!s->web) {
                          if (SUCCEEDED(s->status))
                            s->status = E_FAIL;
                          return S_OK;
                        }
                        bounds(*s);
                        if (!s->pending.empty()) {
                          if (s->html)
                            s->web->NavigateToString(s->pending.c_str());
                          else
                            s->web->Navigate(s->pending.c_str());
                        }
                        return S_OK;
                      })
                      .Get());
              if (FAILED(createController))
                s->status = createController;
              return createController;
            })
            .Get());
  }
  return hwnd;
}
API int64_t mx_property(HWND hwnd, const char *key, const char *text,
                        int64_t value) {
  std::wstring k = wide(key), t = wide(text);
  if (k == L"font")
    return setControlFont(hwnd, t, value > 0 ? (int)std::min<int64_t>(value, 32767) : 12,
                          FW_NORMAL);
  if (k == L"fontSpec")
    return value >= 1000 && value <= 32767900 &&
           setControlFont(hwnd, t, value / 1000, value % 1000);
  if (k == L"border")
    return value >= 0 && value <= INT_MAX && setControlBorder(hwnd, text, value);
  auto s = find(hwnd);
  if (!s)
    return 0;
  if (k == L"imageStretch" && s->kind == L"Image") {
    s->imageStretch = (MiniGuiImageStretch)value;
    InvalidateRect(hwnd, nullptr, FALSE);
    return 1;
  }
  if (k == L"source" && s->kind == L"Image") {
    SIZE dimensions{};
    HBITMAP image = t.empty() ? nullptr : loadImage(t, dimensions);
    if (s->image)
      DeleteObject(s->image);
    s->image = image;
    s->imageSize = dimensions;
    InvalidateRect(hwnd, nullptr, FALSE);
    return image || t.empty();
  }
  if (k == L"url" || k == L"html") {
    s->pending = t;
    s->html = k == L"html";
    if (s->web) {
      HRESULT hr = s->html ? s->web->NavigateToString(t.c_str())
                           : s->web->Navigate(t.c_str());
      return SUCCEEDED(hr);
    }
    return SUCCEEDED(s->status) || s->status == E_PENDING;
  }
  if (k == L"status")
    return s->web ? 1 : (FAILED(s->status) && s->status != E_PENDING ? -1 : 0);
  if (k == L"items" && s->kind == L"TrayIcon") {
    if (s->menu)
      DestroyMenu(s->menu);
    s->menu = CreatePopupMenu();
    RemovePropW(hwnd, L"MiniGuiTraySelection");
    size_t start = 0;
    UINT i = 1;
    while (start < t.size()) {
      size_t end = t.find(L'\n', start);
      auto item = t.substr(start, end - start);
      AppendMenuW(s->menu, MF_STRING, i++, item.c_str());
      if (end == std::wstring::npos)
        break;
      start = end + 1;
    }
    return 1;
  }
  if (k == L"selectedIndex" && s->kind == L"TrayIcon")
    return (INT_PTR)GetPropW(hwnd, L"MiniGuiTraySelection") - 1;
  if (k == L"visible" && s->kind == L"TrayIcon")
    return setTrayVisible(*s, value != 0);
  if (k == L"icon" && s->kind == L"TrayIcon") {
    HICON replacement = t.empty()
        ? LoadIconW(nullptr, IDI_APPLICATION)
        : (HICON)LoadImageW(nullptr, t.c_str(), IMAGE_ICON, 0, 0,
                           LR_LOADFROMFILE | LR_DEFAULTSIZE);
    if (!replacement)
      return 0;
    HICON previous = s->tray.hIcon;
    s->tray.hIcon = replacement;
    if (s->trayVisible && !Shell_NotifyIconW(NIM_MODIFY, &s->tray)) {
      s->tray.hIcon = previous;
      if (!t.empty())
        DestroyIcon(replacement);
      return 0;
    }
    if (s->ownedTrayIcon)
      DestroyIcon(s->ownedTrayIcon);
    s->ownedTrayIcon = t.empty() ? nullptr : replacement;
    return 1;
  }
  if (k == L"language" && s->kind == L"CodeEditor") {
    if (t != L"minilang" && t != L"python" && t != L"json" && t != L"c" &&
        t != L"cpp" && t != L"")
      return 0;
    s->language = t;
    KillTimer(hwnd, 42);
    highlight(s);
    return 1;
  }
  return 0;
}
API int64_t mx_format(HWND hwnd, int64_t start, int64_t end, const char *hex,
                      int64_t bold, int64_t italic) {
  CHARRANGE prior{}, range{(LONG)start, (LONG)end};
  SendMessageW(hwnd, EM_EXGETSEL, 0, (LPARAM)&prior);
  SendMessageW(hwnd, EM_EXSETSEL, 0, (LPARAM)&range);
  CHARFORMAT2W f{};
  f.cbSize = sizeof f;
  f.dwMask = CFM_COLOR | CFM_BOLD | CFM_ITALIC;
  f.crTextColor = color(hex);
  f.dwEffects = (bold ? CFE_BOLD : 0) | (italic ? CFE_ITALIC : 0);
  LRESULT ok = SendMessageW(hwnd, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&f);
  SendMessageW(hwnd, EM_EXSETSEL, 0, (LPARAM)&prior);
  return ok;
}
API void mx_draw(HWND hwnd, int64_t op, double x, double y, double w, double h,
                 const char *hex, const char *text) {
  auto s = find(hwnd);
  if (!s)
    return;
  if (!op)
    s->drawing.clear();
  else
    s->drawing.push_back(
        {(int)op, (int)x, (int)y, (int)w, (int)h, color(hex), wide(text)});
  InvalidateRect(hwnd, nullptr, TRUE);
}
API int64_t mx_pump(int64_t wait) {
  MSG msg{};
  if (wait) {
    if (GetMessageW(&msg, nullptr, 0, 0) <= 0)
      return 0;
  } else if (!PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
    return 0;
  TranslateMessage(&msg);
  DispatchMessageW(&msg);
  return 1;
}
