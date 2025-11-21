#ifndef TURING_MACHINE_UI_H
#define TURING_MACHINE_UI_H

#include "TuringMachine.h"
#include "TuringMachinePrograms.h"
#include "TuringMachineTests.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <chrono>

class TuringMachineUI {
private:
    static void PrintMenu() {
        std::cout << "\n========================================" << std::endl;
        std::cout << "Turing Machine Simulator" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "1. Run predefined program" << std::endl;
        std::cout << "2. Create custom program" << std::endl;
        std::cout << "3. Run tests" << std::endl;
        std::cout << "4. Stress test (large input)" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Your choice: ";
    }

    static void PrintPredefinedPrograms() {
        std::cout << "\nPredefined Programs:" << std::endl;
        std::cout << "1. Invert bits (0->1, 1->0)" << std::endl;
        std::cout << "2. Count ones (mark all '1' as 'X')" << std::endl;
        std::cout << "3. Double string" << std::endl;
        std::cout << "4. Check parity" << std::endl;
        std::cout << "5. Remove zeros" << std::endl;
        std::cout << "6. Unary addition (1^n 0 1^m -> 1^(n+m))" << std::endl;
        std::cout << "7. Check palindrome" << std::endl;
        std::cout << "8. Sort ones (move all '1' to beginning)" << std::endl;
        std::cout << "Your choice: ";
    }

    static void PrintTapeState(const TuringMachine& tm, int window_size = 20) {
        int head_pos = tm.GetHeadPosition();
        int from = head_pos - window_size / 2;
        int to = head_pos + window_size / 2;
        
        std::cout << "\nTape state:" << std::endl;
        std::cout << "Position: " << head_pos << std::endl;
        std::cout << "State: " << tm.GetCurrentState() << std::endl;
        std::cout << "Steps: " << tm.GetStepCount() << std::endl;
        std::cout << "Result: " << tm.GetResult() << std::endl;
        std::cout << "Tape: " << tm.GetTapeContent(from, to) << std::endl;
        
        // Показываем позицию головки
        std::cout << "Head:   ";
        for (int i = from; i <= to; ++i) {
            if (i == head_pos) {
                std::cout << "^";
            } else {
                std::cout << " ";
            }
        }
        std::cout << std::endl;
    }

public:
    static void RunPredefinedProgram() {
        PrintPredefinedPrograms();
        int choice;
        std::cin >> choice;
        std::cin.ignore();

        std::cout << "Enter input string: ";
        std::string input;
        std::getline(std::cin, input);

        TuringMachine tm('B', 1000000);
        
        switch (choice) {
            case 1:
                TuringMachinePrograms::SetupInvertBits(tm);
                break;
            case 2:
                TuringMachinePrograms::SetupCountOnes(tm);
                break;
            case 3:
                TuringMachinePrograms::SetupDoubleString(tm);
                break;
            case 4:
                TuringMachinePrograms::SetupCheckParity(tm);
                break;
            case 5:
                TuringMachinePrograms::SetupRemoveZeros(tm);
                break;
            case 6:
                TuringMachinePrograms::SetupUnaryAddition(tm);
                break;
            case 7:
                TuringMachinePrograms::SetupPalindrome(tm);
                break;
            case 8:
                TuringMachinePrograms::SetupSortOnes(tm);
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
                return;
        }

        tm.InitializeTape(input);
        
        std::cout << "\nRun mode:" << std::endl;
        std::cout << "1. Run to completion" << std::endl;
        std::cout << "2. Step by step" << std::endl;
        std::cout << "Your choice: ";
        int run_mode;
        std::cin >> run_mode;

        if (run_mode == 1) {
            try {
                tm.Run();
                PrintTapeState(tm);
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
                PrintTapeState(tm);
            }
        } else {
            // Пошаговое выполнение
            std::cout << "\nPress Enter to step, 'q' to quit" << std::endl;
            while (!tm.IsHalted()) {
                std::string cmd;
                std::getline(std::cin, cmd);
                if (cmd == "q") break;
                
                try {
                    if (!tm.Step()) break;
                    PrintTapeState(tm);
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << std::endl;
                    break;
                }
            }
            PrintTapeState(tm);
        }
    }

