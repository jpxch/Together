# Reproducible simulation

**Observed** · Configuration exposes a 64-bit seed. The current daily loop uses no randomness. No replay or save system is established by that field.

**Proposal** · For a fixed rules version, initial state and ordered accepted inputs, reproduce the same discrete AETHER reports and durable state. Keep rendering, network arrival timing and Unreal physics outside that guarantee.

## Rules for the first slice

- Process scheduled days in ascending order. Combine same-day food deliveries by checked addition. Input order cannot alter food totals.
- Make future event order explicit using simulation time, phase and stable sequence. Do not use hash iteration, wall time or pointer order to break ties.
- Validate before committing. An unsuccessful advance cannot silently consume an event.
- When randomness is introduced, specify the generator, sampling algorithm and version. Separate streams when unrelated draws could alter world history.
- A future save must preserve time remainder, pending events, ID allocation, relevant random state and rules version. A seed alone cannot recover an altered world.

## Evidence

| Experiment | Compare |
|---|---|
| Shuffle a delivery schedule | Every report field |
| Interleave two worlds | Each with its own uninterrupted run |
| Pause before a same-day group | Restored execution with uninterrupted execution |
| Retry a rejected command | State, pending events and resource totals |
| Change compiler configuration | Discrete report values for the same fixture |

Start with direct field comparisons in Catch2. If results diverge, report the first differing day, input and field. Save and replay cases become executable once supported. Record incompatible rule changes and provide a migration or explicit rejection before loading older saves.
