#ifndef TAPE_H
#define TAPE_H

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

template <class T>
class Tape {
private:
    // Храним материализованные элементы с отрицательными и положительными индексами
    std::map<int, T> cells_;
    int leftmost_index_;  // Самый левый материализованный индекс
    int rightmost_index_; // Самый правый материализованный индекс
    T blank_symbol_;      // Символ пустой ячейки

public:
    Tape(T blank_symbol) 
        : leftmost_index_(0), rightmost_index_(-1), blank_symbol_(blank_symbol) {
        // Инициализируем нулевую позицию пустым символом
        cells_[0] = blank_symbol_;
        rightmost_index_ = 0;
    }

    Tape(T blank_symbol, const std::vector<T>& initial_data, int start_pos = 0)
        : leftmost_index_(start_pos), rightmost_index_(start_pos + (int)initial_data.size() - 1), 
          blank_symbol_(blank_symbol) {
        for (size_t i = 0; i < initial_data.size(); ++i) {
            cells_[start_pos + (int)i] = initial_data[i];
        }
    }

    // Получить символ в позиции index
    T Get(int index) {
        if (cells_.find(index) != cells_.end()) {
            return cells_[index];
        }
        // Если ячейка не материализована, возвращаем пустой символ
        return blank_symbol_;
    }

    // Записать символ в позицию index
    void Write(int index, T symbol) {
        cells_[index] = symbol;
        if (index < leftmost_index_) {
            leftmost_index_ = index;
        }
        if (index > rightmost_index_) {
            rightmost_index_ = index;
        }
    }

    // Получить диапазон материализованных индексов
    int GetLeftmostIndex() const { return leftmost_index_; }
    int GetRightmostIndex() const { return rightmost_index_; }

    // Получить количество материализованных ячеек
    size_t GetMaterializedCount() const { return cells_.size(); }

    // Получить символ пустой ячейки
    T GetBlankSymbol() const { return blank_symbol_; }

    // Получить все материализованные ячейки в виде строки (для отладки)
    std::string ToString(int from = -10, int to = 10) const {
        std::string result = "[";
        for (int i = from; i <= to; ++i) {
            if (i > from) result += " ";
            auto it = cells_.find(i);
            char c;
            if (it != cells_.end()) {
                c = it->second;
            } else {
                c = blank_symbol_;
            }
            result += c;
        }
        result += "]";
        return result;
    }

    // Очистить ленту (оставить только пустые символы)
    void Clear() {
        cells_.clear();
        leftmost_index_ = 0;
        rightmost_index_ = 0;
        cells_[0] = blank_symbol_;
    }
};

#endif // TAPE_H

