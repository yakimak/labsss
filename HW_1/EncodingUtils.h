#ifndef ENCODING_UTILS_H
#define ENCODING_UTILS_H

#include <string>
#include <codecvt>
#include <locale>

inline std::wstring Utf8ToWide(const std::string& utf8) {
    static std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
    return converter.from_bytes(utf8);
}

#endif // ENCODING_UTILS_H

