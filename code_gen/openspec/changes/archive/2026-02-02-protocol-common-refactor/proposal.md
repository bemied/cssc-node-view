## Why

当前 `protocol_common.h` 的错误码与结果结构体设计冗余且膨胀，且反序列化上下文存在位对齐读写缺陷，导致二进制解析存在潜在错误。需要通过统一错误码、精简结果结构、重构上下文读写与对齐策略来降低内存占用并修复对齐 bug。

## What Changes

- 统一错误码为 `ErrorCode`（`enum class`），移除 `ParseError/DomainError/ErrorCategory/ErrorStage` 等多枚举设计（**BREAKING**）
- 精简 `DeserializeResult`/`SerializeResult` 字段与构造方式，删除冗余位置快照与字段路径（**BREAKING**）
- 重构 `DeserializeContext`/`SerializeContext` 使用指针游标与对齐检查，新增 `align()`/`is_aligned()`/`can_read()`/`can_write()` 等接口（**BREAKING**）
- 修复位操作后读取字节类型的未对齐读 bug，引入对齐错误 `AlignmentError`
- 调整通用读写模板函数以使用新上下文接口与对齐检查（**BREAKING**）
- 更新 `ByteOrder` 为 `enum class` 并明确枚举取值（**BREAKING**）

## Capabilities

### New Capabilities
- `protocol-common`: 定义 C++ 解析框架公共类型与行为（ErrorCode/Result/Context/对齐策略），作为生成代码运行时基础契约

### Modified Capabilities

## Impact

- 影响文件：`src/generators/cpp/protocol_parser_framework/protocol_common.h` 及其相关调用点
- 影响生成代码的公共 API（错误码、结果结构体、上下文接口、对齐策略）
- 可能需要同步更新依赖 `protocol_common.h` 的 C++ 生成器与模板
