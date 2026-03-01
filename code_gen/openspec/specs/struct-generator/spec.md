# struct-generator Specification

## Purpose
TBD - created by archiving change add-struct-generator. Update Purpose after archive.
## Requirements
### Requirement: Struct ViewModel Composition
The Struct ViewModel builder SHALL produce a ViewModel with `fieldType: "Struct"` and a `fields` array of child ViewModels built by existing field builders, preserving field order.

#### Scenario: Struct ViewModel contains child ViewModels
- **GIVEN** a Struct field with two child fields in the Domain Model
- **WHEN** the Struct ViewModel builder runs
- **THEN** the resulting ViewModel contains `fields` with two child ViewModels in the same order
- **AND** `fieldType` is "Struct"

### Requirement: Struct Type Naming
The generator SHALL name nested Struct types consistently with existing conventions.

#### Scenario: Raw and Domain nested struct names
- **GIVEN** protocol name "TestStructProtocol" and Struct field "basic_header"
- **WHEN** generating nested Struct type names
- **THEN** the Raw nested type name is `TestStructProtocol_Basic_header_Raw`
- **AND** the Domain nested type name is `TestStructProtocol_Basic_header`

### Requirement: Struct Raw Layer Generator
The generator SHALL emit Raw-layer Struct types and recursive parse/serialize logic by delegating to existing field templates, and SHALL ignore validWhen in Raw.

#### Scenario: Raw ignores validWhen for Struct
- **GIVEN** a Struct field with validWhen
- **WHEN** generating Raw parse/serialize code
- **THEN** the code parses and serializes all child fields without conditional gating

### Requirement: Struct Domain Layer Generator
The generator SHALL emit Domain-layer Struct types and recursive from_raw/to_raw conversions, applying validWhen at the Struct level.

#### Scenario: Struct validWhen false skips child conversion
- **GIVEN** a Struct field with validWhen referencing a top-level field
- **AND** the condition is false
- **WHEN** `from_raw()` runs
- **THEN** `{field}_valid` is set to false
- **AND** child conversions and validations are skipped

### Requirement: Struct Facade Size Calculation
The Facade size calculation SHALL include Struct fields by summing child field sizes using existing size templates.

#### Scenario: Struct size includes variable-length child
- **GIVEN** a Struct field that contains a variable-length String child
- **WHEN** `get_{protocol}_serialized_size()` is generated
- **THEN** the Struct size contribution uses the String size template for that child

### Requirement: Struct Micro-Template Architecture
The generator SHALL use Struct-specific micro-templates and include them from main templates.

#### Scenario: Struct templates are included
- **GIVEN** a protocol that includes a Struct field
- **WHEN** rendering Raw/Domain/Facade templates
- **THEN** Struct micro-templates are included via `{% include %}`

