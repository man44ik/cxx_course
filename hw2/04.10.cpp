#include <type_traits>

template <typename T>
struct is_const : std::false_type {};

template <typename T>
struct is_const < T const > : std::true_type {};

namespace detail
{
    template <typename T>
    std::true_type is_class_test(int T::*);

    template <typename>
    std::false_type is_class_test(...);
}

template <typename T>
struct is_class : decltype(detail::is_class_test<T>(nullptr)) {};

template <typename T>
struct add_const
{
    using type = T const;
};

template <typename T>
struct add_const < T & >
{
    using type = T & ;
};

template <typename T>
struct add_const < T && >
{
    using type = T && ;
};

template <typename T>
struct remove_const
{
    using type = T;
};

template <typename T>
struct remove_const < T const >
{
    using type = T;
};

template <bool B, typename T, typename F>
struct conditional
{
    using type = T;
};

template <typename T, typename F>
struct conditional < false, T, F >
{
    using type = F;
};

template <typename T>
inline constexpr bool is_const_v = is_const<T>::value;

template <typename T>
inline constexpr bool is_class_v = is_class<T>::value;

template <typename T>
using add_const_t = typename add_const<T>::type;

template <typename T>
using remove_const_t = typename remove_const<T>::type;

template <bool B, typename T, typename F>
using conditional_t = typename conditional<B, T, F>::type;

//  ------------------------------------------------------------------

static_assert(std::is_same_v < add_const < int > ::type, const int >);

static_assert(std::is_same_v < add_const < const int > ::type, const int >);

static_assert(std::is_same_v < add_const < int * > ::type, int * const >);

static_assert(std::is_same_v < add_const < const int * > ::type, const int * const >);

static_assert(std::is_same_v < add_const < int & > ::type, int & >);

static_assert(std::is_same_v < add_const < int && > ::type, int && >);

//  ------------------------------------------------------------------

static_assert(std::is_same_v < remove_const < const int > ::type, int >);

static_assert(std::is_same_v < remove_const < const volatile int > ::type, volatile int >);

static_assert(std::is_same_v < remove_const < const int * > ::type, const int * >);

static_assert(std::is_same_v < remove_const < int * const > ::type, int * >);

static_assert(std::is_same_v < remove_const < const int & > ::type, const int & >);

//  ------------------------------------------------------------------

static_assert(std::is_same_v < add_const < int[2] > ::type, const int[2] >);

static_assert(std::is_same_v < remove_const < const int[2] > ::type, int[2] >);

//  ------------------------------------------------------------------

static_assert( is_const_v < const int > );
static_assert( is_const_v < const volatile int > );
static_assert( is_const_v < int * const > );

static_assert(!is_const_v < int > );
static_assert(!is_const_v < volatile int > );
static_assert(!is_const_v < const int * > );
static_assert(!is_const_v < const int & > );

//  ------------------------------------------------------------------

class Entity {};

struct Point {};

static_assert( is_class_v < Entity > );
static_assert( is_class_v < const Entity > );
static_assert( is_class_v < Point > );

static_assert(!is_class_v < int > );
static_assert(!is_class_v < int * > );
static_assert(!is_class_v < int & > );
static_assert(!is_class_v < void > );

//  ------------------------------------------------------------------

static_assert(std::is_same_v < conditional_t < true,  int, double >, int    >);
static_assert(std::is_same_v < conditional_t < false, int, double >, double >);

static_assert(std::is_same_v < conditional_t < true, add_const_t < int >, double >, const int >);

static_assert(std::is_same_v < conditional_t < true,  int &, double  >, int &  >);
static_assert(std::is_same_v < conditional_t < false, int &, double & >, double & >);

int main()
{
    return 0;
}