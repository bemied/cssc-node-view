# code-generation Specification

## Purpose
Define code-generation requirements for supported field types and validation behavior.
## Requirements
### Requirement: SignedInt Code Generation
The code generator SHALL support SignedInt field type with the same architecture pattern as UnsignedInt.

#### Scenario: Raw layer struct generation
- **WHEN** a protocol defines a SignedInt field with byteLength 2
- **THEN** the Raw struct SHALL contain an `int16_t` member
- **AND** the member SHALL be initialized with defaultValue if specified

#### Scenario: Domain layer with validation
- **WHEN** a SignedInt field has valueRange specified
- **THEN** the Domain layer `from_raw()` SHALL validate the value against all ranges
- **AND** SHALL return error if value is outside all ranges

#### Scenario: Scale conversion
- **WHEN** a SignedInt field has scale attribute (e.g., 0.1)
- **THEN** the Domain layer SHALL apply the scale: `physical_value = raw_value × scale`
- **AND** `to_raw()` SHALL apply inverse: `raw_value = physical_value / scale`

#### Scenario: ValidWhen condition handling
- **WHEN** a SignedInt field has validWhen condition
- **THEN** the Domain struct SHALL include a `{fieldName}_valid` boolean flag
- **AND** the flag SHALL be set based on the referenced field's value

### Requirement: Float Code Generation
The code generator SHALL support Float field type for single and double precision floating point numbers.

#### Scenario: Precision-based type mapping
- **WHEN** a Float field specifies precision "float"
- **THEN** the Raw struct SHALL use `float` type
- **WHEN** a Float field specifies precision "double"
- **THEN** the Raw struct SHALL use `double` type

#### Scenario: Float with valueRange validation
- **WHEN** a Float field has valueRange [{"min": 0.0, "max": 5.0}]
- **THEN** the Domain layer SHALL validate the parsed value is within range
- **AND** SHALL return error with clear message if out of range

#### Scenario: Float with scale factor
- **WHEN** a Float field has scale 0.001
- **THEN** the Domain layer SHALL apply: `physical_value = raw_value × 0.001`
- **AND** `to_raw()` SHALL apply: `raw_value = physical_value / 0.001`

### Requirement: MessageId Code Generation
The code generator SHALL support MessageId field type for protocol message identification.

#### Scenario: MessageId as unsigned integer
- **WHEN** a MessageId field has baseType "UnsignedInt" and byteLength 2
- **THEN** the Raw struct SHALL use `uint16_t` type
- **AND** SHALL store messageIdValue in metadata

#### Scenario: MessageId as signed integer
- **WHEN** a MessageId field has baseType "SignedInt" and byteLength 1
- **THEN** the Raw struct SHALL use `int8_t` type

#### Scenario: MessageId with validation
- **WHEN** a MessageId field has valueRange specified
- **THEN** the Domain layer SHALL validate the ID value against the range
- **AND** SHALL support validWhen conditions like other integer types

### Requirement: String Code Generation
The code generator SHALL support String field type for both fixed and variable-length strings.

#### Scenario: Fixed-length string
- **WHEN** a String field has length 32
- **THEN** the Raw struct SHALL use `char[32]` or `std::string` with max length constraint
- **AND** serialization SHALL pad with nulls if content is shorter
- **AND** SHALL truncate if content exceeds length

#### Scenario: Variable-length string
- **WHEN** a String field has length 0
- **THEN** the Raw struct SHALL use `std::string`
- **AND** parsing SHALL read until null terminator
- **AND** serialization SHALL append null terminator

#### Scenario: String with encoding metadata
- **WHEN** a String field specifies encoding "GBK"
- **THEN** the encoding SHALL be stored in ViewModel metadata
- **AND** current implementation SHALL NOT perform encoding conversion (documented limitation)

#### Scenario: String with defaultValue
- **WHEN** a String field has defaultValue "UnknownDevice"
- **THEN** the Raw struct member SHALL be initialized to this value
- **AND** Domain layer SHALL use this value if field is empty

### Requirement: Timestamp Code Generation
The code generator SHALL support Timestamp field type with unit metadata.

#### Scenario: Timestamp as integer
- **WHEN** a Timestamp field has byteLength 4 and unit "seconds"
- **THEN** the Raw struct SHALL use `uint32_t` to store the raw value
- **AND** SHALL store unit metadata in ViewModel

#### Scenario: Timestamp with day-milliseconds unit
- **WHEN** a Timestamp field has unit "day-milliseconds"
- **THEN** the unit SHALL be preserved in metadata
- **AND** current implementation SHALL keep as integer (no conversion per logic doc)

#### Scenario: Timestamp with validWhen
- **WHEN** a Timestamp field has validWhen condition
- **THEN** the Domain layer SHALL generate validity flag
- **AND** SHALL follow the same validWhen processing as integer types

### Requirement: Bcd Code Generation
The code generator SHALL support Bcd (Binary-Coded Decimal) field type with string representation.

#### Scenario: BCD byte array to string
- **WHEN** a Bcd field has byteLength 4
- **THEN** the Raw struct SHALL store the decoded BCD as string representation
- **AND** parsing SHALL decode 4 bytes of BCD to decimal string
- **AND** serialization SHALL encode decimal string to 4 bytes of BCD

#### Scenario: BCD with defaultValue
- **WHEN** a Bcd field has defaultValue "000000"
- **THEN** the Raw struct SHALL initialize with this string value

