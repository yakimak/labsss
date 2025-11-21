#ifndef SEQUENCE_H
#define SEQUENCE_H

#include <vector>
#include <stdexcept>
#include <memory>

template <class T>
class Sequence {
protected:
    std::vector<T> elements_;

public:
    Sequence() = default;
    Sequence(T* items, int count) : elements_(items, items + count) {}
    Sequence(const std::vector<T>& items) : elements_(items) {}

    virtual ~Sequence() = default;

    T GetFirst() const {
        if (elements_.empty()) throw std::out_of_range("Sequence is empty");
        return elements_.front();
    }

    T GetLast() const {
        if (elements_.empty()) throw std::out_of_range("Sequence is empty");
        return elements_.back();
    }

    T Get(int index) const {
        if (index < 0 || index >= (int)elements_.size()) {
            throw std::out_of_range("Index out of range");
        }
        return elements_[index];
    }

    size_t GetLength() const {
        return elements_.size();
    }

    std::shared_ptr<Sequence<T>> GetSubsequence(int startIndex, int endIndex) const {
        if (startIndex < 0 || endIndex >= (int)elements_.size() || startIndex > endIndex) {
            throw std::out_of_range("Invalid index range");
        }
        std::vector<T> sub(elements_.begin() + startIndex, elements_.begin() + endIndex + 1);
        return std::make_shared<Sequence<T>>(sub);
    }

    Sequence<T>* Append(T item) {
        elements_.push_back(item);
        return this;
    }

    Sequence<T>* Prepend(T item) {
        elements_.insert(elements_.begin(), item);
        return this;
    }

    // For easier iteration
    auto begin() const { return elements_.begin(); }
    auto end() const { return elements_.end(); }
    auto begin() { return elements_.begin(); }
    auto end() { return elements_.end(); }
};

#endif // SEQUENCE_H