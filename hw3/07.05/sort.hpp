#pragma once

#include <vector>
#include <cstddef>
#include <utility>
#include <numeric>
#include <iterator>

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
void split(std::vector < T > & vector,
           std::size_t left,
           std::size_t right,
           std::size_t threshold)
{
    if (right - left > threshold)
    {
        auto partition_point = partition(vector, left, right);

        split(vector, left,                partition_point + 1, threshold);

        split(vector, partition_point + 1, right,                threshold);
    }
    else
    {
        order(vector, left, right);
    }
}

////////////////////////////////////////////////////////////////////////////////////

template <typename T>
void sort(std::vector < T > & vector, std::size_t threshold = 16)
{
    split(vector, 0, std::size(vector), threshold);
}