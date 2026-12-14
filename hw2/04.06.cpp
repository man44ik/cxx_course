#include <array>
#include <numbers>

consteval double calc_pi_leibniz(double precision)
{
    const double quarter_precision = precision / 4.0;

    double pi = 0.0;
    double term = 0.0;
    double iter = 0.0;

    while ((term = 1.0 / (2.0 * iter + 1.0)) > quarter_precision)
    {
        pi += term;
        iter += 2.0;
    }

    iter = 1.0;

    while ((term = 1.0 / (2.0 * iter + 1.0)) > quarter_precision)
    {
        pi -= term;
        iter += 2.0;
    }

    return 4.0 * pi;
}

consteval double calc_exponent_macloren(double precision)
{
    double exponent = 0.0;
    double term = 1.0;
    double iter = 1.0;

    while (term > precision)
    {
        exponent += term;
        term /= iter;
        iter += 1.0;
    }

    return exponent;
}

consteval bool close(double x, double y, double tolerance)
{
    return x > y ? x - y < tolerance : y - x < tolerance;
}

int main()
{
    constexpr std::array < double, 3 > epsilons
    {
        1e-2,
        1e-3,
        1e-4
    };

    static_assert(close(calc_pi_leibniz(epsilons[0]), std::numbers::pi, epsilons[0] * 2.0));

    static_assert(close(calc_pi_leibniz(epsilons[1]), std::numbers::pi, epsilons[1] * 2.0));

    static_assert(close(calc_pi_leibniz(epsilons[2]), std::numbers::pi, epsilons[2] * 2.0));

//  -------------------------------------------------------------------------------

    static_assert(close(calc_exponent_macloren(epsilons[0]), std::numbers::e, epsilons[0] * 2.0));

    static_assert(close(calc_exponent_macloren(epsilons[1]), std::numbers::e, epsilons[1] * 2.0));

    static_assert(close(calc_exponent_macloren(epsilons[2]), std::numbers::e, epsilons[2] * 2.0));

    return 0;
}