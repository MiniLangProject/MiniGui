// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string_view>
#include <vector>

namespace minigui {

enum class JsonColor { Constant, Escape, Error };

inline bool jsonDigit(wchar_t c) {
  return c >= L'0' && c <= L'9';
}

inline bool jsonHex(wchar_t c) {
  return jsonDigit(c) || (c >= L'a' && c <= L'f') || (c >= L'A' && c <= L'F');
}

inline size_t endJsonNumber(std::wstring_view text, size_t start) {
  size_t digits = start + (text[start] == L'-');
  if (digits == text.size() || !jsonDigit(text[digits]))
    return start;
  size_t position = digits + 1;
  if (text[digits] != L'0')
    while (position < text.size() && jsonDigit(text[position]))
      ++position;
  size_t integerEnd = position;
  if (position + 1 < text.size() && text[position] == L'.' && jsonDigit(text[position + 1])) {
    position += 2;
    while (position < text.size() && jsonDigit(text[position]))
      ++position;
  }
  if (position < text.size() && (text[position] == L'e' || text[position] == L'E')) {
    size_t exponent = position + 1;
    if (exponent < text.size() && (text[exponent] == L'+' || text[exponent] == L'-'))
      ++exponent;
    if (exponent < text.size() && jsonDigit(text[exponent])) {
      position = exponent + 1;
      while (position < text.size() && jsonDigit(text[position]))
        ++position;
    }
  }
  // Avoid accepting the final digit as a decimal before an unfinished fraction or exponent.
  if (position == integerEnd && position < text.size() &&
      (text[position] == L'.' || text[position] == L'e' || text[position] == L'E'))
    return position - digits > 1 ? position - 1 : start;
  return position;
}

inline bool jsonWord(wchar_t c) {
  return jsonDigit(c) || (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || c == L'_';
}

inline size_t endJsonLiteral(std::wstring_view text, size_t start) {
  if (start && jsonWord(text[start - 1]))
    return start;
  std::wstring_view literal;
  switch (text[start]) {
  case L't': literal = L"true"; break;
  case L'f': literal = L"false"; break;
  case L'n': literal = L"null"; break;
  default: return start;
  }
  size_t end = start + literal.size();
  if (end > text.size() || (end < text.size() && jsonWord(text[end])) ||
      text.substr(start, literal.size()) != literal)
    return start;
  return end;
}

inline size_t endJsonCharacter(std::wstring_view text, size_t start) {
  // Keep a UTF-16 surrogate pair together when marking an invalid character.
  if (text[start] >= 0xd800 && text[start] <= 0xdbff && start + 1 < text.size() &&
      text[start + 1] >= 0xdc00 && text[start + 1] <= 0xdfff)
    return start + 2;
  return start + 1;
}

template <typename Paint>
size_t highlightJsonString(std::wstring_view text, size_t start, Paint paint) {
  size_t end = start + 1;
  while (end < text.size() && text[end] != L'\r' && text[end] != L'\n') {
    wchar_t c = text[end++];
    if (c == L'"')
      break;
    if (c == L'\\' && end < text.size()) {
      wchar_t escaped = text[end++];
      if (escaped == L'\r' && end < text.size() && text[end] == L'\n')
        ++end;
    }
  }
  paint(start, end, JsonColor::Constant);
  for (size_t i = start + 1; i < end;) {
    if (text[i++] != L'\\')
      continue;
    size_t escape = i - 1;
    JsonColor color = JsonColor::Error;
    if (i < end) {
      wchar_t marker = text[i];
      i = endJsonCharacter(text, i);
      if (std::wstring_view(L"ntrfb\"\\/").find(marker) != std::wstring_view::npos) {
        color = JsonColor::Escape;
      } else if (marker == L'u' && end - i >= 4 &&
                 jsonHex(text[i]) && jsonHex(text[i + 1]) &&
                 jsonHex(text[i + 2]) && jsonHex(text[i + 3])) {
        i += 4;
        color = JsonColor::Escape;
      } else if (marker == L'x' && end - i >= 2 && jsonHex(text[i]) && jsonHex(text[i + 1])) {
        i += 2;
      } else if (marker >= L'0' && marker <= L'7') {
        int extra = marker <= L'3' ? 2 : 1;
        while (extra-- > 0 && i < end && text[i] >= L'0' && text[i] <= L'7')
          ++i;
      } else if (marker == L'\r' && i < end && text[i] == L'\n') {
        ++i;
      }
    }
    paint(escape, i, color);
  }
  return end;
}

template <typename Paint>
void highlightJson(std::wstring_view text, Paint paint) {
  enum class Scope : unsigned char { Document, Array, ObjectKey, ObjectValue };
  std::vector<Scope> scopes{Scope::Document};
  size_t errorStart = 0, errorEnd = 0;
  auto emit = [&](size_t start, size_t end, JsonColor color) {
    if (color == JsonColor::Error && errorEnd == start && errorEnd > errorStart) {
      errorEnd = end;
      return;
    }
    if (errorEnd > errorStart)
      paint(errorStart, errorEnd, JsonColor::Error);
    errorStart = errorEnd = 0;
    if (color == JsonColor::Error) {
      errorStart = start;
      errorEnd = end;
    } else {
      paint(start, end, color);
    }
  };
  for (size_t position = 0; position < text.size();) {
    wchar_t c = text[position];
    Scope scope = scopes.back();
    if (std::wstring_view(L" \t\r\n").find(c) != std::wstring_view::npos) {
      ++position;
    } else if (c == L'"') {
      position = highlightJsonString(text, position, emit);
    } else if ((c == L'}' && (scope == Scope::ObjectKey || scope == Scope::ObjectValue)) ||
               (c == L']' && scope == Scope::Array)) {
      scopes.pop_back();
      ++position;
    } else if (c == L':' && scope == Scope::ObjectKey) {
      scopes.back() = Scope::ObjectValue;
      emit(position, position + 1, JsonColor::Constant);
      ++position;
    } else if (c == L',' && (scope == Scope::Array || scope == Scope::ObjectValue)) {
      if (scope == Scope::ObjectValue)
        scopes.back() = Scope::ObjectKey;
      ++position;
    } else if (scope != Scope::ObjectKey && (c == L'{' || c == L'[')) {
      scopes.push_back(c == L'{' ? Scope::ObjectKey : Scope::Array);
      ++position;
    } else {
      size_t end = position;
      if (scope != Scope::ObjectKey)
        end = c == L'-' || jsonDigit(c) ? endJsonNumber(text, position) : endJsonLiteral(text, position);
      if (end > position) {
        emit(position, end, JsonColor::Constant);
      } else {
        end = endJsonCharacter(text, position);
        emit(position, end, JsonColor::Error);
      }
      position = end;
    }
  }
  if (errorEnd > errorStart)
    paint(errorStart, errorEnd, JsonColor::Error);
}

} // namespace minigui
