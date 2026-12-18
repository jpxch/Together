#include <Aether/WorldConfig.hpp>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace
{
    void RequireValid(const aether::WorldConfig& config, std::string_view message)
    {
        try
        {
            aether::ValidateWorldConfig(config);
        }
        catch (const std::exception& exception)
        {
            std::cerr << "[FAIL] " << message << ": " << exception.what() << '\n';
            std::exit(EXIT_FAILURE);
        }
    }

    void RequireInvalid(const aether::WorldConfig& config, std::string_view message)
    {
        try
        {
            aether::ValidateWorldConfig(config);
        }
        catch (const std::invalid_argument&)
        {
            return;
        }
        catch (const std::exception& exception)
        {
            std::cerr << "[FAIL] Unexpected exception: " << exception.what() << '\n';
            std::exit(EXIT_FAILURE);
        }

        std::cerr << "[FAIL] " << message << '\n';
        std::exit(EXIT_FAILURE);
    }

    void TestDefaultConfiguration()
    {
        const aether::WorldConfig config;

        RequireValid(config, "Default configuration must be valid.");

        std::cout << "[PASS] Default world configuration\n";
    }

    void TestEmptySettlement()
    {
        aether::WorldConfig config;

        config.settlement.initialPopulation = 0;
        config.settlement.initialFood = 0;
        config.foodDeliveries.clear();

        RequireValid(config, "Empty settlements must be valid.");

        std::cout << "[PASS] Empty settlement configuration\n";
    }

    void TestInvalidDeliveryDay()
    {
        aether::WorldConfig config;

        config.foodDeliveries = {{0, 10}};

        RequireInvalid(config, "Day-zero deliveries must be rejected.");

        std::cout << "[PASS] Invalid delivery day rejected\n";
    }

    void TestInvalidDeliveryAmount()
    {
        aether::WorldConfig config;

        config.foodDeliveries = {{1, 0}};

        RequireInvalid(config, "Zero-amount deliveries must be rejected.");

        std::cout << "[PASS] Invalid delivery amount rejected\n";
    }

    void TestMultipleUnsortedDeliveries()
    {
        aether::WorldConfig config;

        config.foodDeliveries = {{8, 20}, {4, 9}, {8, 10}, {4, 15}};

        RequireValid(config, "Multiple unsorted deliveries must be valid.");

        std::cout << "[PASS] Multiple unsorted deliveries\n";
    }

    void TestDeliveryCapacityBoundary()
    {
        aether::WorldConfig config;

        constexpr auto maxFood = std::numeric_limits<std::uint32_t>::max();

        config.foodDeliveries = {{1, maxFood - 1}, {1, 1}};

        RequireValid(config, "Maximum representable daily delivery must be valid.");

        std::cout << "[PASS] Delivery capacity boundary\n";
    }

    void TestDeliveryOverflow()
    {
        aether::WorldConfig config;

        constexpr auto maxFood = std::numeric_limits<std::uint32_t>::max();

        config.foodDeliveries = {{1, maxFood}, {1, 1}};

        RequireInvalid(config, "Overflowing daily deliveries must be rejected.");

        std::cout << "[PASS] Delivery overflow rejected\n";
    }
} // namespace

int main()
{
    TestDefaultConfiguration();
    TestEmptySettlement();
    TestInvalidDeliveryDay();
    TestInvalidDeliveryAmount();
    TestMultipleUnsortedDeliveries();
    TestDeliveryCapacityBoundary();
    TestDeliveryOverflow();

    std::cout << "\nAll AETHER world configuration tests passed.\n";

    return EXIT_SUCCESS;
}
