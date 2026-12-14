#include <print>
#include <iostream>
#include <cassert>
#include <numeric>
#include <random>

int gcd_recursive(int a, int b)
{
    if (b == 0)
        return a;
    else    
        return gcd_recursive(b, a % b);
}

int gcd_iterative(int a, int b)
{
    int tmp;
    while (b != 0) {
        tmp = a;
        a = b;
        b = tmp % b;
    }
    
    return a;
}

int lcm(int a, int b)
{
    return a * b / gcd_iterative(a, b);
}

void test()
{
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(1, 1000);

    for (int i = 0; i < 1000; ++i) {
        int a = distribution(generator);
        int b = distribution(generator);

        assert(gcd_recursive(a, b) == std::gcd(a, b));
        assert(gcd_iterative(a, b) == std::gcd(a, b));
        assert(lcm(a, b) == std::lcm(a, b));
    }
}

int main()
{
    test();

    int a, b;
    std::println("Enter 2 integer numbers separated by spce: ");
    std::cin >> a >> b;

    std::println("Greatest Common Divisor calculaed by recursive method: {}", gcd_recursive(a, b));
    std::println("Greatest Common Divisor calculaed by iterative method: {}", gcd_iterative(a, b));
    std::println("Least Common Multiple: {}", lcm(a, b));
}
