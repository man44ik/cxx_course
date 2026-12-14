#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <algorithm>
#include <cstddef>
#include "sort.hpp"

TEST(SortTest, Standard)
{
    std::vector < int > values{ 2, -1, 3, 0, 1 };

    sort(values);

    EXPECT_TRUE(std::ranges::is_sorted(values));
}

TEST(SortTest, Empty)
{
    std::vector < int > values;

    sort(values);

    EXPECT_TRUE(std::ranges::is_sorted(values));
}

TEST(SortTest, SingleElement)
{
    std::vector < int > values{ 1 };

    sort(values);

    EXPECT_TRUE(std::ranges::is_sorted(values));
}

TEST(SortTest, AlreadySorted)
{
    std::vector < int > values{ 1, 2, 3, 4, 5 };

    sort(values);

    EXPECT_TRUE(std::ranges::is_sorted(values));
}

TEST(SortTest, ReverseSorted)
{
    std::vector < int > values{ 5, 4, 3, 2, 1 };

    sort(values);

    EXPECT_TRUE(std::ranges::is_sorted(values));
}

TEST(SortTest, Duplicates)
{
    std::vector < int > values{ 3, 1, 2, 3, 1, 2, 3 };

    sort(values);

    EXPECT_TRUE(std::ranges::is_sorted(values));
}

TEST(SortTest, Double)
{
    std::vector < double > values{ 2.5, -1.0, 3.5, 0.0, 1.5 };

    auto expected = values;

    std::ranges::sort(expected);
    sort(values);

    EXPECT_EQ(values, expected);
}

TEST(SortTest, String)
{
    std::vector < std::string > values{ "bbb", "aaa", "ccc", "aaa" };

    auto expected = values;

    std::ranges::sort(expected);
    sort(values);

    EXPECT_EQ(values, expected);
}

TEST(SortTest, AllEqualLarge)
{
    std::vector < int > values(64, 42);

    sort(values);

    EXPECT_EQ(values, std::vector < int > (64, 42));
}

TEST(SortTest, Size16)
{
    std::vector < int > values;

    for (auto i = 0uz; i < 16uz; ++i)
    {
        values.push_back(static_cast < int > (16uz - i));
    }

    auto expected = values;

    std::ranges::sort(expected);
    sort(values);

    EXPECT_EQ(values, expected);
}

TEST(SortTest, Size17)
{
    std::vector < int > values;

    for (auto i = 0uz; i < 17uz; ++i)
    {
        values.push_back(static_cast < int > (17uz - i));
    }

    auto expected = values;

    std::ranges::sort(expected);
    sort(values);

    EXPECT_EQ(values, expected);
}

TEST(SortTest, LargeMatchesStandardSort)
{
    std::vector < int > values;

    for (auto i = 0uz; i < 1'000uz; ++i)
    {
        values.push_back(static_cast < int > ((i * 67) % 1'000));
    }

    auto expected = values;

    std::ranges::sort(expected);
    sort(values);

    EXPECT_EQ(values, expected);
}