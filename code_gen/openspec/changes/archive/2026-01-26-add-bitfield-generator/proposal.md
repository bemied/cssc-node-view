# Change: Add Bitfield Generator

## Why
Bitfield is defined in the JSON spec and logic docs, but the C++ generator has no Bitfield implementation. This blocks bitfield configs and tests from using the new generator.

## What Changes
- Add C++ Raw/Domain/Facade Bitfield generation following the UnsignedInt gold standard.
- Expand Bitfield into nested Domain structs with subfield values and optional meaning strings (maps).
- Support validWhen that references bitfield subfields during Domain conversion and serialization.
- Add Bitfield micro-templates, ViewModel builders, and filter mappings; update phase indexes.

## Impact
- Affected specs: new `bitfield-generator` capability
- Affected code: `src/generators/cpp/{raw,domain,facade}/`, templates, filters, indexes
- Tests: `tests/configs/test_bitfield.json`, `tests/test_runner/test_bitfield.cpp`
