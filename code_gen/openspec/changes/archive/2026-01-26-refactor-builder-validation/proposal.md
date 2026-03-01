# Change: Refactor Builder Validation

## Why
The builder audit report shows repeated schema-level checks scattered across ViewModel builders. This duplicates config_parser + schema validation, increases maintenance cost, and fragments semantic validation rules.

## What Changes
- Centralize all validation in `src/config_parser.js`, including a semantic validation stage for cross-field rules.
- Remove explicit validation/throw logic from all ViewModel builders and related helpers so they become pure transforms.
- Update specs to reflect validation ownership shifting to config_parser.

## Impact
- Affected specs: core-entry-layer, code-generation, encode-generator, unsigned-int-generator, bitfield-generator
- Affected code: `src/config_parser.js`, `src/generators/cpp/raw/*_builder.js`, `src/generators/cpp/domain/*_builder.js`, `src/generators/cpp/domain/bitfield_expander.js`, `src/generators/cpp/{raw,domain}/raw_viewmodel_builder.js`