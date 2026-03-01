# Target: C++ — Phase 3: Facade (Interface Layer)

版本: 1.0
创建日期: 2026-01-22

---

## 职责

提供 **简单易用的门面模式 (Facade)** 接口，屏蔽两阶段处理的复杂性。

本阶段同样遵循 **Thin Glue Code / Runtime Decoupling**：门面层只负责编排 Raw/Domain 的调用顺序与参数，不在此层实现通用算法或业务规则。

---

## 文件清单

| 文件名 | 职责 |
|--------|------|
| `facade_generator.js` | 阶段入口，接收 Domain Model，输出代码文件 |
| `facade_filters.js` | Nunjucks Filter：类型映射 + 命名转换 + 辅助函数 |
| `facade_viewmodel_builder.js` | ViewModel 构建：字段映射 + 上下文注入 |
| `templates/` | 代码生成模板目录 |

### Templates 目录

#### 主模板

| 模板文件 | 用途 |
|----------|------|
| `codec_header.h.njk` | 编解码接口头文件（Umbrella Header，包含 struct 定义） |
| `codec_impl.cpp.njk` | 编解码接口实现 |

#### 字段大小计算微模板（fields/）

每个字段类型包含一个 `{type}_size.cpp.njk` 模板，用于计算该字段的序列化大小。

| 字段类型 | 模板文件 |
|----------|----------|
| **Array** | `array_size.cpp.njk` |
| **Bcd** | `bcd_size.cpp.njk` |
| **Bitfield** | `bitfield_size.cpp.njk` |
| **Checksum** | `checksum_size.cpp.njk` |
| **Command** | `command_size.cpp.njk` |
| **Encode** | `encode_size.cpp.njk` |
| **Float** | `float_size.cpp.njk` |
| **MessageId** | `message_id_size.cpp.njk` |
| **Padding** | `padding_size.cpp.njk` |
| **Reserved** | `reserved_size.cpp.njk` |
| **SignedInt** | `signed_int_size.cpp.njk` |
| **String** | `string_size.cpp.njk` |
| **Struct** | `struct_size.cpp.njk` |
| **Timestamp** | `timestamp_size.cpp.njk` |
| **UnsignedInt** | `unsigned_int_size.cpp.njk` |

---

## 本阶段约束

### ✅ 必须遵守

- **信任 Parser**：不重复校验基础输入，假设输入 Domain Model 已通过校验
- 提供简洁的 API，一键完成序列化/反序列化
- 正确引用 Raw 和 Domain 阶段的输出
- 隐藏内部的两阶段处理细节
- 反序列化/序列化流程中的底层读写、字节序、校验等应由运行时框架承载，门面层只组装调用
- **动态长度支持**：新增变长字段类型时，必须提供对应 `_size.cpp.njk` 模板

### ❌ 禁止的行为

- 禁止暴露 Raw 结构体细节给调用者
- 禁止在门面层添加业务逻辑

---

## 依赖关系

### 输入

- Config Parser 产出的 Domain Model（语言无关）
- `src/generators/cpp/raw/` 阶段产出的 `{Protocol}_raw.h`
- `src/generators/cpp/domain/` 阶段产出的 `{Protocol}_struct.h` 和 `{Protocol}_domain.h`
- `src/generators/cpp/protocol_parser_framework/`（运行时框架能力）

### 输出

- 生成 `{Protocol}_codec.h` 头文件（Umbrella Header，include struct.h，提供 serialize/deserialize API）
- 生成 `{Protocol}_codec.cpp` 实现文件（include domain.h，编排 Raw/Domain 调用）

---

## 生成能力

### 包含关系（codec.h — 用户可见）

```cpp
#include "{Protocol}_struct.h"   // 来自 domain 阶段（结构体定义）
```

### 包含关系（codec.cpp — 内部实现）

```cpp
#include "{Protocol}_codec.h"
#include "{Protocol}_domain.h"   // 来自 domain 阶段（convert 函数声明）
```

### 接口规范

#### 反序列化接口

```cpp
ParseResult deserialize_{Protocol}(const uint8_t* buffer, size_t length, {Protocol}Result& result, ByteOrder byte_order);
```

**处理流程**：
```
Binary Stream → Raw::parse_from() → convert_{Protocol}_from_raw() → Business Object
```

**作用**：一键将二进制数据转为可用的业务对象，自动处理所有校验和转换。

#### 序列化接口

```cpp
WriteResult serialize_{Protocol}(const {Protocol}Result& result, uint8_t* buffer, size_t buffer_size, ByteOrder byte_order);
```

**处理流程**：
```
Business Object → convert_{Protocol}_to_raw() → Raw::serialize_to() → Binary Stream
```

**作用**：一键将业务对象打包为符合协议规范的二进制数据。

---

## 修改指南

### 添加新的接口

1. 在 `facade_generator.js` 中定义接口元数据
2. 在 `templates/codec_header.h.njk` 中添加接口模板

### 修改接口签名

1. 查看 `templates/codec_header.h.njk`
2. 修改对应的函数声明模板
