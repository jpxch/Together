cmake_minimum_required(VERSION 3.28)

project(Together
	VERSION 0.1.0
	DESCRIPTION "Together in This World and the Next"
	LANGUAGES CXX
)

set(CMAKE_CXX_EXTENSIONS OFF)

if(WIN32 AND NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
	message(FATAL_ERROR "Together requires a 64-bit Windows toolchain.")
endif()

option(
    TOGETHER_WARNINGS_AS_ERRORS
    "Treat first-party compiler warnings as errors"
    OFF
)

option(
    TOGETHER_BUILD_BENCHMARKS
    "Build AETHER performance benchmarks"
    OFF
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/CompilerWarnings.cmake)

include(CTest)

add_subdirectory(Engine/Aether)
add_subdirectory(Tools/AetherSandbox)
