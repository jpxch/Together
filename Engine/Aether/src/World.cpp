#include <Aether/World.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace aether
{
    namespace
    {
        [[nodiscard]]
        std::vector<FoodDelivery> PrepareFoodDeliveries(
            const std::vector<FoodDelivery>& deliveries)
        {
            auto sorted = deliveries;

            std::ranges::sort(sorted, {}, &FoodDelivery::day);

            std::size_t writeIndex = 0;

            for (const auto& delivery : sorted)
            {
                if (writeIndex > 0 && sorted[writeIndex - 1].day == delivery.day)
                {
                    auto& previous = sorted[writeIndex - 1];

                    const auto combined =
                        static_cast<std::uint64_t>(previous.amount) + delivery.amount;

                    previous.amount = static_cast<std::uint32_t>(combined);
                }
                else
                {
                    sorted[writeIndex] = delivery;
                    ++writeIndex;
                }
            }

            sorted.resize(writeIndex);

            return sorted;
        }
    } // namespace

    World::World()
        : World(WorldConfig{})
    {
    }

    World::World(const WorldConfig& config)
    {
        ValidateWorldConfig(config);

        settlement_.population = config.settlement.initialPopulation;
        settlement_.food = config.settlement.initialFood;

        foodDeliveries_ = PrepareFoodDeliveries(config.foodDeliveries);
    }

    std::uint64_t World::GetDay() const noexcept
    {
        return day_;
    }

    const Settlement& World::GetSettlement() const noexcept
    {
        return settlement_;
    }

    DailyReport World::AdvanceDay()
    {
        constexpr auto maxDay = std::numeric_limits<std::uint64_t>::max();
        constexpr auto maxFood = std::numeric_limits<std::uint32_t>::max();

        if (day_ == maxDay)
        {
            throw std::overflow_error("Simulation day exceeds supported range.");
        }

        const auto nextDay = day_ + 1;

        auto nextDelivery = nextFoodDelivery_;

        std::uint32_t deliveredFood = 0;

        if (nextDelivery < foodDeliveries_.size() && foodDeliveries_[nextDelivery].day == nextDay)
        {
            deliveredFood = foodDeliveries_[nextDelivery].amount;

            ++nextDelivery;
        }

        const auto availableFood = static_cast<std::uint64_t>(settlement_.food) + deliveredFood;

        if (availableFood > maxFood)
        {
            throw std::overflow_error("Food delivery exceeds settlement storage capacity.");
        }

        const auto storedFood = static_cast<std::uint32_t>(availableFood);
        const auto requiredFood = settlement_.population;
        const auto consumedFood = std::min(storedFood, requiredFood);
        const auto remainingFood = storedFood - consumedFood;

        const DailyReport report{
            .day = nextDay,
            .foodDelivered = deliveredFood,
            .foodConsumed = consumedFood,
            .unmetMeals = requiredFood - consumedFood,
            .remainingFood = remainingFood,
        };

        day_ = nextDay;
        settlement_.food = remainingFood;
        nextFoodDelivery_ = nextDelivery;

        return report;
    }
} // namespace aether
