#include <iostream>
#include <version>

#define AETHER_FEATURE(feature) \
    std::cout << #feature << ": " << feature << '\n'

#define AETHER_UNAVAILABLE(feature) \
    std::cout << #feature << ": unavailable\n"

int main()
{
    std::cout << "AETHER Language Capability Report\n";
    std::cout << "=================================\n\n";

#ifdef _MSC_VER
    AETHER_FEATURE(_MSC_VER);
#endif

#ifdef _MSVC_LANG
    AETHER_FEATURE(_MSVC_LANG);
#endif

#ifdef __clang_major__
    AETHER_FEATURE(__clang_major__);
    AETHER_FEATURE(__clang_minor__);
#endif

    AETHER_FEATURE(__cplusplus);

    std::cout << "\nC++20 Features\n";
    std::cout << "--------------\n";

#ifdef __cpp_concepts
    AETHER_FEATURE(__cpp_concepts);
#else
    AETHER_UNAVAILABLE(__cpp_concepts);
#endif

#ifdef __cpp_impl_coroutine
    AETHER_FEATURE(__cpp_impl_coroutine);
#else
    AETHER_UNAVAILABLE(__cpp_impl_coroutine);
#endif

#ifdef __cpp_modules
    AETHER_FEATURE(__cpp_modules);
#else
    AETHER_UNAVAILABLE(__cpp_modules);
#endif

    std::cout << "\nC++23 Features\n";
    std::cout << "--------------\n";

#ifdef __cpp_lib_expected
    AETHER_FEATURE(__cpp_lib_expected);
#else
    AETHER_UNAVAILABLE(__cpp_lib_expected);
#endif

#ifdef __cpp_lib_print
    AETHER_FEATURE(__cpp_lib_print);
#else
    AETHER_UNAVAILABLE(__cpp_lib_print);
#endif

#ifdef __cpp_lib_mdspan
    AETHER_FEATURE(__cpp_lib_mdspan);
#else
    AETHER_UNAVAILABLE(__cpp_lib_mdspan);
#endif

#ifdef __cpp_lib_ranges_zip
    AETHER_FEATURE(__cpp_lib_ranges_zip);
#else
    AETHER_UNAVAILABLE(__cpp_lib_ranges_zip);
#endif

#ifdef __cpp_lib_flat_map
    AETHER_FEATURE(__cpp_lib_flat_map);
#else
    AETHER_UNAVAILABLE(__cpp_lib_flat_map);
#endif

#ifdef __cpp_lib_generator
    AETHER_FEATURE(__cpp_lib_generator);
#else
    AETHER_UNAVAILABLE(__cpp_lib_generator);
#endif

#ifdef __cpp_lib_move_only_function
    AETHER_FEATURE(__cpp_lib_move_only_function);
#else
    AETHER_UNAVAILABLE(__cpp_lib_move_only_function);
#endif

    std::cout << "\nC++26 Features\n";
    std::cout << "--------------\n";

#ifdef __cpp_lib_inplace_vector
    AETHER_FEATURE(__cpp_lib_inplace_vector);
#else
    AETHER_UNAVAILABLE(__cpp_lib_inplace_vector);
#endif

#ifdef __cpp_lib_hive
    AETHER_FEATURE(__cpp_lib_hive);
#else
    AETHER_UNAVAILABLE(__cpp_lib_hive);
#endif

#ifdef __cpp_lib_simd
    AETHER_FEATURE(__cpp_lib_simd);
#else
    AETHER_UNAVAILABLE(__cpp_lib_simd);
#endif

#ifdef __cpp_lib_execution
    AETHER_FEATURE(__cpp_lib_execution);
#else
    AETHER_UNAVAILABLE(__cpp_lib_execution);
#endif

#ifdef __cpp_impl_reflection
    AETHER_FEATURE(__cpp_impl_reflection);
#else
    AETHER_UNAVAILABLE(__cpp_impl_reflection);
#endif

    return 0;
}
