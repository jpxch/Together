#pragma once

#include <Aether/WorldConfig.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace aether
{
    struct Settlement
    {
        std::uint32_t population = 3;
        std::uint32_t food = 8;
    };

    struct DailyReport
    {
        std::uint64_t day = 0;

        std::uint32_t foodDelivered = 0;
        std::uint32_t foodConsumed = 0;
        std::uint32_t unmetMeals = 0;
        std::uint32_t remainingFood = 0;
    };

    class World
    {
      public:
        World();

        explicit World(const WorldConfig& config);

        [[nodiscard]]
        std::uint64_t GetDay() const noexcept;

        [[nodiscard]]
        const Settlement& GetSettlement() const noexcept;

        [[nodiscard]]
        DailyReport AdvanceDay();

      private:
        std::uint64_t day_ = 0;

        Settlement settlement_;

        std::vector<FoodDelivery> foodDeliveries_;
        std::size_t nextFoodDelivery_ = 0;
    };
} // namespace aether
