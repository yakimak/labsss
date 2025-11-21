#include "Tests.h"
#include "EncodingUtils.h"
#include <iostream>
#include <locale>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#endif

int main() {
    std::locale::global(std::locale(""));
#ifdef _WIN32
    constexpr UINT kConsoleCodePage = 65001;
    SetConsoleOutputCP(kConsoleCodePage);
    SetConsoleCP(kConsoleCodePage);
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);
#endif

    std::wcout << L"=== ЛАБОРАТОРНАЯ РАБОТА №1: УМНЫЕ УКАЗАТЕЛИ ===\n";
    std::wcout << L"Вариант 4: Арифметика указателей\n\n";

    try {
        TestRunner runner;
        runner.runAllTests();
    }
    catch (const std::exception& e) {
        std::wcerr << L"ОШИБКА: " << Utf8ToWide(e.what()) << L"\n";
        return 1;
    }
    return 0;
}
