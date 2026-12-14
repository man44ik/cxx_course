///////////////////////////////////////////////////////////////////////////////////////////////

// chapter : Object-Oriented Programming

///////////////////////////////////////////////////////////////////////////////////////////////

// content : Rational Arithmetic
//
// content : Class Templates
//
// content : User-Defined Type Conversions
//
// content : Functions std::gcd and std::lcm
//
// content : Operator Overloading
//
// content : Three-Way Comparison
//
// content : Operators >> and <<

///////////////////////////////////////////////////////////////////////////////////////////////

#include <numeric>
#include <compare>
#include <istream>
#include <ostream>
#include <cmath>
#include <vector>
#include <cassert>
#include <sstream>

///////////////////////////////////////////////////////////////////////////////////////////////

template <typename T>
class Rational
{
public :

    Rational(T num = T{}, T den = T{1}) : m_num(num), m_den(den)
    {
        reduce();
    }

//  -------------------------------------------------------------------------------------------

    explicit operator double() const
    {
        return static_cast < double > (m_num) / static_cast < double > (m_den);
    }

//  -------------------------------------------------------------------------------------------

    auto & operator+=(Rational const & other)
    {
        auto lcm = std::lcm(m_den, other.m_den);

        m_num = m_num * (lcm / m_den) + other.m_num * (lcm / other.m_den);

        m_den = lcm;

        reduce();

        return *this;
    }

//  -------------------------------------------------------------------------------------------

    auto & operator-=(Rational const & other)
    {
        return *this += Rational(other.m_num * -1, other.m_den);
    }

//  -------------------------------------------------------------------------------------------

    auto & operator*=(Rational const & other)
    {
        m_num *= other.m_num;

        m_den *= other.m_den;

        reduce();

        return *this;
    }

//  -------------------------------------------------------------------------------------------

    auto & operator/=(Rational const & other)
    {
        return *this *= Rational(other.m_den, other.m_num);
    }

//  -------------------------------------------------------------------------------------------

    auto   operator++(int) & { auto x = *this; *this += 1; return x; }

    auto   operator--(int) & { auto x = *this; *this -= 1; return x; }

//  -------------------------------------------------------------------------------------------

    auto & operator++() { *this += 1; return *this; }

    auto & operator--() { *this -= 1; return *this; }

//  -------------------------------------------------------------------------------------------

    friend auto operator+ (Rational lhs, Rational const & rhs) { return lhs += rhs; }

    friend auto operator- (Rational lhs, Rational const & rhs) { return lhs -= rhs; }

    friend auto operator* (Rational lhs, Rational const & rhs) { return lhs *= rhs; }

    friend auto operator/ (Rational lhs, Rational const & rhs) { return lhs /= rhs; }

//  -------------------------------------------------------------------------------------------

    friend std::strong_ordering operator<=>(Rational const & lhs, Rational const & rhs)
    {
        auto lhs_num = lhs.m_num * rhs.m_den;
        auto rhs_num = rhs.m_num * lhs.m_den;

        return lhs_num <=> rhs_num;
    }

//  -------------------------------------------------------------------------------------------

    friend bool operator==(Rational const & lhs, Rational const & rhs)
    {
        return (lhs <=> rhs) == std::strong_ordering::equal;
    }

//  -------------------------------------------------------------------------------------------

    friend auto & operator>>(std::istream & stream, Rational & rational)
    {
        return (stream >> rational.m_num).ignore() >> rational.m_den;
    }

//  -------------------------------------------------------------------------------------------

    friend auto & operator<<(std::ostream & stream, Rational const & rational)
    {
        return stream << rational.m_num << '/' << rational.m_den;
    }

private :

    void reduce()
    {
        if (m_den < T{})
        {
            m_num = -m_num;

            m_den = -m_den;
        }

        auto gcd = std::gcd(m_num, m_den);

        m_num /= gcd;

        m_den /= gcd;
    }

//  -------------------------------------------------------------------------------------------

    T m_num{}, m_den{1};
};

