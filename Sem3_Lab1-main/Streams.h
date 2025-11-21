#ifndef STREAMS_H
#define STREAMS_H

#include <fstream>
#include <string>
#include <functional>
#include <memory>
#include "LazySequence.h"
#include "Sequence.h"

template <class T>
class ReadOnlyStream {
private:
    std::shared_ptr<Sequence<T>> sequence_;
    std::ifstream file_stream_;
    std::function<T(const std::string&)> deserializer_;
    size_t position_;
    bool from_file_;
    bool can_seek_;

public:
    ReadOnlyStream(std::shared_ptr<Sequence<T>> seq)
        : sequence_(seq), position_(0), from_file_(false), can_seek_(true) {}

    ReadOnlyStream(std::shared_ptr<LazySequence<T>> seq)
        : position_(0), from_file_(false), can_seek_(true) {
        // Convert lazy sequence to regular sequence for simplicity
        std::vector<T> elements;
        for (int i = 0; i < (int)seq->GetMaterializedCount(); ++i) {
            elements.push_back(seq->Get(i));
        }
        sequence_ = std::make_shared<Sequence<T>>(elements);
    }

    ReadOnlyStream(const std::string& filename, std::function<T(const std::string&)> deserializer)
        : deserializer_(deserializer), position_(0), from_file_(true), can_seek_(true) {
        file_stream_.open(filename);
        if (!file_stream_.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
    }

    bool IsEndOfStream() const {
        if (from_file_) {
            return file_stream_.eof();
        }
        else {
            return position_ >= sequence_->GetLength();
        }
    }

    T Read() {
        if (IsEndOfStream()) {
            throw std::out_of_range("End of stream reached");
        }

        if (from_file_) {
            std::string line;
            if (std::getline(file_stream_, line)) {
                position_++;
                return deserializer_(line);
            }
            throw std::runtime_error("Failed to read from file");
        }
        else {
            T value = sequence_->Get((int)position_);
            position_++;
            return value;
        }
    }

    size_t GetPosition() const { return position_; }

    bool IsCanSeek() const { return can_seek_; }

    bool IsCanGoBack() const {
        return can_seek_ && position_ > 0;
    }

    size_t Seek(size_t index) {
        if (!can_seek_) {
            throw std::logic_error("Stream does not support seeking");
        }

        if (from_file_) {
            file_stream_.clear();
            file_stream_.seekg(0, std::ios::beg);
            for (size_t i = 0; i < index; ++i) {
                std::string line;
                if (!std::getline(file_stream_, line)) {
                    throw std::out_of_range("Cannot seek to position");
                }
            }
        }

        position_ = index;
        return position_;
    }

    void Open() {
        // Already opened in constructor
    }

    void Close() {
        if (from_file_ && file_stream_.is_open()) {
            file_stream_.close();
        }
    }
};

template <class T>
class WriteOnlyStream {
private:
    std::shared_ptr<Sequence<T>> sequence_;
    std::ofstream file_stream_;
    std::function<std::string(const T&)> serializer_;
    size_t position_;
    bool to_file_;

public:
    WriteOnlyStream(std::shared_ptr<Sequence<T>> seq)
        : sequence_(seq), position_(0), to_file_(false) {
        // For in-memory stream, we'll append to the sequence
    }

    WriteOnlyStream(const std::string& filename, std::function<std::string(const T&)> serializer)
        : serializer_(serializer), position_(0), to_file_(true) {
        file_stream_.open(filename);
        if (!file_stream_.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
    }

    size_t GetPosition() const { return position_; }

    size_t Write(T item) {
        if (to_file_) {
            if (file_stream_.is_open()) {
                file_stream_ << serializer_(item) << std::endl;
                position_++;
                return position_;
            }
            throw std::runtime_error("File stream is not open");
        }
        else {
            sequence_->Append(item);
            position_ = sequence_->GetLength();
            return position_;
        }
    }

    void Open() {
        // Already opened in constructor
    }

    void Close() {
        if (to_file_ && file_stream_.is_open()) {
            file_stream_.close();
        }
    }
};

#endif // STREAMS_H

