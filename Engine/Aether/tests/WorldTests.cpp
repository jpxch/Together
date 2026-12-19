#include <Aether/World.hpp>
#include <Aether/WorldConfig.hpp>

#include <array>
#include <catch2/catch_test_macros.hpp>
#include <cstdint>
#include <limits>
#include <stdexcept>

TEST_CASE("World begins with its default initial state", "[world][initialization]")
{
    const aether::World world;

    CHECK(world.GetDay() == 0);
    CHECK(world.GetSettlement().population == 3);
    CHECK(world.GetSettlement().food == 8);
}

TEST_CASE("World advances through the expected seven-day simulation", "[world][simulation]")
{
    aether::World world;

    constexpr std::array<aether::DailyReport, 7> expectedReports{{
        {1, 0, 3, 0, 5},
        {2, 0, 3, 0, 2},
        {3, 0, 2, 1, 0},
        {4, 9, 3, 0, 6},
        {5, 0, 3, 0, 3},
        {6, 0, 3, 0, 0},
        {7, 0, 0, 3, 0},
    }};

    for (const auto& expected : expectedReports)
    {
        CAPTURE(expected.day);

        const auto report = world.AdvanceDay();

        CHECK(report.day == expected.day);
        CHECK(report.foodDelivered == expected.foodDelivered);
        CHECK(report.foodConsumed == expected.foodConsumed);
        CHECK(report.unmetMeals == expected.unmetMeals);
        CHECK(report.remainingFood == expected.remainingFood);

        CHECK(world.GetDay() == report.day);
        CHECK(world.GetSettlement().food == report.remainingFood);

        CHECK(report.foodConsumed + report.unmetMeals == world.GetSettlement().population);
    }
}

TEST_CASE("World instances maintain independent simulation state", "[world][isolation]")
{
    aether::World first;
    const aether::World second;

    const auto report = first.AdvanceDay();

    CHECK(report.day == 1);
    CHECK(first.GetDay() == 1);

    CHECK(second.GetDay() == 0);
    CHECK(second.GetSettlement().food == 8);
}

TEST_CASE("World initializes from a custom configuration", "[world][initialization][config]")
{
    aether::WorldConfig config;

    config.settlement.initialPopulation = 12;
    config.settlement.initialFood = 48;
    config.foodDeliveries.clear();

    const aether::World world{config};

    CHECK(world.GetDay() == 0);
    CHECK(world.GetSettlement().population == 12);
    CHECK(world.GetSettlement().food == 48);
}

TEST_CASE("World processes unordered and repeated food deliveries", "[world][simulation][deliveries]")
{
    aether::WorldConfig config;

    config.settlement.initialPopulation = 2;
    config.settlement.initialFood = 1;

    config.foodDeliveries = {
        {3, 1},
        {1, 2},
        {3, 4},
    };

    aether::World world{config};

    constexpr std::array<aether::DailyReport, 4> expectedReports{{
        {1, 2, 2, 0, 1},
        {2, 0, 1, 1, 0},
        {3, 5, 2, 0, 3},
        {4, 0, 2, 0, 1},
    }};

    for (const auto& expected : expectedReports)
    {
        CAPTURE(expected.day);

        const auto report = world.AdvanceDay();

        CHECK(report.day == expected.day);
        CHECK(report.foodDelivered == expected.foodDelivered);
        CHECK(report.foodConsumed == expected.foodConsumed);
        CHECK(report.unmetMeals == expected.unmetMeals);
        CHECK(report.remainingFood == expected.remainingFood);

        CHECK(world.GetDay() == report.day);
        CHECK(world.GetSettlement().food == report.remainingFood);

        CHECK(report.foodConsumed + report.unmetMeals == world.GetSettlement().population);
    }
}

TEST_CASE("World receives no deliveries with an empty schedule", "[world][deliveries]")
{
    aether::WorldConfig config;
    config.foodDeliveries.clear();

    aether::World world{config};

    for (std::uint64_t day = 1; day <= 4; ++day)
    {
        CAPTURE(day);

        const auto report = world.AdvanceDay();

        CHECK(report.day == day);
        CHECK(report.foodDelivered == 0);

        if (day == 4)
        {
            CHECK(report.foodConsumed == 0);
            CHECK(report.unmetMeals == 3);
            CHECK(report.remainingFood == 0);
        }
    }
}

