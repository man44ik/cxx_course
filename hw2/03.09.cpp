#include <array>
#include <cstdint>
#include <cstddef>
#include <istream>
#include <string>
#include <sstream>
#include <ios>
#include <ostream>
#include <cassert>
#include <print>

////////////////////////////////////////////////////////////////////////////////////

class IPv4
{
public :

    IPv4() = default;

//  --------------------------------------------------------------------------------

    explicit IPv4(std::array < std::uint8_t, 4 > const & bytes) : m_bytes(bytes) {}

//  --------------------------------------------------------------------------------

    auto & operator++()
    {
        increment();

        return *this;
    }

//  --------------------------------------------------------------------------------

    auto operator++(int)
    {
        auto copy = *this;

        ++(*this);

        return copy;
    }

//  --------------------------------------------------------------------------------

    auto & operator--()
    {
        decrement();

        return *this;
    }

//  --------------------------------------------------------------------------------

    auto operator--(int)
    {
        auto copy = *this;

        --(*this);

        return copy;
    }

//  --------------------------------------------------------------------------------

    friend bool operator==(IPv4 const & lhs, IPv4 const & rhs)
    {
        return lhs.m_bytes == rhs.m_bytes;
    }

//  --------------------------------------------------------------------------------

    friend bool operator!=(IPv4 const & lhs, IPv4 const & rhs)
    {
        return !(lhs == rhs);
    }

//  --------------------------------------------------------------------------------

    friend bool operator<(IPv4 const & lhs, IPv4 const & rhs)
    {
        for (std::size_t i = 0; i < lhs.m_bytes.size(); ++i)
        {
            if (lhs.m_bytes[i] != rhs.m_bytes[i])
            {
                return lhs.m_bytes[i] < rhs.m_bytes[i];
            }
        }

        return false;
    }

//  --------------------------------------------------------------------------------

    friend bool operator>(IPv4 const & lhs, IPv4 const & rhs)
    {
        return rhs < lhs;
    }

//  --------------------------------------------------------------------------------

    friend bool operator<=(IPv4 const & lhs, IPv4 const & rhs)
    {
        return !(rhs < lhs);
    }

//  --------------------------------------------------------------------------------

    friend bool operator>=(IPv4 const & lhs, IPv4 const & rhs)
    {
        return !(lhs < rhs);
    }

//  --------------------------------------------------------------------------------

    friend auto & operator>>(std::istream & stream, IPv4 & ip)
    {
        std::string string;

        if (!(stream >> string))
        {
            return stream;
        }

        std::stringstream stringstream(string);

        int a = 0, b = 0, c = 0, d = 0;

        char dot_1 = 0, dot_2 = 0, dot_3 = 0;

        if
        (
            !(stringstream >> a >> dot_1 >> b >> dot_2 >> c >> dot_3 >> d) ||
            dot_1 != '.' || dot_2 != '.' || dot_3 != '.' ||
            a < 0 || a > 255 || b < 0 || b > 255 ||
            c < 0 || c > 255 || d < 0 || d > 255
        )
        {
            stream.setstate(std::ios_base::failbit);

            return stream;
        }

        char extra = 0;

        if (stringstream >> extra)
        {
            stream.setstate(std::ios_base::failbit);

            return stream;
        }

        ip.m_bytes =
        {
            static_cast < std::uint8_t > (a),
            static_cast < std::uint8_t > (b),
            static_cast < std::uint8_t > (c),
            static_cast < std::uint8_t > (d)
        };

        return stream;
    }

//  --------------------------------------------------------------------------------

    friend auto & operator<<(std::ostream & stream, IPv4 const & ip)
    {
        std::stringstream stringstream;

        stringstream << static_cast < int > (ip.m_bytes[0]) << '.'
                     << static_cast < int > (ip.m_bytes[1]) << '.'
                     << static_cast < int > (ip.m_bytes[2]) << '.'
                     << static_cast < int > (ip.m_bytes[3]);

        return stream << stringstream.str();
    }

private :

    void increment()
    {
        for (std::size_t i = m_bytes.size(); i > 0; --i)
        {
            if (m_bytes[i - 1] != 255)
            {
                ++m_bytes[i - 1];

                return;
            }

            m_bytes[i - 1] = 0;
        }
    }

//  --------------------------------------------------------------------------------

    void decrement()
    {
        for (std::size_t i = m_bytes.size(); i > 0; --i)
        {
            if (m_bytes[i - 1] != 0)
            {
                --m_bytes[i - 1];

                return;
            }

            m_bytes[i - 1] = 255;
        }
    }

//  --------------------------------------------------------------------------------

    std::array < std::uint8_t, 4 > m_bytes{};
};

////////////////////////////////////////////////////////////////////////////////////

int main()
{
    auto parse = [](std::string const & string)
    {
        std::stringstream stringstream(string);

        IPv4 ip;

        stringstream >> ip;

        assert(!stringstream.fail());

        return ip;
    };

    auto format = [](IPv4 const & ip)
    {
        std::stringstream stringstream;

        stringstream << ip;

        return stringstream.str();
    };

    auto ip_1 = parse("192.168.0.1");

    assert(format(ip_1) == "192.168.0.1");

    auto ip_2 = ip_1++;

    assert(format(ip_1) == "192.168.0.2");
    assert(format(ip_2) == "192.168.0.1");

    auto ip_3 = ++ip_1;

    assert(format(ip_1) == "192.168.0.3");
    assert(format(ip_3) == "192.168.0.3");

    auto ip_4 = ip_1--;

    assert(format(ip_1) == "192.168.0.2");
    assert(format(ip_4) == "192.168.0.3");

    auto ip_5 = --ip_1;

    assert(format(ip_1) == "192.168.0.1");
    assert(format(ip_5) == "192.168.0.1");

//  --------------------------------------------------------------------------------

    auto ip_6 = parse("192.168.0.255");

    ++ip_6;

    assert(format(ip_6) == "192.168.1.0");

    auto ip_7 = parse("192.168.1.0");

    --ip_7;

    assert(format(ip_7) == "192.168.0.255");

//  --------------------------------------------------------------------------------

    auto ip_8 = parse("255.255.255.255");

    ++ip_8;

    assert(format(ip_8) == "0.0.0.0");

    auto ip_9 = parse("0.0.0.0");

    --ip_9;

    assert(format(ip_9) == "255.255.255.255");

//  --------------------------------------------------------------------------------

    auto ip_10 = parse("10.0.0.1");
    auto ip_11 = parse("10.0.0.2");

    assert(ip_10 == parse("10.0.0.1"));
    assert(ip_10 != ip_11);
    assert(ip_10 <  ip_11);
    assert(ip_10 <= ip_11);
    assert(ip_11 >  ip_10);
    assert(ip_11 >= ip_10);

//  --------------------------------------------------------------------------------

    std::stringstream invalid_1("256.0.0.1");

    IPv4 invalid_ip_1;

    invalid_1 >> invalid_ip_1;

    assert(invalid_1.fail());

//  --------------------------------------------------------------------------------

    std::stringstream invalid_2("1.2.3.4x");

    IPv4 invalid_ip_2;

    invalid_2 >> invalid_ip_2;

    assert(invalid_2.fail());

    std::println("All IPv4 tests passed");
}
