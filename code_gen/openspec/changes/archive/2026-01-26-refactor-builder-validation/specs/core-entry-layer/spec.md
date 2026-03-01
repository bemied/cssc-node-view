## ADDED Requirements

### Requirement: Semantic Validation Stage
The config parser SHALL perform semantic validation after schema validation and before returning the Domain Model.

Rules:
- fieldName is a non-empty string.
- validWhen.field resolves to an existing field path (including bitfield subfields).
- valueRange entries satisfy min <= max with type-consistent bounds.
- Bitfield subFields satisfy startBit <= endBit and endBit < byteLength * 8.
- Encode map values are unique within a field.

#### Scenario: valueRange min > max
- **GIVEN** a field with valueRange [{min: 10, max: 5}]
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the field path

#### Scenario: validWhen reference missing
- **GIVEN** a field with validWhen.field referencing a non-existent path
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the missing reference

#### Scenario: Bitfield subField out of range
- **GIVEN** a Bitfield with byteLength 1 and a subField endBit 9
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the bitfield and subField

#### Scenario: Encode maps duplicate values
- **GIVEN** an Encode field whose maps contain duplicate values
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the duplicate value