TEST_CASE("An uninhabited settlement stores deliveries without consuming food", "[world][settlement]")
{
    aether::WorldConfig config;

    config.settlement.initialPopulation = 0;
    config.settlement.initialFood = 5;
    config.foodDeliveries = {{1, 7}};

    aether::World world{config};

    const auto report = world.AdvanceDay();

    CHECK(report.day == 1);
    CHECK(report.foodDelivered == 7);
    CHECK(report.foodConsumed == 0);
    CHECK(report.unmetMeals == 0);
    CHECK(report.remainingFood == 12);

    CHECK(world.GetSettlement().food == 12);
}

TEST_CASE("World owns an independent copy of its delivery schedule", "[world][config][isolation]")
{
    aether::WorldConfig config;

    config.settlement.initialPopulation = 2;
    config.settlement.initialFood = 4;
    config.foodDeliveries = {{1, 6}};

    aether::World world{config};

    config.settlement.initialPopulation = 100;
    config.settlement.initialFood = 500;
    config.foodDeliveries.clear();

    const auto report = world.AdvanceDay();

    CHECK(world.GetSettlement().population == 2);
    CHECK(report.foodDelivered == 6);
    CHECK(report.foodConsumed == 2);
    CHECK(report.remainingFood == 8);
}

TEST_CASE("Equivalent delivery schedules produce identical reports", "[world][determinism]")
{
    aether::WorldConfig firstConfig;
    firstConfig.foodDeliveries = {
        {3, 1},
        {1, 2},
        {3, 4},
    };

    aether::WorldConfig secondConfig;
    secondConfig.foodDeliveries = {
        {1, 2},
        {3, 5},
    };

    aether::World first{firstConfig};
    aether::World second{secondConfig};

    for (int i = 0; i < 7; ++i)
    {
        const auto firstReport = first.AdvanceDay();
        const auto secondReport = second.AdvanceDay();

        CAPTURE(firstReport.day);

        CHECK(firstReport.day == secondReport.day);
        CHECK(firstReport.foodDelivered == secondReport.foodDelivered);
        CHECK(firstReport.foodConsumed == secondReport.foodConsumed);
        CHECK(firstReport.unmetMeals == secondReport.unmetMeals);
        CHECK(firstReport.remainingFood == secondReport.remainingFood);
    }
}

TEST_CASE("World rejects invalid delivery configurations", "[world][config][validation]")
{
    aether::WorldConfig config;

    SECTION("Delivery on day zero")
    {
        config.foodDeliveries = {{0, 5}};
    }

    SECTION("Delivery with zero food")
    {
        config.foodDeliveries = {{1, 0}};
    }

    SECTION("Combined deliveries exceed daily capacity")
    {
        constexpr auto maxFood = std::numeric_limits<std::uint32_t>::max();

        config.foodDeliveries = {
            {1, maxFood},
            {1, 1},
        };
    }

    CHECK_THROWS_AS(aether::World{config}, std::invalid_argument);
}

TEST_CASE("World accepts deliveries that exactly fill food capacity", "[world][deliveries][boundary]")
{
    constexpr auto maxFood = std::numeric_limits<std::uint32_t>::max();

    aether::WorldConfig config;

    config.settlement.initialPopulation = 0;
    config.settlement.initialFood = maxFood - 1;
    config.foodDeliveries = {{1, 1}};

    aether::World world{config};

    const auto report = world.AdvanceDay();

    CHECK(report.day == 1);
    CHECK(report.foodDelivered == 1);
    CHECK(report.remainingFood == maxFood);
    CHECK(world.GetSettlement().food == maxFood);
}

TEST_CASE("World rejects food overflow without advancing simulation state", "[world][overflow][atomicity]")
{
    constexpr auto maxFood = std::numeric_limits<std::uint32_t>::max();

    aether::WorldConfig config;

    config.settlement.initialPopulation = 3;
    config.settlement.initialFood = maxFood;
    config.foodDeliveries = {{1, 1}};

    aether::World world{config};

    const auto originalDay = world.GetDay();
    const auto originalSettlement = world.GetSettlement();

    for (int attempt = 0; attempt < 2; ++attempt)
    {
        CAPTURE(attempt);

        CHECK_THROWS_AS(static_cast<void>(world.AdvanceDay()), std::overflow_error);

        CHECK(world.GetDay() == originalDay);
        CHECK(world.GetSettlement().population == originalSettlement.population);
        CHECK(world.GetSettlement().food == originalSettlement.food);
    }
}
