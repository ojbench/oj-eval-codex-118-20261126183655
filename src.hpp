#ifndef FRACTION_SRC_HPP
#define FRACTION_SRC_HPP

#include <iostream>
#include <stdexcept>

struct divided_by_zero final : std::exception {
    const char *what() const noexcept override { return "Divided by zero!"; }
};

template <typename T>
struct fraction {
private:
    T numerator_;
    T denominator_;

    static T gcd(T a, T b) {
        while (b != T()) {
            T remainder = a % b;
            a = b;
            b = remainder;
        }
        return a;
    }

    void normalize() {
        if (denominator_ == T()) throw divided_by_zero();
        if (numerator_ == T()) {
            denominator_ = 1;
            return;
        }
        T divisor = gcd(numerator_ < T() ? -numerator_ : numerator_,
                        denominator_ < T() ? -denominator_ : denominator_);
        numerator_ /= divisor;
        denominator_ /= divisor;
        if (denominator_ < T()) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
    }

public:
    fraction() : numerator_(), denominator_(1) {}
    fraction(T x) : numerator_(x), denominator_(1) {}
    fraction(T x, T y) : numerator_(x), denominator_(y) { normalize(); }

    fraction operator+(const fraction &rhs) const {
        return fraction(numerator_ * rhs.denominator_ + rhs.numerator_ * denominator_,
                        denominator_ * rhs.denominator_);
    }
    fraction operator-(const fraction &rhs) const {
        return fraction(numerator_ * rhs.denominator_ - rhs.numerator_ * denominator_,
                        denominator_ * rhs.denominator_);
    }
    fraction operator*(const fraction &rhs) const {
        return fraction(numerator_ * rhs.numerator_, denominator_ * rhs.denominator_);
    }
    fraction operator/(const fraction &rhs) const {
        if (rhs.numerator_ == T()) throw divided_by_zero();
        return fraction(numerator_ * rhs.denominator_, denominator_ * rhs.numerator_);
    }
    fraction operator^(long long exponent) const {
        fraction base = *this;
        // Unsigned subtraction also handles the most negative long long.
        unsigned long long magnitude = static_cast<unsigned long long>(exponent);
        if (exponent < 0) {
            base = fraction(denominator_, numerator_);
            magnitude = 0ULL - magnitude;
        }
        fraction result(T(1));
        while (magnitude != 0) {
            if (magnitude & 1ULL) result *= base;
            magnitude >>= 1;
            // Avoid an unused final square, which could overflow the stored type.
            if (magnitude != 0) base *= base;
        }
        return result;
    }

    fraction &operator+=(const fraction &rhs) { return *this = *this + rhs; }
    fraction &operator-=(const fraction &rhs) { return *this = *this - rhs; }
    fraction &operator*=(const fraction &rhs) { return *this = *this * rhs; }
    fraction &operator/=(const fraction &rhs) { return *this = *this / rhs; }
    fraction &operator^=(long long exponent) { return *this = *this ^ exponent; }

    explicit operator double() const {
        return static_cast<double>(numerator_) / static_cast<double>(denominator_);
    }
    explicit operator bool() const { return numerator_ != T(); }

    friend bool operator==(const fraction &lhs, const fraction &rhs) {
        return lhs.numerator_ == rhs.numerator_ && lhs.denominator_ == rhs.denominator_;
    }
    friend bool operator<(const fraction &lhs, const fraction &rhs) {
        return lhs.numerator_ * rhs.denominator_ < rhs.numerator_ * lhs.denominator_;
    }
    friend std::ostream &operator<<(std::ostream &out, const fraction &value) {
        return out << value.numerator_ << '/' << value.denominator_;
    }
};

#endif
