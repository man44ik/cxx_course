#pragma once

#include <ostream>

class Rational
{
    friend std::ostream & operator<<(std::ostream & stream, Rational const & rational);
};
