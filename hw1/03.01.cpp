#include <algorithm>
#include <vector>
#include <cstddef>
#include <cassert>
#include <print>

struct Rectangle 
{
    int left_upper_x, left_upper_y;
    int right_lower_x, right_lower_y;
};

bool rectangle_is_correct(const Rectangle& rect)
{
    return (rect.right_lower_x > rect.left_upper_x) && (rect.right_lower_y > rect.left_upper_y);
}

int rectangle_area(const Rectangle& rect)
{
    if (rectangle_is_correct(rect))
        return (rect.right_lower_x - rect.left_upper_x) * (rect.right_lower_y - rect.left_upper_y);
    else
        return 0;
}

Rectangle rectangle_2_intersection(const Rectangle& rect_1, const Rectangle& rect_2)
{
    Rectangle res = {
        .left_upper_x  = std::max(rect_1.left_upper_x,  rect_2.left_upper_x),
        .left_upper_y  = std::max(rect_1.left_upper_y,  rect_2.left_upper_y),
        .right_lower_x = std::min(rect_1.right_lower_x, rect_2.right_lower_x),
        .right_lower_y = std::min(rect_1.right_lower_y, rect_2.right_lower_y)
    };

    return res;
}

Rectangle rectangle_intersection(const std::vector<Rectangle>& rect_vec)
{
    Rectangle temp = rect_vec.front();
    for (std::size_t i = 1; i < rect_vec.size(); ++i)
        temp = rectangle_2_intersection(temp, rect_vec[i]);

    return temp;
}

int rectangle_intersection_area(const std::vector<Rectangle>& rect_vec)
{
    return rectangle_area(rectangle_intersection(rect_vec));
}

Rectangle rectangle_2_enclosing(const Rectangle& rect_1, const Rectangle& rect_2)
{
    Rectangle res = {
        .left_upper_x  = std::min(rect_1.left_upper_x,  rect_2.left_upper_x),
        .left_upper_y  = std::min(rect_1.left_upper_y,  rect_2.left_upper_y),
        .right_lower_x = std::max(rect_1.right_lower_x, rect_2.right_lower_x),
        .right_lower_y = std::max(rect_1.right_lower_y, rect_2.right_lower_y)
    };

    return res;
}

Rectangle rectangle_enclosing(const std::vector<Rectangle>& rect_vec)
{
    Rectangle temp = rect_vec.front();
    for (std::size_t i = 1; i < rect_vec.size(); ++i)
        temp = rectangle_2_enclosing(temp, rect_vec[i]);

    return temp;
}

