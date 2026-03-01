## Context

本变更聚焦于 C++ 代码生成器的字段类型覆盖。当前生成器采用 M‑V‑VM 与三阶段（Raw/Domain/Facade）结构，`UnsignedInt` 的实现是黄金标准，但 `Padding`/`Reserved` 缺失，导致协议层占位字段无法在流水线中一致生成。配置规范在 `docs/json spec.md` 第 13 节已定义 `Padding/Reserved` 的属性与两阶段特殊处理，逻辑文档 `docs/logic/Padding.md`、`docs/logic/Reserved.md` 说明了现有行为差异。本次变更将扩展为真正的按位填充/保留能力，并据此在运行时框架新增按位读/写/填充支持；`ValidWhen` 语义仍要求字段总是被物理解析，业务层仅作有效性标记并跳过业务校验/换算。

## Goals / Non-Goals

**Goals:**
- 为 `Padding`/`Reserved` 增加与 `UnsignedInt` 一致的三阶段生成能力（Raw/Domain/Facade），严格遵循 `src/AGENTS.md` 与 `src/GLOSSARY.md` 的架构/术语约束。
- 通过新增微模板文件接入现有主模板，不修改生成器主循环逻辑。
- ViewModel/Filter 追加映射与绑定，保持纯净 ViewModel 与 runtime‑first API 绑定风格。
- 严格落实 `ValidWhen` 语义与 “Raw 包含、Domain 不包含” 的结构规则。
- 支持 `bitLength` 的位级读写与填充，运行时框架新增按位读/写/填充 API，避免向上取整到字节。

**Non-Goals:**
- 不引入跨阶段共享代码；若需要新增运行时能力，仅限位级读写/填充所需的最小支持。
- 不改变现有字段类型的行为与语义。

## Decisions

1) **微模板扩展而非修改主模板**
   - 方案：为 `Padding/Reserved` 在 `raw/domain/facade` 各阶段新增独立微模板，通过 `{% include %}` 由主模板动态加载。
   - 备选：直接在主模板内插入条件分支。
   - 选择理由：与 `UnsignedInt` 的扩展方式一致，保持结构可维护与阶段内自包含。

2) **配置校验落在 config_parser/domain_model_schema**
   - 方案：在 `config_parser.js` 与 `domain_model_schema.js` 中校验 `fillValue` 为 **1~2 位十六进制**（单字节模式），并仅在 `byteLength` 或 `bitLength` 存在时允许出现。
   - 备选：在 ViewModel Builder 中重复校验 `byteLength/bitLength/fillValue` 合法性。
   - 选择理由：遵循 AGENTS 中 “Trust Upstream” 与单一事实来源约束，避免生成阶段重复校验。

3) **Filter 负责 API 绑定，模板仅装配调用**
   - 方案：在现有 `*_filters.js` 中追加类型映射与 runtime API 绑定（与 `UnsignedInt` 绑定方式一致，如 `framework::read_xxx` / `write_xxx` 风格）。
   - 备选：在模板中实现读写/填充逻辑。
   - 选择理由：runtime‑first 约束，模板只做装配与结构选择。

4) **Raw 保留、Domain 丢弃**
   - 方案：Raw 结构体包含 `Padding/Reserved` 字段（自动索引命名），Domain 结构体不包含；`from_raw()` 丢弃，`to_raw()` 按 `fillValue` 或默认 0 填充。
   - 备选：在 Domain 中保留为可选字段。
   - 选择理由：与 `docs/json spec.md` 与逻辑文档一致，避免业务层暴露无语义字段。

5) **bitLength 采用真正位级处理**
   - 方案：`bitLength` 按位读取/写入/填充，确保后续字段从正确的 bit 偏移开始；Raw 存储为承载容器（字节数为 `ceil(bitLength/8)`），但读写位数严格等于 `bitLength`。
   - 按位填充：`fillValue` 作为**单字节模式**按位重复填充，位顺序与运行时位偏移一致（字节内 MSB→LSB）；未配置时填 0。
   - 备选：继续按字节向上取整处理。
   - 选择理由：满足更精确的协议语义需求，避免 bit 级布局被破坏。

6) **ValidWhen 语义统一**
   - 方案：Raw 始终解析字段；业务层只在有效性上标记并跳过业务校验/换算。对 `Padding/Reserved` 因 Domain 不暴露，保持解析但不参与业务逻辑。
   - 备选：在条件不满足时跳过解析。
   - 选择理由：遵循 `ValidWhen` 的定义与现有阶段边界约束。

## Risks / Trade-offs

- [位级读写增加运行时复杂度] → 优先复用现有 bitfield/位操作能力，如需新增 API，限定为最小可用集并保持阶段自包含。
- [fillValue 长度与字段长度不匹配] → 依赖上游解析/校验；若现有实现已有断言，保持一致；否则在任务阶段评估是否补充。
- [与 `nodegen/` 真实逻辑偏差] → 在实现时以 `nodegen/` 与 `templates/` 为准进行对齐，避免仅依据逻辑文档。

## Migration Plan

- 更新运行时框架以支持按位读/写/填充，并接入生成模板。
- 以 `tests/generated/padding_reserved/` 产物为契约回归点重新生成与回归，必要时更新预期产物与用例。

## Open Questions

- 暂无（已确定按位填充与上游校验策略）。
