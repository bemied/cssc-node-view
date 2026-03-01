## Context

当前 Step 2（Software Aggregation）生成三个文件 + 复制 10 个运行时框架文件：

**当前生成物**：
- `MessageIDs.h` — 枚举定义（无 namespace）
- `MessageRegistry.h` — 注册 serialize/deserialize 到 NetworkMessageHandle
- `MessageDispatcher.h` — 分发器，依赖 Registry + NetworkMessageHandle
- 10 个 common_files（NetworkMessageHandle、MessageQueue、MessageProcessor、UdpMessageHandler、UvUdpBridge、UvUdpTransport、main.cpp）

**目标生成物**（`MessageTestUdp` 示例）：
- `MessageIDs.h` — `namespace protocol_parser` 内的 `enum class MessageID`
- `MessageService.h` — 单一核心类 + 辅助类型（EncodeResult、DecodedMessage、DispatchResult）
- `MessageService.cpp` — 实现（dispatch_one 模板 + encode/dispatch/回调注册）
- `export.h` — 跨平台动态库导出宏
- `CMakeLists.txt` — 构建配置
- `main.cpp` — 用户使用示例

**约束**：
- 接口契约不变：`generateAndWriteSoftwareCode(softwareConfig, { outputDir })` 返回 `{ files: [...] }`
- M-V-VM 分层不变：ViewModel 禁止生成代码字符串，模板承载实现
- Step 1 生成的 protocol 文件不受影响
- `src/generators/cpp/software/` 之外的文件不修改

## Goals / Non-Goals

**Goals:**
- 生成的 C++ 代码与 `MessageTestUdp` 语义一致：单一 `MessageService` 类提供 encode/dispatch/回调注册
- 生成动态库构建配置（CMakeLists.txt + export.h）
- 公开 API 不暴露 protocol 内部类型（codec.h、protocol_types.h 仅在 .cpp 中 include）
- 保持 M-V-VM 分层架构和接口契约

**Non-Goals:**
- 不修改 Step 1（per-protocol 生成）和 Step 3（postprocess）
- 不修改 `src/generators/cpp/software/` 之外的文件
- 不支持 DDS 模式的 MessageService 架构（DDS 仍使用旧架构或后续单独处理）
- 不实现传输层代码（UDP/TCP 等由用户自行处理）

## Decisions

### Decision 1: 单一 MessageService 类替代三层架构

**选择**：用一个 `MessageService` 类直接聚合 encode/dispatch/回调注册，取消 MessageDispatcher + MessageRegistry + NetworkMessageHandle 间接层。

**理由**：
- `MessageTestUdp` 目标代码已验证此架构可行
- 减少生成文件数量（从 13+ 降到 6）
- 用户只需 `#include "MessageService.h"` 一个入口
- 消除运行时框架依赖，生成物完全自包含

**替代方案**：保留三层架构但修改接口 → 改动量更大且不符合目标

### Decision 2: .h/.cpp 分离 + 匿名命名空间隐藏内部实现

**选择**：`MessageService.h` 只包含公开类型和类声明；`MessageService.cpp` 在匿名命名空间中定义 `dispatch_one` 模板，并 include protocol 内部头文件。

**理由**：
- 动态库场景下，用户不应看到 protocol 内部类型（ByteOrder、ParseResult、WriteResult）
- `dispatch_one` 模板放在匿名命名空间中，避免头文件暴露 protocol 类型签名
- 与 `docs/2026-02-12-step-08-动态库公开API解耦方案.md` 方案一致

### Decision 3: ViewModel 扩展策略

**选择**：在 `software_viewmodel_builder.js` 中为每个消息计算以下派生字段：
- `callbackName` — 回调注册方法名（如 `on_unsignedint9`）
- `decodedMember` — DecodedMessage 成员名（如 `unsignedint9`）
- `codecDeserializeFn` — codec 反序列化函数名（如 `deserialize_NewMessage_unsignedInt_9`）
- `codecSerializeFn` — codec 序列化函数名（如 `serialize_NewMessage_unsignedInt_9`）
- `resultStructName` — Domain 结构体名（如 `NewMessage_unsignedInt_9_Result`）

**理由**：这些是纯数据变换，不包含目标语言语法，符合 ViewModel 约束。模板只做装配。

**替代方案**：全部在 filter 中计算 → filter 会变得过于复杂，且部分命名逻辑需要多字段组合

### Decision 4: 模板文件组织

**选择**：新增以下模板文件到 `templates/` 目录：
- `message_ids.h.njk` — 重写（namespace + enum class MessageID）
- `message_service.h.njk` — 新增
- `message_service.cpp.njk` — 新增
- `export.h.njk` — 新增
- `cmake_lists.txt.njk` — 新增
- `main.cpp.njk` — 新增

删除：
- `message_registry.h.njk`
- `message_dispatcher.h.njk`

**理由**：每个输出文件对应一个模板，符合 Hybrid Flattening 约束

### Decision 5: common_files 目录处理

**选择**：删除 `common_files/` 目录及其全部内容，移除 `software_generator.js` 中的 `copyRuntimeFiles` 逻辑。

**理由**：新架构不依赖运行时框架文件，所有生成物由模板产出。`export.h` 虽然内容固定，但仍通过模板生成以保持一致性。

## Risks / Trade-offs

**[Risk] DDS 模式不兼容** → 本次仅处理 multiprotocal 模式。DDS 模式暂时保持不生成 MessageService，后续单独处理。ViewModel 中保留 topicMessages 字段不删除。

**[Risk] 模板复杂度增加** → MessageService.cpp 模板包含 dispatch_one 模板函数、encode 重载、dispatch switch-case，单文件行数可能较多。通过 Nunjucks macro 和清晰的 section 注释控制复杂度。

**[Risk] 回调命名规则变化** → 旧架构使用 `registerEventHandlers<T>(msgID, fn)`，新架构使用 `on_xxx(fn)` per-type 注册。命名规则需要在 ViewModel 中明确定义，确保与 `MessageTestUdp` 一致。

**[Trade-off] 生成 .cpp 文件** → 旧架构只生成 .h 文件（header-only），新架构需要生成 .cpp 文件。这增加了构建复杂度但实现了 API 解耦，是动态库交付的必要代价。
