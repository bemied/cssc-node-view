## ADDED Requirements

### Requirement: Bitfield Raw Layer Generator
The system SHALL generate Raw-layer members for Bitfield fields as unsigned integers with byteLength mapping, and SHALL use runtime API bindings for unsigned integers.

Constraints:
- Use `deserialize_unsigned_int_generic<T>` and `serialize_unsigned_int_generic<T>`.
- Ignore validWhen in the Raw layer.

#### Scenario: 1-byte Bitfield raw deserialize
- **GIVEN** a Bitfield with byteLength 1
- **WHEN** generating Raw deserialize code
- **THEN** the code calls `deserialize_unsigned_int_generic<uint8_t>`

#### Scenario: 2-byte Bitfield raw serialize
- **GIVEN** a Bitfield with byteLength 2
- **WHEN** generating Raw serialize code
- **THEN** the code calls `serialize_unsigned_int_generic<uint16_t>`

#### Scenario: Raw layer ignores validWhen
- **GIVEN** a Bitfield with validWhen configured
- **WHEN** generating Raw code
- **THEN** the generated code reads and writes the field unconditionally

---

### Requirement: Bitfield ViewModel Validation
The ViewModel builders SHALL validate Bitfield inputs and fail fast with clear errors.

Validation rules:
- fieldName is a non-empty string
- type is `Bitfield`
- byteLength is one of 1, 2, 4, 8
- subFields is a non-empty array
- each subField has name, startBit, endBit, with startBit <= endBit and within 0..(byteLength*8-1)
- maps entries include integer value and string meaning

#### Scenario: Subfield out of range
- **GIVEN** a Bitfield with byteLength 1 and a subField endBit 9
- **WHEN** building the ViewModel
- **THEN** the builder throws an error referencing the field and invalid bit range

#### Scenario: Missing subFields
- **GIVEN** a Bitfield with no subFields
- **WHEN** building the ViewModel
- **THEN** the builder throws an error indicating subFields are required

---

### Requirement: Bitfield Domain Structure
The Domain layer SHALL expand each Bitfield into a nested struct of subfields.

Structure rules:
- Each subfield value uses `uint64_t`
- For each subfield with maps, include a `<name>_meaning` string field
- The Domain struct SHALL NOT add a `_valid` flag for Bitfield fields

#### Scenario: Maps create meaning fields
- **GIVEN** a Bitfield subField with maps
- **WHEN** generating the Domain struct
- **THEN** the struct includes a `<subfield>_meaning` string member

#### Scenario: Domain output matches TestBitfieldProtocolResult shape
- **GIVEN** the `tests/configs/test_bitfield.json` definition
- **WHEN** generating the Domain struct
- **THEN** the Bitfield fields match the nested layout in `TestBitfieldProtocolResult`

---

### Requirement: Bitfield Domain Conversion
The Domain conversion SHALL unpack and pack Bitfield values.

Rules:
- from_raw extracts subfield values by shifting and masking the raw integer
- from_raw sets meaning strings by matching maps; unmatched values yield empty string
- validWhen on Bitfield fields gates unpacking; when invalid, subfields are zeroed and meaning strings cleared
- to_raw packs subfield values into a raw integer; meaning strings are ignored
- scale/unit on subFields are metadata-only and SHALL NOT change values

#### Scenario: Cross-byte unpack and pack
- **GIVEN** a Bitfield with byteLength 2 and a subField spanning bits 4-13
- **WHEN** generating from_raw and to_raw
- **THEN** the code shifts by 4 and masks 10 bits for both directions

#### Scenario: validWhen false zeros subfields
- **GIVEN** a Bitfield with validWhen that is not satisfied
- **WHEN** running from_raw
- **THEN** the subfield values are set to zero and meaning strings set to empty

#### Scenario: validWhen references a bitfield subField
- **GIVEN** a field with validWhen `field.subfield`
- **WHEN** generating from_raw
- **THEN** the condition uses the expanded Domain subfield value rather than Raw storage

---

### Requirement: Bitfield Filter/API Binding
Filters SHALL map Bitfield operations to the unsigned integer runtime APIs.

#### Scenario: Raw API mapping
- **GIVEN** a Bitfield field type
- **WHEN** resolving the Raw deserialize API
- **THEN** the filter returns `deserialize_unsigned_int_generic`

---

### Requirement: Bitfield Micro-Template Architecture
The generator SHALL provide Bitfield micro-templates for Raw, Domain, and Facade phases, and reference them via `{% include %}`.

Required templates:
- Raw: `bitfield_field.h.njk`, `bitfield_deserialize.cpp.njk`, `bitfield_serialize.cpp.njk`
- Domain: `bitfield_field.h.njk`, `bitfield_from_raw.cpp.njk`, `bitfield_to_raw.cpp.njk`
- Facade: `bitfield_size.cpp.njk`

#### Scenario: Bitfield templates included
- **GIVEN** a protocol with Bitfield fields
- **WHEN** rendering main templates
- **THEN** Bitfield micro-templates are included via `{% include %}`

---

### Requirement: Bitfield Facade Size Calculation
The Facade size calculation SHALL add the Bitfield byteLength.

#### Scenario: 8-byte Bitfield size
- **GIVEN** a Bitfield with byteLength 8
- **WHEN** generating size calculation
- **THEN** the Facade adds 8 to the total size

