#include <cmath>
#include <iostream>
#include <print>

const double SQRT_5 = std::sqrt(5);
const double PHI = (1 + SQRT_5) / 2;
const double PSI = (1 - SQRT_5) / 2;

int binet_formula(unsigned n)
{
    double appr_value = ( std::pow(PHI, n) - std::pow(PSI, n) ) / SQRT_5;
    double value = std::round(appr_value);
    return static_cast<int>(value);
}

int main()
{
    unsigned n;
    std::print("Enter the Fibonacci number index: ");
    std::cin >> n;
    std::println("F_{} = {}", n, binet_formula(n));
}