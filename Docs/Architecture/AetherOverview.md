# AETHER engineering guide

**Observed at b221bbf** · The repository builds a standalone C++23 library and console tools for Windows x64. The game designs describe targets. No Unreal project is tracked at this baseline.

| Entry point | Current responsibility |
|---|---|
| [World.hpp](../../Engine/Aether/include/Aether/World.hpp) and [World.cpp](../../Engine/Aether/src/World.cpp) | One settlement, day counter, consumption and a fixed delivery |
| [WorldConfig.hpp](../../Engine/Aether/include/Aether/WorldConfig.hpp) and [validator](../../Engine/Aether/src/WorldConfig.cpp) | Seed, starting data and validation independent of World |
| [Sandbox](../../Tools/AetherSandbox/main.cpp) | Prints seven days for a settlement labeled Willowmere |
| [Tests](../../Engine/Aether/tests/CMakeLists.txt) | Catch2 v3 cases discovered by CTest |
| [Benchmarks](../../Engine/Aether/benchmarks/WorldBenchmarks.cpp) | Construction, repeated advancement and fixed-length runs |

Willowmere is a demo label. The seed has no simulation effect yet. See [01.1](../Production/Milestones.md) for the next proposed contract.

## Development workflow

Use the repository root with PowerShell, mise, Visual Studio x64 C++ tools, Windows SDK and the pinned vcpkg submodule available. Check [tool pins](../../mise.toml), [presets](../../CMakePresets.json) and [dependencies](../../vcpkg.json) before changing machines. The preferred IDE is Visual Studio 2026. Confirm the actual compiler through diagnostics.

| Task | Purpose |
|---|---|
| `mise run doctor` | Inspect tool availability |
| `mise run verify` | Configure, build and test Debug |
| `mise run release` | Configure, build and test Release |
| `mise run sandbox` | Launch the existing Debug demo |
| `mise run build:benchmark` then `mise run benchmark` | Build and run performance measurements |
| `mise run verify:clang` | Secondary compiler check |

Builds may install dependencies and generate files. Run only within the current authorization. Keep both Debug and Release test discovery nonempty. Record failures separately from playtest and visual results.

## Accepted records

[Language](../ADR/0001-standalone-engine-language.md) · [Toolchain](../ADR/0002-development-toolchain.md) · [Verification](../ADR/0003-verification-integrity.md)

## Proposed boundary

AETHER owns durable simulation facts. Unreal owns the interactive scene. The host coordinates changes across them. Keep the core usable from the sandbox without Unreal headers. See [integration](UnrealIntegration.md).
