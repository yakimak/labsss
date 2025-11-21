#pragma once
#include "SmartPointers.h"
#include <stdexcept>
#include <initializer_list>

// ============================================================================
// DynamicArray - Динамический массив с использованием умных указателей
// ============================================================================

template<typename T>
class DynamicArray {
private:
    MemorySpan<T> data;
    size_t capacity_;
    size_t size_;

    void resizeIfNeeded() {
        if (size_ >= capacity_) {
            size_t newCapacity = (capacity_ == 0) ? 1 : capacity_ * 2;
            MemorySpan<T> newData(newCapacity);
            
            // Копируем существующие элементы
            for (size_t i = 0; i < size_; ++i) {
                newData[i] = data[i];
            }
            
            data = std::move(newData);
            capacity_ = newCapacity;
        }
    }

public:
    DynamicArray() : capacity_(0), size_(0) {}

    explicit DynamicArray(size_t initialCapacity) 
        : data(initialCapacity), capacity_(initialCapacity), size_(0) {}

    DynamicArray(std::initializer_list<T> init) : capacity_(init.size()), size_(init.size()) {
        data = MemorySpan<T>(size_);
        size_t i = 0;
        for (const auto& item : init) {
            data[i++] = item;
        }
    }

    ~DynamicArray() = default;

    // Добавление элемента
    void push_back(const T& value) {
        resizeIfNeeded();
        data[size_] = value;
        ++size_;
    }

    void push_back(T&& value) {
        resizeIfNeeded();
        data[size_] = std::move(value);
        ++size_;
    }

    // Доступ к элементам через умные указатели
    typename MemorySpan<T>::MsPtr at(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray: индекс вне границ");
        }
        return data.Locate(index);
    }

    typename MemorySpan<T>::MsPtr operator[](size_t index) {
        return data.Locate(index);
    }

    // Прямой доступ (для совместимости)
    T& get(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray: индекс вне границ");
        }
        return data[index];
    }

    const T& get(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray: индекс вне границ");
        }
        return data[index];
    }

    // Размер и емкость
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    // Очистка
    void clear() {
        size_ = 0;
    }

    // Итераторы через MsPtr
    typename MemorySpan<T>::MsPtr begin() {
        return data.Locate(0);
    }

    typename MemorySpan<T>::MsPtr end() {
        return data.Locate(size_);
    }
};

