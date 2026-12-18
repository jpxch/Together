add_executable(AetherTests
	WorldTests.cpp
)

target_link_libraries(AetherTests
	PRIVATE
		Aether::Core
)

if(MSVC)
	target_compile_options(AetherTests PRIVATE /W4 /permissive-)
else()
	target_compile_options(AetherTests PRIVATE -Wall -Wextra -Wpendantic)
endif()

add_test(
	NAME Aether.World
	COMMAND AetherTests
)