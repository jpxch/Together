# ADR-0003: Automated Verification Integrity

## Status

Accepted

## Date

2026-12-17

## Context

During development infrastructure refactoring, the AETHER test
subdirectory was accidentally excluded from the build.

CTest reported that no tests were discovered but initially
returned a successful verification result.

## Decision

All automated verification entry points must treat an empty test
selection as a failure.

Debug and Release configurations must pass their applicable
automated tests before an engineering baseline is accepted.

Test infrastructure changes must preserve existing behavioral
coverage.

## Consequences

Successful compilation alone is insufficient to establish
engineering correctness.

CTest presets and development automation enforce failure when
no tests are discovered.

Verification infrastructure must itself be tested when its
behavior changes.
