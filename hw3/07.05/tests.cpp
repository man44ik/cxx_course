#include <benchmark/benchmark.h>
#include <vector>
#include <cstddef>
#include "sort.hpp"

void bench_sort(benchmark::State & state)
{
    auto threshold = static_cast < std::size_t > (state.range(0));

    std::vector < double > original(10'000);

    for (auto i = 0uz; i < original.size(); ++i)
    {
        original[i] = static_cast < double > (original.size() - i);
    }

    std::vector < double > values;

    for (auto _ : state)
    {
        state.PauseTiming();

        values = original;

        state.ResumeTiming();

        sort(values, threshold);

        benchmark::DoNotOptimize(values);
        benchmark::ClobberMemory();
    }
}

BENCHMARK(bench_sort)
    ->Arg(1)
    ->Arg(2)
    ->Arg(4)
    ->Arg(8)
    ->Arg(16)
    ->Arg(32)
    ->Arg(64)
    ->Arg(128)
    ->Arg(256)
    ->Arg(512)
    ->Arg(1024)
    ->Arg(4096)
    ->Arg(10'000)
    ->Unit(benchmark::kMillisecond);

BENCHMARK_MAIN();