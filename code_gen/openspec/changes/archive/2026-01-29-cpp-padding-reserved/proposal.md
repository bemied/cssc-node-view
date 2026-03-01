## Why

当前 C++ 代码生成器已完成 UnsignedInt 的三阶段实现，但缺少 Padding 与 Reserved 字段类型，导致协议中这两类字段无法被正确生成与贯通 Raw/Domain/Facade 流水线。此变更用于补齐字段类型覆盖面并与现有黄金标准保持一致，避免人工补丁与逻辑分叉。

## What Changes

- 新增 Padding/Reserved 字段类型的三阶段生成能力（Raw/Domain/Facade），严格复用 UnsignedInt 的模式与目录结构。
- 新增对应的微模板文件（如 `padding_raw.h.njk`、`reserved_domain.cpp.njk` 等），通过 `{% include %}` 动态接入现有主模板。
- 在现有 ViewModelBuilder 与 Filters 中追加类型映射与绑定逻辑，校验应落在 `config_parser.js` / `domain_model_schema.js`，保持 API 绑定与 UnsignedInt 一致。
- 扩展 C++ 运行时框架能力，支持 `bitLength` 的按位读/写/填充。
- 严格落实 `ValidWhen` 语义：字段物理解析始终发生，条件不满足时仅在业务层标记无效并跳过业务校验/换算。
- 参考 `nodegen/` 与 `templates/` 的真实逻辑，并对齐 `docs/logic/Padding.md`、`docs/logic/Reserved.md` 作为解释性依据。
- 生成代码必须包含中文注释。

## Capabilities

### New Capabilities
- `padding-reserved-generator`: 为 C++ 代码生成器新增 Padding 与 Reserved 字段类型的三阶段生成能力与模板覆盖。

### Modified Capabilities

## Impact

- 影响目录：`src/generators/cpp/{raw,domain,facade}/`、`templates/`、相关 `*_viewmodel_builder.js` 与 `*_filters.js`。
- 影响运行时：`src/generators/cpp/protocol_parser_framework/` 增加按位读/写/填充 API。
- 影响产物：新增/变更生成的 C++ 结构体与解析逻辑（参考 `tests/generated/padding_reserved/` 的契约）。
- 依赖输入：`docs/logic/*.md`、`docs/json spec.md`、`src/AGENTS.md`、`src/GLOSSARY.md`、`UnsignedInt` 现有实现。