///////////////////////////////////////////////////////////////////////////////////////////////

auto equal(double x, double y, double epsilon = 1e-6)
{
    return std::abs(x - y) < epsilon;
}

///////////////////////////////////////////////////////////////////////////////////////////////

int main()
{
    Rational < int > x = 1, y(2, 1);

//  -------------------------------------------------------------------------------

//  std::vector < int > vector_1 = 5; // error

    std::vector < int > vector_2(5);

    std::vector < int > vector_3 = { 1, 2, 3, 4, 5 };

//  -------------------------------------------------------------------------------

    assert(equal(static_cast < double > (x), 1));

//  -------------------------------------------------------------------------------

//  assert(x.operator+=(y) == Rational<int>(3, 1)); // bad

//  -------------------------------------------------------------------------------

    assert((x += y) == Rational < int > (+3, 1));

    assert((x -= y) == Rational < int > (+1, 1));

    assert((x *= y) == Rational < int > (+2, 1));

    assert((x /= y) == Rational < int > (+1, 1));

//  -------------------------------------------------------------------------------

    assert((x ++  ) == Rational < int > (+1, 1));

    assert((x --  ) == Rational < int > (+2, 1));

    assert((  ++ y) == Rational < int > (+3, 1));

    assert((  -- y) == Rational < int > (+2, 1));

//  -------------------------------------------------------------------------------

//  x++++; // error

//  -------------------------------------------------------------------------------

    [[maybe_unused]] auto z = 0;

//  -------------------------------------------------------------------------------

//  z++++; // error

//  -------------------------------------------------------------------------------

//  assert(operator+(x, y) == Rational<int>(3, 1)); // bad

//  -------------------------------------------------------------------------------

    assert((x +  y) == Rational < int > (+3, 1));

    assert((x -  y) == Rational < int > (-1, 1));

    assert((x *  y) == Rational < int > (+2, 1));

    assert((x /  y) == Rational < int > (+1, 2));

//  -------------------------------------------------------------------------------

    assert((x += 1) == Rational < int > (+2, 1));

//  assert((1 += x) == Rational<int>(+3, 1)); // error

    assert((x +  1) == Rational < int > (+3, 1));

    assert((1 +  y) == Rational < int > (+3, 1));

    assert((1 +  1) == Rational < int > (+2, 1));

//  -------------------------------------------------------------------------------

    assert((x <  y) == 0);

    assert((x >  y) == 0);

    assert((x <= y) == 1);

    assert((x >= y) == 1);

    assert((x == y) == 1);

    assert((x != y) == 0);

//  -------------------------------------------------------------------------------

    assert((x <=> y) == std::strong_ordering::equal);

    assert((Rational < int > (1, 2) <=> Rational < int > (1, 3)) == std::strong_ordering::greater);

    assert((Rational < int > (1, 3) <=> Rational < int > (1, 2)) == std::strong_ordering::less);

//  -------------------------------------------------------------------------------

    std::stringstream stream_1("1/2");

    std::stringstream stream_2;

//  -------------------------------------------------------------------------------

    stream_1 >> x;

    stream_2 << x;

//  -------------------------------------------------------------------------------

    assert(stream_2.str() == stream_1.str());

//  -------------------------------------------------------------------------------

    Rational < long long > a(1, 2);
    Rational < long long > b(1, 3);

    assert((a + b) == Rational < long long > (5, 6));
    assert((a - b) == Rational < long long > (1, 6));
    assert((a * b) == Rational < long long > (1, 6));
    assert((a / b) == Rational < long long > (3, 2));

    assert((a <=> b) == std::strong_ordering::greater);

    assert(a >  b);
    assert(a != b);

    std::stringstream stream_3("2/3");

    Rational < long long > c;

    stream_3 >> c;

    assert(c == Rational < long long > (2, 3));

    std::stringstream stream_4;

    stream_4 << c;

    assert(stream_4.str() == "2/3");
}

///////////////////////////////////////////////////////////////////////////////////////////////
