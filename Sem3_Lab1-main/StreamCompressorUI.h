#ifndef STREAM_COMPRESSOR_UI_H
#define STREAM_COMPRESSOR_UI_H

#include "StreamCompressor.h"
#include "StreamCompressorTests.h"
#include "Streams.h"
#include "Sequence.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <memory>
#include <iomanip>

class StreamCompressorUI {
private:
    static void PrintMenu() {
        std::cout << "\n========================================" << std::endl;
        std::cout << "Stream Data Compressor" << std::endl;
        std::cout << "Variant 9: Compression with RLE" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "1. Compress string (RLE)" << std::endl;
        std::cout << "2. Decompress string" << std::endl;
        std::cout << "3. Compress integers from stream" << std::endl;
        std::cout << "4. Compress characters from stream" << std::endl;
        std::cout << "5. Show compression statistics" << std::endl;
        std::cout << "6. Run tests" << std::endl;
        std::cout << "7. Exit" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Your choice: ";
    }

    static void CompressString() {
        std::cout << "\n=== Compress String (RLE) ===" << std::endl;
        std::cout << "Enter string to compress: ";
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cout << "Empty string!" << std::endl;
            return;
        }

        StringCompressor compressor;
        std::string compressed = compressor.CompressStringWithStream(input);

        std::cout << "Original:  " << input << std::endl;
        std::cout << "Length:    " << input.length() << " characters" << std::endl;
        std::cout << "Compressed: " << compressed << std::endl;
        std::cout << "Length:    " << compressed.length() << " characters" << std::endl;
        
