#include "Rational.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <format>
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <random>
#include <ranges>
#include <regex>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#include <cassert>
#include <sstream>

auto equal(double x, double y, double epsilon = 1e-6)
{
    return std::abs(x - y) < epsilon;
}

int main()
{
    Rational x = 1, y(2, 1);

//  -------------------------------------------------------------------------------

//  std::vector < int > vector_1 = 5; // error

    std::vector < int > vector_2(5);

    std::vector < int > vector_3 = { 1, 2, 3, 4, 5 };

//  -------------------------------------------------------------------------------

    assert(equal(static_cast < double > (x), 1));

//  -------------------------------------------------------------------------------

//  assert(x.operator+=(y) == Rational(3, 1)); // bad

//  -------------------------------------------------------------------------------

    assert((x += y) == Rational(+3, 1));

    assert((x -= y) == Rational(+1, 1));

    assert((x *= y) == Rational(+2, 1));

    assert((x /= y) == Rational(+1, 1));

//  -------------------------------------------------------------------------------

    assert((x ++  ) == Rational(+1, 1)); // support : https://compiler-explorer.com

    assert((x --  ) == Rational(+2, 1));

    assert((  ++ y) == Rational(+3, 1)); // support : https://compiler-explorer.com

    assert((  -- y) == Rational(+2, 1));

//  -------------------------------------------------------------------------------

//  x++++; // error

//  -------------------------------------------------------------------------------

    [[maybe_unused]] auto z = 0;

//  -------------------------------------------------------------------------------

//  z++++; // error

//  -------------------------------------------------------------------------------

//  assert(operator+(x, y) == Rational(3, 1)); // bad

//  -------------------------------------------------------------------------------

    assert((x +  y) == Rational(+3, 1));

    assert((x -  y) == Rational(-1, 1));

    assert((x *  y) == Rational(+2, 1));

    assert((x /  y) == Rational(+1, 2));

//  -------------------------------------------------------------------------------

    assert((x += 1) == Rational(+2, 1));

//  assert((1 += x) == Rational(+3, 1)); // error

    assert((x +  1) == Rational(+3, 1));

    assert((1 +  y) == Rational(+3, 1));

    assert((1 +  1) == Rational(+2, 1));

//  -------------------------------------------------------------------------------

    assert((x <  y) == 0);

    assert((x >  y) == 0);

    assert((x <= y) == 1);

    assert((x >= y) == 1);

    assert((x == y) == 1);

    assert((x != y) == 0);

//  -------------------------------------------------------------------------------

    assert((x <=> y) == std::strong_ordering::equal);

    assert((Rational(1, 2) <=> Rational(1, 3)) == std::strong_ordering::greater);

    assert((Rational(1, 3) <=> Rational(1, 2)) == std::strong_ordering::less);

//  -------------------------------------------------------------------------------

    std::stringstream stream_1("1/2");

    std::stringstream stream_2;

//  -------------------------------------------------------------------------------

    stream_1 >> x;

    stream_2 << x;

//  -------------------------------------------------------------------------------

    assert(stream_2.str() == stream_1.str());
}


///////////////////////////////////////////////////////////////////////////////////////////////
