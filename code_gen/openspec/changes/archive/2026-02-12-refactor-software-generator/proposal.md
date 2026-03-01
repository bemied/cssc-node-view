## Why

当前 Step 2（`src/generators/cpp/software/`）生成的是以 connection 为中心的 dispatcher + connection_context 代码（输出到 `<softwareName>/<connectionId>/` 子目录），但团队实际需要的是以 `MessageTestUdp/` 为参考的软件层框架代码——即：将所有协议报文文件收集到统一的 `protocol/` 文件夹，生成 `MessageIDs.h`、`MessageDispatcher.h`、`MessageRegistry.h` 三个聚合文件，并将运行时框架文件（如 `NetworkMessageHandle`、`MessageQueue`、`MessageProcessor` 等）复制到输出目录。现有实现与目标结构完全不同，需要完全重构。

## What Changes

- **BREAKING**: 删除现有 `src/generators/cpp/software/` 下的全部实现（`software_generator.js`、`*_viewmodel_builder.js`、`*_filters.js`、所有 `templates/*.njk`）
- 新增 software generator，输出结构对齐 `MessageTestUdp/`：
  - 将 Step 1 生成的所有协议报文 C++ 文件统一收集到输出目录的 `protocol/` 子文件夹
  - 生成 `MessageIDs.h`：包含所有协议报文的 MessageID 枚举定义和类型别名（对应 `NEED_GENERATE` 标注的部分）
  - 生成 `MessageRegistry.h`：为每个协议报文生成注册序列化/反序列化函数的方法（对应 `NEED_GENERATE` 标注的部分）
  - 生成 `MessageDispatcher.h`：包含 `registerAllMessageTypes()`、`injectSendData()` 的 switch 分支、`extractMessageID()` 等需要生成的函数（对应 `NEED_GENERATE` 标注的部分）
- 将 `MessageTestUdp/` 中的非生成文件（运行时框架文件）复制到输出目录：
  - `NetworkMessageHandle.h/.cpp`、`MessageQueue.h`、`MessageProcessor.h`
  - `UdpMessageHandler.h`、`UvUdpTransport.h/.cpp`、`UvUdpBridge.h/.cpp`
  - `main.cpp`（作为使用示例）

## Capabilities

### New Capabilities
- `software-aggregation`: 新的软件层聚合生成能力——收集协议文件到 `protocol/`、生成 `MessageIDs.h` / `MessageRegistry.h` / `MessageDispatcher.h`、复制运行时框架文件

### Modified Capabilities
- `software-connection-dispatcher`: 现有的 connection/dispatcher 生成逻辑将被完全替换，spec 中关于输出目录结构、dispatcher 路由、connection context 的需求将被新的聚合模式取代

## Impact

- `src/generators/cpp/software/` — 全部文件需要重写
- `src/index.js` — 视为接口规范，新的 software generator 必须适配其现有调用约定：动态加载 `software/software_generator.js`，导出 `generateAndWriteSoftwareCode(softwareConfig, { outputDir })`，返回 `{ files: [...] }`。除非接口无法满足需求，否则不修改 `index.js`
- `openspec/specs/software-connection-dispatcher/spec.md` — 需要更新以反映新的输出结构
- 现有 `output/VehicleCommSystem/` 的输出结构将完全改变（从 per-connection 子目录变为扁平 + `protocol/` 子目录）
- `MessageTestUdp/` 目录作为参考模板，其中的非生成文件需要被识别并配置为可复制的运行时文件
