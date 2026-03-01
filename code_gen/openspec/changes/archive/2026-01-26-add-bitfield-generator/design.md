## Context
- Bitfield exists in `docs/logic/Bitfield.md` and `docs/json spec.md`.
- Current generator lacks Bitfield support; UnsignedInt is the gold standard.
- Domain output must match the `TestBitfieldProtocolResult` shape (nested struct, uint64_t subfields, optional meaning strings).

## Goals / Non-Goals
- Goals:
  - Raw layer reads/writes Bitfield as an unsigned integer with byteLength mapping.
  - Domain layer expands Bitfield into subfields and populates meaning strings from maps.
  - validWhen supports `field.subfield` references using expanded values.
  - Metadata-only handling for scale/unit (no arithmetic).
- Non-Goals:
  - Runtime framework bitfield helpers.
  - Scale/unit conversion for Bitfield subfields.
  - Overlap or ordering validation beyond basic bounds checks.

## Decisions
- Store subfield values as `uint64_t` in Domain structs for consistent masking and packing.
- In Domain from_raw, compute `bitLength = endBit - startBit + 1` and extract values via shifts/masks; handle 64-bit masks with `~0ULL` to avoid undefined shifts.
- For validWhen on Bitfield fields, guard unpacking and packing using the condition; when invalid, zero subfields and clear meaning strings.
- For validWhen references to bitfield subfields, use Domain access paths (expanded values) rather than Raw paths.
- Restrict Bitfield byteLength to 1, 2, 4, or 8 to align with existing integer API bindings.

## Risks / Trade-offs
- Mask generation for 64-bit spans must avoid `1ULL << 64` overflow; templates must branch.
- validWhen using expanded values relies on field order; referenced bitfields must appear earlier in the field list.
- Metadata-only scale/unit may surprise users; document as current limitation.

## Migration Plan
- No data migration. Regenerate code for protocols using Bitfield.

## Open Questions
- None.
