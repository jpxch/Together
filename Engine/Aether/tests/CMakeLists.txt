add_executable(AetherTests WorldTests.cpp)

target_link_libraries(AetherTests PRIVATE Aether::Core)

together_enable_warnings(AetherTests)

add_test(NAME Aether.World COMMAND AetherTests)

add_executable(AetherWorldConfigTests WorldConfigTests.cpp)

target_link_libraries(AetherWorldConfigTests PRIVATE Aether::Core)

together_enable_warnings(AetherWorldConfigTests)

add_test(NAME Aether.WorldConfig COMMAND AetherWorldConfigTests)
