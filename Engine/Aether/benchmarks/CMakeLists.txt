find_package(benchmark CONFIG REQUIRED)

add_executable(AetherBenchmarks
    WorldBenchmarks.cpp
)

target_link_libraries(AetherBenchmarks
    PRIVATE
        Aether::Core
        benchmark::benchmark_main
)

together_enable_warnings(AetherBenchmarks)
