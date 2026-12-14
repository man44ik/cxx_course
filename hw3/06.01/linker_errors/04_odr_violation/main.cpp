#include "value.h"

#include <iostream>

int value_from_a();

int main()
{
    std::cout << value_from_a() << ' ' << value() << '\n';

    return value_from_a() == value() ? 0 : 1;
}
