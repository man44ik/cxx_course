#include <string>
#include <memory>
#include <stdexcept>
#include <cassert>

////////////////////////////////////////////////////////////////////////////////////

class Person
{
public :

    Person() = default;

//  --------------------------------------------------------------------------------

    auto const & name() const
    {
        return m_name;
    }

//  --------------------------------------------------------------------------------

    int age() const
    {
        return m_age;
    }

//  --------------------------------------------------------------------------------

    int grade() const
    {
        return m_grade;
    }

private :

    std::string m_name;

    int m_age = 0;

    int m_grade = 0;

    friend class Builder;
};

////////////////////////////////////////////////////////////////////////////////////

class Builder
{
public :

    Builder() : m_person(std::make_unique < Person > ())
    {}

//  --------------------------------------------------------------------------------

    Builder & name(std::string const & value)
    {
        ensure_alive();

        if (value.empty())
        {
            throw std::invalid_argument("name is empty");
        }

        m_person->m_name = value;

        return *this;
    }

//  --------------------------------------------------------------------------------

    Builder & age(int value)
    {
        ensure_alive();

        if (value < 0 || value > 150)
        {
            throw std::invalid_argument("age is out of range");
        }

        m_person->m_age = value;

        return *this;
    }

//  --------------------------------------------------------------------------------

    Builder & grade(int value)
    {
        ensure_alive();

        if (value < 0 || value > 11)
        {
            throw std::invalid_argument("grade is out of range");
        }

        m_person->m_grade = value;

        return *this;
    }

//  --------------------------------------------------------------------------------

    Person * get()
    {
        ensure_alive();

        if (m_person->m_name.empty())
        {
            throw std::logic_error("name is not set");
        }

        return m_person.release();
    }

private :

    void ensure_alive() const
    {
        if (!m_person)
        {
            throw std::logic_error("builder is empty");
        }
    }

//  --------------------------------------------------------------------------------

    std::unique_ptr < Person > m_person;
};

////////////////////////////////////////////////////////////////////////////////////

template <typename F>
bool throws_invalid_argument(F function)
{
    try
    {
        function();
    }
    catch (std::invalid_argument const &)
    {
        return true;
    }

    return false;
}

template <typename F>
bool throws_logic_error(F function)
{
    try
    {
        function();
    }
    catch (std::logic_error const &)
    {
        return true;
    }

    return false;
}

////////////////////////////////////////////////////////////////////////////////////

int main()
{
    Builder builder;

    Person * person = builder.name("Ivan").age(25).grade(10).get();

    assert(person != nullptr);
    assert(person->name() == "Ivan");
    assert(person->age() == 25);
    assert(person->grade() == 10);

    delete person;

//  --------------------------------------------------------------------------------

    assert(throws_logic_error([&builder] { builder.get(); }));

    assert(throws_logic_error([&builder] { builder.name("Petr"); }));

//  --------------------------------------------------------------------------------

    Builder builder_2;

    assert(throws_invalid_argument([&builder_2] { builder_2.name(""); }));
    assert(throws_invalid_argument([&builder_2] { builder_2.age(-1); }));
    assert(throws_invalid_argument([&builder_2] { builder_2.age(151); }));
    assert(throws_invalid_argument([&builder_2] { builder_2.grade(-1); }));
    assert(throws_invalid_argument([&builder_2] { builder_2.grade(12); }));

    Person * person_2 = builder_2.name("Petr").get();

    assert(person_2 != nullptr);
    assert(person_2->name() == "Petr");
    assert(person_2->age() == 0);
    assert(person_2->grade() == 0);

    delete person_2;

//  --------------------------------------------------------------------------------

    Builder builder_3;

    assert(throws_logic_error([&builder_3] { builder_3.get(); }));

    Person * person_3 = builder_3.name("Anna").age(30).grade(11).get();

    assert(person_3 != nullptr);
    assert(person_3->name() == "Anna");
    assert(person_3->age() == 30);
    assert(person_3->grade() == 11);

    delete person_3;

    return 0;
}
