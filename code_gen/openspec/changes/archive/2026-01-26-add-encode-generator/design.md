## Context
Encode fields map integer values to meaning strings. The generator must add Encode support across Raw/Domain/Facade while staying within the M-V-VM layering and micro-template patterns.

## Goals / Non-Goals
- Goals:
  - Generate Encode handling in Raw/Domain/Facade for C++.
  - Keep ViewModel builders pure and add defensive validation.
  - Apply validWhen/valueRange semantics and use "Unknown" for unmatched mappings.
  - Use byteLength + baseType signedness for the value field type.
  - Rename "Encoding" references to "Encode" in glossary and indexes.
- Non-Goals:
  - No runtime framework changes.
  - No generator main-loop changes.
  - No new Python generator implementation (docs only).

## Decisions
- ViewModel shape: add raw/domain Encode builders that compute `isSigned` from baseType, carry `maps`, `hasMaps`, `meaningFieldName`, validWhen/valueRange metadata, and default Unknown behavior.
- API binding: select signed vs unsigned runtime APIs from baseType via filters or precomputed ViewModel fields, avoiding template-side logic.
- Domain structure: emit `<field>_value` with `byteLengthToCppType(byteLength, isSigned)`, `<field>_meaning` as `std::string`, and `<field>_valid` when validWhen is present (non-nested).
- Conversion behavior:
  - from_raw: gate on validWhen, apply range validation only when valid, resolve meaning from maps, default "Unknown".
  - to_raw: ignore meaning; when invalid write zero, otherwise write value.
- Schema: keep baseType required; make maps optional; allow valueRange for Encode.

## Risks / Trade-offs
- Value field types will differ from legacy test fixtures that use uint64_t for all Encode values; this is accepted per requirement.
- Optional maps may yield "Unknown" even for valid values when no mapping is provided.

## Migration Plan
- None; new capability.

## Open Questions
- None.
