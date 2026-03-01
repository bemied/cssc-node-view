## 1. Implementation
- [x] 1.1 Add Raw Struct ViewModel builder with recursive child ViewModels using existing builders
- [x] 1.2 Register Struct builder in `src/generators/cpp/raw/raw_viewmodel_builder.js`
- [x] 1.3 Add Raw Struct micro-templates (field, deserialize, serialize) that iterate child templates
- [x] 1.4 Add Domain Struct ViewModel builder with validWhen handling and recursive child ViewModels
- [x] 1.5 Register Struct builder in `src/generators/cpp/domain/domain_viewmodel_builder.js`
- [x] 1.6 Add Domain Struct micro-templates (nested type definition, from_raw, to_raw) with validWhen rules
- [x] 1.7 Add naming helpers for Struct types in Raw/Domain filters
- [x] 1.8 Add Facade Struct size template and include Struct fields in Facade ViewModel
- [x] 1.9 Regenerate and compare `tests/generated/struct` output (skipped per user; `tests/configs/test_struct.json` fails schema validation)
- [x] 1.10 Update `src/GLOSSARY.md`、`src/AGENTS.md` and `_INDEX.md` files to use "Struct". (Parallel)
- [x] 1.11 Run generator and tests (if available) to validate output (skipped per user)



