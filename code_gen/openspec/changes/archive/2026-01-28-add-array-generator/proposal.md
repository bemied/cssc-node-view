# Change: Add Array generator support

## Why
Array fields are defined in the schema and docs but are not generated in the current Raw/Domain/Facade pipeline. Tests and configs already include Array usage, so generation must be aligned with the documented semantics.

## What Changes
- Add Array ViewModel builders and micro-templates for C++ Raw, Domain, and Facade phases.
- Add array helper filters/globals for element type, element size, and countFromField access paths.
- Extend Facade size calculation to include arrays.
- Add Array semantic validation in src/config_parser.js (countFromField resolution, ordering, greedy element size).

## Impact
- Affected specs: array-generator (new), core-entry-layer (semantic validation).
- Affected code: src/generators/cpp/raw/*, src/generators/cpp/domain/*, src/generators/cpp/facade/*, src/config_parser.js, templates under src/generators/cpp/**/templates/.
