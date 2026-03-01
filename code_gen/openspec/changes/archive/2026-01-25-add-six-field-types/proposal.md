# Change: Add Six New Field Type Generators (SignedInt, MessageId, Float, Bcd, Timestamp, String)

## Why

Currently, the code generator only supports `UnsignedInt` and `Bitfield` types. To achieve feature completeness for the protocol parser framework, we need to implement code generation for six additional field types: `SignedInt`, `MessageId`, `Float`, `Bcd`, `Timestamp`, and `String`.

The `UnsignedInt` implementation has been validated as the **gold standard** that perfectly adheres to the M-V-VM architecture and two-phase processing model defined in `src/AGENTS.md`. This change extends the proven pattern to cover all basic field types.

## What Changes

This change implements code generation for six new field types by replicating the `UnsignedInt` pattern:

### New Field Types (按优先级排序)
1. **SignedInt** - Signed integer with validation and scaling support
2. **Float** - Floating point numbers (float/double precision)
3. **MessageId** - Protocol message identifier for dispatcher routing
4. **String** - Fixed and variable-length string with encoding support
5. **Timestamp** - Time values with unit conversion (seconds/milliseconds/etc.)
6. **Bcd** - Binary-Coded Decimal with string representation

### Implementation Scope (Per Type)
For each type, the following files will be added/modified:

**Raw Phase (协议层)**:
- Extend `src/generators/cpp/raw/raw_viewmodel_builder.js` with validation and ViewModel builder functions
- Add type mappings to `src/generators/cpp/raw/raw_filters.js` for API binding
- Add micro-template in `src/generators/cpp/raw/templates/` (if type-specific logic needed)

**Domain Phase (业务层)**:
- Extend `src/generators/cpp/domain/domain_viewmodel_builder.js` with validation and conversion logic
- Add business logic mappings to `src/generators/cpp/domain/domain_filters.js`
- Add micro-template in `src/generators/cpp/domain/templates/` (if needed)

**Facade Phase (接口层)**:
- No changes required (facade orchestrates existing phases)

**Parser Integration**:
- Update `src/config_parser.js` to handle new type validation and normalization

### Architecture Compliance
- ✅ Strictly follows M-V-VM separation (no C++ keywords in ViewModels)
- ✅ Implements two-phase processing (Raw → Domain → Facade)
- ✅ Micro-template strategy (one template per type, loaded via `{% include %}`)
- ✅ Input validation in ViewModel builders (fail-fast with clear errors)
- ✅ API binding through filters (maps abstract operations to runtime framework)

## Impact

**Affected specs**:
- `code-generation` (new capability - adding support for 6 field types)

**Affected code**:
- `src/generators/cpp/raw/raw_viewmodel_builder.js` - Add 6 new field type handlers
- `src/generators/cpp/raw/raw_filters.js` - Add type mappings for new types
- `src/generators/cpp/domain/domain_viewmodel_builder.js` - Add 6 new converters
- `src/generators/cpp/domain/domain_filters.js` - Add domain-layer mappings
- `src/config_parser.js` - Add validation for new field types
- Template files (new micro-templates if type-specific rendering needed)

**Business logic documents**:
- `docs/logic/SignedInt.md` ✅ (exists)
- `docs/logic/Float.md` ✅ (exists)
- `docs/logic/MessageId.md` ✅ (exists)
- `docs/logic/String.md` ✅ (exists)
- `docs/logic/Timestamp.md` ✅ (exists)
- `docs/logic/Bcd.md` ✅ (exists)

**JSON spec**: `docs/json spec.md` ✅ (already defines all types)

**No breaking changes**: Existing `UnsignedInt` and `Bitfield` code generation remains unchanged.
