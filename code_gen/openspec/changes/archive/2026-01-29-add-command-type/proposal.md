## Why

目前 C++ 代码生成器已支持 `UnsignedInt`，但 `Command` 类型缺失，导致协议中含 `Command` 字段无法生成正确的 Raw/Domain/Facade 代码。为保证生成器类型覆盖完整、与既有黄金标准一致，需要补齐 `Command`。

## What Changes

- 新增 `Command` 类型的 C++ 生成支持，严格复用 `UnsignedInt` 的模式（ViewModelBuilder / Filters / Templates）。
- 新增独立微模板文件（raw/domain/facade）并通过现有主模板的 `{% include %}` 动态加载。
- 在现有过滤器与 ViewModelBuilder 中追加 `Command` 的映射与校验逻辑。
- 保持主循环与既有 API 结构不变，确保向后兼容。

## Capabilities

### New Capabilities
- `command-generator`: 为协议字段类型 `Command` 生成 C++ 代码，覆盖 Raw/Domain/Facade 三阶段，并与 `UnsignedInt` 代码风格与接口保持一致。

### Modified Capabilities
- （无）

## Impact

- 代码生成器：`src/generators/cpp/{raw,domain,facade}/` 相关模板、ViewModelBuilder、Filters。
- 逻辑与规范引用：`docs/logic/Command.md`、`docs/json spec.md`、`src/AGENTS.md`。
- 生成结果与测试：受 `Command` 相关协议解析结构（如 `tests/generated/command/`）影响。
