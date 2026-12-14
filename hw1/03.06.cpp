#include <numbers>
#include <cmath>
#include <cassert>
#include <print>
#include <type_traits>
#include <vector>

class Shape
{
public:
    virtual ~Shape() = default;

    virtual double perimeter() const = 0;
    virtual double area() const = 0;
};

class Circle final : public Shape
{
public:
    Circle(const double radius) : m_radius(radius) {}

    double perimeter() const override
    {
        return 2 * std::numbers::pi * m_radius;
    }

    double area() const override
    {
        return std::numbers::pi * m_radius * m_radius;
    }
private:
    const double m_radius;
};

class Polygon : public Shape {};

class Triangle : public Polygon
{
public:
    Triangle(double side_a, double side_b, double side_c)
    : m_side_a(side_a), m_side_b(side_b), m_side_c(side_c)
    {}

    double perimeter() const override
    {
        return m_side_a + m_side_b + m_side_c;
    }

    double area() const override
    {
        double hp = perimeter() / 2.0;
        return std::sqrt(hp * (hp - m_side_a) * (hp - m_side_b) * (hp - m_side_c));
    }
private:
    const double m_side_a;
    const double m_side_b;
    const double m_side_c;
};

class Rectangle : public Polygon
{
public:
    Rectangle(double len_a, double len_b) 
    : m_len_a(len_a), m_len_b(len_b)
    {}
    
    double perimeter() const override final
    {
        return 2 * (m_len_a + m_len_b);
    }

    double area() const override final
    {
        return m_len_a * m_len_b;
    }

private:
    double m_len_a;
    double m_len_b;
};

class Square final : public Rectangle
{
public:
    Square(double len) : Rectangle(len, len) {}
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

    Rectangle rectangle_1(2.0, 3.0);
    assert(std::abs(rectangle_1.perimeter() - 10.0) < epsilon);
    assert(std::abs(rectangle_1.area()      -  6.0) < epsilon);

    Rectangle rectangle_2(0.5, 4.0);
    assert(std::abs(rectangle_2.perimeter() - 9.0) < epsilon);
    assert(std::abs(rectangle_2.area()      - 2.0) < epsilon);

    static_assert(std::is_abstract_v<Shape>);
    static_assert(std::is_abstract_v<Polygon>);

    static_assert(std::is_final_v<Circle>);
    static_assert(std::is_final_v<Square>);
    static_assert(!std::is_final_v<Rectangle>);

    static_assert(std::is_base_of_v<Shape, Circle>);
    static_assert(std::is_base_of_v<Shape, Polygon>);
    static_assert(std::is_base_of_v<Polygon, Triangle>);
    static_assert(std::is_base_of_v<Polygon, Rectangle>);
    static_assert(std::is_base_of_v<Rectangle, Square>);

    std::vector<Shape*> shapes;

    shapes.push_back(new Circle(1.0));
    shapes.push_back(new Triangle(3.0, 4.0, 5.0));
    shapes.push_back(new Square(2.0));

    assert(shapes.size() == 3);

    assert(std::abs(shapes[0]->perimeter() - 2.0 * std::numbers::pi) < epsilon);
    assert(std::abs(shapes[0]->area()      -     std::numbers::pi) < epsilon);

    assert(std::abs(shapes[1]->perimeter() - 12.0) < epsilon);
    assert(std::abs(shapes[1]->area()      -  6.0) < epsilon);

    assert(std::abs(shapes[2]->perimeter() - 8.0) < epsilon);
    assert(std::abs(shapes[2]->area()      - 4.0) < epsilon);

    for (auto shape : shapes)
    {
        std::println("perimeter = {}, area = {}",
            shape->perimeter(), shape->area());
    }

    for (auto shape : shapes)
    {
        delete shape;
    }

    std::println("All shape tests passed");
}