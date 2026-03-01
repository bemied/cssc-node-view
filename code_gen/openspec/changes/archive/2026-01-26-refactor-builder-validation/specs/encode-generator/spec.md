## RENAMED Requirements
- FROM: `### Requirement: Encode ViewModel Validation`
- TO: `### Requirement: Encode ViewModel Trusts Parser`

## MODIFIED Requirements

### Requirement: Encode ViewModel Trusts Parser
Encode ViewModel builders SHALL assume inputs have been validated by config_parser and SHALL NOT duplicate schema or semantic validation (fieldName, baseType, byteLength, maps, valueRange, validWhen).

#### Scenario: Builder assumes validated input
- **GIVEN** a Domain Model produced by config_parser with a valid Encode field
- **WHEN** the Encode ViewModel builder runs
- **THEN** it builds the ViewModel without performing validation checks