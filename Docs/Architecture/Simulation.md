# Simulation and time

**Observed** · `World::AdvanceDay()` increments the day, applies nine food on day four, consumes up to one meal per resident and returns a report by value. Unmet meals do not change population. `GetSettlement()` returns a reference to live state. Copy it for a historical snapshot.

## Next contract

[01.1](../Production/Milestones.md) moves the delivery schedule into world-owned data. For each successful day, opening stock plus delivered food equals consumed food plus closing stock. Consumed food plus unmet meals equals population. Check sums in a wider type.

## Proposed clock for 01.2

Use one authoritative calendar for the shared adventure. Start with a configurable four real hours per 24-hour game day. At that setting ten real minutes advance one game hour. Treat the 144-day year as an experiment. It would still require 576 uninterrupted real hours per year.

- Feed elapsed time explicitly. Accumulate integer units and carry the remainder across frames and saves.
- Keep world day indexing explicit. Day zero is initialization. Resolve each completed daily interval once, starting with report one.
- Give sleep, travel, training and agreed skips the same event ordering as ordinary advancement. Do not skip intervening deliveries or decisions.
- Both active players approve substantial skips. Stop at a chosen interruption boundary and report what changed. Default to paused when nobody is present pending an offline policy.
- Keep real-time combat cooldowns separate from calendar acceleration.

## Checks

Advance four hours in one call and in uneven chunks. Compare day, remainder and reports. Save just before midnight, restore and cross once. Repeat over day four. Compare a seven-day skip to seven ordinary days. Declining a skip must change nothing.

**Open** · Calendar length, seasonal rules, aging rates and how inactive regions catch up. Tune against [everyday life](../Design/Civilization.md) before fixing them in a save format.
