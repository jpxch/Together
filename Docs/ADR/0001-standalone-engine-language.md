# ADR-0001: Standalone AETHER Language Standard

## Status

Accepted

## Date

2026-12-17

## Context

AETHER is an independently developed simulation engine intended
to power Together in This World and the Next.

The engine requires modern language capabilities, predictable
ownership semantics, strong type safety, and long-term
maintainability.

The development environment provides MSVC and LLVM Clang.

## Decision

C++23 is the production language baseline for standalone AETHER.

C++26 features may be evaluated experimentally but must not become
production requirements without compatibility and stability
verification.

Compiler-specific extensions should be avoided unless their
engineering value is documented.

## Alternatives Considered

- C++20
- Experimental C++26
- Rust
- Mixed-language simulation architecture

## Consequences

AETHER can use modern C++23 facilities, including concepts,
ranges, std::expected, std::mdspan, and other supported features.

Individual features must be verified before adoption.

Unreal Engine integration remains subject to compiler, ABI,
runtime, and language compatibility verification.

C++ modules require an independent evaluation before production
adoption.
