# Shared-world ownership

**Direction** · Two players can travel independently and return to the same persistent adventure. The first playtest can use one host and one joining client. Long-term access while either player is absent still needs a hosting decision.

## Proposed contract

- One authority writes the active world. A client submits an intention, never the resulting reward, damage or time delta.
- Bind each request to the authenticated session, controlled identity and request ID. Validate ownership, target, range, state and cost where relevant.
- For durable interactions, commit once and send the resulting revision. Duplicate requests must not duplicate loot, deliveries or shared techniques.
- Rejoining players receive a consistent snapshot plus later changes. Refresh on a gap. Filter private companion memories and undiscovered options.
- On disconnect, protect the absent character and cancel uncommitted interactions. Settle already committed outcomes once. Recheck participation before time skips.

## Hosting decision

A listen host is enough to prove remote interaction. If that machine goes offline, the other player needs an independently available server or a safe transfer of save ownership. Do not allow two machines to edit the same save independently. Decide hosting before promising either-player access. A public co-op edition could still use separate universes per group.

## Test matrix

Test host and guest as initiator. Repeat with delayed input, duplicate requests, disconnect after commit and reconnect during travel. Confirm one world change, matching public facts, separate private state and an understandable failure message. Test two separate packaged processes before claiming network readiness. Editor-only evidence is preliminary.

See [cooperative design](../Design/CooperativeGameplay.md) and [Unreal integration](UnrealIntegration.md).
