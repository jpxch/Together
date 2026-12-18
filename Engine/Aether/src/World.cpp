#include <Aether/World.hpp>
#include <algorithm>

namespace aether
{
    namespace
    {
        constexpr std::uint64_t DeliveryDay = 4;
        constexpr std::uint32_t DeliveryAmount = 9;
    } // namespace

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
        ++day_;

        DailyReport report;
        report.day = day_;

        if (day_ == DeliveryDay)
        {
            settlement_.food += DeliveryAmount;
            report.foodDelivered = DeliveryAmount;
        }

        const std::uint32_t requiredFood = settlement_.population;

        const std::uint32_t consumedFood = std::min(settlement_.food, requiredFood);

        settlement_.food -= consumedFood;

        report.foodConsumed = consumedFood;
        report.unmetMeals = requiredFood - consumedFood;
        report.remainingFood = settlement_.food;

        return report;
    }
} // namespace aether
