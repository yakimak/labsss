#include <iostream>
#include <cassert>
#include <string>
#include "TuringMachine.h"
#include "Tape.h"
#include "TuringMachineTests.h"
#include "StreamCompressorTests.h"

// Вспомогательная функция для проверки результата
void AssertResult(const std::string& expected, const std::string& actual, const std::string& test_name) {
    if (expected != actual) {
        std::cerr << "TEST FAILED: " << test_name << std::endl;
        std::cerr << "  Expected: " << expected << std::endl;
        std::cerr << "  Actual: " << actual << std::endl;
        assert(false);
    } else {
        std::cout << "TEST PASSED: " << test_name << std::endl;
    }
}

// Тест 1: Базовая работа ленты
void TestTapeBasic() {
    Tape<char> tape('B');
    
    // Тест записи и чтения
    tape.Write(0, 'A');
    assert(tape.Get(0) == 'A');
    
    tape.Write(5, 'C');
    assert(tape.Get(5) == 'C');
    assert(tape.Get(3) == 'B'); // Неинициализированная ячейка
    
    tape.Write(-3, 'D');
    assert(tape.Get(-3) == 'D');
    assert(tape.GetLeftmostIndex() == -3);
    assert(tape.GetRightmostIndex() == 5);
    
    std::cout << "TEST PASSED: TestTapeBasic" << std::endl;
}

