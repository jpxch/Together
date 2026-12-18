#include <Aether/WorldConfig.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cstdint>
#include <limits>
#include <stdexcept>

TEST_CASE("Default world configuration is valid", "[world][config]")
{
    const aether::WorldConfig config;

    REQUIRE_NOTHROW(aether::ValidateWorldConfig(config));
}

TEST_CASE("Empty settlement configuration is valid", "[world][config]")
{
    aether::WorldConfig config;

    config.settlement.initialPopulation = 0;
    config.settlement.initialFood = 0;
    config.foodDeliveries.clear();

    REQUIRE_NOTHROW(aether::ValidateWorldConfig(config));
}

TEST_CASE("Food deliveries cannot occur on day zero", "[world][config][validation]")
{
    aether::WorldConfig config;

    config.foodDeliveries = {{0, 10}};

    REQUIRE_THROWS_AS(aether::ValidateWorldConfig(config), std::invalid_argument);
}

TEST_CASE("Food deliveries must contain a positive amount", "[world][config][validation]")
{
    aether::WorldConfig config;

    config.foodDeliveries = {{1, 0}};

    REQUIRE_THROWS_AS(aether::ValidateWorldConfig(config), std::invalid_argument);
}

TEST_CASE("Food deliveries may be unordered and share a delivery day", "[world][config]")
{
    aether::WorldConfig config;

    config.foodDeliveries = {
        {8, 20},
        {4, 9},
        {8, 10},
        {4, 15},
    };

    REQUIRE_NOTHROW(aether::ValidateWorldConfig(config));
}

TEST_CASE("Daily food delivery may reach the maximum supported capacity", "[world][config][boundary]")
{
    constexpr auto maximumFood = std::numeric_limits<std::uint32_t>::max();

    aether::WorldConfig config;

    config.foodDeliveries = {
        {1, maximumFood - 1},
        {1, 1},
    };

    REQUIRE_NOTHROW(aether::ValidateWorldConfig(config));
}

TEST_CASE("Daily food delivery cannot exceed supported capacity", "[world][config][overflow]")
{
    constexpr auto maximumFood = std::numeric_limits<std::uint32_t>::max();

    aether::WorldConfig config;

    config.foodDeliveries = {
        {1, maximumFood},
        {1, 1},
    };

    REQUIRE_THROWS_AS(aether::ValidateWorldConfig(config), std::invalid_argument);
}
