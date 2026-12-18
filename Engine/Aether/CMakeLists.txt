add_library(AetherCore STATIC
	src/World.cpp
)

add_library(Aether::Core ALIAS AetherCore)

target_include_directories(AetherCore
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(AetherCore
	PUBLIC
		cxx_std_20
)

if(MSVC)
	target_compile_options(AetherCore PRIVATE /W4 /permissive-)
else()
	target_compile_options(AetherCore PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
	add_subdirectory(tests)
endif()