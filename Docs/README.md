# Together in This World and the Next

A cooperative action JRPG about building a shared life in a world that changes while you are away. AETHER is its standalone simulation engine.

**Start here** · Read the [vision](Design/GameVision.md), walk through [one playable evening](Production/VerticalSlice.md), then use the [01.1 implementation handoff](Production/Milestones.md). For the existing C++ project, open the [engineering guide](Architecture/AetherOverview.md).

## How to read this handbook

**Direction** records creative choices from the design discussions. **Proposal** identifies a candidate implementation, scene or tuning value. Examples and working names may change. **Observed** describes inspected source at the stated revision. Only accepted [architecture records](ADR/0001-standalone-engine-language.md) establish formal technical decisions. A roadmap entry is not evidence of working software.

## Production

- [Production roadmap](Production/Roadmap.md)
- [Milestones and implementation handoff](Production/Milestones.md)
- [First playable slice — the return trip](Production/VerticalSlice.md)

## Design

- [Together in This World and the Next](Design/GameVision.md)
- [Core pillars](Design/CorePillars.md)
- [World and universe](Design/WorldAndUniverse.md)
- [Reincarnation](Design/Reincarnation.md)
- [Souls and identity](Design/SoulsAndIdentity.md)
- [Evolution](Design/Evolution.md)
- [Skills and abilities](Design/SkillsAndAbilities.md)
- [Magic](Design/Magic.md)
- [Combat](Design/Combat.md)
- [Cooperative play](Design/CooperativeGameplay.md)
- [Civilization and everyday life](Design/Civilization.md)
- [Companions and the Voice of the World](Design/Companions.md)
- [The Sanctuary](Design/Sanctuary.md)
- [Progression](Design/Progression.md)

## Architecture

- [AETHER engineering guide](Architecture/AetherOverview.md)
- [Simulation and time](Architecture/Simulation.md)
- [Persistent identity](Architecture/Identity.md)
- [Reproducible simulation](Architecture/Determinism.md)
- [Shared-world ownership](Architecture/Multiplayer.md)
- [Unreal integration](Architecture/UnrealIntegration.md)

## Maintaining the handbook

Update the owning page when a rule changes. Link to it from related pages. Record verified outcomes and outstanding failures in the milestone handoff. Keep examples separate from canon. Document significant accepted technical changes in a new ADR with consequences and links to earlier decisions.

Keep personal surprises and identifying material out of distributable content. No public release or multiplayer service is assumed.