    static void CreateCustomProgram() {
        std::cout << "\n=== Custom Program Creation ===" << std::endl;
        
        std::cout << "Enter blank symbol (default 'B'): ";
        std::string blank_str;
        std::getline(std::cin, blank_str);
        char blank = blank_str.empty() ? 'B' : blank_str[0];

        std::cout << "Enter max steps (default 1000000): ";
        std::string max_steps_str;
        std::getline(std::cin, max_steps_str);
        size_t max_steps = max_steps_str.empty() ? 1000000 : std::stoul(max_steps_str);

        TuringMachine tm(blank, max_steps);

        std::cout << "\nEnter start state (default 'q0'): ";
        std::string start_state;
        std::getline(std::cin, start_state);
        if (start_state.empty()) start_state = "q0";
        tm.SetStartState(start_state);

        std::cout << "Enter accept states (comma-separated, default 'accept'): ";
        std::string accept_str;
        std::getline(std::cin, accept_str);
        if (accept_str.empty()) accept_str = "accept";
        std::istringstream accept_stream(accept_str);
        std::string state;
        while (std::getline(accept_stream, state, ',')) {
            tm.AddAcceptState(state);
        }

        std::cout << "Enter reject states (comma-separated, default 'reject'): ";
        std::string reject_str;
        std::getline(std::cin, reject_str);
        if (reject_str.empty()) reject_str = "reject";
        std::istringstream reject_stream(reject_str);
        while (std::getline(reject_stream, state, ',')) {
            tm.AddRejectState(state);
        }

        std::cout << "\nEnter transitions (format: current_state read_symbol write_symbol next_state direction)" << std::endl;
        std::cout << "Direction: L (left), R (right), S (stay)" << std::endl;
        std::cout << "Enter 'done' when finished" << std::endl;

        while (true) {
            std::string line;
            std::getline(std::cin, line);
            if (line == "done" || line.empty()) break;

            std::istringstream iss(line);
            std::string curr_state, read_sym, write_sym, next_state, dir_str;
            if (iss >> curr_state >> read_sym >> write_sym >> next_state >> dir_str) {
                if (read_sym.length() != 1 || write_sym.length() != 1) {
                    std::cout << "Invalid symbol length!" << std::endl;
                    continue;
                }

                MoveDirection dir;
                if (dir_str == "L" || dir_str == "l") {
                    dir = MoveDirection::LEFT;
                } else if (dir_str == "R" || dir_str == "r") {
                    dir = MoveDirection::RIGHT;
                } else if (dir_str == "S" || dir_str == "s") {
                    dir = MoveDirection::STAY;
                } else {
                    std::cout << "Invalid direction!" << std::endl;
                    continue;
                }

                tm.AddTransition(curr_state, read_sym[0], write_sym[0], next_state, dir);
                std::cout << "Transition added: " << curr_state << " " << read_sym[0] 
                          << " -> " << write_sym[0] << " " << next_state << " " << dir_str << std::endl;
            } else {
                std::cout << "Invalid format! Use: state read write next direction" << std::endl;
            }
        }

        std::cout << "\nEnter input string: ";
        std::string input;
        std::getline(std::cin, input);

        tm.InitializeTape(input);

        std::cout << "\nRun mode:" << std::endl;
        std::cout << "1. Run to completion" << std::endl;
        std::cout << "2. Step by step" << std::endl;
        std::cout << "Your choice: ";
        int run_mode;
        std::cin >> run_mode;
        std::cin.ignore();

        if (run_mode == 1) {
            try {
                tm.Run();
                PrintTapeState(tm);
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
                PrintTapeState(tm);
            }
        } else {
            std::cout << "\nPress Enter to step, 'q' to quit" << std::endl;
            while (!tm.IsHalted()) {
                std::string cmd;
                std::getline(std::cin, cmd);
                if (cmd == "q") break;
                
                try {
                    if (!tm.Step()) break;
                    PrintTapeState(tm);
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << std::endl;
                    break;
                }
            }
            PrintTapeState(tm);
        }
    }

    static void RunStressTest() {
        std::cout << "\n=== Stress Test ===" << std::endl;
        std::cout << "This will test the machine with large inputs" << std::endl;
        
        std::cout << "Enter input size (number of characters, default 100000): ";
        std::string size_str;
        std::getline(std::cin, size_str);
        size_t size = size_str.empty() ? 100000 : std::stoul(size_str);

        std::cout << "Generating input string of size " << size << "..." << std::endl;
        std::string large_input(size, '1');
        
        TuringMachine tm('B', 10000000);
        TuringMachinePrograms::SetupInvertBits(tm);
        
        std::cout << "Running machine..." << std::endl;
        auto start = std::chrono::high_resolution_clock::now();
        
        try {
            tm.InitializeTape(large_input);
            tm.Run();
            
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
            
            std::cout << "Completed successfully!" << std::endl;
            std::cout << "Steps: " << tm.GetStepCount() << std::endl;
            std::cout << "Time: " << duration.count() << " ms" << std::endl;
            std::cout << "Result: " << tm.GetResult() << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
            std::cout << "Steps before error: " << tm.GetStepCount() << std::endl;
        }
    }

    static void Run() {
        while (true) {
            PrintMenu();
            int choice;
            std::cin >> choice;
            std::cin.ignore();

            switch (choice) {
                case 1:
                    RunPredefinedProgram();
                    break;
                case 2:
                    CreateCustomProgram();
                    break;
                case 3:
                    std::cout << "\nRunning tests..." << std::endl;
                    RunAllTests();
                    break;
                case 4:
                    RunStressTest();
                    break;
                case 5:
                    std::cout << "Goodbye!" << std::endl;
                    return;
                default:
                    std::cout << "Invalid choice!" << std::endl;
                    break;
            }
        }
    }
};

#endif // TURING_MACHINE_UI_H

