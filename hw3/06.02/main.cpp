import rational;
import std;
import std.compat;

auto equal(double x, double y, double epsilon = 1e-6)
{
    return std::abs(x - y) < epsilon;
}

void test(bool condition, std::string_view name)
{
    if (!condition)
    {
        std::cerr << "FAILED : " << name << '\n';

        std::exit(1);
    }
}

int main()
{
    using math::Rational;

    Rational x = 1, y(2, 1);

//  ---------------------------------------------------------------------------

    test(equal(static_cast < double > (x), 1), "explicit operator double");

//  ---------------------------------------------------------------------------

    test((x += y) == Rational(+3, 1), "operator+=");

    test((x -= y) == Rational(+1, 1), "operator-=");

    test((x *= y) == Rational(+2, 1), "operator*=");

    test((x /= y) == Rational(+1, 1), "operator/=");

//  ---------------------------------------------------------------------------

    test((x ++  ) == Rational(+1, 1), "postfix operator++");

    test((x --  ) == Rational(+2, 1), "postfix operator--");

    test((  ++ y) == Rational(+3, 1), "prefix operator++");

    test((  -- y) == Rational(+2, 1), "prefix operator--");

//  ---------------------------------------------------------------------------

    test((x +  y) == Rational(+3, 1), "operator+");

    test((x -  y) == Rational(-1, 1), "operator-");

    test((x *  y) == Rational(+2, 1), "operator*");

    test((x /  y) == Rational(+1, 2), "operator/");

//  ---------------------------------------------------------------------------

    test((x += 1) == Rational(+2, 1), "operator+= with int");

    test((x +  1) == Rational(+3, 1), "operator+ with int on the right");

    test((1 +  y) == Rational(+3, 1), "operator+ with int on the left");

    test((1 +  1) == Rational(+2, 1), "operator+ with two ints");

//  ---------------------------------------------------------------------------

    test((x <  y) == 0, "operator<");

    test((x >  y) == 0, "operator>");

    test((x <= y) == 1, "operator<=");

    test((x >= y) == 1, "operator>=");

    test((x == y) == 1, "operator==");

    test((x != y) == 0, "operator!=");

//  ---------------------------------------------------------------------------

    test((x <=> y) == std::strong_ordering::equal, "operator<=> equal");

    test((Rational(1, 2) <=> Rational(1, 3)) == std::strong_ordering::greater,
        "operator<=> greater");

    test((Rational(1, 3) <=> Rational(1, 2)) == std::strong_ordering::less,
        "operator<=> less");

//  ---------------------------------------------------------------------------

    test(Rational(2, 4) == Rational(1, 2), "normalization");

    test(Rational(-2, -4) == Rational(1, 2), "two negative signs");

    test(Rational(2, -4) == Rational(-1, 2), "negative denominator");

    test(Rational(3, -6) == Rational(-1, 2), "negative denominator and reduction");

    test(Rational(0, 5) == Rational(0, 1), "zero numerator");

//  ---------------------------------------------------------------------------

    std::stringstream stream_1("1/2");

    std::stringstream stream_2;

    stream_1 >> x;

    stream_2 << x;

    test(stream_2.str() == stream_1.str(), "stream input and output");
}
