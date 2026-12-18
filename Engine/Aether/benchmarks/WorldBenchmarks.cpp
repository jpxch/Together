#include <Aether/World.hpp>

#include <benchmark/benchmark.h>

#include <cstdint>

namespace
{
    void BenchmarkWorldConstruction(benchmark::State& state)
    {
        for (auto _ : state)
        {
            aether::World world;

            benchmark::DoNotOptimize(world);
        }
    }

    void BenchmarkWorldAdvanceDay(benchmark::State& state)
    {
        aether::World world;

        for (auto _ : state)
        {
            const auto report = world.AdvanceDay();

            benchmark::DoNotOptimize(report);
        }

        state.SetItemsProcessed(state.iterations());
    }

    void BenchmarkWorldSimulation(benchmark::State& state)
    {
        const auto days = state.range(0);

        for (auto _ : state)
        {
            aether::World world;

            for (std::int64_t day = 0; day < days; ++day)
            {
                const auto report = world.AdvanceDay();

                benchmark::DoNotOptimize(report);
            }
        }

        state.SetItemsProcessed(state.iterations() * days);
    }

    BENCHMARK(BenchmarkWorldConstruction);

    BENCHMARK(BenchmarkWorldAdvanceDay);

    BENCHMARK(BenchmarkWorldSimulation)
        ->Arg(7)
        ->Arg(365)
        ->Arg(3650)
        ->Arg(36500);
}
