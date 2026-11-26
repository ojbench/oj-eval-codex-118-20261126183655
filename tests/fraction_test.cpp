#include "../src.hpp"
#include <cassert>
#include <climits>
#include <sstream>

// Deliberately provides no implicit conversion to a built-in integer or bool.
struct Integer {
    long long value;
    Integer() : value(0) {}
    Integer(long long x) : value(x) {}
    explicit operator double() const { return static_cast<double>(value); }
    Integer operator-() const { return Integer(-value); }
#define ARITHMETIC(OP) \
    friend Integer operator OP(Integer a, Integer b) { return Integer(a.value OP b.value); } \
    Integer &operator OP##=(Integer b) { value OP##= b.value; return *this; }
    ARITHMETIC(+)
    ARITHMETIC(-)
    ARITHMETIC(*)
    ARITHMETIC(/)
    ARITHMETIC(%)
#undef ARITHMETIC
#define COMPARISON(OP) \
    friend bool operator OP(Integer a, Integer b) { return a.value OP b.value; }
    COMPARISON(==)
    COMPARISON(!=)
    COMPARISON(<)
    COMPARISON(>)
    COMPARISON(<=)
    COMPARISON(>=)
#undef COMPARISON
    friend std::ostream &operator<<(std::ostream &out, Integer x) { return out << x.value; }
};

template <class T>
void check_fraction() {
    using F = fraction<T>;
    assert(F() == F(T(0), T(7)));
    assert(F(T(2), T(-6)) == F(T(-1), T(3)));
    F a(T(2), T(3));
    F b(T(-3), T(4));
    assert(a + b == F(T(-1), T(12)));
    assert(a - b == F(T(17), T(12)));
    assert(a * b == F(T(-1), T(2)));
    assert(a / b == F(T(-8), T(9)));
    assert(b < a);
    assert((a ^ -3LL) == F(T(27), T(8)));
    assert((F() ^ 0LL) == F(T(1)));
    assert((F(T(-1)) ^ LLONG_MIN) == F(T(1)));
    assert((F(T(-1)) ^ LLONG_MAX) == F(T(-1)));
    assert(static_cast<double>(F(T(1), T(2))) == 0.5);
    assert(!static_cast<bool>(F()));
    assert(static_cast<bool>(a));
    a += a;
    assert(a == F(T(4), T(3)));
    a *= a;
    assert(a == F(T(16), T(9)));
    a /= a;
    assert(a == F(T(1)));
    a -= a;
    assert(a == F());
    a = F(T(2));
    try { a /= F(); assert(false); }
    catch (const divided_by_zero &) { assert(a == F(T(2))); }
    try { a = F() ^ -1LL; assert(false); }
    catch (const divided_by_zero &) { assert(a == F(T(2))); }
    std::ostringstream out;
    out << F(T(2), T(-6)) << ' ' << F(T(0), T(-10));
    assert(out.str() == "-1/3 0/1");
}

int main() {
    check_fraction<int>();
    check_fraction<long long>();
    check_fraction<Integer>();
    assert((fraction<int>(2) ^ 30LL) == fraction<int>(1073741824));
    for (int a = -12; a <= 12; ++a) {
        for (int b = 1; b <= 12; ++b) {
            for (int c = -12; c <= 12; ++c) {
                for (int d = 1; d <= 12; ++d) {
                    fraction<int> x(a, b), y(c, d);
                    assert((x < y) == (a * d < c * b));
                    assert((x == y) == (a * d == c * b));
                    assert((x + y) - y == x);
                    if (c) assert((x * y) / y == x);
                }
            }
        }
    }
}
