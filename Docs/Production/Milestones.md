# Milestones and implementation handoff

**00.C** · Documentation baseline. The [index](../README.md) connects the design, architecture and production plan. Accepted technical decisions remain in the ADRs. The next proposed code slice is **01.1**.

## 01.1 — Let the schedule determine the outcome

**Player consequence** · Changing the arrival date of food should change which day a village goes hungry. Demonstrate this in the console before adding a caravan, inventory or quest system.

### Current behavior

[World](../../Engine/Aether/src/World.cpp) uses constants for day four and nine food. [WorldConfig](../../Engine/Aether/include/Aether/WorldConfig.hpp) already describes the same default and [validation](../../Engine/Aether/src/WorldConfig.cpp) already accepts empty settlements, unordered inputs and repeated days. The two paths are separate.

### Proposed implementation sequence

1. **Modify** [WorldTests.cpp](../../Engine/Aether/tests/WorldTests.cpp). Preserve the default seven-day fixture and isolation test. Add a custom-start case and the schedule below. A configured constructor is the first missing API.
2. **Modify** [World.hpp](../../Engine/Aether/include/Aether/World.hpp). Replace the defaulted constructor with `World()` and add `explicit World(const WorldConfig& config)`. Keep existing getters and `AdvanceDay()`. Own an ordered schedule and next-entry index. Never borrow the caller's vector.
3. **Modify** [World.cpp](../../Engine/Aether/src/World.cpp). Delegate default construction to `WorldConfig{}`. Validate, initialize the settlement, sort a private copy and combine matching days with wide arithmetic. Remove fixed delivery constants. Avoid a full schedule scan each day.
4. Calculate the next day, delivery, stock and report in temporaries. Apply delivery before consumption. Commit the day, cursor and settlement only after all checks pass.
5. **Modify** [sandbox main](../../Tools/AetherSandbox/main.cpp). Retain the default run and print a labeled comparison where the same nine food arrive on day three. Compare days three and four. Keep unrelated systems out of this change.

### Error policy to confirm during implementation

Preserve `std::invalid_argument` for day zero, zero quantity or an excessive same-day total. Configuration validation alone cannot detect all stock overflows. Proposed policy: if existing food plus today's delivery exceeds `uint32_t` before consumption, throw `std::overflow_error` without mutation. Guard day wrap as well. Retrying the unchanged state should reproduce the error. Revisit recovery before supporting live deliveries. Do not silently discard food.

### Exact fixtures

Default population 3, opening stock 8. The existing seven-day oracle remains authoritative.

| Day | Delivered | Consumed | Unmet | Remaining |
|---:|---:|---:|---:|---:|
| 1 | 0 | 3 | 0 | 5 |
| 2 | 0 | 3 | 0 | 2 |
| 3 | 0 | 2 | 1 | 0 |
| 4 | 9 | 3 | 0 | 6 |
| 5 | 0 | 3 | 0 | 3 |
| 6 | 0 | 3 | 0 | 0 |
| 7 | 0 | 0 | 3 | 0 |

Move the delivery to day three. Day three now closes with 8 and no missed meal. Day four closes with 5. Day six has one unmet meal. Earlier delivery changes timing, not total supply.

Custom population 2, opening stock 1, ordered pairs supplied as `{(3,1), (1,2), (3,4)}`.

| Day | Delivered | Consumed | Unmet | Remaining |
|---:|---:|---:|---:|---:|
| 1 | 2 | 2 | 0 | 1 |
| 2 | 0 | 1 | 1 | 0 |
| 3 | 5 | 2 | 0 | 3 |
| 4 | 0 | 2 | 0 | 1 |

Also test an empty schedule through day four, zero population, invalid constructor input, shuffled equivalents, modifying the source config after construction, maximum stock plus one and exactly-full stock. Compare the state before and after a rejected day.

### Verification when authorized

From the repository root run `mise run verify` and `mise run release`. Confirm nonempty discovery and inspect the new case names in each configuration. For a focused rerun after a Debug build use `mise exec -- ctest --preset windows-debug -R "^Aether\." --output-on-failure --no-tests=error`. Run `mise run sandbox` and compare the labeled scenarios.

For performance comparisons use [the benchmark tasks](../Architecture/AetherOverview.md) on the same machine and configuration. The ongoing advance benchmark mostly measures days without deliveries. Add a dense schedule measurement if making claims about scheduling cost. Record commit, configuration, case results, observed reports and unresolved issues before closing 01.1.

**Next** · [01.2 simulation clock](../Architecture/Simulation.md). No calendar or randomness is required for 01.1.
