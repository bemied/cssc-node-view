## RENAMED Requirements
- FROM: `### Requirement: UnsignedInt ViewModel Validation`
- TO: `### Requirement: UnsignedInt ViewModel Trusts Parser`

## MODIFIED Requirements

### Requirement: UnsignedInt ViewModel Trusts Parser
UnsignedInt ViewModel builders SHALL assume inputs have been validated by config_parser and SHALL NOT duplicate schema validation (fieldName, type, byteLength).

#### Scenario: Builder assumes validated input
- **GIVEN** a Domain Model produced by config_parser with a valid UnsignedInt field
- **WHEN** the UnsignedInt ViewModel builder runs
- **THEN** it builds the ViewModel without performing validation checks