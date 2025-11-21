#ifndef LAZY_SEQUENCE_H
#define LAZY_SEQUENCE_H

#include <functional>
#include <vector>
#include <memory>
#include <stdexcept>
#include "Cardinal.h"
#include "Sequence.h"

template <class T>
class LazySequence {
private:
    std::vector<T> materialized_;
    std::function<T(const Sequence<T>&)> generator_;
    std::shared_ptr<Sequence<T>> initial_sequence_;
    bool is_infinite_;
    size_t generation_count_;

public:
    // Constructors
    LazySequence() : is_infinite_(false), generation_count_(0) {}

    LazySequence(T* items, int count)
        : materialized_(items, items + count), is_infinite_(false), generation_count_(count) {}

    LazySequence(const Sequence<T>* seq)
        : is_infinite_(false), generation_count_(seq->GetLength()) {
        for (size_t i = 0; i < seq->GetLength(); ++i) {
            materialized_.push_back(seq->Get((int)i));
        }
    }

    LazySequence(std::function<T(const Sequence<T>&)> generator, const Sequence<T>& initial)
        : generator_(generator), is_infinite_(true), generation_count_(0) {
        initial_sequence_ = std::make_shared<Sequence<T>>(initial);
        for (size_t i = 0; i < initial.GetLength(); ++i) {
            materialized_.push_back(initial.Get((int)i));
        }
        generation_count_ = initial.GetLength();
    }

    LazySequence(const LazySequence<T>& other)
        : materialized_(other.materialized_), generator_(other.generator_),
        initial_sequence_(other.initial_sequence_), is_infinite_(other.is_infinite_),
        generation_count_(other.generation_count_) {}

    // Decomposition
    T GetFirst() {
        if (materialized_.empty() && !is_infinite_) {
            throw std::out_of_range("Sequence is empty");
        }
        if (materialized_.empty()) {
            GenerateNext();
        }
        return materialized_.front();
    }

    T GetLast() {
        if (materialized_.empty() && !is_infinite_) {
            throw std::out_of_range("Sequence is empty");
        }
        if (!is_infinite_) {
            EnsureMaterialized((int)materialized_.size() - 1);
            return materialized_.back();
        }
        throw std::logic_error("Cannot get last element of infinite sequence");
    }

    T Get(int index) {
        if (index < 0) {
            throw std::out_of_range("Negative index");
        }
        if (!is_infinite_ && index >= (int)materialized_.size() && materialized_.size() == generation_count_) {
            throw std::out_of_range("Index out of range");
        }

        EnsureMaterialized(index);
        return materialized_[index];
    }

    std::shared_ptr<LazySequence<T>> GetSubsequence(int startIndex, int endIndex) {
        if (startIndex < 0 || startIndex > endIndex) {
            throw std::out_of_range("Invalid index range");
        }

        if (!is_infinite_ && endIndex >= (int)generation_count_) {
            throw std::out_of_range("Index out of range");
        }

        EnsureMaterialized(endIndex);
        std::vector<T> sub_elements(materialized_.begin() + startIndex, materialized_.begin() + endIndex + 1);
        return std::make_shared<LazySequence<T>>(sub_elements.data(), (int)sub_elements.size());
    }

    Cardinal GetLength() const {
        if (is_infinite_) {
            return Cardinal::AlephNull();
        }
        return Cardinal(materialized_.size());
    }

    size_t GetMaterializedCount() const { return materialized_.size(); }

    // Operations
    std::shared_ptr<LazySequence<T>> Append(T item) {
        auto new_seq = std::make_shared<LazySequence<T>>(*this);
        new_seq->materialized_.push_back(item);
        if (!new_seq->is_infinite_) {
            new_seq->generation_count_++;
        }
        return new_seq;
    }

    std::shared_ptr<LazySequence<T>> Prepend(T item) {
        auto new_seq = std::make_shared<LazySequence<T>>(*this);
        new_seq->materialized_.insert(new_seq->materialized_.begin(), item);
        if (!new_seq->is_infinite_) {
            new_seq->generation_count_++;
        }
        return new_seq;
    }

    std::shared_ptr<LazySequence<T>> InsertAt(T item, int index) {
        if (index < 0 || (!is_infinite_ && index > (int)generation_count_)) {
            throw std::out_of_range("Index out of range");
        }

        auto new_seq = std::make_shared<LazySequence<T>>(*this);
        new_seq->EnsureMaterialized(index);
        new_seq->materialized_.insert(new_seq->materialized_.begin() + index, item);
        if (!new_seq->is_infinite_) {
            new_seq->generation_count_++;
        }
        return new_seq;
    }

    std::shared_ptr<LazySequence<T>> Concat(std::shared_ptr<LazySequence<T>> list) {
        auto new_seq = std::make_shared<LazySequence<T>>(*this);

        for (int i = 0; i < (int)list->GetMaterializedCount(); ++i) {
            new_seq->materialized_.push_back(list->Get(i));
        }

        if (!new_seq->is_infinite_ && !list->is_infinite_) {
            new_seq->generation_count_ += list->generation_count_;
        }
        else {
            new_seq->is_infinite_ = true;
        }

        return new_seq;
    }

    // Map-Reduce operations
    template <class T2>
    std::shared_ptr<LazySequence<T2>> Map(T2(*mapper)(T)) {
        auto new_seq = std::make_shared<LazySequence<T2>>();
        new_seq->is_infinite_ = is_infinite_;

        for (const auto& item : materialized_) {
            new_seq->materialized_.push_back(mapper(item));
        }
        new_seq->generation_count_ = materialized_.size();

        return new_seq;
    }

    // Fixed Reduce method - removed template parameter T2
    T Reduce(std::function<T(T, T)> reducer, T initial) {
        T result = initial;
        for (const auto& item : materialized_) {
            result = reducer(result, item);
        }
        return result;
    }

    std::shared_ptr<LazySequence<T>> Where(bool (*predicate)(T)) {
        auto new_seq = std::make_shared<LazySequence<T>>();

        for (const auto& item : materialized_) {
            if (predicate(item)) {
                new_seq->materialized_.push_back(item);
            }
        }
        new_seq->generation_count_ = new_seq->materialized_.size();
        new_seq->is_infinite_ = is_infinite_;

        return new_seq;
    }

private:
    void EnsureMaterialized(int index) {
        while ((int)materialized_.size() <= index && (is_infinite_ || materialized_.size() < generation_count_)) {
            GenerateNext();
        }
    }

    T GenerateNext() {
        if (!generator_ && materialized_.size() >= generation_count_) {
            throw std::logic_error("Cannot generate more elements");
        }

        if (generator_) {
            Sequence<T> current_seq(materialized_);
            T next_element = generator_(current_seq);
            materialized_.push_back(next_element);
            return next_element;
        }
        else {
            if (materialized_.size() < generation_count_) {
                return materialized_[materialized_.size()];
            }
            throw std::logic_error("No generator and no more elements");
        }
    }
};

#endif // LAZY_SEQUENCE_H