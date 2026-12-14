#include <print>

class Entity
{
private:
    friend class Attorney_v1;
    friend class Attorney_v2;

    static void test_v1()
    {
        std::println("Entity::test_v1() ACTIVATED");
    }

    static void test_v2()
    {
        std::println("Entity::test_v2() ACTIVATED");
    }
};

class Attorney_v1
{
private:
    friend class Tester_v1;

    static void test_v1()
    {
        std::println("Attorney_v1::test_v1(): verification completed");

        Entity::test_v1();
    }

    static void test_v2()
    {
        std::println("Attorney_v1::test_v2(): PERMISSION DENIED");
    }
};

class Attorney_v2
{
private:
    friend class Tester_v2;

    static void test_v1()
    {
        std::println("Attorney_v2::test_v1(): PERMISSION DENIED");
    }

    static void test_v2()
    {
        std::println("Attorney_v2::test_v2(): verification completed");

        Entity::test_v2();
    }
};

class Tester_v1
{
public:
    static void test()
    {
        std::println("Tester_v1::test():");

        Attorney_v1::test_v1();
        Attorney_v1::test_v2();
        // Attorney_v2::test_v1();
        // Attorney_v2::test_v2();
    }
};

class Tester_v2
{
public:
    static void test()
    {
        std::println("Tester_v2::test():");

        // Attorney_v1::test_v1();
        // Attorney_v1::test_v2();
        Attorney_v2::test_v1();
        Attorney_v2::test_v2();
    }
};

int main()
{
    Tester_v1::test();
    Tester_v2::test();
}
