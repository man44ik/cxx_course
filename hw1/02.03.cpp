#include <iostream>
#include <print>

// GNU case ranges are a non-standard extension and produce
// -Wpedantic warnings. Enable explicitly to test the extension:
// g++ -DUSE_NON_STANDARD_CASE_EXTENSION -Wpedantic ...
// #define USE_NON_STANDARD_CASE_EXTENSION

auto ascii_class_name(const char symbol)
{
    #ifdef USE_NON_STANDARD_CASE_EXTENSION
        switch (symbol)
        {
            case 'a' ... 'z': return "lowercase letter"; break;
            case 'A' ... 'Z': return "uppercase letter"; break;
            case '0' ... '9': return "digit"; break;

            case '!':
            case ',':
            case '.':
            case ':':
            case ';':
            case '?': return "punctuation mark"; break;

            default: return "specific symbol"; break;
        }
    #else
        switch (symbol)
        {
            case 'a':
            case 'b':
            case 'c':
            case 'd':
            case 'e':
            case 'f': 
            case 'g':
            case 'h':
            case 'i':
            case 'j':
            case 'k':
            case 'n':
            case 'm':
            case 'l':
            case 'o':
            case 'p':
            case 'q':
            case 'r':
            case 's':
            case 't':
            case 'u':
            case 'v':
            case 'w':
            case 'x':
            case 'y':
            case 'z': return "lowercase letter"; break;
            
            case 'A':
            case 'B':
            case 'C':
            case 'D':
            case 'E':
            case 'F': 
            case 'G':
            case 'H':
            case 'I':
            case 'J':
            case 'K':
            case 'N':
            case 'M':
            case 'L':
            case 'O':
            case 'P':
            case 'Q':
            case 'R':
            case 'S':
            case 'T':
            case 'U':
            case 'V':
            case 'W':
            case 'X':
            case 'Y':
            case 'Z': return "uppercase letter"; break;

            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9': return "digit"; break;

            case '!':
            case ',':
            case '.':
            case ':':
            case ';':
            case '?': return "punctuation mark"; break;

            default: return "specific symbol"; break;
        }
    #endif
}

int main()
{
    char symbol;
    std::print("Enter ASCII symbol: "); std::cin >> symbol;
    std::println("Symbol \'{}\' is {}", symbol, ascii_class_name(symbol));

    // for (char i = 127; i >= 32; --i)
    //     std::println("Symbol \'{}\' is {}", i, ascii_class_name(i));
}