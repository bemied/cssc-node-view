## 1. Implementation
- [x] 1.1 Update `src/domain_model_schema.js` and `src/config_parser.js` to validate Encode baseType, optional maps, and optional valueRange. (Blocks 1.2)
- [x] 1.2 Add Encode Raw/Domain ViewModel builders and register them in the phase viewmodel builders. (Depends on 1.1)
- [x] 1.3 Extend Raw/Domain filters for Encode API binding and type mapping. (Parallel with 1.2)
- [x] 1.4 Add Encode micro-templates for Raw/Domain/Facade and wire them via `{% include %}`. (Depends on 1.2/1.3)
- [x] 1.5 Update `src/GLOSSARY.md` and `_INDEX.md` files to use "Encode". (Parallel)
- [x] 1.6 Validation: generate code from `tests/configs/test_encode.json`, attempt to run relevant tests (cmake not available), and run `openspec validate add-encode-generator --strict`.
