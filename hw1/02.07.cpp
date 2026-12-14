#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <print>

double max_double_in_arr(const double* values, const std::size_t size)
{
    assert(size > 0);

    double max_number = values[0];
    for (std::size_t i = 1; i < size; ++i)
    {
        if (max_number < values[i])
            max_number = values[i];
    }

    return max_number;
}

double min_double_in_arr(const double* values, const std::size_t size)
{
    assert(size > 0);

    double min_number = values[0];
    for (std::size_t i = 1; i < size; ++i)
    {
        if (min_number > values[i])
            min_number = values[i];
    }

    return min_number;
}

double avg_in_arr(const double* values, const std::size_t size)
{
    assert(size > 0);

    double sum = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
        sum += values[i];
    }

    return sum / static_cast<double>(size);
}

double stddev_in_arr(const double* values, const std::size_t size)
{
    assert(size > 0);

    double avg = avg_in_arr(values, size);

    double sum_square = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
        sum_square += (values[i] - avg) * (values[i] - avg);
    }
    return std::sqrt(sum_square / static_cast<double>(size));
}

void double_swap(double* a, double* b)
{
    double tmp = *a;
    *a = *b;
    *b = tmp;
}

void bubble_sort(double* values, const std::size_t size)
{
    if (size < 2) return;

    for (std::size_t i = size - 1; i > 0; --i)
        for (std::size_t k = 0; k < i; ++k)
            if (values[k] > values[k+1])
                double_swap(&values[k], &values[k+1]);
}

double median_in_arr(const double* values, const std::size_t size)
{
    assert(size > 0);

    double* buffer = new double[size];
    for (std::size_t i = 0; i < size; ++i)
        buffer[i] = values[i];

    bubble_sort(buffer, size);

    double res = 0.0;
    if (size % 2 == 0)
        res = (buffer[size / 2 - 1] + buffer[size / 2]) / 2.0;
    else
        res = buffer[size / 2];

    delete[] buffer;
    return res;
}

struct array
{
    double* array;
    std::size_t capacity;
    std::size_t size;
};

void init_array(array& arr)
{
    constexpr std::size_t initial_capacity = 1;

    arr.array = new double[initial_capacity];
    arr.capacity = initial_capacity;
    arr.size = 0;
}

void free_array(array& arr)
{
    delete[] arr.array;

    arr.array = nullptr;
    arr.capacity = 0;
    arr.size = 0;
}

void resize_array(array& arr, const std::size_t new_capacity)
{
    assert(new_capacity >= arr.size);

    double* temp = new double[new_capacity];
    for (std::size_t i = 0; i < arr.size; ++i)
        temp[i] = arr.array[i];

    delete[] arr.array;

    arr.array = temp;
    arr.capacity = new_capacity;
}

void add_number_array(array& arr, const double value)
{
    if (arr.size >= arr.capacity)
    {
        constexpr std::size_t growth_factor = 2;

        resize_array(arr, arr.capacity * growth_factor);
    }

    arr.array[arr.size] = value;
    ++arr.size;
}

void test()
{
    constexpr std::size_t initial_capacity = 1;
    constexpr std::size_t final_capacity = 8;
    constexpr std::size_t count = 5;

    array arr;

    init_array(arr);

    assert(arr.size == 0 && arr.capacity == initial_capacity);

    for (std::size_t i = 0; i < count; ++i)
    {
        add_number_array(arr, static_cast<double>(i + 1));
    }

    assert(arr.size == count && arr.capacity == final_capacity);

    for (std::size_t i = 0; i < count; ++i)
    {
        assert(arr.array[i] == static_cast<double>(i + 1));
    }

    assert(max_double_in_arr(arr.array, arr.size) == 5.0);
    assert(min_double_in_arr(arr.array, arr.size) == 1.0);
    assert(avg_in_arr(arr.array, arr.size) == 3.0);

    free_array(arr);

    assert(arr.array == nullptr && arr.size == 0 && arr.capacity == 0);

    const double odd[]{ 1.0, 2.0, 3.0 };
    const double even[]{ 1.0, 2.0, 3.0, 4.0 };
    const double unordered[]{ 4.0, 1.0, 3.0, 2.0 };

    assert(median_in_arr(odd, std::size(odd)) == 2.0);
    assert(median_in_arr(even, std::size(even)) == 2.5);
    assert(median_in_arr(unordered, std::size(unordered)) == 2.5);

    assert(max_double_in_arr(even, std::size(even)) == 4.0);
    assert(min_double_in_arr(even, std::size(even)) == 1.0);
    assert(avg_in_arr(even, std::size(even)) == 2.5);

    constexpr double epsilon = 1e-9;

    assert(std::abs(stddev_in_arr(even, std::size(even)) - std::sqrt(1.25)) < epsilon);
}

int main()
{
    test();

    array arr;

    init_array(arr);

    std::println("Enter doubles separated by space (Ctrl+D to finish):");

    double value = 0.0;

    while (std::cin >> value)
    {
        add_number_array(arr, value);
    }

    if (arr.size == 0)
    {
        std::println("No numbers");

        free_array(arr);

        return 0;
    }

    std::println("Max number in list: {}",               max_double_in_arr(arr.array, arr.size));
    std::println("Min number in list: {}",               min_double_in_arr(arr.array, arr.size));
    std::println("Average value of list: {}",            avg_in_arr(       arr.array, arr.size));
    std::println("Median value of list: {}",             median_in_arr(    arr.array, arr.size));
    std::println("Standard deviation value of list: {}", stddev_in_arr(    arr.array, arr.size));

    free_array(arr);

    return 0;
}
