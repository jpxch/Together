find_package(Catch2 3 CONFIG REQUIRED)

add_executable(AetherTests
    WorldTests.cpp
    WorldConfigTests.cpp
)

target_link_libraries(AetherTests
    PRIVATE
        Aether::Core
        Catch2::Catch2WithMain
)

together_enable_warnings(AetherTests)

include(Catch)

catch_discover_tests(AetherTests
    TEST_PREFIX "Aether."
)
