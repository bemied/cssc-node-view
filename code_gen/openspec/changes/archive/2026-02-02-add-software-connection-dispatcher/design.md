## Context

当前生成器仅覆盖单协议的 C++ 代码，缺少软件级多连接与多协议的统一入口与调度层。此次变更需要扩展配置规范、解析与语义校验，并新增 **软件/连接/调度 三类生成器** 来产出对应层次代码，复用既有单协议 Facade 产物与运行时框架能力，同时遵守 M-V-VM 分层与 Phase 隔离约束。

## Goals / Non-Goals

**Goals:**
- 在配置中新增“软件 -> 连接 -> 调度 -> 协议映射”的结构与字段定义，覆盖 TCP/UDP 的 MessageID 分发与 DDS 的 Topic 分发。
- 在解析/校验层建立软件与连接级 Domain Model，并执行 MessageID 位置/类型一致与数值唯一、Topic 唯一等语义校验。
- 在 C++ 软件/连接/调度 生成层新增代码，生成连接容器、配置注入、调度入口，并调用单协议 Facade 接口完成解析。
- 模板中加入必要的中文注释，满足输出要求。

**Non-Goals:**
- 不重写或替代任何单协议解析逻辑与运行时算法。
- 不新增其他语言生成器或重构既有 Phase 结构。
- 不实现具体网络 IO 或 DDS 中间件，仅生成调度入口与回调框架。

## Decisions

1) **新增软件/连接/调度三类生成器（独立于三阶段）**
- 新增 `src/generators/cpp/software/`、`src/generators/cpp/connection/`、`src/generators/cpp/dispatcher/` 三个独立目录，各自自包含 ViewModel / Filters / Templates。
- 软件级编排不放入 Facade 阶段，保持协议级 Facade 语义纯净，职责边界清晰。
- `src/index.js` 负责在“software 配置”路径下编排：子协议 raw/domain/facade → dispatcher → connection → software。

2) **配置结构以 software 为根**
- 设计 `software` 顶层，包含 `connections` 列表；每个连接包含 `name`、连接级参数（如 port / domainId 等）、`dispatch` 配置与 `messages` 映射。
- `dispatch.mode` 复用现有术语（`singleprotocal` / `multiprotocal` / `dds`），`messages` 的 key 为 MessageID 或 Topic。
- 不兼容 `single/multiple` 别名，统一使用 `singleprotocal/multiprotocal/dds`。
- 备选方案：连接与协议分散于多个文件并在软件层引用；因使用复杂度高而拒绝。

3) **语义校验集中在解析层**
- 在 `config_parser.js` / `config_semantic_validators.js` 中实现一致性与唯一性校验（MessageID 位置/类型一致、值唯一；DDS Topic 唯一）。
- 备选方案：在运行时动态校验；因违背 Single Source of Truth 而拒绝。

4) **调度代码策略**
- TCP/UDP：调度器先从 Buffer 读取 MessageID，再用 `switch-case` 路由到对应协议 Facade。
- DDS：生成 Topic → 回调映射，回调内直接调用对应协议 Facade。
- 选择 `switch-case` 以增强可读性与可调试性；后续可替换为查表优化。

5) **Facade 复用与中文注释**
- 调度层仅 include 并调用既有单协议 Facade API，不重写解析逻辑。
- 模板内为连接入口、分发分支与错误路径增加中文注释，保证生成代码符合要求。

6) **MessageID 读取策略与错误处理**
- 采用 `read_with_byte_order<T>` + 边界检查读取 MessageID（不引入 `DeserializeContext`）。
- 若 `offset + size > length`，返回 `DeserializeResult(INSUFFICIENT_DATA, ...)` 并填写 `needed_bytes`；未知 MessageID 返回 `DeserializeResult(INVALID_VALUE, ...)`。
- 错误消息使用静态字符串（满足 `DeserializeResult` 约束），必要信息通过结果结构体字段携带。
- 读取逻辑对齐现有 `dispatcher` 生成物的行为与错误文案风格，保持一致性。

7) **层次与生成/输出目录隔离**
- **生成器目录**：
  - 软件层：`src/generators/cpp/software/`
  - 连接层：`src/generators/cpp/connection/`
  - 调度层：`src/generators/cpp/dispatcher/`
  - 协议层：`src/generators/cpp/{raw,domain,facade}/`
- **输出目录（精简版，去掉 connections/protocols 中间层）**：
  - 软件层：`<output>/<softwareName>/`（如 `<softwareName>_interface.h`，并包含 `protocol_parser_framework/`）。
  - 连接层：`<output>/<softwareName>/<connectionId>/`（连接上下文/配置注入）。
  - 调度层：`<output>/<softwareName>/<connectionId>/`（`<protocolName>_dispatcher.h/.cpp`）。
  - 协议层：`<output>/<softwareName>/<connectionId>/`（raw/domain/facade 产物与调度层并置，文件名以协议名前缀区分）。
- include 路径采用相对路径（如 `../protocol_parser_framework/...`）或统一根路径策略，确保跨层引用清晰、可追踪。

## Risks / Trade-offs

- [Facade API 不匹配] → 在实现前对照现有 Facade 模板/头文件确定真实调用签名，并在模板中做适配。
- [配置命名歧义] → 以 `docs/json spec.md` 与 `oldversion` 为基准落地字段名与示例。
- [MessageID 读取依赖运行时能力] → 优先调用 `protocol_parser_framework` 中的基础读函数，避免自实现算法。
- [调度分支增多导致编译体积增大] → 先保证正确性，后续视需要引入查表或分文件拆分。

## Migration Plan

- 更新 `docs/json spec.md` 并新增软件级配置示例。
- 扩展 `domain_model_schema.js`、`config_parser.js` 与语义校验。
- 新增 C++ 软件/连接/调度 生成器（ViewModel / Filters / Templates）与相关模板。
- 在 `src/index.js` 中新增软件配置分发流程，驱动“子协议三阶段 + 调度/连接/软件层”输出。
- 添加测试配置与生成样例，验证多连接/多协议与 DDS 场景。
- 保持旧单协议路径不变，避免影响既有用户。

## Open Questions

暂无。
