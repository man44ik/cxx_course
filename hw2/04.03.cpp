#include <algorithm>
#include <cmath>
#include <cassert>
#include <print>

double max_v(double x)
{
    return x;
}

template <typename... Ts>
double max_v(double x, Ts... xs)
{
    return std::max(x, max_v(xs...));
}

double min_v(double x)
{
    return x;
}

template <typename... Ts>
double min_v(double x, Ts... xs)
{
    return std::min(x, min_v(xs...));
}

template <typename... Ts>
double sum_v(Ts... xs)
{
    return (0.0 + ... + xs);
}

template <typename... Ts>
double average_v(Ts... xs)
{
    static_assert(sizeof...(xs) > 0);

    return sum_v(xs...) / static_cast<double>(sizeof...(xs));
}

bool equal(double x, double y, double epsilon = 1e-9)
{
    return std::abs(x - y) < epsilon;
}

int main()
{
    assert(equal(max_v(1.0), 1.0));
    assert(equal(max_v(1.0, 2.0, 3.0), 3.0));
    assert(equal(max_v(3.0, 1.0, 2.0), 3.0));
    assert(equal(max_v(-1.0, -2.0, -3.0), -1.0));
    assert(equal(max_v(2.0, 2.0, 2.0), 2.0));

    assert(equal(min_v(1.0), 1.0));
    assert(equal(min_v(1.0, 2.0, 3.0), 1.0));
    assert(equal(min_v(3.0, 1.0, 2.0), 1.0));
    assert(equal(min_v(-1.0, -2.0, -3.0), -3.0));
    assert(equal(min_v(2.0, 2.0, 2.0), 2.0));

    assert(equal(sum_v(1.0), 1.0));
    assert(equal(sum_v(1.0, 2.0, 3.0), 6.0));
    assert(equal(sum_v(0.5, 0.25, 0.75), 1.5));
    assert(equal(sum_v(-1.0, 1.0), 0.0));

    assert(equal(average_v(1.0), 1.0));
    assert(equal(average_v(1.0, 2.0, 3.0), 2.0));
    assert(equal(average_v(1.0, 2.0, 3.0, 4.0), 2.5));
    assert(equal(average_v(-1.0, 1.0), 0.0));

    std::println("All variadic tests passed");
}
