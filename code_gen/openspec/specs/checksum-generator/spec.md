# checksum-generator Specification

## Purpose
Define Checksum generation requirements across raw, domain, and facade layers.
## Requirements
### Requirement: Checksum Raw Layer Generator
系统必须（SHALL）提供 Checksum Raw 层代码生成器，生成校验值读取、校验与写入逻辑。

**约束**：
- 必须使用 `protocol_checksum.h` 中的算法类（由算法注册表映射）
- 必须使用 `protocol_common.h` 的 `read_with_byte_order` / `write_with_byte_order`
- 必须在 Raw 层始终校验 checksum，不受 validWhen 影响
- rangeStartRef / rangeEndRef 仅支持顶层字段名
- rangeStartRef 为空时使用起始偏移 0
- rangeEndRef 为空时使用当前 checksum 字段起始偏移（`ctx.offset`）

#### Scenario: CRC16-Modbus 反序列化校验
- **GIVEN** 一个 Checksum 字段，algorithm="crc16-modbus"、byteLength=2、rangeStartRef="header"、rangeEndRef="payload"
- **WHEN** 生成 Raw 层反序列化代码
- **THEN** 生成代码 SHALL 读取 `uint16_t` 期望值并实例化算法类进行校验
- **AND** 校验失败时 SHALL 返回失败

#### Scenario: validWhen 不影响 Raw 校验
- **GIVEN** 一个配置了 validWhen 的 Checksum 字段
- **WHEN** 生成 Raw 层代码
- **THEN** 生成代码 SHALL 不包含 validWhen 条件包裹

#### Scenario: 范围默认值处理
- **GIVEN** 一个 Checksum 字段缺省 rangeStartRef 或 rangeEndRef
- **WHEN** 生成 Raw 层代码
- **THEN** rangeStartRef 缺省时 SHALL 使用 0 作为起始偏移
- **AND** rangeEndRef 缺省时 SHALL 使用当前 checksum 字段起始偏移（`ctx.offset`）

---

### Requirement: Checksum Domain Layer Generator
系统必须（SHALL）提供 Checksum Domain 层代码生成器，生成 Raw ↔ Domain 转换代码。

**约束**：
- Domain 层不重新计算或校验 checksum
- validWhen 仅影响 `{field}_valid` 标志，不影响 checksum 值拷贝

#### Scenario: validWhen 标志生成
- **GIVEN** 一个配置了 validWhen 的 Checksum 字段
- **WHEN** 生成 Domain 层代码
- **THEN** Domain 结构体 SHALL 包含 `{fieldName}_valid` 布尔标志
- **AND** `from_raw()` SHALL 根据条件设置该标志
- **AND** checksum 值 SHALL 始终从 Raw 拷贝到 Domain

#### Scenario: 无 validWhen 的值拷贝
- **GIVEN** 一个未配置 validWhen 的 Checksum 字段
- **WHEN** 生成 Domain 层代码
- **THEN** `from_raw()` SHALL 直接拷贝 checksum 值且不进行校验

---

### Requirement: Checksum Facade Layer Generator
系统必须（SHALL）提供 Facade 层代码生成器，保持标准三阶段流水线。

#### Scenario: 序列化大小计算
- **GIVEN** 一个包含 Checksum 字段且 byteLength=4 的协议
- **WHEN** 生成序列化大小计算代码
- **THEN** 计算结果 SHALL 增加 4 字节

---

### Requirement: Checksum ViewModel & Filter Mapping
系统必须（SHALL）提供 Checksum 的 ViewModel 构建与过滤器映射。

**约束**：
- ViewModel 仅包含抽象元数据（algorithm、byteLength、parameters、range refs 等），不得包含 C++ 类型或模板语法
- Filters SHALL 将算法名映射为运行时类与返回类型，并生成构造参数与 setter 调用

#### Scenario: ViewModel 纯净性
- **GIVEN** 一个 Checksum 字段定义
- **WHEN** 构建 ViewModel
- **THEN** ViewModel SHALL 不包含 `uint16_t`、`Checksum_CRC<...>` 等 C++ 语法片段

---

### Requirement: Checksum Config Validation
config_parser SHALL 验证 Checksum 字段的必填属性与引用合法性。

#### Scenario: 缺少 algorithm
- **GIVEN** 一个缺少 algorithm 的 Checksum 字段
- **WHEN** parseConfig 运行
- **THEN** 解析 SHALL 失败并报告缺失属性

#### Scenario: 非顶层范围引用
- **GIVEN** rangeStartRef="header.magic" 的 Checksum 字段
- **WHEN** parseConfig 运行
- **THEN** 解析 SHALL 失败并报告仅支持顶层字段名

#### Scenario: 引用不存在的字段
- **GIVEN** rangeEndRef 指向不存在的字段名
- **WHEN** parseConfig 运行
- **THEN** 解析 SHALL 失败并报告引用无效

---

### Requirement: Checksum Micro-Template Architecture
系统必须（SHALL）为 Checksum 采用独立微模板文件，并由主模板 `{% include %}` 引用。

**模板文件**：
- `checksum_field.h.njk` - Raw/Domain 字段定义
- `checksum_deserialize.cpp.njk` - Raw 层反序列化
- `checksum_serialize.cpp.njk` - Raw 层序列化
- `checksum_from_raw.cpp.njk` - Domain 层 Raw → Domain
- `checksum_to_raw.cpp.njk` - Domain 层 Domain → Raw
- `checksum_size.cpp.njk` - Facade 序列化大小计算

#### Scenario: 微模板通过 include 引用
- **GIVEN** 需要生成 Checksum Raw 反序列化代码
- **WHEN** 渲染主模板
- **THEN** 必须通过 `{% include %}` 引用 `checksum_deserialize.cpp.njk`
