## Context

本设计文档描述 `UnsignedInt` 字段类型 C++ 代码生成器的技术架构，遵循 `src/AGENTS.md` 定义的 M-V-VM 分层与 Language-Phase Matrix 组织方式。

## Goals / Non-Goals

### Goals
- 实现符合 AGENTS.md 架构规范的三阶段代码生成器（Raw/Domain/Facade）
- ViewModel 层严格隔离目标语言（C++）语法
- 生成代码遵循 Runtime-First 原则，仅做 Thin Glue Code
- 支持 UnsignedInt 的完整业务逻辑：byteLength、validWhen、valueRange、defaultValue

### Non-Goals
- 不实现 scale/lsb 缩放功能（根据 `UnsignedInt.md`，当前不参与换算）
- 不实现字段级字节序覆写（当前约束不支持）
- 不实现所有字段类型，仅聚焦 UnsignedInt

## Decisions

### Decision 1: 目录结构采用 Hybrid Flattening

**选择**：JS 文件放在 Phase 根目录，模板文件放在 `templates/` 子目录。

**理由**：
- 符合 AGENTS.md 2.1 节规定
- JS 文件修改频繁，扁平暴露便于 AI 快速定位
- 模板文件数量多，归类整理便于管理

```
src/generators/cpp/raw/
├── raw_generator.js
├── raw_viewmodel_builder.js
├── raw_filters.js
└── templates/
    └── fields/
        ├── unsigned_int_deserialize.cpp.njk
        └── unsigned_int_serialize.cpp.njk
```

### Decision 2: ViewModel 输入校验策略

**选择**：在 ViewModel 构建器入口处对关键参数进行断言。

**校验项**：
- `byteLength` 必须为 1/2/4/8
- `fieldName` 必须非空字符串
- `type` 必须为 'UnsignedInt'

**理由**：
- 符合 AGENTS.md 4.2.2 ViewModel 健壮性要求
- 尽早失败，避免错误延迟到模板渲染阶段
- 错误信息包含字段名等上下文，便于定位

### Decision 3: Filter 负责完整的类型映射与 API 绑定

**类型映射**：
| byteLength | C++ Type |
|------------|----------|
| 1 | uint8_t |
| 2 | uint16_t |
| 4 | uint32_t |
| 8 | uint64_t |

**API 绑定**：
| 操作 | 运行时框架 API |
|------|----------------|
| 反序列化 | `deserialize_unsigned_int_generic<T>` |
| 序列化 | `serialize_unsigned_int_generic<T>` |
| 范围校验 | `validate_range_single<T>` / `validate_multi_range<T>` |

**理由**：
- 符合 AGENTS.md 4.2.3 Runtime-First 强约束
- Filter 负责"词汇"映射，Template 负责"造句"组装

### Decision 4: 三阶段处理语义

#### Phase 1: Raw Layer
- **职责**：生成与二进制流 1:1 物理映射的序列化/反序列化代码
- **行为**：
  - 无条件解析字段（忽略 validWhen）
  - 不执行范围校验
  - 不执行单位换算
  - 调用 `deserialize_unsigned_int_generic<T>` / `serialize_unsigned_int_generic<T>`

#### Phase 2: Domain Layer
- **职责**：生成 Raw ↔ Domain 转换代码
- **行为**：
  - 应用 validWhen 条件，设置 `{field}_valid` 标志
  - 仅在有效时执行范围校验
  - 生成 `from_raw()` 和 `to_raw()` 转换方法

#### Phase 3: Facade Layer
- **职责**：提供一键式序列化/反序列化入口
- **行为**：
  - 串联 Raw 解析 → Domain 转换 流程
  - 屏蔽两阶段处理复杂度

### Decision 5: 微模板拆分策略

**选择**：为 UnsignedInt 创建独立的微模板文件。

**模板文件**：
- `unsigned_int_deserialize.cpp.njk` - 反序列化
- `unsigned_int_serialize.cpp.njk` - 序列化
- `unsigned_int_from_raw.cpp.njk` - Raw → Domain
- `unsigned_int_to_raw.cpp.njk` - Domain → Raw

**理由**：
- 符合 prompt.md 4. 模板策略要求
- 禁止单体大循环，保证可扩展性
- 主模板通过 `{% include %}` 引用微模板

## Risks / Trade-offs

### Risk 1: 模板文件碎片化
- **风险**：微模板过多可能导致查找困难
- **缓解**：使用 `templates/fields/` 子目录归类，保持命名一致性

### Risk 2: ViewModel 与 Filter 边界模糊
- **风险**：开发者可能误将 C++ 语法放入 ViewModel
- **缓解**：代码审查时检查 ViewModel 是否包含 C++ 关键字

## Migration Plan

此为新增能力，无需迁移。

## Open Questions

1. **是否需要支持嵌套在 Struct/Array 中的 UnsignedInt？**
   - 当前聚焦顶层 UnsignedInt 字段
   - 嵌套支持可在后续迭代中添加

2. **defaultValue 的序列化行为？**
   - 根据 `UnsignedInt.md`，无效时写入零值或默认填充值
   - 需要在 Domain → Raw 转换中处理