        double ratio = (double)compressed.length() / (double)input.length();
        double percentage = (1.0 - ratio) * 100.0;
        std::cout << "Ratio:     " << std::fixed << std::setprecision(2) << ratio << std::endl;
        std::cout << "Savings:   " << std::fixed << std::setprecision(2) << percentage << "%" << std::endl;
    }

    static void DecompressString() {
        std::cout << "\n=== Decompress String ===" << std::endl;
        std::cout << "Enter compressed string (format: a3b2c1): ";
        std::string compressed;
        std::getline(std::cin, compressed);

        if (compressed.empty()) {
            std::cout << "Empty string!" << std::endl;
            return;
        }

        StringCompressor compressor;
        try {
            std::string decompressed = compressor.DecompressString(compressed);

            std::cout << "Compressed:   " << compressed << std::endl;
            std::cout << "Decompressed: " << decompressed << std::endl;
            std::cout << "Length:       " << decompressed.length() << " characters" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    static void CompressIntegersFromStream() {
        std::cout << "\n=== Compress Integers from Stream ===" << std::endl;
        std::cout << "Enter integers separated by spaces: ";
        std::string line;
        std::getline(std::cin, line);

        std::vector<int> numbers;
        std::istringstream iss(line);
        int num;
        while (iss >> num) {
            numbers.push_back(num);
        }

        if (numbers.empty()) {
            std::cout << "No numbers entered!" << std::endl;
            return;
        }

        // Создаем входной поток
        auto input_seq = std::make_shared<Sequence<int>>(numbers);
        ReadOnlyStream<int> input_stream(input_seq);

        // Создаем выходную последовательность для сжатых данных
        auto output_seq = std::make_shared<Sequence<CompressedChunk<int>>>();
        WriteOnlyStream<CompressedChunk<int>> output_stream(output_seq);

        // Сжимаем
        StreamCompressor<int> compressor;
        compressor.CompressStream(input_stream, output_stream);

        std::cout << "Original:  ";
        for (size_t i = 0; i < numbers.size(); ++i) {
            std::cout << numbers[i];
            if (i < numbers.size() - 1) std::cout << " ";
        }
        std::cout << std::endl;
        std::cout << "Length:    " << numbers.size() << " elements" << std::endl;

        std::cout << "Compressed: ";
        for (size_t i = 0; i < output_seq->GetLength(); ++i) {
            auto chunk = output_seq->Get((int)i);
            std::cout << "(" << chunk.value << "," << chunk.count << ")";
            if (i < output_seq->GetLength() - 1) std::cout << " ";
        }
        std::cout << std::endl;
        std::cout << "Length:    " << output_seq->GetLength() << " chunks" << std::endl;

        double ratio = (double)output_seq->GetLength() / (double)numbers.size();
        double percentage = (1.0 - ratio) * 100.0;
        std::cout << "Ratio:     " << std::fixed << std::setprecision(2) << ratio << std::endl;
        std::cout << "Savings:   " << std::fixed << std::setprecision(2) << percentage << "%" << std::endl;
    }

    static void CompressCharactersFromStream() {
        std::cout << "\n=== Compress Characters from Stream ===" << std::endl;
        std::cout << "Enter string: ";
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cout << "Empty string!" << std::endl;
            return;
        }

        std::vector<char> chars(input.begin(), input.end());
        auto input_seq = std::make_shared<Sequence<char>>(chars);
        ReadOnlyStream<char> input_stream(input_seq);

        auto output_seq = std::make_shared<Sequence<CompressedChunk<char>>>();
        WriteOnlyStream<CompressedChunk<char>> output_stream(output_seq);

        StreamCompressor<char> compressor;
        compressor.CompressStream(input_stream, output_stream);

        std::cout << "Original:  " << input << std::endl;
        std::cout << "Length:    " << input.length() << " characters" << std::endl;

        std::cout << "Compressed: ";
        for (size_t i = 0; i < output_seq->GetLength(); ++i) {
            auto chunk = output_seq->Get((int)i);
            std::cout << chunk.value << chunk.count;
            if (i < output_seq->GetLength() - 1) std::cout << " ";
        }
        std::cout << std::endl;
        std::cout << "Length:    " << output_seq->GetLength() << " chunks" << std::endl;

        double ratio = (double)output_seq->GetLength() / (double)input.length();
        double percentage = (1.0 - ratio) * 100.0;
        std::cout << "Ratio:     " << std::fixed << std::setprecision(2) << ratio << std::endl;
        std::cout << "Savings:   " << std::fixed << std::setprecision(2) << percentage << "%" << std::endl;
    }

    static void ShowCompressionStatistics() {
        std::cout << "\n=== Compression Statistics ===" << std::endl;
        std::cout << "Enter string to analyze: ";
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cout << "Empty string!" << std::endl;
            return;
        }

        StringCompressor compressor;
        std::string compressed = compressor.CompressStringWithStream(input);

        size_t original_size = input.length();
        size_t compressed_size = compressed.length();
        
        std::cout << "\nStatistics:" << std::endl;
        std::cout << "Original size:    " << original_size << " bytes" << std::endl;
        std::cout << "Compressed size:  " << compressed_size << " bytes" << std::endl;
        std::cout << "Compression ratio: " << std::fixed << std::setprecision(2) 
                  << (double)compressed_size / (double)original_size << std::endl;
        std::cout << "Space saved:      " << std::fixed << std::setprecision(2)
                  << (1.0 - (double)compressed_size / (double)original_size) * 100.0 << "%" << std::endl;
        std::cout << "Bytes saved:      " << (original_size > compressed_size ? original_size - compressed_size : 0) << std::endl;
    }

public:
    static void Run() {
        while (true) {
            PrintMenu();
            int choice;
            std::cin >> choice;
            std::cin.ignore();

            switch (choice) {
                case 1:
                    CompressString();
                    break;
                case 2:
                    DecompressString();
                    break;
                case 3:
                    CompressIntegersFromStream();
                    break;
                case 4:
                    CompressCharactersFromStream();
                    break;
                case 5:
                    ShowCompressionStatistics();
                    break;
                case 6:
                    RunStreamCompressorTests();
                    break;
                case 7:
                    std::cout << "Goodbye!" << std::endl;
                    return;
                default:
                    std::cout << "Invalid choice!" << std::endl;
                    break;
            }
        }
    }
};

#endif // STREAM_COMPRESSOR_UI_H

