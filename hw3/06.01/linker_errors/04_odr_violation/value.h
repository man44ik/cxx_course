#pragma once

#ifdef USE_ALT

inline int value()
{
    return 2;
}

#else

inline int value()
{
    return 1;
}

#endif
