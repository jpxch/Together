add_library(AetherCore STATIC
	src/World.cpp
	src/WorldConfig.cpp
)

add_library(Aether::Core ALIAS AetherCore)

target_include_directories(AetherCore
	PUBLIC
		"${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(AetherCore
	PUBLIC
		cxx_std_23
)

together_enable_warnings(AetherCore)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

if(TOGETHER_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