int main()
{
    const Rectangle a{ 0, 0, 4, 4 };
    const Rectangle b{ 2, 2, 6, 6 };

    // Частичное пересечение
    const auto i1 = rectangle_2_intersection(a, b);
    assert(rectangle_is_correct(i1));
    assert(i1.left_upper_x  == 2);
    assert(i1.left_upper_y  == 2);
    assert(i1.right_lower_x == 4);
    assert(i1.right_lower_y == 4);
    assert(rectangle_area(i1) == 4);

    // Один прямоугольник внутри другого
    const Rectangle outer{ 0, 0, 10, 10 };
    const Rectangle inner{ 2, 3, 5, 7 };

    const auto i2 = rectangle_2_intersection(outer, inner);
    assert(rectangle_is_correct(i2));
    assert(i2.left_upper_x  == 2);
    assert(i2.left_upper_y  == 3);
    assert(i2.right_lower_x == 5);
    assert(i2.right_lower_y == 7);
    assert(rectangle_area(i2) == 12);

    // Касание в углу: пересечение вырожденное
    const Rectangle touching{ 4, 4, 8, 8 };
    const auto i3 = rectangle_2_intersection(a, touching);
    assert(!rectangle_is_correct(i3));
    assert(rectangle_area(i3) == 0);

    // Касание стороной
    const Rectangle touching_side{ 4, 0, 8, 4 };
    const auto i4 = rectangle_2_intersection(a, touching_side);
    assert(!rectangle_is_correct(i4));
    assert(rectangle_area(i4) == 0);

    // Непересекающиеся прямоугольники
    const Rectangle disjoint{ 10, 10, 12, 12 };
    const auto i5 = rectangle_2_intersection(a, disjoint);
    assert(!rectangle_is_correct(i5));
    assert(rectangle_area(i5) == 0);

    // Совпадающие прямоугольники
    const auto i6 = rectangle_2_intersection(a, a);
    assert(rectangle_is_correct(i6));
    assert(i6.left_upper_x  == 0);
    assert(i6.left_upper_y  == 0);
    assert(i6.right_lower_x == 4);
    assert(i6.right_lower_y == 4);
    assert(rectangle_area(i6) == 16);

    // Отрицательные координаты
    const Rectangle negative_1{ -5, -4, 3, 2 };
    const Rectangle negative_2{ -2, -1, 10, 10 };

    const auto i7 = rectangle_2_intersection(negative_1, negative_2);
    assert(rectangle_is_correct(i7));
    assert(i7.left_upper_x  == -2);
    assert(i7.left_upper_y  == -1);
    assert(i7.right_lower_x == 3);
    assert(i7.right_lower_y == 2);
    assert(rectangle_area(i7) == 15);

    // Пересечение нескольких прямоугольников
    const std::vector<Rectangle> nested
    {
        { 0, 0, 10, 10 },
        { 2, 2,  8,  8 },
        { 4, 4,  6,  6 }
    };

    const auto i8 = rectangle_intersection(nested);
    assert(rectangle_is_correct(i8));
    assert(i8.left_upper_x  == 4);
    assert(i8.left_upper_y  == 4);
    assert(i8.right_lower_x == 6);
    assert(i8.right_lower_y == 6);
    assert(rectangle_area(i8) == 4);

    // Порядок аргументов не должен влиять на результат
    const std::vector<Rectangle> reordered
    {
        { 4, 4,  6,  6 },
        { 0, 0, 10, 10 },
        { 2, 2,  8,  8 }
    };

    const auto i9 = rectangle_intersection(reordered);
    assert(i9.left_upper_x  == i8.left_upper_x);
    assert(i9.left_upper_y  == i8.left_upper_y);
    assert(i9.right_lower_x == i8.right_lower_x);
    assert(i9.right_lower_y == i8.right_lower_y);
    assert(rectangle_area(i9) == 4);

    // Один прямоугольник в контейнере
    const std::vector<Rectangle> single{ a };
    const auto i10 = rectangle_intersection(single);
    assert(rectangle_area(i10) == 16);

    // Общего пересечения нет
    const std::vector<Rectangle> no_common
    {
        { 0, 0, 2, 2 },
        { 10, 10, 12, 12 }
    };

    const auto i11 = rectangle_intersection(no_common);
    assert(!rectangle_is_correct(i11));
    assert(rectangle_area(i11) == 0);

    // Пустое пересечение не «оживает» от третьего прямоугольника
    const std::vector<Rectangle> no_common_then_big
    {
        { 0, 0, 2, 2 },
        { 10, 10, 12, 12 },
        { -100, -100, 100, 100 }
    };

    const auto i12 = rectangle_intersection(no_common_then_big);
    assert(!rectangle_is_correct(i12));
    assert(rectangle_area(i12) == 0);

    // Проверка корректности прямоугольника
    assert(rectangle_is_correct(a));
    assert(!rectangle_is_correct(Rectangle{ 4, 4, 0, 0 }));
    assert(!rectangle_is_correct(Rectangle{ 0, 0, 0, 4 }));
    assert(rectangle_area(Rectangle{ 4, 4, 0, 0 }) == 0);

    // Площадь пересечения нескольких прямоугольников
    assert(rectangle_intersection_area(single) == 16);
    assert(rectangle_intersection_area(nested) == 4);
    assert(rectangle_intersection_area(no_common) == 0);

    // Ограничивающий прямоугольник для двух
    const auto e1 = rectangle_2_enclosing(a, b);
    assert(e1.left_upper_x  == 0);
    assert(e1.left_upper_y  == 0);
    assert(e1.right_lower_x == 6);
    assert(e1.right_lower_y == 6);
    assert(rectangle_area(e1) == 36);

    const auto e2 = rectangle_2_enclosing(outer, inner);
    assert(e2.left_upper_x  == 0);
    assert(e2.left_upper_y  == 0);
    assert(e2.right_lower_x == 10);
    assert(e2.right_lower_y == 10);
    assert(rectangle_area(e2) == 100);

    const auto e3 = rectangle_2_enclosing(negative_1, negative_2);
    assert(e3.left_upper_x  == -5);
    assert(e3.left_upper_y  == -4);
    assert(e3.right_lower_x == 10);
    assert(e3.right_lower_y == 10);
    assert(rectangle_area(e3) == 210);

    const auto e4 = rectangle_2_enclosing(a, disjoint);
    assert(e4.left_upper_x  == 0);
    assert(e4.left_upper_y  == 0);
    assert(e4.right_lower_x == 12);
    assert(e4.right_lower_y == 12);
    assert(rectangle_area(e4) == 144);

    // Ограничивающий прямоугольник для нескольких
    const auto e5 = rectangle_enclosing(nested);
    assert(e5.left_upper_x  == 0);
    assert(e5.left_upper_y  == 0);
    assert(e5.right_lower_x == 10);
    assert(e5.right_lower_y == 10);
    assert(rectangle_area(e5) == 100);

    const auto e6 = rectangle_enclosing(reordered);
    assert(e6.left_upper_x  == e5.left_upper_x);
    assert(e6.left_upper_y  == e5.left_upper_y);
    assert(e6.right_lower_x == e5.right_lower_x);
    assert(e6.right_lower_y == e5.right_lower_y);
    assert(rectangle_area(e6) == 100);

    const auto e7 = rectangle_enclosing(single);
    assert(e7.left_upper_x  == 0);
    assert(e7.left_upper_y  == 0);
    assert(e7.right_lower_x == 4);
    assert(e7.right_lower_y == 4);
    assert(rectangle_area(e7) == 16);

    const auto e8 = rectangle_enclosing(no_common);
    assert(e8.left_upper_x  == 0);
    assert(e8.left_upper_y  == 0);
    assert(e8.right_lower_x == 12);
    assert(e8.right_lower_y == 12);
    assert(rectangle_area(e8) == 144);

    const std::vector<Rectangle> mixed{ negative_1, negative_2, outer };

    const auto e9 = rectangle_enclosing(mixed);
    assert(e9.left_upper_x  == -5);
    assert(e9.left_upper_y  == -4);
    assert(e9.right_lower_x == 10);
    assert(e9.right_lower_y == 10);
    assert(rectangle_area(e9) == 210);

    std::println("All tests passed");
}