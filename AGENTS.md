# AGENTS.md

## Layout
- C++23 (`cxx_std_23`) CMake 3.28+ project, Windows x64 only, MSVC (`cl.exe`) + Ninja presets.
- `Engine/Aether`: static library `AetherCore` (alias `Aether::Core`, namespace `aether`). Public headers in `Engine/Aether/include/Aether`, included as `<Aether/...>`.
- `Engine/Aether/tests`: standalone console executables (no test framework); `Tools/AetherSandbox`: console demo linked to `Aether::Core`.
- `ThirdParty/vcpkg` is a submodule with `vcpkg.json` (pinned baseline, no dependencies yet; `VCPKG_ROOT` is set by `mise.toml`, but CMake presets do not yet use the vcpkg toolchain).

## Toolchain and commands
- Toolchain is managed by `mise` (`mise.toml` pins CMake 4.5.1 and Ninja 1.13.2, requires mise >= 2026.12.10). `Scripts/Enter-DevelopmentShell.ps1` loads the VS x64 dev shell via `vswhere` and fails if x86 `LIB` paths or 32-bit arch are present.
- Prefer `mise run <task>`: `doctor`, `configure`, `build`, `test`, `verify` (configure+build+test Debug), `release`, `rebuild` (clean Debug+test), `rebuild-release`, `sandbox`, `format`, `format:check`, `probe:language`. These wrap `Scripts/Build.ps1`, which calls `mise exec -- cmake ...` and passes `-DCMAKE_MAKE_PROGRAM` from `mise which ninja`.
- Plain `cmake`/`ninja`/`ctest` only work after entering the mise env and dev shell; otherwise use `mise exec -- cmake --preset windows-debug` etc. `out/` and `build/` are ignored; build dir is `build/windows-debug` or `build/windows-release`.
- Single target: `pwsh -NoProfile -File Scripts/Build.ps1 -Configuration Debug -Target AetherSandbox` (or `mise run sandbox` to build and launch).
- Tests: `Aether.World` (`AetherTests.exe`, `WorldTests.cpp`) and `Aether.WorldConfig` (`AetherWorldConfigTests.exe`, `WorldConfigTests.cpp`). Anchor filters: `ctest --preset windows-debug -R "^Aether\.World$"` (plain `Aether.World` also matches `Aether.WorldConfig`). Presets/tasks use `--no-tests=error`.
- `Scripts/Format.ps1` runs `clang-format` over the first-party C++ dirs using `.clang-format`; `clang-format` is not provisioned by `mise` or the VS dev shell, so install LLVM or the format tasks fail. `doctor` reports available LLVM tools.
- `probe:language` compiles `Scripts/Probes/LanguageFeatures.cpp` with `/std:c++23`, `/std:c++latest` and `clang-cl` into `build/probes/`.

## Conventions and gotchas
- Sources are listed explicitly in CMake (no globbing): add new core `.cpp` files to `Engine/Aether/CMakeLists.txt`.
- To add a test, create an executable in `Engine/Aether/tests/CMakeLists.txt`, link `Aether::Core`, call `together_enable_warnings`, and register `add_test(NAME Aether.<Name> COMMAND <target>)`.
- Apply warnings with `together_enable_warnings(<target>)` from `cmake/CompilerWarnings.cmake` (MSVC `/W4 /permissive- /Zc:__cplusplus`; clang-cl and GCC/Clang branches exist). `TOGETHER_WARNINGS_AS_ERRORS=ON` promotes warnings to errors; default is OFF, but keep code warning-clean.
- Tests use plain `Require`-style helpers that print and `std::exit(EXIT_FAILURE)` on first failure; follow that pattern instead of adding a test library.
- Formatting/style: Allman braces, 4 spaces (no tabs), indented namespaces, 120 columns, LF, `PointerAlignment: Left` (see `.clang-format`, `.editorconfig`).
- `World` still has only default state (population 3, food 8) and hardcodes the day-4 food delivery (+9) in `World.cpp`; `WorldConfig` and `ValidateWorldConfig` (rejects day 0, zero amount, or combined daily deliveries > `uint32_t` max) are not yet wired into `World`.
