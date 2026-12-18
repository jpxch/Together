include_guard(GLOBAL)

function(together_enable_warnings target)
    if(NOT TARGET "${target}")
        message(FATAL_ERROR "Unknown target: ${target}")
    endif()

    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options("${target}" PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
        )
    elseif(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        target_compile_options("${target}" PRIVATE
            /W4
            /clang:-Wextra
            /clang:-Wpedantic
            /clang:-Wshadow
        )
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options("${target}" PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wsign-conversion
            -Wshadow
        )
    else()
        message(WARNING
            "No warning policy for ${CMAKE_CXX_COMPILER_ID}"
        )
    endif()

    set_property(
        TARGET "${target}"
        PROPERTY COMPILE_WARNING_AS_ERROR
        "${TOGETHER_WARNINGS_AS_ERRORS}"
    )
endfunction()
