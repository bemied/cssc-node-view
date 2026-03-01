## ADDED Requirements

### Requirement: Protocol file collection into protocol/ subdirectory
The software generator SHALL collect all Step 1 generated protocol files from each connection's output directory and move them into a `protocol/` subdirectory within that connection directory.

#### Scenario: Protocol files are moved to protocol/ subdirectory
- **WHEN** Step 2 executes for a connection that has Step 1 generated files (e.g., `<msg>_raw.h`, `<msg>_codec.h`, `protocol_types.h`)
- **THEN** all protocol files are moved from `<connectionId>/` to `<connectionId>/protocol/`

#### Scenario: Missing protocol files are reported
- **WHEN** Step 2 executes but expected protocol files do not exist in the connection directory
- **THEN** the generator logs a warning and continues processing remaining files

### Requirement: MessageIDs.h generation
The software generator SHALL generate a `MessageIDs.h` file for each connection, containing a MessageID enum and type alias based on the connection's dispatch configuration and message mappings.

#### Scenario: Multiprotocal connection generates MessageID enum
- **WHEN** a connection has `dispatch.mode` = `multiprotocal` with messages mapped to numeric keys
- **THEN** `MessageIDs.h` SHALL contain:
  - An `enum class BaseMessageID` with entries for each message, using the message key as the enum value
  - A `MessageID` type alias matching the dispatch field's byte size (e.g., `uint16_t` for 2-byte dispatch)
  - A `toMessageID()` constexpr conversion helper function

#### Scenario: Singleprotocal connection generates minimal MessageIDs
- **WHEN** a connection has `dispatch.mode` = `singleprotocal`
- **THEN** `MessageIDs.h` SHALL contain a single enum entry with value 0 for the sole message

#### Scenario: DDS connection generates topic-based identifiers
- **WHEN** a connection has `dispatch.mode` = `dds`
- **THEN** `MessageIDs.h` SHALL contain string constants for each Topic key instead of numeric enum values

### Requirement: MessageRegistry.h generation
The software generator SHALL generate a `MessageRegistry.h` file for each connection, containing per-message registration functions that bind codec serialize/deserialize functions to the `NetworkMessageHandle` framework.

#### Scenario: Registration function generated for each message
- **WHEN** a connection has N messages
- **THEN** `MessageRegistry.h` SHALL contain N private registration methods (e.g., `register<MessageName>MessagesAll()`), each calling `m_msgHandler.regMsgParseFunc` with the message's codec deserialize function

#### Scenario: Codec API adaptation in registration lambda
- **WHEN** the codec function uses `const uint8_t*` and `ByteOrder` parameters
- **THEN** the registration lambda SHALL adapt the `NetworkMessageHandle` API (`const char*`) to the codec API using `reinterpret_cast` and the connection's configured byte order

### Requirement: MessageDispatcher.h generation
The software generator SHALL generate a `MessageDispatcher.h` file for each connection, containing generated function bodies for `registerAllMessageTypes()`, `injectSendData()`, and `extractMessageID()`.

#### Scenario: registerAllMessageTypes() calls all registry functions
- **WHEN** a connection has N messages
- **THEN** `registerAllMessageTypes()` SHALL call all N `register<MessageName>MessagesAll()` methods from the MessageRegistry

#### Scenario: injectSendData() generates switch cases per message
- **WHEN** a connection has N messages in multiprotocal mode
- **THEN** `injectSendData()` SHALL contain a switch statement on `msgID` with N cases, each casting `buffer` to the corresponding `<MessageName>_Result*` type

#### Scenario: extractMessageID() uses dispatch configuration
- **WHEN** a connection has `dispatch.mode` = `multiprotocal` with `offset`, `size`, and `byteOrder` configured
- **THEN** `extractMessageID()` SHALL read the MessageID from the configured byte position using the specified byte order

### Requirement: Runtime framework file copying
The software generator SHALL copy non-generated runtime framework files to each connection's output directory.

#### Scenario: All runtime files are copied
- **WHEN** Step 2 executes for a connection
- **THEN** the following files SHALL be copied from the source directory to the connection output directory: `NetworkMessageHandle.h`, `NetworkMessageHandle.cpp`, `MessageQueue.h`, `MessageProcessor.h`, `UdpMessageHandler.h`, `UvUdpTransport.h`, `UvUdpTransport.cpp`, `UvUdpBridge.h`, `UvUdpBridge.cpp`, `main.cpp`

#### Scenario: Missing source file is reported
- **WHEN** a runtime framework source file does not exist at the configured source path
- **THEN** the generator logs a warning and continues with remaining files

### Requirement: Interface contract with index.js
The software generator SHALL export `generateAndWriteSoftwareCode(softwareConfig, { outputDir })` and return `{ files: Array<{fileName, filePath, content}> }`, matching the existing Step 2 interface contract defined in `src/index.js`.

#### Scenario: Function signature matches index.js expectations
- **WHEN** `index.js` dynamically loads `software/software_generator.js`
- **THEN** the module SHALL export `generateAndWriteSoftwareCode` as a named export

#### Scenario: Return value includes all generated and copied files
- **WHEN** the generator completes successfully
- **THEN** the returned `files` array SHALL include entries for all generated files (MessageIDs.h, MessageRegistry.h, MessageDispatcher.h) and all copied runtime files
