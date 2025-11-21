#include <iostream>
#include "TuringMachine.h"
#include "TuringMachineUI.h"
#include "TuringMachineTests.h"
#include "StreamCompressorUI.h"

int main() {
    try {
        std::cout << "========================================" << std::endl;
        std::cout << "Laboratory Work #1" << std::endl;
        std::cout << "========================================" << std::endl << std::endl;

        std::cout << "Choose mode:" << std::endl;
        std::cout << "1. Turing Machine Simulator (Variant 7.1)" << std::endl;
        std::cout << "2. Stream Data Compressor (Variant 9)" << std::endl;
        std::cout << "3. Run Unit Tests" << std::endl;
        std::cout << "Your choice: ";
        
        int mode;
        std::cin >> mode;
        std::cin.ignore();

        if (mode == 1) {
            // Запуск симулятора машины Тьюринга
            TuringMachineUI::Run();
        } else if (mode == 2) {
            // Запуск компрессора потока данных
            StreamCompressorUI::Run();
        } else if (mode == 3) {
            // Запуск модульных тестов
            RunAllTests();
        } else {
            std::cout << "Invalid choice!" << std::endl;
            return 1;
        }

        std::cout << std::endl << "Program completed successfully!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}