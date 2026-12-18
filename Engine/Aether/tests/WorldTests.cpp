#include <Aether/World.hpp>
#include <array>
#include <catch2/catch_test_macros.hpp>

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
