#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <print>
#include <vector>

std::size_t calc_collatz_seq_len(unsigned long long int start_num)
{
    constexpr std::size_t cache_size = 100000;
    static std::vector<std::size_t> cache(cache_size, 0);

    assert(start_num > 0 && start_num < cache.size());
    std::vector<unsigned long long int> path;
    auto value = start_num;
    std::size_t length = 1;

    while (value != 1) {
        assert(value < cache.size());

        if (cache[value] != 0) {
            length += cache[value] - 1;
            break;
        }

        if (value % 2 == 0) {
            value /= 2;
        } else {
            value = 3 * value + 1;
        }

        path.push_back(value);
        ++length;
    }

    cache[start_num] = length;
    auto path_length = length - 1;
    for (auto & item : path) {
        assert(item < cache.size());

        cache[item] = path_length;
        --path_length;
    }

    return length;
}

int main()
{
    constexpr std::size_t max_start = 100;

    std::vector<std::size_t> lengths(max_start + 1, 0);

    for (unsigned long long int i = 1; i <= max_start; ++i)
        lengths[i] = calc_collatz_seq_len(i);

    auto max_it = std::ranges::max_element(
        std::next(lengths.begin(), 1),
        std::next(lengths.begin(), 1 + max_start)
    );
    std::println(
        "Max seq len is {} - start from number {}",
        *max_it,
        static_cast<std::size_t>(std::distance(lengths.begin(), max_it))
    );

    return 0;
}
