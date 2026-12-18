# ADR-0002: Development Toolchain and Build Orchestration

## Status

Accepted

## Date

2026-12-17

## Context

Together requires a reproducible native development environment
that supports standalone simulation development, automated
testing, profiling, and eventual Unreal Engine integration.

## Decision

The project uses:

- Mise for tool version management and task orchestration.
- CMake for native build configuration.
- Ninja for build execution.
- MSVC as the primary Windows compiler.
- LLVM Clang as a secondary compiler.
- PowerShell for Windows development automation.
- CTest for automated test orchestration.
- vcpkg for C++ dependency management.

The vcpkg checkout is maintained as a project-local Git submodule.

Tool and dependency versions must be explicitly recorded.

## Consequences

Development tasks can be executed consistently through mise.

Compiler-specific behavior remains isolated within the build
configuration.

Visual Studio and Windows SDK installation remain external
development environment requirements.

Cross-platform compatibility requires independent verification.
