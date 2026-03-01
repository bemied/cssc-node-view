## Context
ViewModel builders currently re-implement schema checks (fieldName/type/byteLength, validWhen, valueRange, maps). The audit recommends trusting config_parser + schema and consolidating semantic rules in one place.

## Goals / Non-Goals
- Goals:
  - Centralize schema and semantic validation in config_parser.
  - Remove redundant validation logic from all ViewModel builders.
  - Keep builders as pure transformations that assume valid inputs.
- Non-Goals:
  - No runtime framework changes.
  - No changes to generator main loops or template logic.
  - No new field types.

## Decisions
- Add `validateSemanticRules(domainModel)` in `src/config_parser.js`, invoked after schema validation and before returning the Domain Model.
- Semantic checks include:
  - `fieldName` must be non-empty.
  - `valueRange` must have min <= max with type-consistent bounds.
  - `validWhen.field` must resolve to an existing field path (including bitfield subfields).
  - Bitfield subFields must satisfy startBit <= endBit and endBit < byteLength*8.
  - Encode map values must be unique per field.
- Remove explicit validation and custom error throws from all ViewModel builders and `bitfield_expander.js`.
- Keep error reporting in config_parser with field path context to retain debuggability.

## Risks / Trade-offs
- Validation errors move to config_parser, so error messages and call sites change.
- Missing semantic checks in config_parser would allow invalid data to reach builders.

## Migration Plan
- No migration steps required for generated output; this is internal validation refactor.

## Open Questions
- None.