#### Scenario: BCD with valueRange (string comparison)
- **WHEN** a Bcd field has valueRange [{"min": "000000", "max": "999999"}]
- **THEN** the Domain layer SHALL validate using string comparison
- **AND** SHALL document that numeric range semantics may not apply correctly

#### Scenario: BCD with scale factor
- **WHEN** a Bcd field has scale 1.0
- **THEN** the ViewModel SHALL store scale in metadata
- **AND** current implementation MAY support numeric scaling of decoded value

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

### Requirement: API Binding for New Types
The code generator SHALL map each new field type to the correct runtime framework API.

#### Scenario: SignedInt API mapping
- **WHEN** generating Raw layer deserialize for SignedInt
- **THEN** the filter SHALL return API name "deserialize_signed_int_generic"
- **WHEN** generating Raw layer serialize for SignedInt
- **THEN** the filter SHALL return API name "serialize_signed_int_generic"

#### Scenario: Float API mapping
- **WHEN** generating Raw layer deserialize for Float
- **THEN** the filter SHALL return API name "deserialize_float_generic"

#### Scenario: String API mapping
- **WHEN** generating Raw layer deserialize for String
- **THEN** the filter SHALL return API name "deserialize_string_generic"

#### Scenario: BCD API mapping
- **WHEN** generating Raw layer deserialize for Bcd
- **THEN** the filter SHALL return API name "deserialize_bcd_generic"

#### Scenario: Timestamp uses integer API
- **WHEN** generating Raw layer deserialize for Timestamp
- **THEN** the filter SHALL return API name "deserialize_unsigned_int_generic"
- **AND** unit conversion (if any) SHALL happen in Domain layer

### Requirement: Two-Phase Processing Compliance
All new field types SHALL implement complete two-phase processing (Raw → Domain).

#### Scenario: Raw layer struct for all types
- **WHEN** generating code for any new field type
- **THEN** the Raw layer SHALL generate a struct member with appropriate C++ type
- **AND** SHALL generate parse_from() that calls runtime framework API
- **AND** SHALL generate serialize_to() that calls runtime framework API

#### Scenario: Domain layer conversion for all types
- **WHEN** generating code for any new field type
- **THEN** the Domain layer SHALL generate a Business struct member
- **AND** SHALL generate from_raw() that applies validWhen, valueRange, scale
- **AND** SHALL generate to_raw() that performs inverse conversion

#### Scenario: No business logic in Raw layer
- **WHEN** generating Raw layer code for any type
- **THEN** the code SHALL NOT contain validWhen checks
- **AND** SHALL NOT contain valueRange validation
- **AND** SHALL NOT contain scale/unit conversion
- **AND** SHALL only handle physical byte layout

### Requirement: Architecture Consistency
All new type implementations SHALL follow the UnsignedInt gold standard pattern.

#### Scenario: ViewModel purity
- **WHEN** building ViewModel for any new type
- **THEN** the ViewModel object SHALL NOT contain C++ keywords
- **AND** SHALL NOT contain C++ type names (use abstract values like "byteLength", "precision")
- **AND** SHALL be pure data transformation

#### Scenario: Filter responsibility
- **WHEN** applying filters to ViewModel
- **THEN** filters SHALL map abstract values to C++ types
- **AND** filters SHALL map abstract operations to runtime API names
- **AND** filters SHALL NOT generate control flow code

#### Scenario: Template responsibility
- **WHEN** rendering templates
- **THEN** templates SHALL read ViewModel data only (read-only)
- **AND** templates SHALL decide code structure (if/for/function calls)
- **AND** templates SHALL NOT modify ViewModel
- **AND** templates SHALL NOT contain complex logic calculations

### Requirement: Config Parser Integration
The config parser SHALL validate and normalize all new field types.

#### Scenario: Type-specific validation
- **WHEN** parsing a protocol JSON with SignedInt field
- **THEN** config_parser SHALL validate byteLength is 1, 2, 4, or 8
- **WHEN** parsing a Float field
- **THEN** config_parser SHALL validate precision is "float" or "double"
- **WHEN** parsing a String field
- **THEN** config_parser SHALL validate length is non-negative integer

#### Scenario: Field sanitization
- **WHEN** parsing any field
- **THEN** config_parser SHALL trim whitespace from fieldName
- **AND** SHALL normalize defaultValue if present
- **AND** SHALL validate required attributes before passing to generators

#### Scenario: Common attributes validation
- **WHEN** parsing validWhen for any type
- **THEN** config_parser SHALL validate field reference exists
- **AND** SHALL validate value is appropriate type
- **WHEN** parsing valueRange for numeric types
- **THEN** config_parser SHALL validate min ≤ max for each range

### Requirement: Checksum Field Type Support
The code generator SHALL support Checksum field type with the same three-phase architecture pattern as UnsignedInt.

#### Scenario: Raw/Domain 类型映射
- **WHEN** a protocol defines a Checksum field with byteLength 2
- **THEN** the Raw struct SHALL contain a `uint16_t` member for the checksum value
- **AND** the Domain struct SHALL contain a `uint16_t` member for the checksum value

#### Scenario: Raw 校验始终执行
- **WHEN** generating Raw layer code for a Checksum field
- **THEN** the generated code SHALL validate the checksum using runtime checksum algorithms
- **AND** SHALL NOT be gated by validWhen conditions

#### Scenario: 序列化大小计算
- **WHEN** computing serialized size for a protocol containing a Checksum field with byteLength 4
- **THEN** size calculation SHALL add 4 bytes for that field
