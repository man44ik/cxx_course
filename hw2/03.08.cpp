#include <string>
#include <cstddef>
#include <print>
#include <cassert>

////////////////////////////////////////////////////////////////////////////////////

class String
{
private :

    struct Data
    {
        std::string value;

        std::size_t count = 1;
    };

public :

    String(std::string const & string = "") : m_data(new Data{ string })
    {
        std::print("String:: String (1)\n");
    }

//  --------------------------------------------------------------------------------

    String(String const & other) : m_data(other.m_data)
    {
        std::print("String:: String (2)\n");

        ++m_data->count;
    }

//  --------------------------------------------------------------------------------

   ~String()
    {
        std::print("String::~String\n");

        --m_data->count;

        if (m_data->count == 0)
        {
            delete m_data;
        }
    }

//  --------------------------------------------------------------------------------

    auto & operator=(String const & other)
    {
        std::print("String::operator=\n");

        if (this != &other)
        {
            --m_data->count;

            if (m_data->count == 0)
            {
                delete m_data;
            }

            m_data = other.m_data;

            ++m_data->count;
        }

        return *this;
    }

//  --------------------------------------------------------------------------------

    auto const & get() const
    {
        return m_data->value;
    }

//  --------------------------------------------------------------------------------

    void set(std::string const & string)
    {
        copy();

        m_data->value = string;
    }

private :

    void copy()
    {
        if (m_data->count > 1)
        {
            auto data = new Data{ m_data->value };

            --m_data->count;

            m_data = data;
        }
    }

//  --------------------------------------------------------------------------------

    Data * m_data = nullptr;
};

////////////////////////////////////////////////////////////////////////////////////

int main()
{
    String string_1("hello");

    assert(string_1.get() == "hello");

//  --------------------------------------------------------------------------------

    String string_2 = string_1;

    assert(&string_1.get() == &string_2.get());

    string_2.set("world");

    assert(string_1.get() == "hello");
    assert(string_2.get() == "world");

    assert(&string_1.get() != &string_2.get());

//  --------------------------------------------------------------------------------

    String string_3("abc");

    string_3 = string_1;

    assert(&string_3.get() == &string_1.get());

    string_3.set("xyz");

    assert(string_1.get() == "hello");
    assert(string_3.get() == "xyz");

//  --------------------------------------------------------------------------------

    String string_4 = string_1;

    String string_5 = string_1;

    assert(&string_1.get() == &string_4.get());
    assert(&string_4.get() == &string_5.get());

    string_4.set("four");

    assert(string_1.get() == "hello");
    assert(string_5.get() == "hello");

    string_5.set("five");

    assert(string_1.get() == "hello");
    assert(string_4.get() == "four");
    assert(string_5.get() == "five");

//  --------------------------------------------------------------------------------

    String string_6("self");

    string_6 = string_6;

    assert(string_6.get() == "self");

//  --------------------------------------------------------------------------------

    String string_7;

    assert(string_7.get().empty());

    string_7.set("seven");

    assert(string_7.get() == "seven");

    std::println("All string tests passed");
}
