#include <Aether/World.hpp>
#include <array>
#include <cstdlib>
#include <iostream>
#include <string_view>

namespace
{
    void Require(bool condition, std::string_view message)
    {
        if (!condition)
        {
            std::cerr << "[FAIL] " << message << '\n';
            std::exit(EXIT_FAILURE);
        }
    }

    void TestInitialWorldState()
    {
        const aether::World world;

        Require(world.GetDay() == 0, "Initial world day must be zero.");
        Require(world.GetSettlement().population == 3, "Initial population must be three.");
        Require(world.GetSettlement().food == 8, "Initial food must be eight.");

        std::cout << "[PASS] Initial world state\n";
    }

    void TestDailySimulation()
    {
        aether::World world;

        constexpr std::array<aether::DailyReport, 7> expected{{{1, 0, 3, 0, 5},
                                                               {2, 0, 3, 0, 2},
                                                               {3, 0, 2, 1, 0},
                                                               {4, 9, 3, 0, 6},
                                                               {5, 0, 3, 0, 3},
                                                               {6, 0, 3, 0, 0},
                                                               {7, 0, 0, 3, 0}}};

        for (const auto& expectation : expected)
        {
            const auto report = world.AdvanceDay();

            Require(report.day == expectation.day, "Incorrect report day.");
            Require(report.foodDelivered == expectation.foodDelivered, "Incorrect food delivery.");
            Require(report.foodConsumed == expectation.foodConsumed, "Incorrect food consumption.");
            Require(report.unmetMeals == expectation.unmetMeals, "Incorrect unmet meals.");
            if (report.remainingFood != expectation.remainingFood)
            {
                std::cerr << "[FAIL] Incorrect remaining food on day " << report.day
                          << "\n Expected: " << expectation.remainingFood << "\n Actual: " << report.remainingFood
                          << '\n';

                std::exit(EXIT_FAILURE);
            }

            Require(world.GetDay() == report.day, "World and report day disagree.");
            Require(world.GetSettlement().food == report.remainingFood, "World and report food disagree.");
            Require(report.foodConsumed + report.unmetMeals == world.GetSettlement().population,
                    "Daily meal accounting is inconsistent.");
        }

        std::cout << "[PASS] Seven-day world simulation\n";
    }

    void TestIndependentWorlds()
    {
        aether::World first;
        const aether::World second;

        const auto report = first.AdvanceDay();

        Require(report.day == 1, "First world did not advance.");
        Require(second.GetDay() == 0, "Second world was unexpectedly modified.");
        Require(second.GetSettlement().food == 8, "Second world food was unexpectedly modified.");

        std::cout << "[PASS] Independent world instances\n";
    }
} // namespace

int main()
{
    TestInitialWorldState();
    TestDailySimulation();
    TestIndependentWorlds();

    std::cout << "\nAll AETHER world tests passed. \n";

    return EXIT_SUCCESS;
}
