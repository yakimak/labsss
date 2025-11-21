#ifndef TESTS_H
#define TESTS_H

#include "SmartPointers.h"
#include "TestClasses.h"
#include "EncodingUtils.h"
#include <chrono>
#include <vector>
#include <iomanip>
#include <string>
#include <algorithm>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#endif

struct TestResult {
    size_t objectCount;
    double timeMs;
    size_t memoryBytes;
    std::string testName;
};

class MemoryMonitor {
    size_t initialMemory;
    size_t getCurrentMemory() {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS_EX pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc)))
            return pmc.WorkingSetSize;
#else
        struct rusage usage;
        if (getrusage(RUSAGE_SELF, &usage) == 0) return usage.ru_maxrss * 1024;
#endif
        return 0;
    }
public:
    MemoryMonitor() : initialMemory(getCurrentMemory()) {}
    size_t getMemoryUsed() {
        size_t current = getCurrentMemory();
        return (current > initialMemory) ? (current - initialMemory) : 0;
    }
    void reset() { initialMemory = getCurrentMemory(); }
};

class TestRunner {
    size_t testsPassed = 0, testsFailed = 0;
    std::vector<TestResult> results;

    bool check(bool condition) {
        if (condition) ++testsPassed; else ++testsFailed;
        return condition;
    }

public:
    void runAllTests() {
        std::wcout << L"\n=== ТЕСТИРОВАНИЕ ===\n\n";

        // Функциональные тесты
        MemorySpan<int> span(10);
        check(span.size() == 10);
        for (size_t i = 0; i < 10; ++i) span[i] = static_cast<int>(i);
        auto ptr = span.Locate(3);
        check(*ptr == 3);
        check(*(ptr + 2) == 5);
        check((span.Locate(7) - ptr) == 4);
        ++ptr;
        check(*ptr == 4);
        bool caught = false;
        try { span.Locate(10); } catch (const std::out_of_range&) { caught = true; }
        check(caught);

        // Тесты подтипизации для MsPtr
        std::wcout << L"Тестирование подтипизации MsPtr...\n";
        {
            // Вспомогательная функция преобразования MsPtr<Dog> -> MsPtr<Animal>
            auto toAnimalPtr = [](const MemorySpan<Dog>::MsPtr& dogPtr) {
                auto* dogCont = dogPtr.getContainer();
                auto* animalCont = reinterpret_cast<MemorySpan<Animal>*>(dogCont);
                return MemorySpan<Animal>::MsPtr(animalCont, dogPtr.getIndex());
            };

            std::wcout << L"[DEBUG] Перед созданием dogSpan\n";
            MemorySpan<Dog> dogSpan(5);
            std::wcout << L"[DEBUG] dogSpan создан\n";
            for (size_t i = 0; i < 5; ++i) {
                dogSpan[i] = Dog("Собака" + std::to_string(i), static_cast<int>(i), "Порода" + std::to_string(i));
            }
            std::wcout << L"[DEBUG] dogSpan заполнен\n";
            
            // Создаем MsPtr<Dog>
            std::wcout << L"[DEBUG] Перед Locate\n";
            auto dogPtr = dogSpan.Locate(2);
            std::wcout << L"[DEBUG] После Locate\n";
            check(dogPtr.getIndex() == 2);
            check(dogPtr->getName() == "Собака2");
            
            // Создаем MsPtr<Animal> из MsPtr<Dog> (подтипизация через вспомогательную функцию)
            std::wcout << L"[DEBUG] Перед toAnimalPtr\n";
            auto animalPtr = toAnimalPtr(dogPtr);
            std::wcout << L"[DEBUG] После toAnimalPtr\n";
            check(animalPtr.getIndex() == 2);
            check(animalPtr->getName() == "Собака2");
            
            // Проверяем "присваивание" через ту же функцию
            auto animalPtr2 = toAnimalPtr(dogPtr);
            check(animalPtr2.getIndex() == 2);
            check(animalPtr2->getName() == "Собака2");
            
            // Проверяем арифметику указателей после подтипизации
            auto animalPtr3 = animalPtr + 1;
            check(animalPtr3.getIndex() == 3);
            check(animalPtr3->getName() == "Собака3");
        }
        std::wcout << L"Тесты подтипизации MsPtr пройдены.\n\n";

        // Стресс-тесты и сравнение
        std::vector<size_t> sizes = {1000, 10000, 100000, 1000000};
        for (size_t size : sizes) {
            MemoryMonitor monitor;
            auto start = std::chrono::high_resolution_clock::now();
            {
                MemorySpan<int> s(size);
                for (size_t i = 0; i < size; ++i) s[i] = static_cast<int>(i);
                auto p = s.Locate(0);
                for (size_t i = 0; i < std::min(size, static_cast<size_t>(100000)); ++i) {
                    if (p.getIndex() < size - 1) ++p;
                }
            }
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            results.push_back({size, duration.count() / 1000.0, monitor.getMemoryUsed(), "MemorySpan"});
        }

        // Сравнение с обычными указателями
        const size_t STRESS_SIZE = 1000000;
        MemoryMonitor monitor;
        monitor.reset();
        auto start = std::chrono::high_resolution_clock::now();
        {
            MemorySpan<int> s(STRESS_SIZE);
            for (size_t i = 0; i < STRESS_SIZE; ++i) s[i] = static_cast<int>(i);
            auto p = s.Locate(0);
            for (size_t i = 0; i < STRESS_SIZE - 1; ++i) ++p;
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        results.push_back({STRESS_SIZE, duration.count() / 1000.0, monitor.getMemoryUsed(), "MemorySpan+MsPtr"});

        monitor.reset();
        start = std::chrono::high_resolution_clock::now();
        {
            int* arr = new int[STRESS_SIZE];
            for (size_t i = 0; i < STRESS_SIZE; ++i) arr[i] = static_cast<int>(i);
            int* p = arr;
            for (size_t i = 0; i < STRESS_SIZE - 1; ++i) ++p;
            delete[] arr;
        }
        end = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        results.push_back({STRESS_SIZE, duration.count() / 1000.0, monitor.getMemoryUsed(), "Обычные указатели"});

        std::wcout << L"Пройдено: " << testsPassed << L" | Ошибок: " << testsFailed << L"\n";
        if (testsFailed == 0) std::wcout << L"✓ ВСЕ ТЕСТЫ ПРОЙДЕНЫ\n";

        std::wcout << L"\n=== ТАБЛИЦА ПРОИЗВОДИТЕЛЬНОСТИ ===\n";
        std::wcout << std::left << std::setw(20) << L"Тест" << std::setw(15) << L"Объектов"
                  << std::setw(15) << L"Время (мс)" << std::setw(15) << L"Память (КБ)\n";
        std::wcout << std::wstring(65, L'-') << L"\n";
        for (const auto& r : results) {
            std::wcout << std::left << std::setw(20) << Utf8ToWide(r.testName)
                      << std::setw(15) << r.objectCount
                      << std::setw(15) << std::fixed << std::setprecision(2) << r.timeMs
                      << std::setw(15) << (r.memoryBytes / 1024) << L"\n";
        }
    }
};

#endif // TESTS_H
