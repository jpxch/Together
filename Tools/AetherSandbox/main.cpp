#include <Aether/World.hpp>
#include <Aether/WorldConfig.hpp>

#include <cstdint>
#include <iomanip>
#include <iostream>

int main()
{
    aether::World standardWorld;

    aether::WorldConfig earlyConfig;
    earlyConfig.foodDeliveries = {{3, 9}};

    aether::World earlyWorld{earlyConfig};

    const auto& settlement = standardWorld.GetSettlement();

    std::cout << "============================================================\n"
              << "                       AETHER ENGINE                        \n"
              << "============================================================\n\n"
              << "Settlement     Willowmere\n"
              << "Population     " << settlement.population << '\n'
              << "Initial food   " << settlement.food << "\n\n"
              << "Standard route : 9 food arriving on day 4\n"
              << "Early delivery : 9 food arriving on day 3\n\n"
              << "       |      Standard route      |      Early delivery      \n"
              << " Day   | Delivered   Food   Unmet | Delivered   Food   Unmet \n"
              << "-------+--------------------------+--------------------------\n";

    std::uint64_t standardUnmet = 0;
    std::uint64_t earlyUnmet = 0;

    for (int i = 0; i < 7; ++i)
    {
        const auto standard = standardWorld.AdvanceDay();
        const auto early = earlyWorld.AdvanceDay();

        standardUnmet += standard.unmetMeals;
        earlyUnmet += early.unmetMeals;

        std::cout << std::setw(4) << standard.day
                  << "   |"
                  << std::setw(10) << standard.foodDelivered
                  << std::setw(7) << standard.remainingFood
                  << std::setw(8) << standard.unmetMeals
                  << " |"
                  << std::setw(10) << early.foodDelivered
                  << std::setw(7) << early.remainingFood
                  << std::setw(8) << early.unmetMeals
                  << '\n';
    }

    std::cout << "-------+--------------------------+--------------------------\n\n"
              << "Total unmet meals\n"
              << "  Standard route   " << standardUnmet << '\n'
              << "  Early delivery   " << earlyUnmet << "\n\n"
              << "Simulation complete.\n";

    return 0;
}
