export module rational;

import std;

export import :details;

export namespace math
{
    class Rational
    {
    public :

        Rational(int num = 0, int den = 1) : m_num(num), m_den(den)
        {
            reduce();
        }

        explicit operator double() const
        {
            return 1.0 * m_num / m_den;
        }

        Rational & operator+=(Rational const & other);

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

        auto   operator++(int) & { auto x = *this; *this += 1; return x; }
        auto   operator--(int) & { auto x = *this; *this -= 1; return x; }

        auto & operator++() { *this += 1; return *this; }
        auto & operator--() { *this -= 1; return *this; }

        friend auto operator+ (Rational lhs, Rational const & rhs) { return lhs += rhs; }
        friend auto operator- (Rational lhs, Rational const & rhs) { return lhs -= rhs; }
        friend auto operator* (Rational lhs, Rational const & rhs) { return lhs *= rhs; }
        friend auto operator/ (Rational lhs, Rational const & rhs) { return lhs /= rhs; }

        friend std::strong_ordering operator<=>(Rational const & lhs, Rational const & rhs)
        {
            auto lhs_num = lhs.m_num * rhs.m_den;
            auto rhs_num = rhs.m_num * lhs.m_den;

            return lhs_num <=> rhs_num;
        }

        friend bool operator==(Rational const & lhs, Rational const & rhs)
        {
            return (lhs <=> rhs) == std::strong_ordering::equal;
        }

        friend std::istream & operator>>(std::istream & stream, Rational       & rational);
        friend std::ostream & operator<<(std::ostream & stream, Rational const & rational);

    private :

        void reduce();

        int m_num = 0, m_den = 1;
    };
}
