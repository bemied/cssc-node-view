## 1. SignedInt Implementation
- [ ] 1.1 Add `validateSignedIntField()` to `raw_viewmodel_builder.js`
- [ ] 1.2 Add `buildSignedIntRawViewModel()` to `raw_viewmodel_builder.js`
- [ ] 1.3 Update `buildRawViewModel()` to handle `SignedInt` type
- [ ] 1.4 Add signed integer type mapping to `raw_filters.js` (`byteLengthToSignedCppType`)
- [ ] 1.5 Update `deserializeApi()` and `serializeApi()` in `raw_filters.js` for SignedInt
- [ ] 1.6 Add `validateSignedIntField()` to `domain_viewmodel_builder.js`
- [ ] 1.7 Add `buildSignedIntDomainViewModel()` to `domain_viewmodel_builder.js`
- [ ] 1.8 Update `buildDomainViewModel()` to handle SignedInt conversion
- [ ] 1.9 Test SignedInt with validation, valueRange, scale attributes

## 2. Float Implementation
- [ ] 2.1 Add `validateFloatField()` to `raw_viewmodel_builder.js`
- [ ] 2.2 Add `buildFloatRawViewModel()` to `raw_viewmodel_builder.js`
- [ ] 2.3 Update `buildRawViewModel()` to handle `Float` type
- [ ] 2.4 Add precision mapping to `raw_filters.js` (`precisionToCppType`: float→`float`, double→`double`)
- [ ] 2.5 Update `deserializeApi()` and `serializeApi()` in `raw_filters.js` for Float
- [ ] 2.6 Add `validateFloatField()` to `domain_viewmodel_builder.js`
- [ ] 2.7 Add `buildFloatDomainViewModel()` to `domain_viewmodel_builder.js`
- [ ] 2.8 Update `buildDomainViewModel()` to handle Float conversion
- [ ] 2.9 Test Float with precision (float/double), valueRange, scale

## 3. MessageId Implementation
- [ ] 3.1 Add `validateMessageIdField()` to `raw_viewmodel_builder.js`
- [ ] 3.2 Add `buildMessageIdRawViewModel()` to `raw_viewmodel_builder.js`
- [ ] 3.3 Update `buildRawViewModel()` to handle `MessageId` type
- [ ] 3.4 Add MessageId type mapping based on `baseType` (UnsignedInt/SignedInt)
- [ ] 3.5 Update `deserializeApi()` and `serializeApi()` in `raw_filters.js` for MessageId
- [ ] 3.6 Add `validateMessageIdField()` to `domain_viewmodel_builder.js`
- [ ] 3.7 Add `buildMessageIdDomainViewModel()` to `domain_viewmodel_builder.js`
- [ ] 3.8 Update `buildDomainViewModel()` to handle MessageId conversion
- [ ] 3.9 Test MessageId with baseType, messageIdValue, valueRange

## 4. String Implementation
- [ ] 4.1 Add `validateStringField()` to `raw_viewmodel_builder.js`
- [ ] 4.2 Add `buildStringRawViewModel()` to `raw_viewmodel_builder.js`
- [ ] 4.3 Update `buildRawViewModel()` to handle `String` type
- [ ] 4.4 Add string length handling (fixed vs variable-length with `length==0`)
- [ ] 4.5 Update `deserializeApi()` and `serializeApi()` in `raw_filters.js` for String
- [ ] 4.6 Add `validateStringField()` to `domain_viewmodel_builder.js`
- [ ] 4.7 Add `buildStringDomainViewModel()` to `domain_viewmodel_builder.js`
- [ ] 4.8 Update `buildDomainViewModel()` to handle String conversion
- [ ] 4.9 Test String with fixed-length, variable-length (length=0), encoding

## 5. Timestamp Implementation
- [ ] 5.1 Add `validateTimestampField()` to `raw_viewmodel_builder.js`
- [ ] 5.2 Add `buildTimestampRawViewModel()` to `raw_viewmodel_builder.js`
- [ ] 5.3 Update `buildRawViewModel()` to handle `Timestamp` type
- [ ] 5.4 Add timestamp unit mapping to `raw_filters.js` (seconds/milliseconds/etc.)
- [ ] 5.5 Update `deserializeApi()` and `serializeApi()` in `raw_filters.js` for Timestamp
- [ ] 5.6 Add `validateTimestampField()` to `domain_viewmodel_builder.js`
- [ ] 5.7 Add `buildTimestampDomainViewModel()` to `domain_viewmodel_builder.js`
- [ ] 5.8 Update `buildDomainViewModel()` to handle Timestamp unit conversion
- [ ] 5.9 Test Timestamp with various units (seconds/milliseconds/day-milliseconds/etc.)

## 6. Bcd Implementation
- [ ] 6.1 Add `validateBcdField()` to `raw_viewmodel_builder.js`
- [ ] 6.2 Add `buildBcdRawViewModel()` to `raw_viewmodel_builder.js`
- [ ] 6.3 Update `buildRawViewModel()` to handle `Bcd` type
- [ ] 6.4 Add BCD byte length validation (must be valid)
- [ ] 6.5 Update `deserializeApi()` and `serializeApi()` in `raw_filters.js` for Bcd
- [ ] 6.6 Add `validateBcdField()` to `domain_viewmodel_builder.js`
- [ ] 6.7 Add `buildBcdDomainViewModel()` to `domain_viewmodel_builder.js`
- [ ] 6.8 Update `buildDomainViewModel()` to handle Bcd string conversion
- [ ] 6.9 Test Bcd with byteLength, defaultValue (string), valueRange (string)

## 7. Config Parser Updates
- [ ] 7.1 Add validation rules for SignedInt in `config_parser.js`
- [ ] 7.2 Add validation rules for Float in `config_parser.js`
- [ ] 7.3 Add validation rules for MessageId in `config_parser.js`
- [ ] 7.4 Add validation rules for String in `config_parser.js`
- [ ] 7.5 Add validation rules for Timestamp in `config_parser.js`
- [ ] 7.6 Add validation rules for Bcd in `config_parser.js`
- [ ] 7.7 Add field sanitization for all new types (trim, normalize)

## 8. Integration Testing
- [ ] 8.1 Create test protocol with all 6 new field types
- [ ] 8.2 Verify Raw layer code generation (structs, parse_from, serialize_to)
- [ ] 8.3 Verify Domain layer code generation (business structs, from_raw, to_raw)
- [ ] 8.4 Verify Facade layer integration (end-to-end parsing pipeline)
- [ ] 8.5 Test validWhen conditions for all types
- [ ] 8.6 Test valueRange validation for numeric types
- [ ] 8.7 Test scale/unit conversion for applicable types
- [ ] 8.8 Verify error messages are clear and traceable

## 9. Documentation
- [ ] 9.1 Verify all logic docs (`docs/logic/*.md`) are complete
- [ ] 9.2 Update main README with new supported types (if applicable)
- [ ] 9.3 Add code generation examples for each new type
