// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <algorithm>
#include <cwctype>
#include <string>
#include <string_view>

namespace minigui {

enum class CodeLanguage { Python, C, Cpp };
enum class CodeColor { Plain, Comment, Constant, Escape, Identifier, Keyword, Type, Directive };

inline bool codeWordIn(std::wstring_view word, std::wstring_view words) {
  if (word.empty()) return false;
  for (size_t hit = words.find(word); hit != words.npos; hit = words.find(word, hit + 1)) {
    size_t end = hit + word.size();
    if ((!hit || words[hit - 1] == L' ') && (end == words.size() || words[end] == L' '))
      return true;
  }
  return false;
}

inline CodeColor codeWordColor(std::wstring_view word, CodeLanguage language) {
  if (language == CodeLanguage::Python) {
    if (codeWordIn(word, L"from import as"))
      return CodeColor::Directive;
    if (codeWordIn(word, L"False True None NotImplemented Ellipsis"))
      return CodeColor::Constant;
    if (codeWordIn(word, L"and assert async await break class continue def del elif else except exec finally for "
                         L"global if in is lambda nonlocal not or pass print raise return try while with yield"))
      return CodeColor::Keyword;
    if (codeWordIn(word, L"Exception ArithmeticError AssertionError AttributeError EOFError ImportError "
                         L"IndexError KeyError LookupError MemoryError NameError OSError OverflowError "
                         L"RuntimeError StopIteration SyntaxError SystemExit TypeError UnicodeError "
                         L"ValueError Warning ZeroDivisionError"))
      return CodeColor::Type;
    if (codeWordIn(word, L"__name__ __file__ __doc__ abs all any ascii bin callable chr compile delattr dir "
                         L"divmod eval filter format getattr globals hasattr hash help hex id input isinstance "
                         L"issubclass iter len locals map max min next oct open ord pow repr reversed round "
                         L"setattr sorted sum vars bool bytearray bytes complex dict enumerate float frozenset "
                         L"int list memoryview object range set slice str tuple type zip"))
      return CodeColor::Identifier;
    return CodeColor::Plain;
  }
  if (codeWordIn(word, L"true false NULL stdin stdout stderr EOF EXIT_FAILURE EXIT_SUCCESS __cplusplus "
                       L"__LINE__ __FILE__ __func__ __STDC__"))
    return CodeColor::Constant;
  if (codeWordIn(word, L"auto bool char const double extern float inline int long register restrict short signed "
                       L"static unsigned void volatile _Bool _Complex _Imaginary size_t ptrdiff_t intptr_t uintptr_t "
                       L"int8_t uint8_t int16_t uint16_t int32_t uint32_t int64_t uint64_t wchar_t FILE"))
    return CodeColor::Type;
  if (codeWordIn(word, L"break case continue default do else enum for goto if return sizeof struct switch typedef "
                       L"union while _Alignas _Alignof _Atomic _Generic _Noreturn _Static_assert _Thread_local"))
    return CodeColor::Keyword;
  if (language != CodeLanguage::Cpp)
    return CodeColor::Plain;
  if (codeWordIn(word, L"char8_t char16_t char32_t explicit mutable nullptr_t"))
    return CodeColor::Type;
  if (codeWordIn(word, L"alignas alignof and and_eq asm bitand bitor catch class compl concept const_cast "
                       L"consteval constexpr constinit co_await co_return co_yield decltype delete dynamic_cast "
                       L"export final friend import module namespace new noexcept not not_eq nullptr operator or "
                       L"or_eq override private protected public reinterpret_cast requires static_assert "
                       L"static_cast template this thread_local throw try typeid typename using virtual xor xor_eq"))
    return CodeColor::Keyword;
  return CodeColor::Plain;
}

inline bool codeLineBreak(wchar_t c) { return c == L'\r' || c == L'\n'; }
inline bool codeIdentifierStart(wchar_t c) { return c == L'_' || std::iswalpha(c) != 0; }
inline bool codeIdentifierPart(wchar_t c) { return c == L'_' || std::iswalnum(c) != 0; }
inline bool codeDigit(wchar_t c) { return c >= L'0' && c <= L'9'; }

inline int codeDigitValue(wchar_t c) {
  if (codeDigit(c)) return c - L'0';
  if (c >= L'a' && c <= L'f') return c - L'a' + 10;
  if (c >= L'A' && c <= L'F') return c - L'A' + 10;
  return 16;
}

inline size_t codeLineEnd(std::wstring_view text, size_t i, bool splice) {
  while (i < text.size()) {
    if (codeLineBreak(text[i])) {
      if (!splice || !i || text[i - 1] != L'\\')
        break;
      if (text[i] == L'\r' && i + 1 < text.size() && text[i + 1] == L'\n') ++i;
    }
    ++i;
  }
  return i;
}

inline size_t codeNumberEnd(std::wstring_view text, size_t i, CodeLanguage language) {
  bool python = language == CodeLanguage::Python;
  wchar_t separator = python ? L'_' : language == CodeLanguage::Cpp ? L'\'' : L'\0';
  int base = 10;
  if (text[i] == L'0' && i + 1 < text.size()) {
    wchar_t prefix = static_cast<wchar_t>(std::towlower(text[i + 1]));
    if (prefix == L'x') base = 16;
    else if (prefix == L'b') base = 2;
    else if (prefix == L'o' && python) base = 8;
    if (base != 10) i += 2;
  }
  auto digits = [&](int radix) {
    while (i < text.size()) {
      if (codeDigitValue(text[i]) < radix) ++i;
      else if (separator && text[i] == separator && i + 1 < text.size() &&
               codeDigitValue(text[i + 1]) < radix) ++i;
      else break;
    }
  };
  digits(base);
  if ((base == 10 || (base == 16 && !python)) && i < text.size() && text[i] == L'.') {
    ++i;
    digits(base);
  }
  if (i < text.size() && ((base == 10 && (text[i] == L'e' || text[i] == L'E')) ||
      (base == 16 && !python && (text[i] == L'p' || text[i] == L'P')))) {
    size_t exponent = i++;
    if (i < text.size() && (text[i] == L'+' || text[i] == L'-')) ++i;
    if (i < text.size() && codeDigit(text[i])) digits(10);
    else i = exponent;
  }
  if (python) {
    if (i < text.size() && (text[i] == L'j' || text[i] == L'J')) ++i;
  } else {
    while (i < text.size() && std::wstring_view(L"uUlLfF").find(text[i]) != text.npos) ++i;
  }
  return i;
}

struct CodeQuote {
  size_t position;
  bool raw;
};

inline CodeQuote codeQuote(std::wstring_view text, size_t start, CodeLanguage language) {
  auto quote = [](wchar_t c) { return c == L'"' || c == L'\''; };
  if (quote(text[start])) return {start, false};
  size_t at = start;
  while (at < text.size() && at - start < 3 && !quote(text[at])) ++at;
  if (at == text.size() || !quote(text[at])) return {text.npos, false};
  std::wstring_view prefix = text.substr(start, at - start);
  if (language == CodeLanguage::Python) {
    wchar_t lower[4] = {};
    for (size_t i = 0; i < prefix.size(); i++) lower[i] = static_cast<wchar_t>(std::towlower(prefix[i]));
    if (codeWordIn(lower, L"r b u f rb br rf fr ur ru"))
      return {at, std::wstring_view(lower).find(L'r') != text.npos};
  } else {
    if (language == CodeLanguage::Cpp && text[at] == L'"' &&
        codeWordIn(prefix, L"R u8R uR UR LR"))
      return {at, true};
    if (codeWordIn(prefix, L"u8 u U L"))
      return {at, false};
  }
  return {text.npos, false};
}

inline size_t codeEscapeEnd(std::wstring_view text, size_t start, size_t end, bool python) {
  size_t at = std::min(start + 2, end);
  if (start + 1 >= end) return at;
  wchar_t kind = text[start + 1];
  if (kind == L'\r' && at < end && text[at] == L'\n') return at + 1;
  if (kind >= L'0' && kind <= L'7') {
    while (at < end && at < start + 4 && text[at] >= L'0' && text[at] <= L'7') ++at;
  } else if (kind == L'x' || kind == L'u' || kind == L'U') {
    size_t limit = kind == L'U' ? start + 10 : kind == L'u' ? start + 6 : python ? start + 4 : end;
    while (at < end && at < limit && codeDigitValue(text[at]) < 16) ++at;
  }
  return at;
}

template <typename Paint>
size_t paintCodeString(std::wstring_view text, size_t start, CodeQuote quote, bool python, Paint &paint) {
  wchar_t delimiter = text[quote.position];
  size_t at = quote.position + 1;
  if (quote.raw && !python) {
    size_t open = at;
    while (open < text.size() && open - at <= 16 && text[open] != L'(' &&
           !std::iswspace(text[open]) && text[open] != L')' && text[open] != L'\\') ++open;
    if (open == text.size() || open - at > 16 || text[open] != L'(') return start;
    const std::wstring closing = L")" + std::wstring(text.substr(at, open - at)) + L"\"";
    size_t end = text.find(closing, open + 1);
    at = end == text.npos ? text.size() : end + closing.size();
    paint(start, at, CodeColor::Constant);
    return at;
  }
  const std::wstring_view triple = delimiter == L'"' ? L"\"\"\"" : L"'''";
  bool multiline = python && text.substr(quote.position, 3) == triple;
  if (multiline) at += 2;
  size_t content = at;
  while (at < text.size()) {
    if (text[at] == L'\\') {
      at = codeEscapeEnd(text, at, text.size(), python);
    } else if (multiline && text.substr(at, 3) == triple) {
      break;
    } else if (!multiline && (text[at] == delimiter || codeLineBreak(text[at]))) {
      break;
    } else {
      ++at;
    }
  }
  size_t end = at;
  if (at < text.size() && text[at] == delimiter) at += multiline ? 3 : 1;
  paint(start, at, CodeColor::Constant);
  if (!quote.raw && (python || delimiter == L'"')) {
    for (size_t escape = content; escape < end;) {
      if (text[escape] != L'\\') { ++escape; continue; }
      size_t next = codeEscapeEnd(text, escape, end, python);
      paint(escape, next, CodeColor::Escape);
      escape = next;
    }
  }
  return at;
}

template <typename Paint>
void highlightSource(std::wstring_view text, CodeLanguage language, Paint paint) {
  bool python = language == CodeLanguage::Python;
  bool leading = true;
  bool declaration = false;
  for (size_t i = 0; i < text.size();) {
    size_t start = i;
    wchar_t ch = text[i];
    if (std::iswspace(ch)) {
      if (codeLineBreak(ch)) {
        leading = true;
        declaration = false;
      }
      ++i;
      continue;
    }
    if ((python && ch == L'#') || (!python && text.substr(i, 2) == L"//")) {
      i = codeLineEnd(text, i, !python);
      paint(start, i, CodeColor::Comment);
    } else if (!python && text.substr(i, 2) == L"/*") {
      size_t end = text.find(L"*/", i + 2);
      i = end == text.npos ? text.size() : end + 2;
      paint(start, i, CodeColor::Comment);
    } else if (leading && !python && ch == L'#') {
      i = codeLineEnd(text, i, true);
      paint(start, i, CodeColor::Directive);
      size_t word = start + 1;
      while (word < i && (text[word] == L' ' || text[word] == L'\t')) ++word;
      size_t name = word;
      while (word < i && codeIdentifierPart(text[word])) ++word;
      if (codeWordIn(text.substr(name, word - name), L"include include_next import")) {
        while (word < i && (text[word] == L' ' || text[word] == L'\t')) ++word;
        if (word < i && (text[word] == L'<' || text[word] == L'"')) {
          size_t close = text.find(text[word] == L'<' ? L'>' : L'"', word + 1);
          if (close < i) paint(word, close + 1, CodeColor::Constant);
        }
      }
    } else if (leading && python && ch == L'@') {
      ++i;
      while (i < text.size() && (codeIdentifierPart(text[i]) || text[i] == L'.')) ++i;
      paint(start, i, CodeColor::Directive);
    } else if (codeDigit(ch) || (ch == L'.' && i + 1 < text.size() && codeDigit(text[i + 1]))) {
      i = codeNumberEnd(text, i, language);
      paint(start, i, CodeColor::Constant);
    } else {
      CodeQuote quote = codeQuote(text, start, language);
      if (quote.position != text.npos)
        i = paintCodeString(text, start, quote, python, paint);
      if (i == start && codeIdentifierStart(ch)) {
        ++i;
        while (i < text.size() && codeIdentifierPart(text[i])) ++i;
        std::wstring_view word = text.substr(start, i - start);
        CodeColor color = declaration ? CodeColor::Identifier : codeWordColor(word, language);
        if (python && !declaration && start && text[start - 1] == L'.' &&
            (color == CodeColor::Identifier || color == CodeColor::Type || color == CodeColor::Constant))
          color = CodeColor::Plain;
        declaration = python && (word == L"def" || word == L"class");
        if (color != CodeColor::Plain) paint(start, i, color);
      }
      if (i == start) ++i;
    }
    leading = false;
  }
}

} // namespace minigui
