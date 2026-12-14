#include <limits>

template <int N>
struct Fibonacci
{
    static_assert(N >= 3, "N must be greater than or equal to 3");

    static_assert
    (
        Fibonacci<N - 1>::value <=
        std::numeric_limits<int>::max() - Fibonacci<N - 2>::value,
        "Fibonacci overflow"
    );

    static const int value =
        Fibonacci<N - 1>::value + Fibonacci<N - 2>::value;
};

template <>
struct Fibonacci<1>
{
    static const int value = 1;
};

template <>
struct Fibonacci<2>
{
    static const int value = 1;
};

template <int N>
inline constexpr int fibonacci_v = Fibonacci<N>::value;

template <int N>
constexpr int fibonacci_alt_v =
    fibonacci_alt_v<N - 1> + fibonacci_alt_v<N - 2>;

template <>
constexpr int fibonacci_alt_v<1> = 1;

template <>
constexpr int fibonacci_alt_v<2> = 1;

static_assert(fibonacci_v<1> == 1);
static_assert(fibonacci_v<2> == 1);
static_assert(fibonacci_v<3> == 2);
static_assert(fibonacci_v<5> == 5);
static_assert(fibonacci_v<10> == 55);
static_assert(fibonacci_v<20> == 6765);
static_assert(fibonacci_v<46> == 1836311903);

static_assert(fibonacci_alt_v<1> == 1);
static_assert(fibonacci_alt_v<2> == 1);
static_assert(fibonacci_alt_v<3> == 2);
static_assert(fibonacci_alt_v<5> == 5);
static_assert(fibonacci_alt_v<10> == 55);
static_assert(fibonacci_alt_v<20> == 6765);

int main()
{
    return 0;
}