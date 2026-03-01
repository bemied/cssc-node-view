## MODIFIED Requirements

### Requirement: Bitfield ViewModel Trusts Parser
Bitfield ViewModel builders SHALL assume inputs have been validated by config_parser and SHALL NOT duplicate schema or semantic validation (fieldName, type, byteLength, subFields, maps). Builders only compute expansion metadata.

#### Scenario: Builder assumes validated input
- **GIVEN** a Domain Model produced by config_parser with a valid Bitfield
- **WHEN** the Bitfield ViewModel builder runs
- **THEN** it expands subFields without performing validation checks
