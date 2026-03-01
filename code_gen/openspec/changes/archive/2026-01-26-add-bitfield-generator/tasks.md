## 1. Implementation
- [x] 1.1 Add Raw Bitfield ViewModel builder with validation (byteLength, subFields, bit ranges) and register in `src/generators/cpp/raw/raw_viewmodel_builder.js`.
- [x] 1.2 Add Domain Bitfield ViewModel builder (including subfield metadata and maps) and register in `src/generators/cpp/domain/domain_viewmodel_builder.js`.
- [x] 1.3 Implement `src/generators/cpp/domain/bitfield_expander.js` to compute subfield metadata (bitLength, mask strategy). (depends on 1.2)
- [x] 1.4 Update filters and helpers for Bitfield API mapping and validWhen subfield references (`src/generators/cpp/raw/raw_filters.js`, `src/generators/cpp/domain/domain_filters.js`, Domain templates). (depends on 1.1, 1.2)
- [x] 1.5 Add Bitfield micro-templates for Raw/Domain/Facade and include them via `{% include %}` in main templates.
- [x] 1.6 Update `_INDEX.md` files in `src/generators/cpp/raw`, `src/generators/cpp/domain`, and `src/generators/cpp/facade` to list Bitfield assets.
- [x] 1.7 Generate code for `tests/configs/test_bitfield.json` and inspect output against `tests/generated/bitfield/testbitfieldprotocol_parser.h`.
- [x] 1.8 Run the Bitfield test in `tests/test_runner` and confirm it passes. (skipped per user request: no tests)
