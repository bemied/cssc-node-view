## ADDED Requirements

### Requirement: Encode Raw Layer Generator
The system SHALL generate Raw-layer members and integer read/write calls for Encode fields based on baseType and byteLength.

Constraints:
- baseType=unsigned uses `deserialize_unsigned_int_generic<T>` / `serialize_unsigned_int_generic<T>`.
- baseType=signed uses `deserialize_signed_int_generic<T>` / `serialize_signed_int_generic<T>`.
- Raw layer ignores validWhen, maps, and valueRange.

#### Scenario: Unsigned Encode uses unsigned API
- **GIVEN** an Encode field with baseType=unsigned and byteLength=2
- **WHEN** generating Raw deserialize code
- **THEN** the code calls `deserialize_unsigned_int_generic<uint16_t>`

#### Scenario: Signed Encode uses signed API
- **GIVEN** an Encode field with baseType=signed and byteLength=1
- **WHEN** generating Raw serialize code
- **THEN** the code calls `serialize_signed_int_generic<int8_t>`

#### Scenario: Raw layer ignores validWhen
- **GIVEN** an Encode field with validWhen configured
- **WHEN** generating Raw code
- **THEN** the generated code reads and writes the field unconditionally

---

### Requirement: Encode ViewModel Validation
ViewModel builders SHALL validate Encode inputs and fail fast with clear errors.

Validation rules:
- fieldName is a non-empty string
- type is `Encode`
- baseType is `signed` or `unsigned`
- byteLength is one of 1, 2, 4, 8
- maps is optional; when present it is an array of `{ value: integer, meaning: string }`
- valueRange is optional; when present it is an array of `{ min, max }` with min <= max
- validWhen, when present, contains a non-empty field and a defined value

#### Scenario: Missing baseType fails validation
- **GIVEN** an Encode field without baseType
- **WHEN** building the ViewModel
- **THEN** the builder throws an error referencing the field and missing baseType

#### Scenario: Maps omitted is accepted
- **GIVEN** an Encode field without maps
- **WHEN** building the ViewModel
- **THEN** the builder accepts the field and marks maps as absent

#### Scenario: Invalid map entry fails validation
- **GIVEN** an Encode field with a maps entry missing meaning
- **WHEN** building the ViewModel
- **THEN** the builder throws an error referencing the invalid map entry

---

### Requirement: Encode Domain Structure
The Domain layer SHALL expose an Encode value field and meaning field, plus a valid flag when validWhen is present.

Structure rules:
- The value field type derives from byteLength and baseType signedness.
- The meaning field is a `std::string`.
- When validWhen is present and non-nested, add `<field>_valid`.

#### Scenario: Meaning field is generated
- **GIVEN** an Encode field named `mode`
- **WHEN** generating the Domain struct
- **THEN** the struct includes `mode_meaning` as a string field

#### Scenario: Value type respects signedness
- **GIVEN** an Encode field with baseType=signed and byteLength=2
- **WHEN** generating the Domain struct
- **THEN** the value field type is `int16_t`

---

### Requirement: Encode Domain Conversion
Domain conversion SHALL resolve meaning strings from maps, apply validWhen/valueRange semantics, and ignore meaning on serialization.

Rules:
- from_raw applies validWhen; when invalid, set value to zero, meaning to "Unknown", and `<field>_valid` false when present.
- from_raw applies valueRange only when validWhen passes.
- from_raw sets meaning to the mapped string when a value matches; otherwise "Unknown".
- to_raw ignores meaning and writes zero when invalid; otherwise writes the value.

#### Scenario: ValidWhen false writes Unknown and zero
- **GIVEN** an Encode field with validWhen that is not satisfied
- **WHEN** running from_raw
- **THEN** the value is zero and meaning is "Unknown"

#### Scenario: Map match produces meaning
- **GIVEN** an Encode field with a maps entry `value=1, meaning="Auto"`
- **WHEN** running from_raw with value 1
- **THEN** the meaning field is "Auto"

#### Scenario: Range validation runs when valid
- **GIVEN** an Encode field with validWhen satisfied and a valueRange
- **WHEN** running from_raw
- **THEN** the code performs range validation and fails on out-of-range values

---

### Requirement: Encode Facade Size Calculation
The Facade size calculation SHALL add the Encode byteLength.

#### Scenario: 4-byte Encode adds 4
- **GIVEN** an Encode field with byteLength 4
- **WHEN** generating size calculation
- **THEN** the Facade adds 4 to the total size

---

### Requirement: Encode Filter/API Binding
Filters SHALL map Encode API bindings based on baseType.

#### Scenario: baseType signed maps to signed API
- **GIVEN** an Encode field with baseType=signed
- **WHEN** resolving the deserialize API
- **THEN** the result is `deserialize_signed_int_generic`

---

### Requirement: Encode Micro-Template Architecture
The generator SHALL provide Encode micro-templates for Raw, Domain, and Facade phases and include them via `{% include %}`.

Required templates:
- Raw: `encode_field.h.njk`, `encode_deserialize.cpp.njk`, `encode_serialize.cpp.njk`
- Domain: `encode_field.h.njk`, `encode_from_raw.cpp.njk`, `encode_to_raw.cpp.njk`
- Facade: `encode_size.cpp.njk`

#### Scenario: Encode templates are included
- **GIVEN** a protocol with Encode fields
- **WHEN** rendering the main templates
- **THEN** the Encode micro-templates are included via `{% include %}`

---

### Requirement: Encode Config Schema Integration
The Domain Model schema SHALL accept Encode fields with baseType required and maps/valueRange optional.

#### Scenario: Maps omitted passes schema validation
- **GIVEN** an Encode field with no maps
- **WHEN** validating against the Domain Model schema
- **THEN** the schema validation succeeds