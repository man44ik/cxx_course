#include <numeric>
#include <compare>
#include <istream>
#include <ostream>
#include <cmath>
#include <type_traits>
#include <cassert>
#include <sstream>

template <typename D>
class addable
{
public :
    friend D operator+(D lhs, D const & rhs)
    {
        return lhs += rhs;
    }
};

template <typename D>
class subtractable
{
public :
    friend D operator-(D lhs, D const & rhs)
    {
        return lhs -= rhs;
    }
};

template <typename D>
class multipliable
{
public :
    friend D operator*(D lhs, D const & rhs)
    {
        return lhs *= rhs;
    }
};

template <typename D>
class dividable
{
public :
    friend D operator/(D lhs, D const & rhs)
    {
        return lhs /= rhs;
    }
};

template <typename D>
class incrementable
{
public :
    friend D & operator++(D & value)
    {
        value += D(1);

        return value;
    }

    friend D operator++(D & value, int)
    {
        auto copy = value;

        ++value;

        return copy;
    }
};

template <typename D>
class decrementable
{
public :
    friend D & operator--(D & value)
    {
        value -= D(1);

        return value;
    }

    friend D operator--(D & value, int)
    {
        auto copy = value;

        --value;

        return copy;
    }
};

template <typename T>
class Rational
:
    public addable < Rational < T > > ,
    public subtractable < Rational < T > > ,
    public multipliable < Rational < T > > ,
    public dividable < Rational < T > > ,
    public incrementable < Rational < T > > ,
    public decrementable < Rational < T > >
{
public :
    Rational(T num = T{}, T den = T{1}) : m_num(num), m_den(den)
    {
        reduce();
    }

    explicit operator double() const
    {
        return static_cast < double > (m_num) / static_cast < double > (m_den);
    }

    auto & operator+=(Rational const & other)
    {
        auto lcm = std::lcm(m_den, other.m_den);

        m_num = m_num * (lcm / m_den) + other.m_num * (lcm / other.m_den);

        m_den = lcm;

        reduce();

        return *this;
    }

    auto & operator-=(Rational const & other)
    {
        return *this += Rational(other.m_num * -1, other.m_den);
    }

    auto & operator*=(Rational const & other)
    {
        m_num *= other.m_num;

        m_den *= other.m_den;

        reduce();

        return *this;
    }

    auto & operator/=(Rational const & other)
    {
        return *this *= Rational(other.m_den, other.m_num);
    }

    friend std::strong_ordering operator<=>(Rational const & lhs, Rational const & rhs)
    {
        return lhs.m_num * rhs.m_den <=> rhs.m_num * lhs.m_den;
    }

    friend bool operator==(Rational const & lhs, Rational const & rhs)
    {
        return (lhs <=> rhs) == std::strong_ordering::equal;
    }

    friend auto & operator>>(std::istream & stream, Rational & rational)
    {
        return (stream >> rational.m_num).ignore() >> rational.m_den;
    }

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

    T m_num{}, m_den{1};
};

auto equal(double x, double y, double epsilon = 1e-6)
{
    return std::abs(x - y) < epsilon;
}

int main()
{
    Rational < int > x(1, 2);
    Rational < int > y(1, 3);

    assert((x + y) == Rational < int > (5, 6));
    assert((x - y) == Rational < int > (1, 6));
    assert((x * y) == Rational < int > (1, 6));
    assert((x / y) == Rational < int > (3, 2));

//  -------------------------------------------------------------------------------

    auto post_increment = x++;

    assert(post_increment == Rational < int > (1, 2));
    assert(x == Rational < int > (3, 2));

    auto pre_increment = ++x;

    assert(pre_increment == Rational < int > (5, 2));
    assert(x == Rational < int > (5, 2));

    auto post_decrement = x--;

    assert(post_decrement == Rational < int > (5, 2));
    assert(x == Rational < int > (3, 2));

    auto pre_decrement = --x;

    assert(pre_decrement == Rational < int > (1, 2));
    assert(x == Rational < int > (1, 2));

//  -------------------------------------------------------------------------------

    static_assert(std::is_base_of_v < addable < Rational < int > >, Rational < int > >);
    static_assert(std::is_base_of_v < subtractable < Rational < int > >, Rational < int > >);
    static_assert(std::is_base_of_v < multipliable < Rational < int > >, Rational < int > >);
    static_assert(std::is_base_of_v < dividable < Rational < int > >, Rational < int > >);
    static_assert(std::is_base_of_v < incrementable < Rational < int > >, Rational < int > >);
    static_assert(std::is_base_of_v < decrementable < Rational < int > >, Rational < int > >);

//  -------------------------------------------------------------------------------

    assert(equal(static_cast < double > (Rational < int > (1, 2)), 0.5));

//  -------------------------------------------------------------------------------

    std::stringstream stream_1("2/3");
    std::stringstream stream_2;

    Rational < int > z;

    stream_1 >> z;
    stream_2 << z;

    assert(z == Rational < int > (2, 3));
    assert(stream_2.str() == "2/3");

//  -------------------------------------------------------------------------------

    Rational < long long > a(1, 2);
    Rational < long long > b(1, 3);

    assert((a + b) == Rational < long long > (5, 6));
    assert((a - b) == Rational < long long > (1, 6));
    assert((a * b) == Rational < long long > (1, 6));
    assert((a / b) == Rational < long long > (3, 2));

    assert((a <=> b) == std::strong_ordering::greater);

//  -------------------------------------------------------------------------------

    assert(Rational < int > (2, 4) == Rational < int > (1, 2));

    Rational < int > reduced(2, 4);

    reduced += 1;

    assert(reduced == Rational < int > (3, 2));

    reduced -= Rational < int > (1, 2);

    assert(reduced == Rational < int > (1, 1));

    Rational < int > negative_denominator(1, -2);

    assert(negative_denominator == Rational < int > (-1, 2));

    assert(Rational < int > () == Rational < int > (0, 1));

    return 0;
}