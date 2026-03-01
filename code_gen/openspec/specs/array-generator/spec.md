# array-generator Specification

## Purpose
TBD - created by archiving change add-array-generator. Update Purpose after archive.
## Requirements
### Requirement: Array Raw Layer Generator
The system SHALL generate Raw-layer members for Array fields as std::vector and SHALL generate parsing/serialization loops for static, dynamic, and greedy length modes.

Constraints:
- Raw layer ignores validWhen and business validation.
- Static count: parse exactly `count` elements; serialize requires vector.size() == count.
- Dynamic count: parse `countFromField` value; serialize requires vector.size() == countFromField value.
- Greedy (bytesInTrailer): available = remaining_bytes - bytesInTrailer; fail if remaining_bytes < bytesInTrailer or available is not aligned to element_size; parse available/element_size elements; serialize writes vector length elements with no size check.
- Element parsing/serialization SHALL reuse existing element micro-templates; Struct elements are expanded recursively.

#### Scenario: Static count parse uses count
- **GIVEN** an Array with count = 3
- **WHEN** generating Raw deserialize code
- **THEN** the code loops exactly 3 times to parse elements

#### Scenario: Dynamic count uses referenced field path
- **GIVEN** an Array with countFromField "header.item_count"
- **WHEN** generating Raw deserialize code
- **THEN** the code reads the count from the referenced field path

#### Scenario: Greedy alignment error
- **GIVEN** a greedy Array where available bytes are not aligned to element_size
- **WHEN** parsing Raw data
- **THEN** the generated code returns failure

#### Scenario: Raw layer ignores validWhen
- **GIVEN** an Array with validWhen configured
- **WHEN** generating Raw code
- **THEN** the generated code reads and writes the array unconditionally

---

### Requirement: Array Domain Layer Generator
The system SHALL generate Domain-layer std::vector fields for Array types and provide from_raw/to_raw conversions.

Constraints:
- Domain struct members use std::vector<element_domain_type>.
- from_raw converts each element for all arrays.
- If validWhen is configured and not satisfied, from_raw SHALL set <field>_valid=false and skip element business logic (valueRange/unit/scale) while preserving element data.
- to_raw ignores <field>_valid and always serializes the array data; static/dynamic arrays still enforce size checks.

#### Scenario: validWhen false marks invalid but preserves data
- **GIVEN** an Array with validWhen that is not satisfied
- **WHEN** running from_raw
- **THEN** <field>_valid is false and the vector is populated with element data without business validation

#### Scenario: Dynamic array conversion uses countFromField
- **GIVEN** an Array with countFromField referencing a header field
- **WHEN** running from_raw
- **THEN** the Domain array contains exactly that many converted elements

#### Scenario: to_raw ignores validWhen flag
- **GIVEN** a static Array with validWhen false
- **WHEN** running to_raw
- **THEN** the Raw array is serialized from the Domain array data and size checks still apply

---

### Requirement: Array Facade Size Calculation
The Facade size calculation SHALL include Array sizes based on mode and element sizes.

Rules:
- Static: size += count * element_size.
- Dynamic: size += countFromField value * element_size.
- Greedy: size += vector.size() * element_size.
- Variable-length element types are handled by iterating elements and summing per-element sizes via existing size templates.

#### Scenario: Static Array adds fixed size
- **GIVEN** an Array with count = 4 and element_size = 2
- **WHEN** generating size calculation
- **THEN** the Facade adds 8 to the total size

#### Scenario: Dynamic Array uses countFromField value
- **GIVEN** an Array with countFromField "header.item_count" = 5
- **WHEN** generating size calculation
- **THEN** the Facade adds 5 * element_size

#### Scenario: Variable-length elements iterate sizes
- **GIVEN** an Array of variable-length Strings
- **WHEN** generating size calculation
- **THEN** the Facade sums element sizes in a loop

---

### Requirement: Array Micro-Template Architecture
The generator SHALL provide Array micro-templates for Raw, Domain, and Facade phases, and reference them via `{% include %}`.

Required templates:
- Raw: `array_field.h.njk`, `array_deserialize.cpp.njk`, `array_serialize.cpp.njk`
- Domain: `array_field.h.njk`, `array_from_raw.cpp.njk`, `array_to_raw.cpp.njk`
- Facade: `array_size.cpp.njk`

#### Scenario: Array templates included
- **GIVEN** a protocol with Array fields
- **WHEN** rendering main templates
- **THEN** Array micro-templates are included via `{% include %}`

---

### Requirement: Array ViewModel Trusts Parser
Array ViewModel builders SHALL assume inputs have been validated by config_parser and SHALL NOT duplicate schema or semantic validation (length mode, countFromField path, element size rules). Builders only compute metadata for templates.

#### Scenario: Builder assumes validated input
- **GIVEN** a Domain Model produced by config_parser with a valid Array field
- **WHEN** the Array ViewModel builder runs
- **THEN** it computes metadata without performing validation checks

