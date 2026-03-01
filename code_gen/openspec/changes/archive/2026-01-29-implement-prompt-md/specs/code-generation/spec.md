## ADDED Requirements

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
