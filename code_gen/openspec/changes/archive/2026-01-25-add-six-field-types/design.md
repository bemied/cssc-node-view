## Context

This change extends the C++ code generator to support six additional field types beyond the current `UnsignedInt` and `Bitfield` implementations. The `UnsignedInt` implementation has been validated as a **gold standard** that perfectly follows the M-V-VM architecture and two-phase processing model.

### Background
- Current state: Only `UnsignedInt` and `Bitfield` are fully implemented
- Target state: Complete coverage of all basic field types defined in `docs/json spec.md`
- Business logic: Each type has detailed specifications in `docs/logic/*.md`

### Constraints
- Must strictly follow `src/AGENTS.md` architecture principles
- Must maintain M-V-VM separation (no C++ keywords in ViewModels)
- Must implement complete two-phase processing (Raw → Domain)
- Input validation required with clear error messages
- File size limit: 150-300 lines (split if larger)

## Goals / Non-Goals

### Goals
- Implement code generation for 6 new field types using UnsignedInt as the pattern
- Maintain architectural consistency across all type implementations
- Provide comprehensive input validation in ViewModel builders
- Support all attributes defined in JSON spec (validWhen, valueRange, scale, etc.)
- Generate code that correctly calls runtime framework APIs

### Non-Goals
- ❌ Changing the architecture or introducing new patterns
- ❌ Modifying existing UnsignedInt or Bitfield implementations
- ❌ Implementing Struct, Array, Command, Encode types (future work)
- ❌ Modifying C++ runtime framework (`protocol_parser_framework/`)
- ❌ Creating new template strategies (use existing micro-template pattern)

## Decisions

### Decision 1: Replicate UnsignedInt Pattern Exactly
**What**: For each new type, create the exact same file structure and function signatures as UnsignedInt.

**Why**:
- UnsignedInt is proven to work correctly
- Consistency reduces cognitive load
- Easier to maintain and debug

**Pattern to replicate**:
```javascript
// Raw layer
function validate{Type}Field(field) { /* validation */ }
function build{Type}RawViewModel(field) { /* return ViewModel */ }

// Domain layer
function validate{Type}Field(field) { /* validation with business rules */ }
function build{Type}DomainViewModel(field) { /* return ViewModel with conversion */ }
```

### Decision 2: Incremental Implementation Order
**What**: Implement types in this order:
1. SignedInt (most similar to UnsignedInt)
2. Float (numeric, similar validation)
3. MessageId (special-purpose integer)
4. String (different type category)
5. Timestamp (requires unit conversion)
6. Bcd (most complex - string representation)

**Why**:
- Start with easiest to validate the pattern
- Build confidence before tackling complex types
- Each type adds incremental complexity

**Alternatives considered**:
- All at once: Rejected - too risky, hard to debug
- By complexity: Rejected - mixing type categories would be confusing

### Decision 3: Share Type Mapping Logic Where Possible
**What**: Extend existing filter functions rather than duplicating:
```javascript
// Extend existing function
function byteLengthToCppType(byteLength, isSigned = false) {
    const baseMap = { 1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t', 8: 'uint64_t' };
    if (isSigned) {
        return baseMap[byteLength].replace('uint', 'int');
    }
    return baseMap[byteLength];
}
```

**Why**:
- Reduces code duplication
- Centralized type mapping logic
- Easier to maintain

### Decision 4: Validation Strategy
**What**: Use fail-fast validation with detailed error messages:
```javascript
if (!validByteLengths.includes(field.byteLength)) {
    throw new Error(
        `[ViewModel Builder] 字段 '${field.fieldName}' 的 byteLength 必须为 1、2、4 或 8。` +
        `收到: ${field.byteLength}`
    );
}
```

**Why**:
- Errors caught early in ViewModel builder
- Clear context for debugging (field name, expected vs actual)
- Follows UnsignedInt gold standard pattern

### Decision 5: Template Strategy
**What**: Use conditional rendering in main templates, not micro-templates for each type:
```nunjucks
{% for field in fields %}
    {% if field.fieldType == 'SignedInt' %}
    {{ field.byteLength | byteLengthToCppType(true) }} {{ field.fieldName }};
    {% elif field.fieldType == 'Float' %}
    {{ field.precision | precisionToCppType }} {{ field.fieldName }};
    {% endif %}
{% endfor %}
```

**Why**:
- Most types have minimal differences in rendering
- Avoids template file explosion
- Only create micro-templates if type-specific logic is complex

