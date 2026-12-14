#include <cmath>
#include <iostream>
#include <print>
#include <utility>
#include <optional>
#include <complex>
#include <format>

const double EPSILON = 1e-5;

// GPT work start
template <class T>
struct std::formatter<std::complex<T>, char> {
    std::formatter<T, char> inner;

    constexpr auto parse(std::format_parse_context& ctx) {
        return inner.parse(ctx);
    }

    auto format(const std::complex<T>& z, std::format_context& ctx) const {
        auto out = inner.format(z.real(), ctx);
        if (z.imag() == T{}) return out;
        out = std::format_to(out, "{:+}", z.imag());
        return std::format_to(out, "i");
    }
};
// GPT work end

auto solve_quad_eq(double coeff_a, double coeff_b, double coeff_c) 
    -> std::pair<std::complex<double>, std::optional<std::complex<double>>>
{
    if (std::abs(coeff_a) < EPSILON) {
        return {-coeff_c / coeff_b, std::nullopt};
    } else {
        double discriminant = coeff_b * coeff_b - 4 * coeff_a * coeff_c;
        if (std::abs(discriminant) < EPSILON) {
            return {-coeff_b / (2 * coeff_a), std::nullopt};
        } else {
            std::complex<double> compl_discr = std::complex<double>(discriminant, 0.0);
            return {
                (-coeff_b - std::sqrt(compl_discr)) / (2 * coeff_a), 
                (-coeff_b + std::sqrt(compl_discr)) / (2 * coeff_a)
            };
        }
    }
}

int main()
{
    double coeff_a, coeff_b, coeff_c;
    std::println(
        "Enter the coefficients a, b, and c "
        "of the quadratic equation (ax^2 + bx + c = 0),"
        " separated by spaces:"
    );
    std::cin >> coeff_a >> coeff_b >> coeff_c;

    auto res = solve_quad_eq(coeff_a, coeff_b, coeff_c);
    if (!res.second) {
        std::println("Result: x = {}", res.first);
    } else {
        std::println("Results: x = {}; {}", res.first, *res.second);
    }
}