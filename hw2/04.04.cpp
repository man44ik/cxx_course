#include <utility>
#include <vector>
#include <string>
#include <cassert>
#include <print>

template <typename Container>
void handle(Container & container, int value)
{
    container.push_back(value);
}

template <typename Container, typename T>
void handle(Container &, T const &)
{
}

template <typename Container, typename... Ts>
void insert(Container & container, Ts && ... values)
{
    (handle(container, std::forward < Ts > (values)), ...);
}

int main()
{
    std::vector < int > values;

    insert(values, 1, 2.5, 3, std::string("ignored"), 4);

    assert((values == std::vector < int > { 1, 3, 4 }));

//  -------------------------------------------------------------------------------

    insert(values, 'a', static_cast < short > (2), 7uL);

    assert((values == std::vector < int > { 1, 3, 4 }));

//  -------------------------------------------------------------------------------

    const int constant = 5;

    int variable = 6;

    insert(values, constant, variable, 7);

    assert((values == std::vector < int > { 1, 3, 4, 5, 6, 7 }));

//  -------------------------------------------------------------------------------

    insert(values);

    assert((values == std::vector < int > { 1, 3, 4, 5, 6, 7 }));

//  -------------------------------------------------------------------------------

    std::vector < int > only_ignored;

    insert(only_ignored, 1.5, 2.5, std::string("text"), false);

    assert(only_ignored.empty());

    std::println("All handle tests passed");
}