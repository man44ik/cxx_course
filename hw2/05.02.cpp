////////////////////////////////////////////////////

// chapter : Software Engineering Patterns

////////////////////////////////////////////////////

// content : Pattern Decorator

////////////////////////////////////////////////////

#include <print>
#include <type_traits>

////////////////////////////////////////////////////

class Entity
{
public :

    virtual ~Entity() = default;

//  ------------------------------

    virtual void test() const = 0;
};

////////////////////////////////////////////////////

class Client : public virtual Entity
{
public :

    void test() const override
    {
        std::print("Client::test\n");
    }
};

////////////////////////////////////////////////////

class Server : public virtual Entity
{
public :

    void test() const override
    {
        std::print("Server::test\n");
    }
};

////////////////////////////////////////////////////

template <typename T>
class Decorator : public virtual Entity, public T
{
public :
    void test() const override
    {
        std::print("Decorator::test : ");

        T::test();
    }
};

////////////////////////////////////////////////////

static_assert(std::is_base_of_v < Entity, Decorator < Client > >);
static_assert(std::is_base_of_v < Client, Decorator < Client > >);

static_assert(std::is_base_of_v < Entity, Decorator < Server > >);
static_assert(std::is_base_of_v < Server, Decorator < Server > >);

static_assert(!std::is_abstract_v < Decorator < Client > >);
static_assert(!std::is_abstract_v < Decorator < Server > >);

static_assert(std::is_base_of_v < Entity, Decorator < Decorator < Client > > >);
static_assert(!std::is_abstract_v < Decorator < Decorator < Client > > >);

//  ------------------------------------------------------------------

int main()
{
    Entity * entity_1 = new Client;

    entity_1->test();

    delete entity_1;

//  ---------------------------------------------

    Decorator < Client > decorator_1;

    decorator_1.test();

//  ---------------------------------------------

    Entity * entity_2 = new Decorator < Client >;

    entity_2->test();

    delete entity_2;

//  ---------------------------------------------

    Decorator < Server > decorator_2;

    decorator_2.test();

//  ---------------------------------------------

    Decorator < Decorator < Client > > decorator_3;

    decorator_3.test();

    return 0;
}

////////////////////////////////////////////////////