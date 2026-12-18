#include <Aether/World.hpp>
#include <iostream>

int main()
{
    aether::World world;

    const auto& settlement = world.GetSettlement();

    std::cout << "========================================\n"
              << "             AETHER ENGINE              \n"
              << "========================================\n\n"
              << "Settlement   Willowmere\n"
              << "Population   " << settlement.population << '\n'
              << "Stored food  " << settlement.food << "\n\n";

    for (int i = 0; i < 7; ++i)
    {
        const auto report = world.AdvanceDay();

        std::cout << "Day " << report.day << '\n'
                  << "  Delivered       " << report.foodDelivered << '\n'
                  << "  Consumed        " << report.foodConsumed << '\n'
                  << "  Remaining       " << report.remainingFood << '\n'
                  << "  Unmet meals     " << report.unmetMeals << '\n';

        if (report.unmetMeals > 0)
        {
            std::cout << " [WARNING] Food shortage detected.\n";
        }

        std::cout << '\n';
    }

    return 0;
}
