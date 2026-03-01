# Change: Add Encode Generator

## Why
Encode fields are defined in the JSON spec and logic docs but are not supported by the C++ generator yet. We need to implement Encode across Raw/Domain/Facade with the same architecture patterns as UnsignedInt, while applying the clarified rules (baseType required, maps optional, Unknown meaning, validWhen flag).

## What Changes
- Add C++ Encode support in Raw/Domain/Facade via new ViewModel builders, filters, and micro-templates.
- Update Domain Model schema and config parsing to validate Encode (baseType required, maps optional, valueRange supported).
- Update glossary and phase indexes to use the Encode naming consistently.

## Impact
- Affected specs: encode-generator (new)
- Affected code: src/domain_model_schema.js, src/config_parser.js, src/generators/cpp/{raw,domain,facade}/..., src/GLOSSARY.md, src/generators/*/_INDEX.md
