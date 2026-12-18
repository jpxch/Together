add_executable(AetherSandbox
	main.cpp
)

target_link_libraries(AetherSandbox
	PRIVATE
		Aether::Core
)

together_enable_warnings(AetherSandbox)
