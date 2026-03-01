## 1. Implementation
- [x] 1.1 Add a semantic validation stage in `src/config_parser.js` that enforces fieldName non-empty, valueRange min<=max, validWhen reference resolution, bitfield subField bounds, and Encode map uniqueness; call it from `parseConfig` and `parseConfigFromString`.
- [x] 1.2 Remove explicit validation logic from all ViewModel builders and `src/generators/cpp/domain/bitfield_expander.js`, updating comments to state inputs are trusted.
- [x] 1.3 Validate by parsing a representative set of configs (including Encode and Bitfield) and run `openspec validate refactor-builder-validation --strict`.
