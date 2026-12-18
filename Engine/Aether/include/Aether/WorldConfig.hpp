#pragma once

#include <cstdint>
#include <vector>

namespace aether
{
    using WorldSeed = std::uint64_t;

    struct FoodDelivery
    {
        std::uint64_t day = 0;
        std::uint32_t amount = 0;
    };

    struct SettlementConfig
    {
        std::uint32_t initialPopulation = 3;
        std::uint32_t initialFood = 8;
    };

    struct WorldConfig
    {
        WorldSeed seed = 0;

        SettlementConfig settlement;

        std::vector<FoodDelivery> foodDeliveries{{4, 9}};
    };

    void ValidateWorldConfig(const WorldConfig& config);
} // namespace aether
