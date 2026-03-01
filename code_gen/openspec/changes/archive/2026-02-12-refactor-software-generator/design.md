## Context

当前 `src/generators/cpp/software/` 实现了以 connection 为中心的 dispatcher + connection_context 代码生成，输出到 `<softwareName>/<connectionId>/` 子目录。团队需要的是以 `MessageTestUdp/` 为参考的软件层框架代码。

关键约束：
- `src/index.js` 是接口规范，Step 2 调用约定为：`generateAndWriteSoftwareCode(softwareConfig, { outputDir })` → `{ files: [...] }`
- `outputDir` 由 index.js 计算为 `path.join(outputDir, domainModel.softwareName)`
- Step 1 已将协议文件生成到 `<softwareName>/<connectionId>/` 目录下
- 生成代码使用 `protocol_parser` 命名空间，codec 函数签名为 `deserialize_<Name>(const uint8_t*, size_t, <Name>_Result&, ByteOrder)` 和 `serialize_<Name>(const <Name>_Result&, uint8_t*, size_t, ByteOrder)`
- `NetworkMessageHandle` 运行时框架的注册 API 为 `regMsgParseFunc<DATA>(msgID, function<bool(const char*, size_t, DATA&)>)`

## Goals / Non-Goals

**Goals:**
- 完全重构 `src/generators/cpp/software/`，输出结构对齐 `MessageTestUdp/`
- 将所有 connection 下的所有协议文件统一收集到一个 `protocol/` 子目录
- 生成一套 `MessageIDs.h`、`MessageRegistry.h`、`MessageDispatcher.h`（包含所有 connection 的所有消息）
- 将运行时框架文件复制到输出目录
- 适配 `src/index.js` 的现有调用接口，不修改 `index.js`

**Non-Goals:**
- 不修改 Step 1（raw/domain/facade）的生成逻辑
- 不修改 `src/index.js` 的管线编排
- 不修改 `NetworkMessageHandle` 等运行时框架的实现

## Decisions

### Decision 1: 输出粒度 — 按 software 统一输出（无 connection 子目录）

一个 software 只生成一个输出目录，结构对齐 `MessageTestUdp/`：

```
<softwareName>/
├── protocol/              ← 所有 connection 的所有协议文件（统一收集）
│   ├── <msg>_raw.h/.cpp
│   ├── <msg>_struct.h
│   ├── <msg>_codec.h/.cpp
│   ├── protocol_raw.h
│   └── protocol_types.h
├── MessageIDs.h           ← 生成（包含所有消息的 MessageID）
├── MessageRegistry.h      ← 生成（包含所有消息的注册函数）
├── MessageDispatcher.h    ← 生成（包含所有消息的分发逻辑）
├── NetworkMessageHandle.h/.cpp  ← 复制
├── MessageQueue.h         ← 复制
├── MessageProcessor.h     ← 复制
└── ...其他运行时文件       ← 复制
```

**理由**：团队需求是一个 software 对应一个类似 `MessageTestUdp/` 的输出，所有协议统一管理，不按 connection 分割。

### Decision 2: 协议文件收集策略 — 从所有 connection 子目录收集到统一 protocol/

Step 1 将协议文件生成到 `<softwareName>/<connectionId>/`，software generator 遍历所有 connection 子目录，将协议文件统一移动到 `<softwareName>/protocol/`。

**理由**：Step 1 的输出路径由 `index.js` 的 `flattenToProtocolJobs` 决定，software generator 无法控制 Step 1 的输出位置，只能在 Step 2 中重新组织。

### Decision 3: 模板驱动生成 — 沿用 Nunjucks

三个生成文件使用 Nunjucks 模板，遵循项目 M-V-VM 架构：
- `software_viewmodel_builder.js` — 构建 ViewModel（所有消息列表、MessageID 映射等）
- `software_filters.js` — 类型映射和命名转换
- `templates/` — MessageIDs.h.njk、MessageRegistry.h.njk、MessageDispatcher.h.njk

**理由**：与项目现有架构一致，遵循 AGENTS.md 的 M-V-VM 规范。

### Decision 4: 运行时框架文件 — 从固定源目录复制

运行时框架文件从 `MessageTestUdp/` 目录复制到 `<softwareName>/` 输出目录。

### Decision 5: codec API 适配

生成的代码需要在注册 lambda 中做适配（类型转换 + 默认 ByteOrder 参数）。

## Risks / Trade-offs

- [文件移动时序] Step 2 移动 Step 1 的输出文件，如果 Step 1 失败或部分生成，Step 2 会遇到缺失文件 → 在移动前检查文件是否存在，缺失时报错并跳过
- [MessageID 冲突] 不同 connection 的消息可能有相同的 MessageID key → 需要在 ViewModel 构建时检测并报错，或通过命名前缀区分
- [运行时文件源路径硬编码] 默认从 `MessageTestUdp/` 复制 → 后续应迁移到 `src/generators/cpp/protocol_parser_framework/`
