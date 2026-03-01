## MODIFIED Requirements

### Requirement: Input Validation for All New Types
The config_parser SHALL validate required attributes and semantic rules for each field type before any ViewModel builder runs. ViewModel builders SHALL NOT duplicate schema or semantic validation.

#### Scenario: Missing required attribute
- **GIVEN** a SignedInt field missing byteLength
- **WHEN** parseConfig runs
- **THEN** it fails before any ViewModel builder is invoked

#### Scenario: Invalid precision
- **GIVEN** a Float field with precision "half"
- **WHEN** parseConfig runs
- **THEN** it fails with an error listing expected values

#### Scenario: Invalid valueRange format
- **GIVEN** a field with valueRange where min > max
- **WHEN** parseConfig runs
- **THEN** it fails before code generation