## 1. 配置规范与示例

- [x] 1.1 更新 `docs/json spec.md`：新增软件级根结构、连接对象与 dispatch/messages 规则
- [x] 1.2 补充软件级配置示例（含 singleprotocal/multiprotocal/dds 三种场景）
- [x] 1.3 更新/新增测试配置文件到 `tests/configs/` 并与新规范对齐

## 2. 配置解析与语义校验

- [x] 2.1 扩展 `domain_model_schema.js`：加入 software/connection/dispatch/messages 结构
- [x] 2.2 扩展 `config_parser.js`：识别 software 配置，构建 software/connection Domain Model
- [x] 2.3 新增/更新语义校验：MessageID 位置/类型一致性、数值唯一性、DDS Topic 唯一性
- [x] 2.4 对接解析流程：在软件配置路径下驱动子协议解析与合并

## 3. 生成器目录与入口编排

- [x] 3.1 新增生成器目录骨架：`src/generators/cpp/software/connection/dispatcher/`
- [x] 3.2 在 `src/index.js` 中新增 software 生成路径：raw/domain/facade → dispatcher → connection → software
- [x] 3.3 定义统一输出根：`<output>/<softwareName>/` 并实现 connectionId 子目录布局

## 4. 调度层生成（C++）

- [x] 4.1 实现 dispatcher ViewModel（不含语言关键字）与 Filters（类型映射/命名）
- [x] 4.2 编写 dispatcher 模板：MessageID 嗅探、switch 分发、DDS Topic 路由
- [x] 4.3 实现错误处理：边界检查、InsufficientData/InvalidValue 返回
- [x] 4.4 实现序列化路由：根据 messageType 调用对应子协议 serialize

## 5. 连接层生成（C++）

- [x] 5.1 实现 connection ViewModel/Filters/模板：连接上下文与配置注入
- [x] 5.2 生成连接入口代码：持有 dispatcher 实例并提供调用入口

## 6. 软件层生成（C++）

- [x] 6.1 实现 software ViewModel/Filters/模板：生成 `<softwareName>_interface.h`
- [x] 6.2 聚合所有连接入口，提供统一对外访问接口

## 7. 生成产物与测试

- [x] 7.1 生成样例输出到 `tests/generated/software/` 并校验目录结构
- [x] 7.2 对比旧版生成物，确认调度逻辑与错误处理一致
- [x] 7.3 必要时更新 README/文档说明生成用法
