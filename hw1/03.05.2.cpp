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

class Adapter_v1 : public Entity_v1
{
public:
    void test() const override
    {
        test_v1();
    }

    virtual void test_v1() const
    {
        std::println("Entity_v1::test()");
    }
};

class Adapter_v2 : public Entity_v2
{
public:
    void test() const override
    {
        test_v2();
    }

    virtual void test_v2() const
    {
        std::println("Entity_v2::test()");
    }
};

class Client : public Adapter_v1, public Adapter_v2
{
public:
    void test_v1() const override
    {
        std::println("Client::test_v1");
    }

    void test_v2() const override
    {
        std::println("Client::test_v2");
    }
};

int main()
{
    Client cl;
    cl.test_v1();
    cl.test_v2();
}