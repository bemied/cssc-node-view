## Context
- Struct is present in `src/domain_model_schema.js` and `src/config_parser.js`, but generator layers do not implement recursive Struct output.
- `docs/logic/Struct.md` documents the current gap for nested Struct conversion and serialization.
- The expected naming style is demonstrated in `tests/generated/struct/teststructprotocol_parser.h`.

## Goals / Non-Goals
- Goals:
  - Implement recursive Struct handling across Raw, Domain, and Facade layers.
  - Reuse existing field builders and micro-templates for child fields (no new per-type logic).
  - Keep naming consistent with current generator conventions and tests.
- Non-Goals:
  - Change config parser semantics or schema.
  - Add new runtime framework APIs.
  - Change behavior of non-Struct field types.

## Decisions
- Nested Struct types are emitted as named types:
  - Raw type: `ProtocolName_<StructFieldName>_Raw`
  - Domain type: `ProtocolName_<StructFieldName>`
  - `ProtocolName` is PascalCase, `StructFieldName` preserves underscores with first character uppercased.
- Struct templates only orchestrate iteration and scoping; child fields are rendered via existing field templates.
- Struct validWhen follows the existing pattern:
  - When valid, convert children normally.
  - When invalid, set `{field}_valid = false` (when not a nested ref) and keep default-constructed values.

## Alternatives considered
- Anonymous inline struct definitions: rejected (inconsistent naming, harder reuse).
- New runtime APIs for Struct conversion: rejected (violates "reuse existing code" constraint).

## Risks / Trade-offs
- Deep nesting can increase header size; mitigate by keeping templates minimal and reusing child templates.

## Migration Plan
- No config/schema changes required.
- Regenerate Struct test output to confirm naming and recursion.

## Open Questions
- None.
