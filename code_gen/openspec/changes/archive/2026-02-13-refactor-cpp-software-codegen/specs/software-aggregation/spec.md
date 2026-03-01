## MODIFIED Requirements

### Requirement: Protocol file collection into protocol/ subdirectory
The software generator SHALL collect all Step 1 generated protocol files from the software output directory and move them into a `protocol/` subdirectory.

#### Scenario: Protocol files are moved to protocol/ subdirectory
- **WHEN** Step 2 executes and Step 1 generated files exist (e.g., `<msg>_raw.h`, `<msg>_codec.h`, `protocol_types.h`)
- **THEN** all protocol files are moved from the output root to `protocol/`

#### Scenario: Missing protocol files are reported
- **WHEN** Step 2 executes but expected protocol files do not exist
- **THEN** the generator logs a warning and continues processing remaining files

### Requirement: MessageIDs.h generation
The software generator SHALL generate a `MessageIDs.h` file containing a `MessageID` enum class within `namespace protocol_parser`, with a `to_id()` constexpr helper and a `MessageIDType` type alias.

#### Scenario: Multiprotocal connection generates MessageID enum class
- **WHEN** a connection has `dispatch.mode` = `multiprotocal` with messages mapped to numeric keys
- **THEN** `MessageIDs.h` SHALL contain:
  - `namespace protocol_parser` wrapping all definitions
  - An `enum class MessageID : <uint_type>` with entries for each message using the message key as the enum value
  - A `MessageIDType` type alias matching the dispatch field's byte size
  - A `constexpr MessageIDType to_id(MessageID id)` conversion helper

#### Scenario: DDS connection generates topic-based identifiers
- **WHEN** a connection has `dispatch.mode` = `dds`
- **THEN** `MessageIDs.h` SHALL contain string constants for each Topic key within `namespace protocol_parser`

### Requirement: Software-level code generation outputs
The software generator SHALL generate the following files for each software configuration: `MessageIDs.h`, `MessageService.h`, `MessageService.cpp`, `export.h`, `CMakeLists.txt`, `main.cpp`. Protocol files SHALL be collected into a `protocol/` subdirectory.

#### Scenario: Complete output file set
- **WHEN** code generation runs on a software config
- **THEN** the output directory SHALL contain: `MessageIDs.h`, `MessageService.h`, `MessageService.cpp`, `export.h`, `CMakeLists.txt`, `main.cpp`, and `protocol/` subdirectory

#### Scenario: No runtime framework files are copied
- **WHEN** Step 2 executes
- **THEN** no files from `common_files/` SHALL be copied to the output directory (the common_files mechanism is removed)

### Requirement: Interface contract with index.js
The software generator SHALL export `generateAndWriteSoftwareCode(softwareConfig, { outputDir })` and return `{ files: Array<{fileName, filePath, content}> }`, matching the existing Step 2 interface contract defined in `src/index.js`.

#### Scenario: Function signature matches index.js expectations
- **WHEN** `index.js` dynamically loads `software/software_generator.js`
- **THEN** the module SHALL export `generateAndWriteSoftwareCode` as a named export

#### Scenario: Return value includes all generated files
- **WHEN** the generator completes successfully
- **THEN** the returned `files` array SHALL include entries for all 6 generated files (MessageIDs.h, MessageService.h, MessageService.cpp, export.h, CMakeLists.txt, main.cpp)

### Requirement: main.cpp example code generation
The software generator SHALL generate a `main.cpp` file demonstrating Push mode (callback registration + dispatch), Pull mode (DecodedMessage struct), encode + dispatch round-trip, and unknown message handling.

#### Scenario: Example covers Push mode with callback registration
- **WHEN** `main.cpp` is generated
- **THEN** it SHALL include code that registers per-type callbacks via `on_<shortname>()`, encodes a message, and dispatches it to trigger the callback

#### Scenario: Example covers Pull mode with DecodedMessage
- **WHEN** `main.cpp` is generated
- **THEN** it SHALL include code that dispatches with a `DecodedMessage*` parameter and reads the result via `is_<shortname>()` query methods

#### Scenario: Example covers unknown message handling
- **WHEN** `main.cpp` is generated
- **THEN** it SHALL include code that dispatches an unrecognized frame and demonstrates the `on_unknown` callback

## REMOVED Requirements

### Requirement: MessageRegistry.h generation
**Reason**: Replaced by MessageService architecture. Registration logic is now internal to MessageService.cpp's dispatch switch-case and encode overloads.
**Migration**: Remove `message_registry.h.njk` template. Registry functionality is subsumed by MessageService.

### Requirement: MessageDispatcher.h generation
**Reason**: Replaced by MessageService architecture. Dispatcher functionality (registerAllMessageTypes, injectSendData, extractMessageID, dispatchMessage) is replaced by MessageService's encode/dispatch/callback API.
**Migration**: Remove `message_dispatcher.h.njk` template. Dispatcher functionality is subsumed by MessageService.

### Requirement: Runtime framework file copying
**Reason**: New MessageService architecture is self-contained and does not depend on runtime framework files (NetworkMessageHandle, MessageQueue, MessageProcessor, UdpMessageHandler, UvUdpBridge, UvUdpTransport).
**Migration**: Remove `common_files/` directory and `copyRuntimeFiles()` logic from `software_generator.js`.
