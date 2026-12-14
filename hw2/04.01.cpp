////////////////////////////////////////////////////////////////////////////////////

// chapter : Language Core Basics

////////////////////////////////////////////////////////////////////////////////////

// content : Insertion Sort Algorithm
//
// content : Time Complexity O(N^2)
//
// content : Merge Sort Algorithm
//
// content : Time Complexity O(N*log(N))
//
// content : Hybrid Sort Algorithm
//
// content : Spatial and Temporal Locality
//
// content : Function std::midpoint
//
// content : Function std::inplace_merge

////////////////////////////////////////////////////////////////////////////////////

// support : https://www.cs.usfca.edu/~galles/visualization/ComparisonSort.html

////////////////////////////////////////////////////////////////////////////////////

#include <vector>
#include <cstddef>
#include <utility>
#include <numeric>
#include <iterator>
#include <algorithm>
#include <cassert>
#include <string>

////////////////////////////////////////////////////////////////////////////////////

template <typename T>
void order(std::vector < T > & vector, std::size_t left, std::size_t right)
{
    for (auto i = left + 1; i < right; ++i)
    {
        for (auto j = i; j > left; --j)
        {
            if (vector[j - 1] > vector[j])
            {
                std::swap(vector[j], vector[j - 1]);
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////////

template <typename T>
T median_of_three(T const & a, T const & b, T const & c)
{
    if (a < b)
    {
        if (b < c) return b;
        return (a < c) ? c : a;
    }
    else
    {
        if (a < c) return a;
        return (b < c) ? c : b;
    }
}

////////////////////////////////////////////////////////////////////////////////////

template <typename T>
std::size_t partition(std::vector < T > & vector,
                      std::size_t left,
                      std::size_t right)
{
    auto last = right - 1;

    auto pivot = median_of_three(
        vector[left],
        vector[std::midpoint(left, last)],
        vector[last]
    );

    auto i = static_cast < std::ptrdiff_t > (left) - 1;
    auto j = static_cast < std::ptrdiff_t > (last) + 1;

    while (true)
    {
        do { ++i; } while (vector[i] < pivot);
        do { --j; } while (vector[j] > pivot);

        if (i >= j)
        {
            return static_cast < std::size_t > (j);
        }

        std::swap(vector[i], vector[j]);
    }
}

////////////////////////////////////////////////////////////////////////////////////

template <typename T>
void split(std::vector < T > & vector, std::size_t left, std::size_t right)
{
    if (right - left > 16)
    {
        auto partition_point = partition(vector, left, right);

        split(vector, left,                partition_point + 1);

        split(vector, partition_point + 1, right               );
    }
    else
    {
        order(vector, left,   right );
    }
}

////////////////////////////////////////////////////////////////////////////////////

template <typename T>
void sort(std::vector < T > & vector)
{
    split(vector, 0, std::size(vector));
}

////////////////////////////////////////////////////////////////////////////////////

int main()
{
    auto size = 1uz << 10;

//  ---------------------------------------

    std::vector < int > vector(size, 0);

//  ---------------------------------------

    for (auto i = 0uz; i < size; ++i)
    {
        vector[i] = size - i;
    }

//  ---------------------------------------

    sort(vector);

//  ---------------------------------------

    assert(std::ranges::is_sorted(vector));

//  ---------------------------------------

    std::vector < int > empty;

    sort(empty);

    assert(std::ranges::is_sorted(empty));

//  ---------------------------------------

    std::vector < int > single = { 1 };

    sort(single);

    assert(std::ranges::is_sorted(single));

//  ---------------------------------------

    std::vector < int > duplicates = { 3, 1, 2, 3, 1, 2, 3 };

    sort(duplicates);

    assert(std::ranges::is_sorted(duplicates));

//  ---------------------------------------

    std::vector < double > doubles = { 2.5, 1.5, 3.5, -1.0, 0.0 };

    sort(doubles);

    assert(std::ranges::is_sorted(doubles));

//  ---------------------------------------

    std::vector < std::string > strings = { "bbb", "aaa", "ccc", "aaa" };

    sort(strings);

    assert(std::ranges::is_sorted(strings));
}

////////////////////////////////////////////////////////////////////////////////////