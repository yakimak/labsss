
#ifndef CARDINAL_H
#define CARDINAL_H

#include <stdexcept>
#include <string>

enum class CardinalType {
    FINITE,
    ALEPH_NULL  //  - countable infinity
};

class Cardinal {
private:
    CardinalType type_;
    size_t finite_value_;

public:
    // Constructor for finite values
    Cardinal(size_t value = 0) : type_(CardinalType::FINITE), finite_value_(value) {}

    // Constructor for countable infinity
    static Cardinal AlephNull() {
        Cardinal c;
        c.type_ = CardinalType::ALEPH_NULL;
        return c;
    }

    bool IsFinite() const { return type_ == CardinalType::FINITE; }
    bool IsInfinite() const { return type_ == CardinalType::ALEPH_NULL; }

    size_t GetFiniteValue() const {
        if (!IsFinite()) {
            throw std::logic_error("Cardinal is infinite");
        }
        return finite_value_;
    }

    std::string ToString() const {
        if (IsFinite()) {
            return std::to_string(finite_value_);
        }
        else {
            return "aleph_0";  // Countable infinity symbol
        }
    }

    // Comparison operators
    bool operator==(const Cardinal& other) const {
        if (type_ != other.type_) return false;
        if (IsFinite()) return finite_value_ == other.finite_value_;
        return true;
    }

    bool operator<(const Cardinal& other) const {
        if (IsFinite() && other.IsFinite()) {
            return finite_value_ < other.finite_value_;
        }
        if (IsFinite() && other.IsInfinite()) return true;
        return false;
    }
};

#endif // CARDINAL_H