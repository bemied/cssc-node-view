## MODIFIED Requirements
### Requirement: Semantic Validation Stage
The config parser SHALL perform semantic validation after schema validation and before returning the Domain Model.

Rules:
- fieldName is a non-empty string.
- validWhen.field resolves to an existing field path (including bitfield subfields).
- valueRange entries satisfy min <= max with type-consistent bounds.
- Bitfield subFields satisfy startBit <= endBit and endBit < byteLength * 8.
- Encode map values are unique within a field.
- Array countFromField resolves to an existing field path and refers to an integer-like field (UnsignedInt, SignedInt, MessageId) or a Bitfield subField.
- Array countFromField MUST reference a field defined earlier in the same containing scope.
- Array bytesInTrailer requires element size to be statically known; variable-length String (length=0) or dynamic/greedy nested Arrays are invalid; Struct elements are allowed only when all descendants are fixed-size.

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

#### Scenario: Array countFromField missing
- **GIVEN** an Array with countFromField referencing a non-existent path
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the missing reference

#### Scenario: Array countFromField points to non-integer
- **GIVEN** an Array with countFromField referencing a String field
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the countFromField path

#### Scenario: Array countFromField references later field
- **GIVEN** an Array whose countFromField references a field defined after the array in the same scope
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the ordering constraint

#### Scenario: Greedy array element size not fixed
- **GIVEN** an Array with bytesInTrailer and a variable-length element (String length=0 or dynamic/greedy nested Array)
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the Array element
