# messageservice-api Specification

## Purpose
Define the MessageService class API for encoding, dispatching, and callback-based message handling in generated C++ software code.

## Requirements

### Requirement: MessageService class with encode capability
The software generator SHALL generate a `MessageService` class that provides per-message-type `encode()` overloads. Each overload SHALL accept a const reference to the message's Domain struct, a `uint8_t*` buffer, and a `size_t buffer_size`, and return an `EncodeResult`.

#### Scenario: Encode overload generated for each message type
- **WHEN** the software config contains N messages
- **THEN** `MessageService.h` SHALL declare N `encode()` overloads, one per message type, each taking `const <MessageName>_Result&` as the first parameter

#### Scenario: Encode delegates to codec serialize and converts return type
- **WHEN** `encode()` is called with a Domain struct
- **THEN** `MessageService.cpp` SHALL call the corresponding `serialize_<MessageName>()` codec function with the message's configured byte order, and convert the `WriteResult` to an `EncodeResult`

### Requirement: MessageService class with dispatch capability
The software generator SHALL generate a `dispatch()` method on `MessageService` that extracts the msgID from raw binary data, routes to the correct codec deserializer, fills a `DecodedMessage` output struct (if provided), and invokes the registered per-type callback (if registered).

#### Scenario: dispatch extracts msgID using dispatch configuration
- **WHEN** `dispatch()` receives binary data
- **THEN** it SHALL extract the msgID from the configured offset/size/byteOrder position using `extract_msg_id()`

#### Scenario: dispatch routes to correct deserializer via switch-case
- **WHEN** the extracted msgID matches a known message type
- **THEN** `dispatch()` SHALL call `dispatch_one()` with the corresponding codec deserialize function, byte order, DecodedMessage member pointer, and registered callback

#### Scenario: dispatch handles unknown msgID
- **WHEN** the extracted msgID does not match any known message type
- **THEN** `dispatch()` SHALL invoke the `on_unknown` callback (if registered) and return a `DispatchResult` with `ok=false` and `message="unknown msgID"`

#### Scenario: dispatch handles null or empty data
- **WHEN** `dispatch()` receives null data or size=0
- **THEN** it SHALL return a `DispatchResult` with `ok=false` without attempting to extract msgID

### Requirement: dispatch_one template function in anonymous namespace
The software generator SHALL generate a `dispatch_one` template function in an anonymous namespace within `MessageService.cpp`. This function SHALL handle single-type decode, output filling, and callback invocation.

#### Scenario: dispatch_one decodes and fills DecodedMessage
- **WHEN** `dispatch_one` is called with a non-null `DecodedMessage*`
- **THEN** it SHALL deserialize the data, set `decoded->msg_id`, and assign the result to the corresponding `DecodedMessage` member via pointer-to-member

#### Scenario: dispatch_one invokes callback if registered
- **WHEN** a per-type callback is registered and deserialization succeeds
- **THEN** `dispatch_one` SHALL invoke the callback with the deserialized result and set `callback_invoked=true` in the returned `DispatchResult`

#### Scenario: dispatch_one handles deserialization failure
- **WHEN** deserialization fails (ParseResult is not success)
- **THEN** `dispatch_one` SHALL invoke the error callback (if registered) with the msgID and error reason, and return a `DispatchResult` with `ok=false`

### Requirement: Per-type callback registration methods
The software generator SHALL generate per-message-type callback registration methods on `MessageService`, plus `on_unknown` and `on_decode_error` fallback callbacks.

#### Scenario: Per-type callback method generated for each message
- **WHEN** the software config contains N messages
- **THEN** `MessageService` SHALL declare N `on_<shortname>()` methods, each accepting `std::function<void(const <MessageName>_Result&)>`

#### Scenario: on_unknown callback registration
- **WHEN** `on_unknown()` is called with a callback
- **THEN** `MessageService` SHALL store the callback and invoke it when `dispatch()` encounters an unrecognized msgID, passing `(uint16_t msg_id, const uint8_t* data, size_t size)`

#### Scenario: on_decode_error callback registration
- **WHEN** `on_decode_error()` is called with a callback
- **THEN** `MessageService` SHALL store the callback and invoke it when deserialization fails, passing `(uint16_t msg_id, const std::string& reason)`

### Requirement: EncodeResult auxiliary type
The software generator SHALL generate an `EncodeResult` struct in `MessageService.h` within `namespace protocol_parser`.

#### Scenario: EncodeResult struct fields
- **WHEN** `MessageService.h` is generated
- **THEN** `EncodeResult` SHALL contain: `bool ok`, `size_t bytes_written`, `const char* message`, a default constructor, a parameterized constructor, and a static `success(size_t written)` factory method

### Requirement: DecodedMessage auxiliary type
The software generator SHALL generate a `DecodedMessage` struct in `MessageService.h` within `namespace protocol_parser`, containing one member per message type plus per-type `is_<shortname>()` query methods.

#### Scenario: DecodedMessage contains all message type members
- **WHEN** the software config contains N messages
- **THEN** `DecodedMessage` SHALL contain `uint16_t msg_id` plus N members of the corresponding `<MessageName>_Result` types

#### Scenario: DecodedMessage provides is_xxx query methods
- **WHEN** the software config contains N messages
- **THEN** `DecodedMessage` SHALL provide N `is_<shortname>()` const methods, each returning `msg_id == to_id(MessageID::<MessageName>)`

### Requirement: DispatchResult auxiliary type
The software generator SHALL generate a `DispatchResult` struct in `MessageService.h` within `namespace protocol_parser`.

#### Scenario: DispatchResult struct fields
- **WHEN** `MessageService.h` is generated
- **THEN** `DispatchResult` SHALL contain: `bool ok`, `const char* message`, `size_t bytes_consumed`, `uint16_t msg_id`, `bool callback_invoked`, a default constructor, a parameterized constructor, and a static `success(size_t consumed, uint16_t id, bool cb)` factory method

### Requirement: MessageService.h does not expose protocol internals
The software generator SHALL ensure that `MessageService.h` does NOT include any protocol internal headers (`protocol_types.h`, `*_codec.h`). It SHALL only include `MessageIDs.h`, `export.h`, and `*_struct.h` headers.

#### Scenario: Header includes only public types
- **WHEN** `MessageService.h` is generated
- **THEN** its include list SHALL contain only: standard library headers, `export.h`, `MessageIDs.h`, and `protocol/<msg>_struct.h` for each message type

#### Scenario: Protocol internals included only in .cpp
- **WHEN** `MessageService.cpp` is generated
- **THEN** it SHALL include `protocol/protocol_types.h` and `protocol/<msg>_codec.h` for each message type, in addition to `MessageService.h`
