//////////////////////////////////////////////////////////////////

// chapter : Generic Programming

//////////////////////////////////////////////////////////////////

// content : Tuples
//
// content : Dependent Nested Templates
//
// content : Disambiguation Specifier template

//////////////////////////////////////////////////////////////////

#include <cstddef>
#include <utility>
#include <type_traits>

//////////////////////////////////////////////////////////////////

template <typename... Ts>
class Tuple
{
public:
    constexpr std::size_t size() const
    {
        return sizeof...(Ts);
    }
};

//////////////////////////////////////////////////////////////////

template <typename T, typename... Ts>
class Tuple < T, Ts... >
{
public :

    constexpr Tuple(T && x, Ts && ... xs)
    :
        m_head(std::forward < T  > (x )   ),

        m_tail(std::forward < Ts > (xs)...)
    {}

//  ------------------------------------------------

    template <std::size_t I> constexpr auto get() const
    {
        if constexpr (I > 0)
        {
            return m_tail.template get < I - 1 > ();
        }
        else
        {
            return m_head;
        }
    }

//  ------------------------------------------------

    constexpr std::size_t size() const
    {
        return 1 + sizeof...(Ts);
    }

private :

    T m_head;

    Tuple < Ts... > m_tail;
};

//////////////////////////////////////////////////////////////////

constexpr Tuple < int, double > tuple(1, 2.0);

static_assert(tuple.get<0>() == 1);
static_assert(tuple.get<1>() == 2.0);

static_assert(tuple.size() == 2);

static_assert(std::is_same_v < decltype(tuple.get<0>()), int >);
static_assert(std::is_same_v < decltype(tuple.get<1>()), double >);

//  ----------------------------------------------------------

constexpr Tuple < int, double, int > tuple_3(1, 2.0, 3);

static_assert(tuple_3.get<0>() == 1);
static_assert(tuple_3.get<1>() == 2.0);
static_assert(tuple_3.get<2>() == 3);

static_assert(tuple_3.size() == 3);

//  ----------------------------------------------------------

constexpr Tuple <> empty{};

static_assert(empty.size() == 0);

int main()
{
    return 0;
}

//////////////////////////////////////////////////////////////////