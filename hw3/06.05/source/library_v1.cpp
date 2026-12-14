#include <print>

namespace library
{
    extern "C" [[gnu::visibility("default")]] void test()
    {
        std::print("library version 1: test\n");
    }
}

