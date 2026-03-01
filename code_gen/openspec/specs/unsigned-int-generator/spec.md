# unsigned-int-generator Specification

## Purpose
Define UnsignedInt generation requirements across raw and domain layers.
## Requirements
### Requirement: UnsignedInt Raw Layer Generator
系统必须（SHALL）提供 Raw 层代码生成器，生成与二进制流 1:1 物理映射的序列化/反序列化代码。

**约束**：
- 必须调用运行时框架 `deserialize_unsigned_int_generic<T>` 进行反序列化
- 必须调用运行时框架 `serialize_unsigned_int_generic<T>` 进行序列化
- 禁止在生成代码中实现字节序转换逻辑（由运行时框架处理）
- 禁止执行 validWhen 条件判断
- 禁止执行 valueRange 范围校验

#### Scenario: 1字节无符号整数反序列化
- **GIVEN** 一个 byteLength=1 的 UnsignedInt 字段定义
- **WHEN** 生成 Raw 层反序列化代码
- **THEN** 生成调用 `deserialize_unsigned_int_generic<uint8_t>` 的代码

#### Scenario: 4字节无符号整数序列化
- **GIVEN** 一个 byteLength=4 的 UnsignedInt 字段定义
- **WHEN** 生成 Raw 层序列化代码
- **THEN** 生成调用 `serialize_unsigned_int_generic<uint32_t>` 的代码

#### Scenario: 忽略 validWhen 条件
- **GIVEN** 一个配置了 validWhen 的 UnsignedInt 字段
- **WHEN** 生成 Raw 层代码
- **THEN** 生成的代码无条件解析该字段，不包含条件判断

---

### Requirement: UnsignedInt Domain Layer Generator
系统必须（SHALL）提供 Domain 层代码生成器，生成 Raw ↔ Domain 转换代码。

**约束**：
- 必须应用 validWhen 条件，生成 `{field}_valid` 标志
- 必须在 validWhen 满足时执行 valueRange 范围校验
- 校验失败必须返回错误
- 禁止在 ViewModel 中包含 C++ 关键字

#### Scenario: validWhen 条件满足时进行范围校验
- **GIVEN** 一个配置了 validWhen 和 valueRange 的 UnsignedInt 字段
- **AND** validWhen 条件满足
- **WHEN** 执行 from_raw 转换
- **THEN** 执行范围校验，校验失败返回错误

#### Scenario: validWhen 条件不满足时跳过校验
- **GIVEN** 一个配置了 validWhen 和 valueRange 的 UnsignedInt 字段
- **AND** validWhen 条件不满足
- **WHEN** 执行 from_raw 转换
- **THEN** 设置 `{field}_valid = false`，跳过范围校验

#### Scenario: 多范围校验
- **GIVEN** 一个配置了多个 valueRange 区间的 UnsignedInt 字段（如 [0-10], [20-30]）
- **WHEN** 执行 from_raw 转换
- **THEN** 生成调用 `validate_multi_range` 的代码

---

### Requirement: UnsignedInt Facade Layer Generator
系统必须（SHALL）提供 Facade 层代码生成器，提供一键式序列化/反序列化入口。

**约束**：
- 反序列化流程：Binary Stream → Raw Deserialize → Domain Convert → Business Object
- 序列化流程：Business Object → Domain Convert → Raw Serialize → Binary Stream
- 禁止暴露 Raw 结构体给调用者

#### Scenario: 一键反序列化
- **GIVEN** 一个包含 UnsignedInt 字段的协议定义
- **WHEN** 调用 `deserialize_{Protocol}` 函数
- **THEN** 自动完成 Raw 解析和 Domain 转换，返回业务对象

#### Scenario: 一键序列化
- **GIVEN** 一个业务对象
- **WHEN** 调用 `serialize_{Protocol}` 函数
- **THEN** 自动完成 Domain 到 Raw 转换和序列化，输出二进制数据

---

### Requirement: UnsignedInt Filter Type Mapping
Filter 必须（SHALL）提供 byteLength 到 C++ 类型的映射。

**映射规则**：
| byteLength | C++ Type |
|------------|----------|
| 1 | uint8_t |
| 2 | uint16_t |
| 4 | uint32_t |
| 8 | uint64_t |

#### Scenario: 类型映射正确
- **GIVEN** byteLength = 2
- **WHEN** 应用 `byteLengthToCppType` 过滤器
- **THEN** 返回 "uint16_t"

---

### Requirement: UnsignedInt Micro-Template Architecture
系统必须（SHALL）采用微模板架构，将 UnsignedInt 逻辑拆分为独立模板文件。

**模板文件**：
- `unsigned_int_deserialize.cpp.njk` - Raw 层反序列化
- `unsigned_int_serialize.cpp.njk` - Raw 层序列化
- `unsigned_int_from_raw.cpp.njk` - Domain 层 Raw → Domain
- `unsigned_int_to_raw.cpp.njk` - Domain 层 Domain → Raw

#### Scenario: 微模板通过 include 引用
- **GIVEN** 主模板需要生成 UnsignedInt 反序列化代码
- **WHEN** 渲染主模板
- **THEN** 通过 `{% include %}` 引用 `unsigned_int_deserialize.cpp.njk`

---

### Requirement: UnsignedInt Default Value Handling
系统必须（SHALL）在序列化时正确处理 defaultValue。

**约束**：
- validWhen 满足时写入业务值
- validWhen 不满足时写入零值或 defaultValue

#### Scenario: 有效时写入业务值
- **GIVEN** 一个配置了 defaultValue=100 的 UnsignedInt 字段
- **AND** validWhen 条件满足
- **WHEN** 执行 to_raw 转换
- **THEN** 写入实际业务值

#### Scenario: 无效时写入默认值
- **GIVEN** 一个配置了 defaultValue=100 的 UnsignedInt 字段
- **AND** validWhen 条件不满足
- **WHEN** 执行 to_raw 转换
- **THEN** 写入 defaultValue (100)

#### Scenario: 无效且无默认值时写入零
- **GIVEN** 一个未配置 defaultValue 的 UnsignedInt 字段
- **AND** validWhen 条件不满足
- **WHEN** 执行 to_raw 转换
- **THEN** 写入零值

### Requirement: UnsignedInt ViewModel Trusts Parser
UnsignedInt ViewModel builders SHALL assume inputs have been validated by config_parser and SHALL NOT duplicate schema validation (fieldName, type, byteLength).

#### Scenario: Builder assumes validated input
- **GIVEN** a Domain Model produced by config_parser with a valid UnsignedInt field
- **WHEN** the UnsignedInt ViewModel builder runs
- **THEN** it builds the ViewModel without performing validation checks

