#include <iostream>
#include <print>
#include <cmath>
#include <cstddef>

constexpr std::size_t N = 1000;

double max_double_in_arr(const double* values, const std::size_t size)
{
    double max_number = values[0];
    for (std::size_t i = 1; i < size; ++i) {
        if (max_number < values[i])
            max_number = values[i];
    }

    return max_number;
}

double min_double_in_arr(const double* values, const std::size_t size)
{
    double min_number = values[0];
    for (std::size_t i = 1; i < size; ++i) {
        if (min_number > values[i])
            min_number = values[i];
    }

    return min_number;
}

double avg_in_arr(const double* values, const std::size_t size)
{
    double sum = 0.0;
    for (std::size_t i = 0; i < size; ++i) {
        sum += values[i];
    }

    return (sum / size);
}

double stddev_in_arr(const double* values, const std::size_t size)
{
    double avg = avg_in_arr(values, size);

    double sum_square = 0.0;
    for (std::size_t i = 0; i < size; ++i) {
        sum_square += (values[i] - avg) * (values[i] - avg);
    }
    sum_square /= size;

    return std::sqrt(sum_square);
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
    double buffer[N];
    for (std::size_t i = 0; i < size; ++i)
        buffer[i] = values[i];

    bubble_sort(buffer, size);

    return buffer[size / 2];
}

int main()
{
    int num_doubles;
    std::println("Enter the number of numbers:"); std::cin >> num_doubles;

    double arr_doubles[N];
    std::println("Enter doubles separated by space:");
    for (int i = 0; i < num_doubles; ++i)
    {
        std::cin >> arr_doubles[i];
    }

    std::println("Max number in list: {}",               max_double_in_arr(arr_doubles, num_doubles));
    std::println("Min number in list: {}",               min_double_in_arr(arr_doubles, num_doubles));
    std::println("Average value of list: {}",            avg_in_arr(       arr_doubles, num_doubles));
    std::println("Median value of list: {}",             median_in_arr(    arr_doubles, num_doubles));
    std::println("Standard deviation value of list: {}", stddev_in_arr(    arr_doubles, num_doubles));
}
