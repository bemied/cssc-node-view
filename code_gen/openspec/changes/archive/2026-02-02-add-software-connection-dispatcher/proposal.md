## Why

当前代码生成仅覆盖单协议，缺少软件级的多连接与多协议调度入口，无法为真实系统生成统一的连接与分发框架。现在需要扩展配置与生成逻辑以支持连接层/调度层，并复用既有单协议 Facade 产物。

## What Changes

- 扩展 JSON 配置规范，新增“软件/连接/调度/协议映射”的配置层级与字段定义（含 TCP/UDP 的 MessageID 分发与 DDS 的 Topic 分发）。
- 在配置解析与语义校验中加入软件/连接/调度层的 Domain Model 结构与一致性校验（MessageID 位置/类型一致、数值唯一性等）。
- 新增 C++ 连接层与调度层生成器：生成连接容器、配置注入、调度入口，并路由到对应的单协议 Facade。
- 增补测试配置与生成示例，覆盖多连接、多协议、DDS 直通等场景。

## Capabilities

### New Capabilities
- `software-connection-dispatcher`: 定义软件级多连接/多协议的配置结构、校验规则与 C++ 连接层/调度层代码生成。

### Modified Capabilities
（无）

## Impact

- 配置规范与示例：`docs/json spec.md`、`tests/configs/`、`tests/generated/software/`
- 解析与校验：`src/config_parser.js`、`src/config_semantic_validators.js`、`src/domain_model_schema.js`
- C++ 生成器：`src/generators/cpp/`（新增连接层与调度层相关 ViewModel / Filters / Templates）
