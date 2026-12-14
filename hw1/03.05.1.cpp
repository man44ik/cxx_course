#include <print>

class Entity_v1
{
public:
    virtual void test() const
    {
        std::println("Entity_v1::test()");
    }
};

class Entity_v2
{
public:
    virtual void test() const
    {
        std::println("Entity_v2::test()");
    }
};

class Client : public Entity_v1, public Entity_v2
{};

int main()
{
    Client cl;

    // cl.test(); // error: request for member 'test' is ambiguous

    Entity_v1& entity_1 = cl;
    Entity_v2& entity_2 = cl;

    entity_1.test();
    entity_2.test();
}