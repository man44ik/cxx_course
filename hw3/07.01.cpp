#include <optional>
#include <variant>
#include <utility>
#include <cmath>
#include <cassert>
#include <iostream>
#include <print>

using Root = double;
using Two_roots = std::pair<double, double>;
using Roots = std::variant<Root, Two_roots, std::monostate>;
using Result = std::optional<Roots>;

constexpr double EPSILON = 1e-5;

auto solve(double a, double b, double c) -> Result
{
    if (std::abs(a) < EPSILON)
    {
        if (std::abs(b) < EPSILON)
        {
            if (std::abs(c) < EPSILON)
            {
                return Roots{ std::monostate{} };
            }

            return std::nullopt;
        }

        return Roots{ -c / b };
    }

    double discriminant = b * b - 4.0 * a * c;

    if (std::abs(discriminant) < EPSILON)
    {
        return Roots{ -b / (2.0 * a) };
    }

    if (discriminant < 0.0)
    {
        return std::nullopt;
    }

    double root = std::sqrt(discriminant);

    return Roots
    {
        Two_roots
        {
            (-b - root) / (2.0 * a),
            (-b + root) / (2.0 * a)
        }
    };
}

auto equal(double x, double y, double epsilon = 1e-9)
{
    return std::abs(x - y) < epsilon;
}

void test()
{
    // Two real roots
    auto two_roots = solve(1.0, -3.0, 2.0);

    assert(two_roots.has_value());

    auto pair_1 = std::get_if<Two_roots>(&*two_roots);

    assert(pair_1 != nullptr);
    assert(equal(pair_1->first,  1.0));
    assert(equal(pair_1->second, 2.0));

    // Two real roots: x^2 - 1 = 0
    auto two_roots_2 = solve(1.0, 0.0, -1.0);

    assert(two_roots_2.has_value());

    auto pair_2 = std::get_if<Two_roots>(&*two_roots_2);

    assert(pair_2 != nullptr);
    assert(equal(pair_2->first,  -1.0));
    assert(equal(pair_2->second,  1.0));

    // One root: linear equation 2x - 4 = 0
    auto linear = solve(0.0, 2.0, -4.0);

    assert(linear.has_value());

    auto root_1 = std::get_if<double>(&*linear);

    assert(root_1 != nullptr);
    assert(equal(*root_1, 2.0));

    // One root: x^2 + 2x + 1 = 0
    auto double_root = solve(1.0, 2.0, 1.0);

    assert(double_root.has_value());

    auto root_2 = std::get_if<double>(&*double_root);

    assert(root_2 != nullptr);
    assert(equal(*root_2, -1.0));

    // One root: x^2 = 0
    auto zero_root = solve(1.0, 0.0, 0.0);

    assert(zero_root.has_value());

    auto root_3 = std::get_if<double>(&*zero_root);

    assert(root_3 != nullptr);
    assert(equal(*root_3, 0.0));

    // Near-zero a is treated as linear
    auto near_linear = solve(1e-12, 2.0, -4.0);

    assert(near_linear.has_value());

    auto root_4 = std::get_if<double>(&*near_linear);

    assert(root_4 != nullptr);
    assert(equal(*root_4, 2.0));

    // No real roots
    assert(!solve(1.0, 0.0, 1.0).has_value());

    // Equation 0 = 1: no roots
    assert(!solve(0.0, 0.0, 1.0).has_value());

    // Equation 0 = 0: infinitely many roots
    auto infinite = solve(0.0, 0.0, 0.0);

    assert(infinite.has_value());
    assert(std::holds_alternative<std::monostate>(*infinite));
}

int main()
{
    test();

    double coeff_a = 0.0;
    double coeff_b = 0.0;
    double coeff_c = 0.0;

    std::println(
        "Enter the coefficients a, b, and c "
        "of the quadratic equation (ax^2 + bx + c = 0),"
        " separated by spaces:"
    );

    if (!(std::cin >> coeff_a >> coeff_b >> coeff_c))
    {
        std::println("Input error");
        return 1;
    }

    auto result = solve(coeff_a, coeff_b, coeff_c);

    if (!result)
    {
        std::println("No real roots");
        return 0;
    }

    auto const & roots = *result;

    if (auto root = std::get_if<double>(&roots))
    {
        std::println("One root: x = {}", *root);
    }
    else if (auto roots_pair = std::get_if<Two_roots>(&roots))
    {
        std::println("Two roots: x1 = {}, x2 = {}", roots_pair->first, roots_pair->second);
    }
    else
    {
        std::println("Infinitely many roots");
    }

    return 0;
}
