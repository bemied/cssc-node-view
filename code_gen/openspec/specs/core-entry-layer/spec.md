# Core Entry Layer Specification

## Purpose
Define the core parser and schema responsibilities for producing valid Domain Models.
## Requirements
### Requirement: Domain Model Schema Definition

系统 **必须 (SHALL)** 提供 `src/domain_model_schema.js` 文件，定义 Domain Model 的 JSON Schema 契约。

**约束:**
- Schema **必须** 作为单一事实来源 (Single Source of Truth)
- Schema **禁止** 包含任何运行时逻辑，只能定义数据结构
- Schema **必须** 覆盖 `docs/json spec.md` 中定义的所有字段类型

**支持的字段类型:**
- 基础类型: SignedInt, UnsignedInt, Float
- 特殊类型: MessageId, Bcd, Timestamp, String
- 复合类型: Bitfield, Encode, Struct, Array, Command
- 辅助类型: Padding, Reserved, Checksum

#### Scenario: Schema exports valid JSON Schema object
- **WHEN** `domain_model_schema.js` 被导入
- **THEN** 导出的对象是有效的 JSON Schema (Draft-07)
- **AND** 包含 `$schema`, `type`, `properties`, `required` 等必要字段

#### Scenario: Schema covers all root properties
- **WHEN** 检查 Schema 的 `properties` 定义
- **THEN** 包含 `name`, `description`, `version`, `defaultByteOrder`, `structAlignment`, `fields`
- **AND** `name`, `defaultByteOrder`, `fields` 标记为必填

#### Scenario: Schema covers all field types
- **WHEN** 检查 Schema 的 field type 定义
- **THEN** 支持所有 14 种字段类型的校验
- **AND** 每种类型包含其特有属性的校验规则

---

### Requirement: Config Parser Implementation

系统 **必须 (SHALL)** 提供 `src/config_parser.js` 文件，负责读取原始 JSON、验证 Schema、补全默认值、输出纯净的 Domain Model。

**硬性约束 (AGENTS.md 4.2):**
- **绝对禁止** 包含任何目标语言（C++, Python）的特定逻辑
- **绝对禁止** 出现 `isCpp`, `structName`, `cppType` 等语言相关字段
- **必须** 是语言无关的纯配置解析器

**功能要求:**
- 读取 JSON 配置文件
- 使用 `domain_model_schema.js` 进行 Schema 校验
- 补全缺失的默认值
- 返回纯净的 Domain Model 对象

#### Scenario: Parse valid JSON configuration
- **WHEN** 调用 `parseConfig(filePath)` 传入有效的 JSON 配置文件路径
- **THEN** 返回解析后的 Domain Model 对象
- **AND** Domain Model 包含完整的、补全默认值后的数据

#### Scenario: Reject invalid JSON structure
- **WHEN** 调用 `parseConfig(filePath)` 传入结构不符合 Schema 的 JSON 文件
- **THEN** 抛出包含详细错误信息的异常
- **AND** 错误信息包含具体的校验失败位置和原因

#### Scenario: Apply default values
- **WHEN** JSON 配置中缺少可选字段
- **THEN** Domain Model 中填充 Schema 定义的默认值
- **AND** 例如 `defaultByteOrder` 缺失时默认为 `"big"`

#### Scenario: No target language logic
- **WHEN** 检查 `config_parser.js` 的源代码
- **THEN** 不包含任何 C++/Python 关键字或类型名称
- **AND** 不包含 `struct`, `class`, `uint8_t`, `int32_t` 等目标语言词汇

---

### Requirement: Index Entry Implementation

系统 **必须 (SHALL)** 提供 `src/index.js` 文件，作为流程编排入口，负责调度后续的生成器。

**功能要求:**
- 接收输入文件路径和输出目录
- 调用 `config_parser.js` 获取 Domain Model
- 动态发现并调度 `src/generators/<language>/` 下的生成器
- 支持 Raw/Domain/Facade 三阶段调度

#### Scenario: Complete generation pipeline
- **WHEN** 调用 `generate(inputPath, outputDir, options)` 传入有效配置
- **THEN** 依次调用 config_parser 解析配置
- **AND** 依次调用 Raw、Domain、Facade 生成器
- **AND** 在 outputDir 生成对应的代码文件

#### Scenario: Dynamic generator discovery
- **WHEN** `src/generators/cpp/` 目录存在 `raw/`, `domain/`, `facade/` 子目录
- **THEN** 自动发现并调用各阶段的生成器
- **AND** 生成器不存在时跳过并记录警告

#### Scenario: Multi-language support preparation
- **WHEN** 调用 `generate()` 时指定 `languages: ['cpp']`
- **THEN** 仅调用 C++ 生成器
- **AND** 支持未来扩展 Python 等其他语言

---

### Requirement: CLI Tool Implementation

系统 **必须 (SHALL)** 提供 `bin/cli.js` 文件，作为命令行入口用于测试代码生成器。

**功能要求:**
- 解析命令行参数（输入文件、输出目录）
- 调用 `src/index.js` 的主函数
- 输出执行日志（Success/Error）

#### Scenario: Generate code via CLI
- **WHEN** 执行 `node bin/cli.js --input config.json --output ./output`
- **THEN** 调用代码生成器处理 config.json
- **AND** 在 ./output 目录生成代码文件
- **AND** 输出成功日志

#### Scenario: Display error on invalid input
- **WHEN** 执行 `node bin/cli.js --input nonexistent.json`
- **THEN** 输出清晰的错误信息
- **AND** 返回非零退出码

#### Scenario: Display help information
- **WHEN** 执行 `node bin/cli.js --help`
- **THEN** 输出使用说明和参数列表

### Requirement: Semantic Validation Stage
The config parser SHALL perform semantic validation after schema validation and before returning the Domain Model.

Rules:
- fieldName is a non-empty string.
- validWhen.field resolves to an existing field path (including bitfield subfields).
- valueRange entries satisfy min <= max with type-consistent bounds.
- Bitfield subFields satisfy startBit <= endBit and endBit < byteLength * 8.
- Encode map values are unique within a field.
- Array countFromField resolves to an existing field path and refers to an integer-like field (UnsignedInt, SignedInt, MessageId) or a Bitfield subField.
- Array countFromField MUST reference a field defined earlier in the same containing scope.
- Array bytesInTrailer requires element size to be statically known; variable-length String (length=0) or dynamic/greedy nested Arrays are invalid; Struct elements are allowed only when all descendants are fixed-size.

#### Scenario: valueRange min > max
- **GIVEN** a field with valueRange [{min: 10, max: 5}]
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the field path

#### Scenario: validWhen reference missing
- **GIVEN** a field with validWhen.field referencing a non-existent path
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the missing reference

#### Scenario: Bitfield subField out of range
- **GIVEN** a Bitfield with byteLength 1 and a subField endBit 9
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the bitfield and subField

#### Scenario: Encode maps duplicate values
- **GIVEN** an Encode field whose maps contain duplicate values
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the duplicate value

#### Scenario: Array countFromField missing
- **GIVEN** an Array with countFromField referencing a non-existent path
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the missing reference

#### Scenario: Array countFromField points to non-integer
- **GIVEN** an Array with countFromField referencing a String field
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the countFromField path

#### Scenario: Array countFromField references later field
- **GIVEN** an Array whose countFromField references a field defined after the array in the same scope
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the ordering constraint

#### Scenario: Greedy array element size not fixed
- **GIVEN** an Array with bytesInTrailer and a variable-length element (String length=0 or dynamic/greedy nested Array)
- **WHEN** parseConfig runs
- **THEN** it fails with an error referencing the Array element

