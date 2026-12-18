#include <Aether/WorldConfig.hpp>
#include <limits>
#include <stdexcept>
#include <unordered_map>

namespace aether
{
    void ValidateWorldConfig(const WorldConfig& config)
    {
        constexpr auto maxFood = std::numeric_limits<std::uint32_t>::max();

        std::unordered_map<std::uint64_t, std::uint64_t> dailyTotals;

        for (const auto& delivery : config.foodDeliveries)
        {
            if (delivery.day == 0)
            {
                throw std::invalid_argument("Food deliveries must occur after day zero.");
            }

            if (delivery.amount == 0)
            {
                throw std::invalid_argument("Food delivery amounts must be greater than zero.");
            }

            auto& total = dailyTotals[delivery.day];

            total += delivery.amount;

            if (total > maxFood)
            {
                throw std::invalid_argument("Combined daily food deliveries exceed food capacity.");
            }
        }
    }
} // namespace aether
