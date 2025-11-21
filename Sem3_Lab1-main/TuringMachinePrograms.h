#ifndef TURING_MACHINE_PROGRAMS_H
#define TURING_MACHINE_PROGRAMS_H

#include "TuringMachine.h"
#include <memory>

// Класс для хранения заготовленных программ машины Тьюринга
class TuringMachinePrograms {
public:
    // Программа 1: Инвертирование битов (0->1, 1->0)
    static void SetupInvertBits(TuringMachine& tm) {
        tm.AddTransition("q0", '0', '1', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", '1', '0', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
        tm.SetStartState("q0");
        tm.AddAcceptState("halt");
    }

    // Программа 2: Подсчет единиц (заменяет все '1' на 'X')
    static void SetupCountOnes(TuringMachine& tm) {
        tm.AddTransition("q0", '1', 'X', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", '0', '0', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
        tm.SetStartState("q0");
        tm.AddAcceptState("halt");
    }

    // Программа 3: Удвоение строки (добавляет копию в конец)
    static void SetupDoubleString(TuringMachine& tm) {
        // q0: читаем символ, запоминаем, идем в конец
        tm.AddTransition("q0", '0', 'X', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q0", '1', 'Y', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
        
        // q1: идем до конца строки
        tm.AddTransition("q1", '0', '0', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q1", '1', '1', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q1", 'B', 'B', "q2", MoveDirection::LEFT);
        
        // q2: возвращаемся назад, ищем помеченный символ (X или Y)
        tm.AddTransition("q2", '0', '0', "q2", MoveDirection::LEFT);
        tm.AddTransition("q2", '1', '1', "q2", MoveDirection::LEFT);
        // Нашли X (был 0) - восстанавливаем и идем писать 0 в конец
        tm.AddTransition("q2", 'X', '0', "q3a", MoveDirection::RIGHT);
        // Нашли Y (был 1) - восстанавливаем и идем писать 1 в конец
        tm.AddTransition("q2", 'Y', '1', "q3b", MoveDirection::RIGHT);
        // Если дошли до начала и не нашли X/Y, значит все обработано
        tm.AddTransition("q2", 'B', 'B', "q6", MoveDirection::RIGHT);
        
        // q3a: идем в конец, чтобы записать '0'
        tm.AddTransition("q3a", '0', '0', "q3a", MoveDirection::RIGHT);
        tm.AddTransition("q3a", '1', '1', "q3a", MoveDirection::RIGHT);
        tm.AddTransition("q3a", 'B', '0', "q4", MoveDirection::LEFT);
        
        // q3b: идем в конец, чтобы записать '1'
        tm.AddTransition("q3b", '0', '0', "q3b", MoveDirection::RIGHT);
        tm.AddTransition("q3b", '1', '1', "q3b", MoveDirection::RIGHT);
        tm.AddTransition("q3b", 'B', '1', "q4", MoveDirection::LEFT);
        
        // q4: возвращаемся к началу
        tm.AddTransition("q4", '0', '0', "q4", MoveDirection::LEFT);
        tm.AddTransition("q4", '1', '1', "q4", MoveDirection::LEFT);
        tm.AddTransition("q4", 'B', 'B', "q5", MoveDirection::RIGHT);
        
        // q5: переходим к следующему символу
        tm.AddTransition("q5", '0', '0', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q5", '1', '1', "q0", MoveDirection::RIGHT);
        
        // q6: все обработано, возвращаемся к началу для завершения
        tm.AddTransition("q6", '0', '0', "q6", MoveDirection::RIGHT);
        tm.AddTransition("q6", '1', '1', "q6", MoveDirection::RIGHT);
        tm.AddTransition("q6", 'B', 'B', "halt", MoveDirection::STAY);
        
        tm.SetStartState("q0");
        tm.AddAcceptState("halt");
    }

    // Программа 4: Проверка четности (остаток от деления на 2)
    static void SetupCheckParity(TuringMachine& tm) {
        // Если количество '1' четное -> ACCEPT, иначе -> REJECT
        tm.AddTransition("q0", '0', '0', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", '1', '1', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q0", 'B', 'B', "accept", MoveDirection::STAY); // 0 единиц - четное
        
        tm.AddTransition("q1", '0', '0', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q1", '1', '1', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q1", 'B', 'B', "reject", MoveDirection::STAY); // Нечетное количество
        
        tm.SetStartState("q0");
        tm.AddAcceptState("accept");
        tm.AddRejectState("reject");
    }

    // Программа 5: Удаление всех нулей (заменяет нули на пробелы, не сдвигает)
    static void SetupRemoveZeros(TuringMachine& tm) {
        tm.AddTransition("q0", '0', 'B', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", '1', '1', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
        
        tm.SetStartState("q0");
        tm.AddAcceptState("halt");
    }

    // Программа 6: Сложение двух чисел в унарной системе (n + m)
    // Вход: 1^n 0 1^m (n единиц, ноль, m единиц)
    // Выход: 1^(n+m)
    static void SetupUnaryAddition(TuringMachine& tm) {
        // q0: ищем разделитель '0'
        tm.AddTransition("q0", '1', '1', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", '0', '1', "q1", MoveDirection::RIGHT);
        
        // q1: удаляем оставшиеся единицы после разделителя
        tm.AddTransition("q1", '1', 'B', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q1", 'B', 'B', "q2", MoveDirection::LEFT);
        
        // q2: возвращаемся и удаляем разделитель
        tm.AddTransition("q2", '1', '1', "q2", MoveDirection::LEFT);
        tm.AddTransition("q2", 'B', 'B', "halt", MoveDirection::STAY);
        
        tm.SetStartState("q0");
        tm.AddAcceptState("halt");
    }

    // Программа 7: Проверка палиндрома (для бинарных строк)
    static void SetupPalindrome(TuringMachine& tm) {
        // q0: читаем первый символ
        tm.AddTransition("q0", '0', 'X', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q0", '1', 'Y', "q2", MoveDirection::RIGHT);
        tm.AddTransition("q0", 'B', 'B', "accept", MoveDirection::STAY);
        
        // q1: ищем конец
        tm.AddTransition("q1", '0', '0', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q1", '1', '1', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q1", 'B', 'B', "q3", MoveDirection::LEFT);
        
        // q2: ищем конец
        tm.AddTransition("q2", '0', '0', "q2", MoveDirection::RIGHT);
        tm.AddTransition("q2", '1', '1', "q2", MoveDirection::RIGHT);
        tm.AddTransition("q2", 'B', 'B', "q4", MoveDirection::LEFT);
        
        // q3: проверяем последний (ожидаем '0')
        tm.AddTransition("q3", '0', 'B', "q5", MoveDirection::LEFT);
        tm.AddTransition("q3", '1', '1', "reject", MoveDirection::STAY);
        tm.AddTransition("q3", 'X', 'B', "accept", MoveDirection::STAY);
        
        // q4: проверяем последний (ожидаем '1')
        tm.AddTransition("q4", '1', 'B', "q5", MoveDirection::LEFT);
        tm.AddTransition("q4", '0', '0', "reject", MoveDirection::STAY);
        tm.AddTransition("q4", 'Y', 'B', "accept", MoveDirection::STAY);
        
        // q5: возвращаемся
        tm.AddTransition("q5", '0', '0', "q5", MoveDirection::LEFT);
        tm.AddTransition("q5", '1', '1', "q5", MoveDirection::LEFT);
        tm.AddTransition("q5", 'X', 'X', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q5", 'Y', 'Y', "q0", MoveDirection::RIGHT);
        
        tm.SetStartState("q0");
        tm.AddAcceptState("accept");
        tm.AddRejectState("reject");
    }

    // Программа 8: Сортировка (перемещает все '1' в начало)
    static void SetupSortOnes(TuringMachine& tm) {
        // q0: ищем '0' после '1'
        tm.AddTransition("q0", '0', '0', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q0", '1', '1', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q0", 'B', 'B', "halt", MoveDirection::STAY);
        
        // q1: ищем '0'
        tm.AddTransition("q1", '1', '1', "q1", MoveDirection::RIGHT);
        tm.AddTransition("q1", '0', '1', "q2", MoveDirection::LEFT);
        tm.AddTransition("q1", 'B', 'B', "halt", MoveDirection::STAY);
        
        // q2: возвращаемся и ставим '0'
        tm.AddTransition("q2", '1', '1', "q2", MoveDirection::LEFT);
        tm.AddTransition("q2", '0', '0', "q0", MoveDirection::RIGHT);
        tm.AddTransition("q2", 'B', 'B', "q0", MoveDirection::RIGHT);
        
        tm.SetStartState("q0");
        tm.AddAcceptState("halt");
    }
};

#endif // TURING_MACHINE_PROGRAMS_H

