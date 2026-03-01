## Context
Array is defined in docs/logic/Array.md and docs/json spec.md, but Raw/Domain/Facade generators do not implement it. We need Array generation consistent with existing UnsignedInt patterns, std::vector usage, and validWhen semantics.

## Goals / Non-Goals
- Goals:
  - Implement Array across Raw/Domain/Facade using std::vector<T>.
  - Support static count, countFromField, and bytesInTrailer (greedy) modes.
  - Support nested element types and reuse existing element micro-templates.
  - Keep validation in src/config_parser.js.
- Non-Goals:
  - Introduce new runtime APIs for arrays.
  - Add performance optimizations beyond current patterns.

## Decisions
- Storage: Raw and Domain store arrays as std::vector<element_type>.
- ViewModel shape: Array ViewModels include lengthMode (static|dynamic|greedy), count/countFromFieldPath/bytesInTrailer, element ViewModel, and element size metadata (fixed vs variable).
- Access paths: add raw/domain helpers to build countFromField access paths using the same dotted path semantics as validWhen.
- Raw parsing:
  - Static: loop count times.
  - Dynamic: loop countFromField value from the raw data.
  - Greedy: available = remaining_bytes - bytesInTrailer; require alignment to element_size; loop available / element_size.
- Domain conversion:
  - validWhen false -> set <field>_valid=false, preserve array data, and skip business logic (valueRange/unit/scale) during element conversion.
  - validWhen true -> convert each element with existing element templates (including business logic).
  - to_raw ignores <field>_valid and always serializes the array data; size checks for static/dynamic still apply.
- Greedy constraints: element size must be statically computable; config_parser enforces (no variable-length String, no dynamic/greedy nested Arrays; Struct must be fixed-size).
- Size calculation: Facade size uses count/countFromField or vector length; for variable-length elements iterate elements and sum per-element sizes via existing size templates.

## Risks / Trade-offs
- Element size inference adds complexity; mitigated by strict greedy validation in config_parser.
- Nested arrays increase template recursion depth; reuse existing templates to keep logic minimal.

## Migration Plan
- Additive change only; no migration steps.

## Open Questions
- None.
