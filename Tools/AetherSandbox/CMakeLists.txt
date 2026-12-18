add_executable(AetherSandbox
	main.cpp
)

target_link_libraries(AetherSandbox
	PRIVATE
		Aether::Core
)

if(MSVC)
	target_compile_options(AetherSandbox PRIVATE /W4 /permissive-)
else()
	target_compile_options(AetherSandbox PRIVATE -Wall -Wextra -Wpendantic)
endif()