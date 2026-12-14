#include <iostream>
#include <print>

double calc_pi_leibniz(double precision)
{
    const double quarter_precision = precision / 4;
    double pi = 0;
    double term;
    
    double iter = 0.0;
    while ((term = 1 / (2 * iter + 1)) > quarter_precision) {
        pi += term;
        iter += 2;
    }

    iter = 1.0;
    while ((term = 1 / (2 * iter + 1)) > quarter_precision) {
        pi -= term;
        iter += 2;
    }
    
    pi *= 4;
    return pi;
}

double calc_exponent_macloren(double precision)
{
    double exponent = 0.0;
    double term = 1.0;
    double iter = 1.0;

    while (term > precision) {
        exponent += term;
        term /= iter; 
        iter += 1;
    }

    return exponent;
}

int main()
{
    double epsilon;
    std::print("Enter the calculation precision (epsilon): "); std::cin >> epsilon;

    std::println("Pi value with {} precision: {}", epsilon, calc_pi_leibniz(epsilon));
    std::println("Exponent value with {} precision: {}", epsilon, calc_exponent_macloren(epsilon));
}