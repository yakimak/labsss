#ifndef STREAM_COMPRESSOR_H
#define STREAM_COMPRESSOR_H

#include "Streams.h"
#include "Sequence.h"
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>
#include <cctype>

// Структура для представления сжатых данных (RLE)
template <class T>
struct CompressedChunk {
    T value;
    size_t count;
    
    CompressedChunk(T val, size_t cnt) : value(val), count(cnt) {}
};

template <class T>
class StreamCompressor {
private:
    // RLE (Run-Length Encoding) - сжатие повторяющихся последовательностей
    // Формат: (значение, количество повторений)
    
public:
    // Сжатие потока данных методом RLE
    // Читает из входного потока, сжимает и записывает в выходной поток
    void CompressStream(ReadOnlyStream<T>& input_stream, WriteOnlyStream<CompressedChunk<T>>& output_stream) {
        if (input_stream.IsEndOfStream()) {
            return; // Пустой поток
        }
        
        T current_value = input_stream.Read();
        size_t count = 1;
        
        while (!input_stream.IsEndOfStream()) {
            T next_value = input_stream.Read();
            
            if (next_value == current_value) {
                // Продолжаем последовательность
                count++;
            } else {
                // Записываем текущую последовательность
                CompressedChunk<T> chunk(current_value, count);
                output_stream.Write(chunk);
                
                // Начинаем новую последовательность
                current_value = next_value;
                count = 1;
            }
        }
        
        // Записываем последнюю последовательность
        CompressedChunk<T> chunk(current_value, count);
        output_stream.Write(chunk);
    }
    
    // Распаковка потока данных
    void DecompressStream(ReadOnlyStream<CompressedChunk<T>>& input_stream, WriteOnlyStream<T>& output_stream) {
        while (!input_stream.IsEndOfStream()) {
            CompressedChunk<T> chunk = input_stream.Read();
            
            // Записываем значение chunk.count раз
            for (size_t i = 0; i < chunk.count; ++i) {
                output_stream.Write(chunk.value);
            }
        }
    }
    
    // Сжатие последовательности (удобный метод)
    std::shared_ptr<Sequence<CompressedChunk<T>>> CompressSequence(std::shared_ptr<Sequence<T>> input_seq) {
        ReadOnlyStream<T> input_stream(input_seq);
        auto output_seq = std::make_shared<Sequence<CompressedChunk<T>>>();
        WriteOnlyStream<CompressedChunk<T>> output_stream(output_seq);
        
        CompressStream(input_stream, output_stream);
        return output_seq;
    }
    
    // Распаковка последовательности (удобный метод)
    std::shared_ptr<Sequence<T>> DecompressSequence(std::shared_ptr<Sequence<CompressedChunk<T>>> input_seq) {
        ReadOnlyStream<CompressedChunk<T>> input_stream(input_seq);
        auto output_seq = std::make_shared<Sequence<T>>();
        WriteOnlyStream<T> output_stream(output_seq);
        
        DecompressStream(input_stream, output_stream);
        return output_seq;
    }
    
    // Сжатие вектора (удобный метод)
    std::vector<CompressedChunk<T>> CompressVector(const std::vector<T>& input) {
        auto input_seq = std::make_shared<Sequence<T>>(input);
        auto output_seq = CompressSequence(input_seq);
        
        std::vector<CompressedChunk<T>> result;
        for (size_t i = 0; i < output_seq->GetLength(); ++i) {
            result.push_back(output_seq->Get((int)i));
        }
        return result;
    }
    
    // Распаковка вектора (удобный метод)
    std::vector<T> DecompressVector(const std::vector<CompressedChunk<T>>& input) {
        auto input_seq = std::make_shared<Sequence<CompressedChunk<T>>>(input);
        auto output_seq = DecompressSequence(input_seq);
        
        std::vector<T> result;
        for (size_t i = 0; i < output_seq->GetLength(); ++i) {
            result.push_back(output_seq->Get((int)i));
        }
        return result;
    }
    
    // Вычисление коэффициента сжатия
    double GetCompressionRatio(size_t original_size, size_t compressed_size) {
        if (original_size == 0) return 0.0;
        return (double)compressed_size / (double)original_size;
    }
    
    // Вычисление процента сжатия
    double GetCompressionPercentage(size_t original_size, size_t compressed_size) {
        if (original_size == 0) return 0.0;
        return (1.0 - (double)compressed_size / (double)original_size) * 100.0;
    }
};

// Специализация для строк (более удобная работа)
class StringCompressor {
private:
    StreamCompressor<char> compressor_;
    
public:
    // Распаковка строки
    std::string DecompressString(const std::string& compressed_str) {
        // Парсим строку формата "a3b2c1" -> chunks
        std::vector<CompressedChunk<char>> chunks;
        
        for (size_t i = 0; i < compressed_str.length(); ) {
            if (i + 1 >= compressed_str.length()) break;
            
            char value = compressed_str[i];
            size_t j = i + 1;
            size_t count = 0;
            
            while (j < compressed_str.length() && std::isdigit(compressed_str[j])) {
                count = count * 10 + (compressed_str[j] - '0');
                j++;
            }
            
            if (count > 0) {
                chunks.push_back(CompressedChunk<char>(value, count));
            }
            
            i = j;
        }
        
        auto decompressed = compressor_.DecompressVector(chunks);
        return std::string(decompressed.begin(), decompressed.end());
    }
    
    // Сжатие с использованием потоков
    std::string CompressStringWithStream(const std::string& input) {
        std::vector<char> chars(input.begin(), input.end());
        auto input_seq = std::make_shared<Sequence<char>>(chars);
        auto compressed_seq = compressor_.CompressSequence(input_seq);
        
        std::string result;
        for (size_t i = 0; i < compressed_seq->GetLength(); ++i) {
            auto chunk = compressed_seq->Get((int)i);
            result += chunk.value;
            result += std::to_string(chunk.count);
        }
        return result;
    }
};

#endif // STREAM_COMPRESSOR_H

