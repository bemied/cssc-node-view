## Context

当前 C++ 代码生成器已具备 `UnsignedInt` 的完整三阶段实现，并被视为黄金标准。新增 `Command` 类型需要在不改动主循环的前提下，通过追加模板、ViewModelBuilder 与 Filters 的方式实现，且必须遵循 `src/AGENTS.md` 与 `src/GLOSSARY.md` 约束。`Command` 的真实逻辑以 `nodegen/` 与 `templates/` 目录为准，`docs/logic/Command.md` 仅作参考。特别是 `ValidWhen` 语义：字段总是被物理解析，但当条件不满足时，在业务层标记为无效，并跳过范围校验、单位换算等业务逻辑。

## Goals / Non-Goals

**Goals:**
- 为 `Command` 类型补齐 Raw/Domain/Facade 三阶段生成能力，模板与 API 风格与 `UnsignedInt` 一致。
- 保持主模板/主循环不变，使用微模板 `{% include %}` 扩展。
- 在 ViewModelBuilder 与 Filters 中追加映射与校验逻辑，保证向后兼容。

**Non-Goals:**
- 不重构已有生成流程或改变现有类型的输出格式。
- 不改变 JSON 规范或协议结构，仅新增 `Command` 类型支持。

## Decisions

- **沿用 `UnsignedInt` 的实现模式**：复用现有目录与文件组织方式（raw/domain/facade），降低风格偏差与维护成本。
  - 备选：新建独立生成流程或统一大模板；被否决因为会破坏主循环与现有结构。
- **新增独立微模板文件**：为 `Command` 创建专用模板文件，由主模板 include 动态加载。
  - 备选：在现有模板内写分支逻辑；被否决因为会加重模板复杂度并偏离黄金标准。
- **追加式修改 ViewModelBuilder 与 Filters**：仅追加 `Command` 映射，不删改原逻辑。
  - 备选：重排现有映射或抽象公共逻辑；被否决因为风险大且违反一致性约束。
- **Domain 结构体与既有生成结果对齐**：`Command` 的 Domain 输出需严格对齐 `tests/generated/command/commandtestprotocol_parser.h` 中的结构体形态与字段布局。
  - 备选：仅遵循逻辑文档抽象设计；被否决因为可能破坏兼容性与既有测试基线。
- **Filters 命名无额外约束**：`framework::read_xxx` 按 `UnsignedInt` 规则选择与映射，不引入额外命名规范。
  - 备选：新增自定义命名规则；被否决因为未发现需求且会增大一致性风险。

## Risks / Trade-offs

- [Risk] `Command` 逻辑与 `docs/logic/Command.md` 细节偏差 → Mitigation：对照逻辑文档逐项落地，并与 `tests/generated/command/` 结构一致。
- [Risk] 过滤器映射到错误的 `framework::read_xxx` API → Mitigation：严格对照 `UnsignedInt` 的绑定方式与命名规则。
- [Risk] 模板 include 路径或命名不一致导致生成缺失 → Mitigation：复用 `UnsignedInt` 的模板命名规范与目录结构。

## Migration Plan

- 实现新增模板与映射逻辑后，运行既有生成流程验证产物。
- 若出现兼容性问题，可通过回滚新增文件与新增映射来恢复。

## Open Questions

- 无
