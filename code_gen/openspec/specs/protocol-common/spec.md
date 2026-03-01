# Protocol Common Specification

## Purpose
Define shared protocol parser runtime types and behaviors for C++ code generation (error codes, results, contexts, and alignment policy).

## Requirements

### Requirement: Unified error code and ranges
The system SHALL define a single `enum class ErrorCode : uint8_t` for all parse/domain/system errors, with value ranges identifying error classes.

#### Scenario: Error code range classification
- **WHEN** an error code is in `0x01~0x1F`
- **THEN** it SHALL be treated as a Raw/IO error

#### Scenario: Domain error range
- **WHEN** an error code is in `0x20~0x3F`
- **THEN** it SHALL be treated as a Domain/Business error

#### Scenario: System error range
- **WHEN** an error code is in `0xFE~0xFF`
- **THEN** it SHALL be treated as a System error

### Requirement: Error code members
The system SHALL provide the following error code members at minimum: `Success`, `InsufficientData`, `BufferOverflow`, `InvalidFormat`, `InvalidChecksum`, `AlignmentError`, `InvalidValue`, `RangeViolation`, `ConstraintFailed`, `LengthMismatch`, `RequiredFieldMissing`, `NotSupported`, `InternalError`, and `Unknown`.

#### Scenario: Error code availability
- **WHEN** `protocol_common.h` is included
- **THEN** the listed `ErrorCode` members SHALL be available

### Requirement: DeserializeResult layout and semantics
The system SHALL define `DeserializeResult` with fields `code`, `bytes_consumed`, `needed_bytes`, and `message`, and it SHALL be a POD type suitable for efficient copy.

#### Scenario: Minimal result fields
- **WHEN** inspecting `DeserializeResult`
- **THEN** it SHALL NOT include `category`, `stage`, `domain_error`, `field_path`, or context position snapshots

#### Scenario: Failure bytes consumption
- **WHEN** a deserialize operation fails while `bit_offset > 0`
- **THEN** `bytes_consumed` SHALL count only fully consumed bytes (the partial byte is not counted)

### Requirement: SerializeResult layout and semantics
The system SHALL define `SerializeResult` with fields `code`, `bytes_written`, and `message`.

#### Scenario: Minimal serialize fields
- **WHEN** inspecting `SerializeResult`
- **THEN** it SHALL NOT include error category or stage metadata

### Requirement: Context pointer cursor model
The system SHALL define `DeserializeContext` and `SerializeContext` using `start_ptr`, `current_ptr`, and `end_ptr`, with `bit_offset` to track bit-level position.

#### Scenario: Remaining byte calculation
- **WHEN** `remaining_bytes()` is called on `DeserializeContext`
- **THEN** it SHALL return `end_ptr - current_ptr` as a `size_t`

#### Scenario: Remaining space calculation
- **WHEN** `remaining_space()` is called on `SerializeContext`
- **THEN** it SHALL return `end_ptr - current_ptr` as a `size_t`

### Requirement: Alignment checks and strict policy
The system SHALL enforce byte-aligned access for byte-level reads/writes and return `AlignmentError` when violated; it SHALL NOT implicitly align any field type.

#### Scenario: Unaligned byte read
- **WHEN** a byte-level read is attempted while `bit_offset != 0`
- **THEN** the operation SHALL fail with `ErrorCode::AlignmentError`

#### Scenario: No implicit alignment
- **WHEN** a field type requires byte-aligned access
- **THEN** the generated code SHALL call `align()` explicitly and the runtime SHALL NOT auto-align

### Requirement: Context alignment helpers
The system SHALL provide `is_aligned()` and `align()` on both contexts, with `align()` advancing to the next byte boundary when `bit_offset != 0`.

#### Scenario: Align advances pointer
- **WHEN** `bit_offset` is 3 and `align()` is called
- **THEN** `current_ptr` SHALL advance by 1 and `bit_offset` SHALL become 0

### Requirement: Read/write capability checks
The system SHALL provide `can_read(n)` and `can_write(n)` that account for `bit_offset` when computing availability.

#### Scenario: can_read accounts for partial byte
- **WHEN** `bit_offset != 0` and `can_read(n)` is evaluated
- **THEN** it SHALL include an extra byte in its availability check

#### Scenario: can_write accounts for partial byte
- **WHEN** `bit_offset != 0` and `can_write(n)` is evaluated
- **THEN** it SHALL include an extra byte in its availability check

### Requirement: Generic integer deserialization alignment
The system SHALL require byte alignment before reading fixed-size integers and SHALL return `AlignmentError` otherwise.

#### Scenario: Unaligned integer read
- **WHEN** `deserialize_unsigned_int_generic` is called with `bit_offset != 0`
- **THEN** it SHALL return `ErrorCode::AlignmentError`
