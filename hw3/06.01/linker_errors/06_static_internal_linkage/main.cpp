#include "counter.h"

#include <iostream>

int increment_a();

int increment_b();

int main()
{
    std::cout << increment_a() << ' ' << increment_b() << ' ' << ++counter << '\n';
}
