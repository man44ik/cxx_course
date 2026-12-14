#include <numbers>
#include <cmath>
#include <cassert>
#include <print>

class Circle
{
public:
    Circle(const double radius) : m_radius(radius) {}

    double perimeter() const
    {
        return 2 * std::numbers::pi * m_radius;
    }

    double area() const
    {
        return std::numbers::pi * m_radius * m_radius;
    }
private:
    const double m_radius;
};

class Triangle
{
public:
    Triangle(double side_a, double side_b, double side_c)
    : m_side_a(side_a), m_side_b(side_b), m_side_c(side_c)
    {}

    double perimeter() const
    {
        return m_side_a + m_side_b + m_side_c;
    }

    double area() const
    {
        double hp = perimeter() / 2.0;
        return std::sqrt(hp * (hp - m_side_a) * (hp - m_side_b) * (hp - m_side_c));
    }
private:
    const double m_side_a;
    const double m_side_b;
    const double m_side_c;
};

class Square
{
public:
    Square(double len) : m_len(len) {}

    double perimeter() const
    {
        return 4 * m_len;
    }

    double area() const
    {
        return m_len * m_len;
    }
private:
    const double m_len;
};

int main()
{
    constexpr double epsilon = 1e-9;

    Circle circle_1(1.0);
    assert(std::abs(circle_1.perimeter() - 2.0 * std::numbers::pi) < epsilon);
    assert(std::abs(circle_1.area()     -     std::numbers::pi) < epsilon);

    Circle circle_2(2.0);
    assert(std::abs(circle_2.perimeter() - 4.0 * std::numbers::pi) < epsilon);
    assert(std::abs(circle_2.area()     - 4.0 * std::numbers::pi) < epsilon);

    Circle circle_0(0.0);
    assert(std::abs(circle_0.perimeter()) < epsilon);
    assert(std::abs(circle_0.area()     ) < epsilon);

    Triangle triangle_1(3.0, 4.0, 5.0);
    assert(std::abs(triangle_1.perimeter() - 12.0) < epsilon);
    assert(std::abs(triangle_1.area()     -  6.0) < epsilon);

    Triangle triangle_2(2.0, 2.0, 2.0);
    assert(std::abs(triangle_2.perimeter() - 6.0) < epsilon);
    assert(std::abs(triangle_2.area() - std::sqrt(3.0)) < epsilon);

    Square square_1(2.0);
    assert(std::abs(square_1.perimeter() - 8.0) < epsilon);
    assert(std::abs(square_1.area()     - 4.0) < epsilon);

    Square square_2(0.5);
    assert(std::abs(square_2.perimeter() - 2.0 ) < epsilon);
    assert(std::abs(square_2.area()     - 0.25) < epsilon);

    std::println("All shape tests passed");
}