// Тест 2: Машина Тьюринга - простое копирование символа
void TestTuringMachineSimple() {
    TuringMachine tm('B', 1000);
    
    // Программа: если видим '1', заменяем на '0' и останавливаемся
    tm.AddTransition("q0", '1', '0', "halt", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("halt");
    
    tm.InitializeTape("1");
    tm.Run();
    
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineSimple");
    assert(tm.GetTape().Get(0) == '0');
}

// Тест 3: Машина Тьюринга - движение вправо
void TestTuringMachineMoveRight() {
    TuringMachine tm('B', 1000);
    
    // Программа: читаем '1', пишем 'X', двигаемся вправо, останавливаемся
    tm.AddTransition("q0", '1', 'X', "q1", MoveDirection::RIGHT);
    tm.AddTransition("q1", 'B', 'B', "halt", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("halt");
    
    tm.InitializeTape("1");
    tm.Run();
    
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineMoveRight");
    assert(tm.GetTape().Get(0) == 'X');
    assert(tm.GetHeadPosition() == 1);
}

// Тест 4: Машина Тьюринга - движение влево
void TestTuringMachineMoveLeft() {
    TuringMachine tm('B', 1000);
    
    // Программа: читаем '1', пишем 'X', двигаемся влево, останавливаемся
    tm.AddTransition("q0", '1', 'X', "q1", MoveDirection::LEFT);
    tm.AddTransition("q1", 'B', 'B', "halt", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("halt");
    
    tm.InitializeTape("1", 5); // Начинаем с позиции 5
    tm.Run();
    
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineMoveLeft");
    assert(tm.GetTape().Get(5) == 'X');
    assert(tm.GetHeadPosition() == 4);
}

// Тест 5: Инвертирование битов (0->1, 1->0)
void TestTuringMachineInvertBits() {
    TuringMachine tm('B', 1000);
    
    // Программа: инвертируем биты и останавливаемся на пустом символе
    tm.AddTransition("q0", '0', '1', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q0", '1', '0', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("halt");
    
    tm.InitializeTape("101");
    tm.Run();
    
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineInvertBits");
    assert(tm.GetTape().Get(0) == '0');
    assert(tm.GetTape().Get(1) == '1');
    assert(tm.GetTape().Get(2) == '0');
}

// Тест 6: Подсчет единиц
void TestTuringMachineCountOnes() {
    TuringMachine tm('B', 1000);
    
    // Программа: заменяем все '1' на 'X' и считаем шаги
    tm.AddTransition("q0", '1', 'X', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q0", '0', '0', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("halt");
    
    tm.InitializeTape("1011");
    tm.Run();
    
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineCountOnes");
    assert(tm.GetTape().Get(0) == 'X');
    assert(tm.GetTape().Get(1) == '0');
    assert(tm.GetTape().Get(2) == 'X');
    assert(tm.GetTape().Get(3) == 'X');
}

// Тест 7: Проверка на пустую строку
void TestTuringMachineEmptyString() {
    TuringMachine tm('B', 1000);
    
    tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("halt");
    
    tm.InitializeTape("");
    tm.Run();
    
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineEmptyString");
}

// Тест 8: Большая лента (тест на предельных значениях)
void TestTuringMachineLargeTape() {
    TuringMachine tm('B', 1000000);
    
    // Программа: просто двигаемся вправо до конца
    tm.AddTransition("q0", '1', '1', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q0", '0', '0', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("halt");
    
    // Создаем большую строку (10000 символов)
    std::string large_input(10000, '1');
    tm.InitializeTape(large_input);
    tm.Run();
    
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineLargeTape");
    assert(tm.GetStepCount() == 10001); // 10000 шагов вправо + 1 остановка
}

// Тест 9: Циклическое поведение (должно остановиться по max_steps)
void TestTuringMachineCycle() {
    TuringMachine tm('B', 100);
    
    // Программа с циклом
    tm.AddTransition("q0", '1', '1', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q0", 'B', '1', "q0", MoveDirection::LEFT);
    tm.SetStartState("q0");
    
    tm.InitializeTape("1");
    
    bool exception_thrown = false;
    try {
        tm.Run();
    } catch (const std::runtime_error& e) {
        exception_thrown = true;
        assert(tm.GetStepCount() == 100);
    }
    
    assert(exception_thrown);
    std::cout << "TEST PASSED: TestTuringMachineCycle" << std::endl;
}

// Тест 10: Проверка состояний ACCEPT и REJECT
void TestTuringMachineAcceptReject() {
    TuringMachine tm('B', 1000);
    
    // Программа: если видим '1' -> ACCEPT, если '0' -> REJECT
    tm.AddTransition("q0", '1', '1', "accept", MoveDirection::STAY);
    tm.AddTransition("q0", '0', '0', "reject", MoveDirection::STAY);
    tm.SetStartState("q0");
    tm.AddAcceptState("accept");
    tm.AddRejectState("reject");
    
    tm.InitializeTape("1");
    tm.Run();
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachineAcceptReject - ACCEPT case");
    
    tm.InitializeTape("0");
    tm.Run();
    AssertResult("REJECT", tm.GetResult(), "TestTuringMachineAcceptReject - REJECT case");
}

// Тест 11: Сложная программа - проверка палиндрома (упрощенная версия)
void TestTuringMachinePalindrome() {
    TuringMachine tm('B', 10000);
    
    // Упрощенная проверка: отмечаем первый и последний символ, сравниваем
    // q0: читаем первый символ, запоминаем, идем в конец
    tm.AddTransition("q0", '0', 'X', "q1", MoveDirection::RIGHT);
    tm.AddTransition("q0", '1', 'Y', "q2", MoveDirection::RIGHT);
    tm.AddTransition("q0", 'B', 'B', "accept", MoveDirection::STAY); // Пустая строка - палиндром
    
    // q1: ищем конец строки
    tm.AddTransition("q1", '0', '0', "q1", MoveDirection::RIGHT);
    tm.AddTransition("q1", '1', '1', "q1", MoveDirection::RIGHT);
    tm.AddTransition("q1", 'B', 'B', "q3", MoveDirection::LEFT);
    
    // q2: ищем конец строки
    tm.AddTransition("q2", '0', '0', "q2", MoveDirection::RIGHT);
    tm.AddTransition("q2", '1', '1', "q2", MoveDirection::RIGHT);
    tm.AddTransition("q2", 'B', 'B', "q4", MoveDirection::LEFT);
    
    // q3: проверяем последний символ (ожидаем '0')
    tm.AddTransition("q3", '0', 'B', "q5", MoveDirection::LEFT);
    tm.AddTransition("q3", '1', '1', "reject", MoveDirection::STAY);
    tm.AddTransition("q3", 'X', 'B', "accept", MoveDirection::STAY); // Один символ
    
    // q4: проверяем последний символ (ожидаем '1')
    tm.AddTransition("q4", '1', 'B', "q5", MoveDirection::LEFT);
    tm.AddTransition("q4", '0', '0', "reject", MoveDirection::STAY);
    tm.AddTransition("q4", 'Y', 'B', "accept", MoveDirection::STAY); // Один символ
    
    // q5: возвращаемся к началу
    tm.AddTransition("q5", '0', '0', "q5", MoveDirection::LEFT);
    tm.AddTransition("q5", '1', '1', "q5", MoveDirection::LEFT);
    tm.AddTransition("q5", 'X', 'X', "q0", MoveDirection::RIGHT);
    tm.AddTransition("q5", 'Y', 'Y', "q0", MoveDirection::RIGHT);
    
    tm.SetStartState("q0");
    tm.AddAcceptState("accept");
    tm.AddRejectState("reject");
    
    // Тест палиндрома
    tm.InitializeTape("101");
    tm.Run();
    AssertResult("ACCEPT", tm.GetResult(), "TestTuringMachinePalindrome - 101");
    
    // Тест не-палиндрома
    tm.InitializeTape("10");
    tm.Run();
    AssertResult("REJECT", tm.GetResult(), "TestTuringMachinePalindrome - 10");
}

// Запуск тестов машины Тьюринга
void RunTuringMachineTests() {
    std::cout << "========================================" << std::endl;
    std::cout << "Running Turing Machine Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    
    TestTapeBasic();
    TestTuringMachineSimple();
    TestTuringMachineMoveRight();
    TestTuringMachineMoveLeft();
    TestTuringMachineInvertBits();
    TestTuringMachineCountOnes();
    TestTuringMachineEmptyString();
    TestTuringMachineLargeTape();
    TestTuringMachineCycle();
    TestTuringMachineAcceptReject();
    TestTuringMachinePalindrome();
    
    std::cout << "========================================" << std::endl;
    std::cout << "All Turing Machine tests completed!" << std::endl;
    std::cout << "========================================" << std::endl;
}

// Запуск всех тестов
void RunAllTests() {
    RunTuringMachineTests();
    
    std::cout << std::endl;
    
    // Запускаем тесты для компрессора потока данных
    RunStreamCompressorTests();
    
    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "All tests completed!" << std::endl;
    std::cout << "========================================" << std::endl;
}

