# AGENTS.md

## Together in This World and the Next
- Start with [the handbook](Docs/README.md), [milestones](Docs/Production/Milestones.md) and the owning source. Check the current branch, status and applicable instructions before relying on a prior baseline.
- Together is a third-person cooperative action JRPG for two players building a shared life. Protect independent progression, shared adventures, a safe Sanctuary and a world whose inhabitants act on their own. Keep the personal prologue private.
- AETHER is the standalone simulation engine. Unreal integration is planned. Distinguish inspected behavior, design direction, proposals and verified outcomes. Preserve accepted decisions in Docs/ADR.
- Default to mentoring. The user implements. Give exact files, symbols, edits and observable checkpoints. Obtain explicit task authorization before changing files or running commands that generate outputs. Documentation permission does not authorize gameplay changes, commits or publication.

## Layout
- C++23 (`cxx_std_23`) CMake 3.28+ project, Windows x64 only, MSVC (`cl.exe`) + Ninja presets.
- `Engine/Aether`: static library `AetherCore` (alias `Aether::Core`, namespace `aether`). Public headers in `Engine/Aether/include/Aether`, included as `<Aether/...>`.
- `Engine/Aether/tests` builds `AetherTests` with Catch2 v3. `Tools/AetherSandbox` demonstrates the daily reports. `Engine/Aether/benchmarks` uses Google Benchmark.
- `ThirdParty/vcpkg` is the project submodule. CMake presets use its toolchain. `vcpkg.json` pins the baseline and declares catch2 and benchmark.

## Toolchain and commands
- Toolchain is managed by `mise` (`mise.toml` pins CMake 4.5.1 and Ninja 1.13.2, requires mise >= 2026.12.10). `Scripts/Enter-DevelopmentShell.ps1` loads the VS x64 dev shell via `vswhere` and fails if x86 `LIB` paths or 32-bit arch are present.
- Prefer `mise run <task>`. Use `verify` and `release` for Debug and Release build plus tests. `test` runs existing Debug tests. `sandbox` launches an existing Debug executable. See `mise.toml` for configure, build, clean rebuild, formatting, language probe, Clang, lint and benchmark tasks.
- Plain `cmake`/`ninja`/`ctest` only work after entering the mise env and dev shell; otherwise use `mise exec -- cmake --preset windows-debug` etc. `out/` and `build/` are ignored; build dir is `build/windows-debug` or `build/windows-release`.
- Single target: `pwsh -NoProfile -File Scripts/Build.ps1 -Configuration Debug -Target AetherSandbox` (or `mise run sandbox` to build and launch).
- Catch2 cases are discovered individually with the `Aether.` prefix. After building, list them with `mise exec -- ctest --preset windows-debug -N`. Verification must fail on empty selection. See Docs/ADR/0003-verification-integrity.md.
- `Scripts/Format.ps1` runs `clang-format` over the first-party C++ dirs using `.clang-format`; `clang-format` is not provisioned by `mise` or the VS dev shell, so install LLVM or the format tasks fail. `doctor` reports available LLVM tools.
- `probe:language` compiles `Scripts/Probes/LanguageFeatures.cpp` with `/std:c++23`, `/std:c++latest` and `clang-cl` into `build/probes/`.

## Conventions and gotchas
- Sources are listed explicitly in CMake (no globbing): add new core `.cpp` files to `Engine/Aether/CMakeLists.txt`.
- Add Catch2 cases to the relevant existing test file. List any new test translation unit under AetherTests in Engine/Aether/tests/CMakeLists.txt. Keep automatic test discovery.
- Apply warnings with `together_enable_warnings(<target>)` from `cmake/CompilerWarnings.cmake` (MSVC `/W4 /permissive- /Zc:__cplusplus`; clang-cl and GCC/Clang branches exist). `TOGETHER_WARNINGS_AS_ERRORS=ON` promotes warnings to errors; default is OFF, but keep code warning-clean.
- Follow the existing TEST_CASE, CHECK, REQUIRE and CAPTURE conventions. Report build, test, benchmark and playtest evidence separately.
- Formatting/style: Allman braces, 4 spaces (no tabs), indented namespaces, 120 columns, LF, `PointerAlignment: Left` (see `.clang-format`, `.editorconfig`).
- For the configured-world handoff and expected reports see [01.1](Docs/Production/Milestones.md). Check World.cpp and WorldConfig.cpp before assuming implementation status.
