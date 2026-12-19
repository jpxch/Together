# Persistent identity

**Proposal for 01.3** · Start with one person who changes bodies while a second person remembers them. The current settlement count has no individual records.

## Ownership

| Record | Lifetime | Minimum information |
|---|---|---|
| Soul | Across incarnations | Stable ID, known skills, current body reference if embodied |
| Body | One physical existence | Stable ID, form, condition and capabilities |
| Relationship | Across changes of form | Participant IDs, type and relevant history |
| Player binding | Across network sessions | Authorized player and controlled soul |

Allocate IDs within a saved universe. Keep a display name, memory address, vector position and live Unreal actor out of persistent references. A controller disconnect does not destroy a soul. A temporarily disembodied soul can have no body.

## First transition

1. Resolve the current soul and expected old body. Reject stale requests.
2. Validate the proposed form, resource costs, equipment disposition and destination.
3. Prepare the replacement and changes to references before retiring the old body.
4. Commit once. Emit the transition with both IDs and a stable event identifier. Rebuild presentation from committed state.

A failed transition leaves the original body and inventory intact. Duplicate requests return the existing result or a clear stale response. Do not infer possession, simultaneous bodies or independent companion souls until those story rules are settled.

## Verification

Save and restore a changed individual. Resolve the same relationship, a new body and a retained discipline. Verify the old body's movement privileges are gone. Test missing references, duplicate active ownership and a repeated transition. Define aggregate versus named population accounting before adding residents to the current settlement total.

See [soul rules](../Design/SoulsAndIdentity.md).
