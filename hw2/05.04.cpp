/////////////////////////////////////////////////////////

// chapter : Software Engineering Patterns

/////////////////////////////////////////////////////////

// content : Static Polymorphism
//
// content : Policy-Based Programming

/////////////////////////////////////////////////////////

#include <print>
#include <type_traits>
#include <cassert>

/////////////////////////////////////////////////////////

class Strategy_v1
{
public :

    void test() const
    {
        std::print("Strategy_v1::test\n");
    }
};

/////////////////////////////////////////////////////////

class Strategy_v2
{
public :

    void test() const
    {
        std::print("Strategy_v2::test\n");
    }
};

/////////////////////////////////////////////////////////

template <typename T>
class Entity : public T
{
public :

    void test() const
    {
        T::test();
    }
};

/////////////////////////////////////////////////////////

static_assert(std::is_base_of_v < Strategy_v1, Entity < Strategy_v1 > >);
static_assert(std::is_base_of_v < Strategy_v2, Entity < Strategy_v2 > >);

static_assert(!std::is_polymorphic_v < Entity < Strategy_v1 > >);
static_assert(!std::is_polymorphic_v < Entity < Strategy_v2 > >);

static_assert(!std::has_virtual_destructor_v < Entity < Strategy_v1 > >);

static_assert(std::is_default_constructible_v < Entity < Strategy_v1 > >);
static_assert(std::is_default_constructible_v < Entity < Strategy_v2 > >);

static_assert(!std::is_abstract_v < Entity < Strategy_v1 > >);
static_assert(!std::is_abstract_v < Entity < Strategy_v2 > >);

static_assert(!std::is_same_v < Entity < Strategy_v1 >, Entity < Strategy_v2 > >);

/////////////////////////////////////////////////////////

class Counting_strategy
{
public :

    void test() const
    {
        ++m_count;
    }

//  --------------------------------------

    int count() const
    {
        return m_count;
    }

private :

    mutable int m_count = 0;
};

/////////////////////////////////////////////////////////

int main()
{
    Entity < Strategy_v1 > entity_1;

    entity_1.test();

//  --------------------------------------

    Entity < Strategy_v2 > entity_2;

    entity_2.test();

//  --------------------------------------

    Entity < Counting_strategy > entity_3;

    assert(entity_3.count() == 0);

    entity_3.test();

    assert(entity_3.count() == 1);

    entity_3.test();

    assert(entity_3.count() == 2);

    return 0;
}
