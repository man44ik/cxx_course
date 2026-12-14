#include <string>
#include <exception>
#include <utility>
#include <numeric>
#include <compare>
#include <istream>
#include <ostream>
#include <cmath>
#include <cassert>
#include <type_traits>
#include <sstream>
#include <iostream>
#include <vector>
#include <variant>
#include <optional>
#include <stdexcept>
#include <new>

class Exception : public std::exception
{
public :
    explicit Exception(std::string message) : m_message(std::move(message))
    {}

    char const * what() const noexcept override
    {
        return m_message.c_str();
    }

private :
    std::string m_message;
};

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
        if (m_den == T{})
        {
            throw Exception("Rational: zero denominator");
        }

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
        T num{};
        T den{1};

        if (!(stream >> num))
        {
            return stream;
        }

        if (!(stream.ignore() >> den))
        {
            return stream;
        }

        if (den == T{})
        {
            throw Exception("Rational: zero denominator");
        }

        rational.m_num = num;
        rational.m_den = den;

        rational.reduce();

        return stream;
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

//  -------------------------------------------------------------------------------

    static_assert(std::is_base_of_v < std::exception, Exception >);

    try
    {
        Rational < int > bad(1, 0);
        assert(false);
    }
    catch (Exception const & exception)
    {
        std::cerr << "Exception: " << exception.what() << '\n';
        assert(std::string(exception.what()) == "Rational: zero denominator");
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        auto result = Rational < int > (1, 2) / Rational < int > (0, 1);
        (void)result;
        assert(false);
    }
    catch (Exception const & exception)
    {
        std::cerr << "Rational division: " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        std::stringstream stream("1/0");
        Rational < int > value;
        stream >> value;
        assert(false);
    }
    catch (Exception const & exception)
    {
        std::cerr << "Rational input: " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        // В реальной программе std::bad_alloc возникает, когда operator new
        // не может выделить запрошенную память.
        throw std::bad_alloc{};
    }
    catch (std::bad_alloc const & exception)
    {
        std::cerr << "bad_alloc: " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        std::variant < int, double > variant = 1;
        (void)std::get < double > (variant);
        assert(false);
    }
    catch (std::bad_variant_access const & exception)
    {
        std::cerr << "bad_variant_access: " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        std::optional < int > optional;
        (void)optional.value();
        assert(false);
    }
    catch (std::bad_optional_access const & exception)
    {
        std::cerr << "bad_optional_access: " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        std::vector < int > vector;
        vector.resize(vector.max_size() + 1);
        assert(false);
    }
    catch (std::length_error const & exception)
    {
        std::cerr << "length_error: " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        std::vector < int > vector{ 1 };
        (void)vector.at(10);
        assert(false);
    }
    catch (std::out_of_range const & exception)
    {
        std::cerr << "out_of_range: " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(false);
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        throw std::runtime_error("runtime");
    }
    catch (std::exception const & exception)
    {
        std::cerr << "std::exception: " << exception.what() << '\n';
        assert(std::string(exception.what()) == "runtime");
    }
    catch (...)
    {
        std::cerr << "unknown exception\n";
        assert(false);
    }

//  -------------------------------------------------------------------------------

    try
    {
        throw 67;
    }
    catch (...)
    {
        std::cerr << "unknown exception: 67\n";
    }

    return 0;
}