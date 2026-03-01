## 1. Core validation
- [x] 1.1 Add Array semantic validation rules in src/config_parser.js
- [ ] 1.2 Add/adjust negative test configs for Array validation failures（未执行）

## 2. Raw phase
- [x] 2.1 Add raw_array_builder.js and register in raw_viewmodel_builder.js and raw_struct_builder.js
- [x] 2.2 Extend raw_filters.js with Array helpers (element type, countFromField path)
- [x] 2.3 Add Raw Array micro-templates (field/deserialize/serialize)
- [x] 2.4 Update src/generators/cpp/raw/_INDEX.md

## 3. Domain phase
- [x] 3.1 Add domain_array_builder.js and register in domain_viewmodel_builder.js and domain_struct_builder.js
- [x] 3.2 Extend domain_filters.js with Array helpers
- [x] 3.3 Add Domain Array micro-templates (field/from_raw/to_raw) with validWhen semantics per GLOSSARY (set _valid, preserve data, skip business logic)
- [x] 3.4 Update src/generators/cpp/domain/_INDEX.md

## 4. Facade phase
- [x] 4.1 Extend facade_generator buildFacadeFieldViewModel to include Array metadata
- [x] 4.2 Add array_size.cpp.njk and register via template include
- [x] 4.3 Update src/generators/cpp/facade/_INDEX.md

## 5. Validation
- [ ] 5.1 Regenerate code for tests/configs/test_array.json and compare behaviors（未执行）
- [ ] 5.2 Run Array-related tests if available (test_array, checksum array)（未执行）
