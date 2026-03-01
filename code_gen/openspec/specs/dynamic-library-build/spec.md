# dynamic-library-build Specification

## Purpose
Define the shared library build configuration and symbol export mechanism for generated C++ software code.

## Requirements

### Requirement: export.h generation with cross-platform DLL export macro
The software generator SHALL generate an `export.h` file defining a `PROTOCOL_CONVERT_API` macro that handles symbol visibility for Windows (dllexport/dllimport) and GCC/Clang (visibility("default")).

#### Scenario: Windows export/import distinction
- **WHEN** compiling on Windows with `PROTOCOL_CONVERT_BUILDING` defined
- **THEN** `PROTOCOL_CONVERT_API` SHALL expand to `__declspec(dllexport)`; without the define, it SHALL expand to `__declspec(dllimport)`

#### Scenario: GCC/Clang visibility attribute
- **WHEN** compiling with GCC or Clang
- **THEN** `PROTOCOL_CONVERT_API` SHALL expand to `__attribute__((visibility("default")))`

#### Scenario: Fallback for other compilers
- **WHEN** compiling with an unrecognized compiler
- **THEN** `PROTOCOL_CONVERT_API` SHALL expand to empty

### Requirement: CMakeLists.txt generation for shared library build
The software generator SHALL generate a `CMakeLists.txt` file that defines a shared library target containing `MessageService.cpp` and all protocol source files, plus an example executable linking against the library.

#### Scenario: Shared library target includes all source files
- **WHEN** the software config contains N messages
- **THEN** `CMakeLists.txt` SHALL list `MessageService.cpp` and all N messages' protocol source files (`*_raw.cpp`, `*_domain_convert.cpp`, `*_codec.cpp`) in the library sources

#### Scenario: Library compile definition for export macro
- **WHEN** the shared library target is defined
- **THEN** `CMakeLists.txt` SHALL add `PROTOCOL_CONVERT_BUILDING` as a PRIVATE compile definition

#### Scenario: Symbol visibility hidden by default on non-MSVC
- **WHEN** compiling with a non-MSVC compiler
- **THEN** `CMakeLists.txt` SHALL set `CMAKE_CXX_VISIBILITY_PRESET` to `hidden` and `CMAKE_VISIBILITY_INLINES_HIDDEN` to `ON`

#### Scenario: Example executable links against shared library
- **WHEN** `CMakeLists.txt` is generated
- **THEN** it SHALL define an `example_app` executable from `main.cpp` that links PRIVATE against the shared library

#### Scenario: C++11 standard enforced
- **WHEN** `CMakeLists.txt` is generated
- **THEN** it SHALL set `CMAKE_CXX_STANDARD` to 11 with `CMAKE_CXX_STANDARD_REQUIRED ON`

### Requirement: MessageService class marked with export macro
The software generator SHALL apply the `PROTOCOL_CONVERT_API` macro to the `MessageService` class declaration in `MessageService.h`.

#### Scenario: Class declaration includes export macro
- **WHEN** `MessageService.h` is generated
- **THEN** the class declaration SHALL be `class PROTOCOL_CONVERT_API MessageService`
