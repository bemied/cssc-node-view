## Why

当前 Step 2（Software Aggregation）生成的 C++ 代码架构为 MessageDispatcher + MessageRegistry + NetworkMessageHandle 三层间接调用模式，依赖大量运行时框架文件（10 个 common_files），且公开 API 暴露了 protocol 层内部类型。目标架构（`MessageTestUdp` 示例）采用单一 `MessageService` 类直接聚合 encode/dispatch/回调注册三大能力，以动态库形式交付，用户只需 `#include "MessageService.h"` 即可获得全部接口，不依赖任何 protocol 内部头文件。

需要将代码生成器从旧架构迁移到新架构，使生成的代码与 `MessageTestUdp` 语义一致。

## What Changes

- **BREAKING** 删除 `MessageDispatcher.h`、`MessageRegistry.h` 模板及其生成逻辑，替换为 `MessageService.h` + `MessageService.cpp` 模板
- **BREAKING** 删除所有 common_files 运行时框架文件（NetworkMessageHandle、MessageQueue、MessageProcessor、UdpMessageHandler、UvUdpBridge、UvUdpTransport、旧 main.cpp），不再复制到输出目录
- 新增 `export.h` 模板：跨平台动态库导出宏（`PROTOCOL_CONVERT_API`）
- 新增 `CMakeLists.txt` 模板：构建动态库 + 示例可执行文件
- 新增 `MessageService.h` 模板：包含 `EncodeResult`、`DecodedMessage`、`DispatchResult` 辅助类型定义 + `MessageService` 类声明（encode 重载、dispatch、per-type 回调注册、on_unknown、on_decode_error）
- 新增 `MessageService.cpp` 模板：匿名命名空间内 `dispatch_one` 模板函数 + 构造/析构 + extract_msg_id + encode 实现（委托 codec serialize 并转换返回类型）+ dispatch 实现（switch-case 路由）+ 回调注册实现
- 新增 `main.cpp` 模板：用户使用示例代码（Push/Pull/混合模式 + encode 闭环验证 + 未知消息处理）
- 重写 `MessageIDs.h` 模板：改为 `namespace protocol_parser` 内的 `enum class MessageID : uint16_t`，使用 `to_id()` 辅助函数
- 更新 `software_viewmodel_builder.js`：为新模板提供所需的 ViewModel 字段（每个消息的 callback 名称、decoded 成员名、codec 函数名等）
- 更新 `software_filters.js`：新增模板所需的 filter（如 callback 名称生成、decoded 成员名生成等）
- 更新 `software_generator.js`：替换模板列表、移除 common_files 复制逻辑、新增 export.h/CMakeLists.txt/MessageService.cpp 生成

## Capabilities

### New Capabilities
- `messageservice-api`: MessageService 核心类生成——encode/dispatch/回调注册三大能力，动态库导出宏，辅助类型（EncodeResult、DecodedMessage、DispatchResult）
- `dynamic-library-build`: 动态库构建配置生成——CMakeLists.txt、export.h、符号可见性控制

### Modified Capabilities
- `software-aggregation`: 整体架构从 Dispatcher+Registry+NetworkMessageHandle 迁移到 MessageService 单类模式；删除运行时框架文件复制；替换全部模板和生成逻辑

## Impact

- **生成器代码**（`src/generators/cpp/software/`）：全部 3 个 JS 文件需要修改，全部 3 个模板需要替换/重写，新增 4-5 个模板文件
- **common_files 目录**：整个目录可删除（10 个运行时框架文件不再需要）
- **生成输出**：输出目录结构从 `{MessageDispatcher.h, MessageRegistry.h, MessageIDs.h, 10个运行时文件, protocol/}` 变为 `{MessageService.h, MessageService.cpp, MessageIDs.h, export.h, CMakeLists.txt, main.cpp, protocol/}`
- **现有 spec**：`software-aggregation` spec 需要更新以反映新架构
- **不影响**：Step 1（per-protocol 生成）和 Step 3（postprocess）不受影响；protocol/ 子目录内的文件不变
