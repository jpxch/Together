# Unreal integration

**Proposal for 02.1–02.3** · Keep the headless simulation executable through the sandbox. Confirm the installed Unreal version, supported compiler and project modules when creating the game. No Unreal module or plugin is assumed here.

| Owner | Responsibility |
|---|---|
| AETHER | Calendar, settlement stock, durable causal history and later persistent identity |
| Unreal gameplay authority | Movement, collision, local encounter timing, hit validation and combat resolution |
| Host integration code | Session lifetime, conversion of accepted outcomes into world changes, saves and replication |
| Client presentation | Camera, input feedback, animation, effects, audio and readable UI |

## First round trip

A player completes a delivery. The host validates the interaction and records one accepted delivery for a defined simulation day. AETHER processes it. The host publishes the report. Both players see the same market stock. A presentation failure can be repaired by refreshing the view. It cannot grant the delivery again.

01.1 only configures scheduled deliveries at construction. A later runtime command is needed for player submissions. Prove the read path first with the existing schedule.

## Lifetime and failure

Create the simulation once per authoritative adventure. Keep map travel from resetting it. Start on a single owner thread. Copy reports into Unreal-owned data before handing them to UI or asynchronous work. Do not retain references into a destroyed world. Translate failures at the boundary. Stop accepting requests before saving and shutting down.

Before linking, verify runtime library, build configuration, compiler compatibility and exception policy. Keep engine-specific types out of public AETHER headers. Decide packaging after a minimal link test.

## Acceptance

Compare day-four results in the standalone sandbox and host. Join late, travel, return and verify no duplicate day or delivery. Repeat in a packaged build. Track compilation, editor play, packaged execution and visual inspection separately.
