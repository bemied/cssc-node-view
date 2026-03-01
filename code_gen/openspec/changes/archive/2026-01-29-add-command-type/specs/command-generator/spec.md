## ADDED Requirements

### Requirement: Command type is generated across all phases
The generator SHALL create Command support for Raw, Domain, and Facade phases using micro-templates that are included by the existing main templates without changing the main generation loop.

#### Scenario: Command templates are emitted via includes
- **WHEN** code generation runs for a schema containing a Command field
- **THEN** Raw, Domain, and Facade outputs include Command-specific content sourced from dedicated Command micro-template files

### Requirement: ViewModelBuilder provides a Command viewmodel with validation
The generator SHALL add Command viewmodel creation logic that mirrors the UnsignedInt pattern and validates inputs according to docs/logic/Command.md and docs/json spec.md, without introducing C++ keywords into the viewmodel.

#### Scenario: ViewModelBuilder handles Command fields
- **WHEN** a Command field is processed in viewmodel building
- **THEN** the resulting viewmodel contains validated, keyword-free values suitable for template rendering

### Requirement: ValidWhen follows glossary semantics in Application Layer
The generator SHALL implement ValidWhen semantics from src/GLOSSARY.md: fields are always physically parsed, but if ValidWhen is not satisfied, the Application Layer marks the field as invalid and skips range checks, unit conversion, and other business logic.

#### Scenario: ValidWhen not satisfied
- **WHEN** a Command field has ValidWhen that evaluates to false
- **THEN** the Application Layer marks it invalid and does not run range validation or unit/scale conversions for that field

### Requirement: Filters map Command to framework read APIs
The generator SHALL extend existing C++ filters to map Command fields to the appropriate framework::read_xxx bindings, appending new mappings without removing or altering existing ones.

#### Scenario: Filter mapping exists for Command
- **WHEN** a Command field is rendered through filters
- **THEN** the filter output uses the correct framework::read_xxx API binding for Command

### Requirement: Domain outputs are backward compatible
The generator SHALL emit Domain-phase structures for Command that are backward compatible and aligned with the structures shown in tests/generated/command/commandtestprotocol_parser.h.

#### Scenario: Domain structures match expected layout
- **WHEN** Command domain code is generated
- **THEN** the output structures align with the expected Command parsing structs and preserve existing compatibility guarantees

### Requirement: Generated C++ includes Chinese comments
The generator SHALL include Chinese comments in the generated C++ output for Command, consistent with existing project conventions.

#### Scenario: Command output contains Chinese comments
- **WHEN** Command C++ code is generated
- **THEN** the output includes at least one Chinese comment in the Command-related sections