**Alternatives considered**:
- One micro-template per type: Rejected - overkill for simple types
- Macro-based approach: Rejected - less readable, harder to debug

## Type-Specific Handling

### SignedInt
- **Raw**: Use `int8_t`, `int16_t`, `int32_t`, `int64_t` based on byteLength
- **Domain**: Same as UnsignedInt (validation, scale, valueRange)
- **API**: `deserialize_signed_int_generic`, `serialize_signed_int_generic`

### Float
- **Raw**: Use `float` or `double` based on `precision` attribute
- **Validation**: `precision` must be "float" or "double"
- **Domain**: Support valueRange, scale conversion
- **API**: `deserialize_float_generic`, `serialize_float_generic`

### MessageId
- **Raw**: Treat as integer (signed or unsigned based on `baseType`)
- **Special**: Store `messageIdValue` in metadata for dispatcher use
- **Domain**: Optional validation against `messageIdValue`
- **API**: Same as integer APIs

### String
- **Raw**: `std::string` or `char[N]` based on `length`
- **Fixed-length**: `length > 0` → `char[length]`
- **Variable-length**: `length == 0` → `std::string`
- **Encoding**: Store in metadata (not used in current implementation per logic doc)
- **API**: `deserialize_string_generic`, `serialize_string_generic`

### Timestamp
- **Raw**: Store as integer (unsigned, sized by byteLength)
- **Unit**: Store unit in metadata (seconds/milliseconds/day-milliseconds/etc.)
- **Domain**: Current implementation keeps as integer (no conversion per logic doc)
- **Future**: Unit conversion logic placeholder
- **API**: Same as unsigned integer APIs

### Bcd
- **Raw**: Store as `std::string` (BCD decoded to decimal string)
- **Validation**: `byteLength` must be valid
- **Domain**: String representation, optional valueRange (string comparison)
- **Scale**: Optional numeric scaling
- **API**: `deserialize_bcd_generic`, `serialize_bcd_generic`

## Risks / Trade-offs

### Risk 1: Type System Complexity
**Risk**: Adding 6 types at once could introduce subtle bugs.

**Mitigation**:
- Implement incrementally (one type at a time)
- Test each type independently before moving to next
- Use UnsignedInt tests as reference

### Risk 2: File Size Growth
**Risk**: `raw_viewmodel_builder.js` could exceed 300 lines.

**Mitigation**:
- Monitor file size during implementation
- Split into `raw_viewmodel_builder_primitives.js` if needed
- Keep validation and builder functions focused

### Risk 3: API Binding Inconsistency
**Risk**: Different types might call runtime APIs inconsistently.

**Mitigation**:
- Centralize API mapping in `raw_filters.js`
- Document API naming conventions
- Verify against C++ framework implementation

## Migration Plan

### Phase 1: Preparation (No user impact)
1. Review UnsignedInt implementation files
2. Create test protocols for each new type
3. Verify C++ runtime framework has required APIs

### Phase 2: Implementation (One type at a time)
For each type:
1. Implement Raw layer (ViewModel + filters)
2. Implement Domain layer (ViewModel + filters)
3. Update config_parser.js validation
4. Test with simple protocol
5. Test with complex attributes (validWhen, valueRange, scale)
6. Commit when type is fully working

### Phase 3: Integration Testing
1. Create comprehensive test protocol using all 6 types
2. Verify end-to-end code generation
3. Verify generated C++ code compiles
4. Run C++ test suite

### Phase 4: Documentation
1. Update README with supported types
2. Add examples for each type

### Rollback Plan
- Each type is independent
- Can revert individual type implementation without affecting others
- UnsignedInt and Bitfield remain untouched

## Open Questions

### Q1: Should we add unit conversion for Timestamp now or later?
**Status**: Deferred to future work

**Rationale**: According to `docs/logic/Timestamp.md`, current implementation does not perform unit conversion. Domain layer keeps as integer. This can be added later without breaking changes.

### Q2: Should String encoding conversion be implemented?
**Status**: Deferred to future work

**Rationale**: According to `docs/logic/String.md`, encoding is stored but not used for conversion. This aligns with current runtime framework capabilities.

### Q3: How to handle BCD string valueRange validation?
**Status**: Implement as string comparison

**Rationale**: BCD is represented as string in Domain layer. ValueRange will use string comparison, which may not be semantically correct for numeric ranges. Document this limitation.
