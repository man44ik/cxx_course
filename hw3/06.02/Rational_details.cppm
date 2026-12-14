export module rational:details;

import std;

export namespace math
{
    class Rational;

//  ---------------------------------------------------------------------------

    std::istream & operator>>(std::istream & stream, Rational       & rational);
    std::ostream & operator<<(std::ostream & stream, Rational const & rational);
}
