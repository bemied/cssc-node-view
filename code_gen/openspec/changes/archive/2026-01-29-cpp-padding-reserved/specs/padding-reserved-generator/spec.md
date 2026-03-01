## ADDED Requirements

### Requirement: C++ 生成器支持 Padding/Reserved 三阶段产出
当 JSON 配置中出现 `Padding` 或 `Reserved` 字段时，C++ 生成器 MUST 在 Raw/Domain/Facade 三阶段生成对应产物，且三阶段目录结构与 `UnsignedInt` 模式一致。

#### Scenario: 生成三阶段产物
- **WHEN** 输入配置包含 `Padding` 与 `Reserved` 字段
- **THEN** 生成结果中 Raw/Domain/Facade 三阶段均包含对应文件与管线装配

### Requirement: Raw 阶段按位/按字节读取并保留字段
Raw 层 MUST 读取并保留 `Padding/Reserved` 的物理布局：当存在 `byteLength` 时按字节读取指定长度；当存在 `bitLength` 时按位读取指定长度，保持位级精度并确保后续字段从正确的 bit 偏移开始。生成的 Raw 结构体包含该字段（使用显式 `fieldName` 或自动索引命名）。

#### Scenario: byteLength 读取
- **WHEN** `Padding` 配置为 `byteLength = 4`
- **THEN** Raw 反序列化读取 4 字节并写入对应 Raw 字段

#### Scenario: bitLength 位级读取
- **WHEN** `Reserved` 配置为 `bitLength = 12`
- **THEN** Raw 反序列化读取 12 位并保持位级偏移一致

### Requirement: Domain 层丢弃字段并按 fillValue 填充
Domain 结构体 MUST 不包含 `Padding/Reserved` 字段；`from_raw()` MUST 丢弃对应 Raw 数据；`to_raw()` MUST 使用 `fillValue`（若缺省则填 0）填充 Raw 字段。对 `byteLength`，填充按字节重复该单字节模式；对 `bitLength`，按位重复该单字节模式，位顺序与运行时位偏移一致（字节内 MSB→LSB）。

#### Scenario: to_raw 使用 fillValue
- **WHEN** `Padding` 配置 `fillValue = "FF"`
- **THEN** `to_raw()` 生成的 Raw 字段以 `0xFF` 填充

#### Scenario: to_raw 默认填 0
- **WHEN** `Reserved` 未配置 `fillValue`
- **THEN** `to_raw()` 生成的 Raw 字段以 `0x00` 填充

#### Scenario: bitLength 按位重复填充
- **WHEN** `Padding` 配置 `bitLength = 6` 且 `fillValue = "3F"`
- **THEN** `to_raw()` 按位重复 `0x3F` 的模式填充 6 位

### Requirement: 配置解析校验 fillValue 格式与长度
配置解析阶段 MUST 校验 `fillValue` 为合法十六进制字符串且长度为 **1~2 个十六进制字符**（单字节模式）；长度超过 2 必须报错。

#### Scenario: fillValue 超过 1 字节
- **WHEN** `fillValue = "0F0F"`
- **THEN** 配置解析报错，提示填充值长度超过 1 字节

#### Scenario: fillValue 为单个十六进制字符
- **WHEN** `fillValue = "F"`
- **THEN** 配置解析通过并按单字节模式处理

### Requirement: ValidWhen 语义保持一致
无论 `ValidWhen` 条件是否满足，Raw 层 MUST 解析 `Padding/Reserved` 的物理字段；当条件不满足时，业务层 MUST 仅标记无效并跳过业务校验/单位换算。

#### Scenario: ValidWhen 不满足
- **WHEN** `ValidWhen` 条件为 false
- **THEN** Raw 仍完成解析，业务层不执行校验与换算

### Requirement: 生成代码包含中文注释
生成的 C++ 代码 MUST 在 `Padding/Reserved` 相关逻辑处包含中文注释，用于解释该字段的占位或保留语义。

#### Scenario: 注释存在
- **WHEN** 生成 C++ 代码包含 `Padding/Reserved` 字段
- **THEN** 对应位置出现中文注释说明
