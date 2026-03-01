# Change: Add Struct generator support

## Why
Struct fields already exist in the JSON model and tests, but the C++ generator does not yet support recursive Struct handling across Raw/Domain/Facade. This blocks nested protocol definitions from being generated correctly.

## What Changes
- Add Struct ViewModel builders in Raw and Domain with recursive child composition using existing field builders.
- Add Struct micro-templates for Raw/Domain field declaration and conversion/serialization, delegating to existing child templates.
- Extend Facade serialized-size calculation to include Struct fields by summing child sizes recursively.
- Add naming helpers for nested Struct types to match existing test expectations.

## Impact
- Affected specs: `struct-generator` (new)
- Affected code: `src/generators/cpp/raw`, `src/generators/cpp/domain`, `src/generators/cpp/facade`
