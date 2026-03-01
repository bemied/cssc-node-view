## 1. 协议公共类型重构

- [x] 1.1 在 `protocol_common.h` 中引入 `enum class ErrorCode`，补充 `NotSupported` 与 `InternalError`
- [x] 1.2 重构 `DeserializeResult`/`SerializeResult` 字段与构造函数，移除冗余字段
- [x] 1.3 更新 `ByteOrder` 为 `enum class` 并明确枚举值

## 2. Context 与对齐策略

- [x] 2.1 重构 `DeserializeContext`/`SerializeContext` 为指针游标模型并补齐辅助方法
- [x] 2.2 实现严格对齐策略：新增 `is_aligned()`/`align()` 并在字节级读取前检查
- [x] 2.3 调整 `consumed_bytes()`/`written_bytes()` 语义以匹配失败路径“仅统计完整字节”

## 3. 通用读写模板函数更新

- [x] 3.1 迁移通用反序列化模板到新 Context 接口（`ptr`/`can_read`/`advance_bytes` 等）
- [x] 3.2 在整数读取模板中添加对齐检查并返回 `AlignmentError`
- [x] 3.3 适配 `insufficient_data`/`success` 返回值为新 Result 构造方式

## 4. 关联调用点与清理

- [x] 4.1 更新 `protocol_common.h` 内部引用旧枚举/字段的逻辑
- [ ] 4.2 编译检查或快速自测生成代码（若本仓库支持）
