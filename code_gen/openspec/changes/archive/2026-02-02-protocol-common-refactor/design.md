## Context

当前 `protocol_common.h` 存在多套错误枚举与冗余元数据，导致 `DeserializeResult/SerializeResult` 体积膨胀；同时 `DeserializeContext` 的位偏移与字节读取未对齐处理，存在读取错误的缺陷。该文件属于 C++ 解析框架公共基础设施，面向嵌入式/低内存场景，要求 C++11 兼容与更小的内存占用。

## Goals / Non-Goals

**Goals:**
- 统一错误码表示并减少错误相关冗余字段
- 精简 Result 结构体，降低对象尺寸与 `.rodata` 占用
- 修复位操作后读取字节类型的对齐 bug
- 重构 Context 以更明确的指针游标与对齐检查表达状态
- 保持 C++11 兼容并尽量最小化运行时开销

**Non-Goals:**
- 不改变协议解析的业务语义或字段定义规则
- 不引入异常机制或国际化错误消息体系
- 不在本次变更中扩展生成器支持的新字段类型
- 不重写上层 Raw/Domain/Facade 生成流程

## Decisions

1) **统一错误码为 `enum class ErrorCode`**
- 采用单一枚举替代 `ParseError/DomainError/ErrorCategory/ErrorStage`。
- 通过值范围表达错误层级，避免额外字段。
- 备选方案：保留分类/阶段字段或使用位掩码。拒绝原因：字段冗余、结构体膨胀、运行时无明确收益。

2) **精简 Result 结构体**
- `DeserializeResult` 只保留 `code/bytes_consumed/needed_bytes/message`；`SerializeResult` 仅保留 `code/bytes_written/message`。
- 移除 `field_path`、位置快照与多错误码字段，调用者直接使用 Context 查询位置。
- 备选方案：继续存储上下文快照以便调试。拒绝原因：嵌入式场景对体积敏感，且上下文可直接获取。

3) **Context 改为指针游标 + 显式对齐检查**
- 引入 `start_ptr/current_ptr/end_ptr`，使用 `bit_offset` 表示位偏移。
- 提供 `is_aligned/align/can_read/can_write/consumed_bytes/written_bytes` 等接口。
- 备选方案：沿用 `base + offset`。拒绝原因：位操作场景下易产生错误，指针游标更直观。

4) **对齐策略采用严格模式**
- 字节级读取前必须对齐，否则返回 `AlignmentError`。
- 不对任何字段类型提供隐式自动对齐；如需对齐由生成器显式插入 `align()`。
- 备选方案：自动对齐到下一字节。拒绝原因：可能掩盖错误并改变语义，生成器应显式插入 `align()`。

5) **`ByteOrder` 使用 `enum class`**
- 明确枚举值 `Big/Little/System/Reverse`，避免与系统宏冲突。
- 备选方案：保留旧枚举。拒绝原因：命名冲突风险与类型不安全。

6) **`bytes_consumed` 在失败路径仅统计完整字节**
- 失败时不计入未对齐的当前半字节，保持“已完全消费的字节数”语义。
- 备选方案：将当前部分字节也计入（更接近“占用”）。拒绝原因：语义不一致且易引起误解。

7) **补充系统级错误码**
- 新增 `NotSupported` 与 `InternalError` 两个系统级错误，以覆盖明确的系统类失败。

## Risks / Trade-offs

- **[Risk] API 破坏性变更** → 需要同步修改生成器模板与调用点，提供迁移映射表缓解。
- **[Risk] 对齐严格导致新增失败路径** → 在生成代码时显式插入 `align()`，并增加清晰错误消息。
- **[Risk] 消息字符串固定英文** → 保持静态字符串以减小体积；如需本地化另行扩展。
- **[Risk] 性能开销增加** → 对齐检查为常数级判断，保持最小化实现。

## Migration Plan

1) 更新 `protocol_common.h`：引入 `ErrorCode`、重写 Result 与 Context 定义。
2) 修改通用读写模板函数：使用 `ctx.ptr()`、`ctx.can_read()`、`ctx.advance_bytes()` 等新接口，并加入对齐检查。
3) 生成器调用点替换：将旧错误码与 Result 构造方式映射为新接口。
4) 运行现有单元/集成测试，重点验证位操作与字节读取场景。
5) 如需回滚：保留旧版本文件备份，必要时恢复旧 API 与枚举。

## Open Questions

已全部确认，无未决问题。
