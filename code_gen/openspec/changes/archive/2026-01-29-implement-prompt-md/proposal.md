## Why

当前 C++ 代码生成器已实现 UnsignedInt 的完整三阶段流程，但缺少 Checksum 字段类型，导致包含校验字段的协议需要手工补齐逻辑。为补齐字段类型矩阵并与既有架构约束对齐，需要新增 Checksum 的端到端生成能力。

## What Changes

- 新增 Checksum 字段类型的 Raw/Domain/Facade 三阶段生成能力，整体模式严格对齐 UnsignedInt（复制模式，替换逻辑）。
- 在 config_parser 与 domain_model_schema 中补齐 Checksum 所需属性校验与解析（algorithm、byteLength、rangeStartRef/rangeEndRef、parameters 等）。
- 扩展各阶段 ViewModel Builder、Filters 与微模板，确保运行时 API 绑定一致并保持 ViewModel 纯净性。
- 落实 ValidWhen 语义：物理层始终解析字段，业务层在条件不满足时仅标记无效并跳过范围校验与单位/缩放处理。
- 补充/更新相关生成测试样例或基准产物以覆盖 Checksum。

## Capabilities

### New Capabilities
- `checksum-generator`: 为 Checksum 字段提供 C++ Raw/Domain/Facade 三阶段生成能力与微模板体系。

### Modified Capabilities
- `code-generation`: 扩展已支持字段类型清单与通用约束，纳入 Checksum 的生成要求与 API 绑定规则。

## Impact

- 受影响代码目录：`src/generators/cpp/raw/`、`src/generators/cpp/domain/`、`src/generators/cpp/facade/` 及其 `templates/`。
- 受影响共享文件：`src/config_parser.js`、`src/domain_model_schema.js`、各阶段 `*_filters.js` 与 `*_viewmodel_builder.js`。
- 运行时框架可能需新增/复用校验相关 API 绑定（以现有运行时能力为准）。
- 生成物与测试基线需要扩展以覆盖 Checksum 字段场景。
