# Target: C++ — Phase 1: Raw (Protocol Layer)

版本: 1.0
创建日期: 2026-01-22

---

## 职责

生成与二进制流 **1:1 物理映射**的 Raw 结构体，专注于数据的**物理形态（Layout）**。

本阶段遵循 **Thin Glue Code / Runtime Decoupling**：生成产物应尽量只做字段与运行时框架 API 的映射调用，通用读写/字节序/位操作等逻辑由 `src/generators/cpp/protocol_parser_framework/` 提供。

---

## 文件清单

| 文件名 | 职责 |
|--------|------|
| `raw_generator.js` | 阶段入口，接收 Domain Model，输出代码文件 |
| `raw_viewmodel_builder.js` | ViewModel 主入口，聚合各字段 Builder 并提供统一 API |
| `raw_filters.js` | Nunjucks Filter 聚合注册入口 |
| `templates/` | 代码生成模板目录 |

### Filter 模块（按职责拆分）

| 文件名 | 职责 |
|--------|------|
| `raw_type_mapping.js` | 类型映射（byteLength → C++ 类型、字节序枚举） |
| `raw_serialization_api.js` | 序列化/反序列化 API 绑定 |
| `raw_checksum.js` | Checksum 算法配置与 API 绑定 |
| `raw_naming.js` | 命名规则转换（协议名/字段名 → C++ 命名） |

### 字段类型 Builder（按类型拆分，每个 ~50 行）

| 文件名 | 职责 |
|--------|------|
| `raw_unsigned_int_builder.js` | UnsignedInt 字段的验证与 ViewModel 构建 |
| `raw_encode_builder.js` | Encode 字段的验证与 ViewModel 构建 |
| `raw_bitfield_builder.js` | Bitfield 字段的验证与 ViewModel 构建 |
| `raw_signed_int_builder.js` | SignedInt 字段的验证与 ViewModel 构建 |
| `raw_float_builder.js` | Float 字段的验证与 ViewModel 构建 |
| `raw_message_id_builder.js` | MessageId 字段的验证与 ViewModel 构建 |
| `raw_bcd_builder.js` | Bcd 字段的验证与 ViewModel 构建 |
| `raw_timestamp_builder.js` | Timestamp 字段的验证与 ViewModel 构建 |
| `raw_string_builder.js` | String 字段的验证与 ViewModel 构建 |
| `raw_struct_builder.js` | Struct 字段的验证与 ViewModel 构建 |
| `raw_array_builder.js` | Array 字段的验证与 ViewModel 构建 |
| `raw_command_builder.js` | Command 字段的验证与 ViewModel 构建 |
| `raw_checksum_builder.js` | Checksum 字段的验证与 ViewModel 构建 |
| `raw_padding_builder.js` | Padding 字段的验证与 ViewModel 构建 |
| `raw_reserved_builder.js` | Reserved 字段的验证与 ViewModel 构建 |

### Templates 目录

#### 主模板

| 模板文件 | 用途 |
|----------|------|
| `raw_header.h.njk` | Raw 结构体头文件 |
| `raw_impl.cpp.njk` | 序列化/反序列化实现（主模板） |

#### 字段微模板（fields/）

每个字段类型包含三类模板：
- `{type}_field.h.njk` - 字段定义
- `{type}_deserialize.cpp.njk` - 反序列化逻辑
- `{type}_serialize.cpp.njk` - 序列化逻辑

| 字段类型 | 模板文件 |
|----------|----------|
| **Array** | `array_field.h.njk`、`array_deserialize.cpp.njk`、`array_serialize.cpp.njk` |
| **Bcd** | `bcd_field.h.njk`、`bcd_deserialize.cpp.njk`、`bcd_serialize.cpp.njk` |
| **Bitfield** | `bitfield_field.h.njk`、`bitfield_deserialize.cpp.njk`、`bitfield_serialize.cpp.njk` |
| **Checksum** | `checksum_field.h.njk`、`checksum_deserialize.cpp.njk`、`checksum_serialize.cpp.njk` |
| **Command** | `command_field.h.njk`、`command_deserialize.cpp.njk`、`command_serialize.cpp.njk` |
| **Encode** | `encode_field.h.njk`、`encode_deserialize.cpp.njk`、`encode_serialize.cpp.njk` |
| **Float** | `float_field.h.njk`、`float_deserialize.cpp.njk`、`float_serialize.cpp.njk` |
| **MessageId** | `message_id_field.h.njk`、`message_id_deserialize.cpp.njk`、`message_id_serialize.cpp.njk` |
| **Padding** | `padding_field.h.njk`、`padding_deserialize.cpp.njk`、`padding_serialize.cpp.njk` |
| **Reserved** | `reserved_field.h.njk`、`reserved_deserialize.cpp.njk`、`reserved_serialize.cpp.njk` |
| **SignedInt** | `signed_int_field.h.njk`、`signed_int_deserialize.cpp.njk`、`signed_int_serialize.cpp.njk` |
| **String** | `string_field.h.njk`、`string_deserialize.cpp.njk`、`string_serialize.cpp.njk` |
| **Struct** | `struct_definition.h.njk`、`struct_field.h.njk`、`struct_deserialize.cpp.njk`、`struct_serialize.cpp.njk` |
| **Timestamp** | `timestamp_field.h.njk`、`timestamp_deserialize.cpp.njk`、`timestamp_serialize.cpp.njk` |
| **UnsignedInt** | `unsigned_int_field.h.njk`、`unsigned_int_deserialize.cpp.njk`、`unsigned_int_serialize.cpp.njk` |

---

## 本阶段约束

### ✅ 必须遵守

- **信任 Parser**：不重复校验基础字段属性（如类型、长度），假设输入已通过 Schema 与语义校验
- 保留 Padding/Reserved 字段（维持内存布局）
- 位域保持为原始整数（不展开）
- 使用定长整数类型 (`uint8_t`, `uint16_t`, `uint32_t`)
- 尽量保持线性内存布局，接近 `memcpy` 的形态
- 反序列化/序列化优先通过运行时框架提供的读写原语完成（生成代码负责“按字段调用”）

### ❌ 禁止的行为

- 禁止应用 ValidWhen 条件（协议层只负责读取物理上存在的字节）
- 禁止执行单位转换
- 禁止使用 `enum class` 或 `std::optional`
- 禁止剔除任何物理存在的字段
- 禁止在生成代码中内联实现通用算法（字节序交换、位操作循环、CRC 等），这些应位于运行时框架中

---

## 依赖关系

### 输入

- Config Parser 产出的 Domain Model（语言无关）
- `src/generators/cpp/protocol_parser_framework/`（运行时框架能力）

### 输出

- 生成 `{Protocol}_raw.h` 头文件
- 生成 `{Protocol}_raw.cpp` 实现文件（可选）
- 被 `src/generators/cpp/domain/` 阶段消费

---

## 数据处理规则

| 字段类型 | 协议层处理方式 |
|----------|---------------|
| **Bitfield** | 不展开，直接映射为对应字节宽度的整数类型 |
| **Encode** | 映射为基础整数类型 (`baseType`)，不进行语义解析 |
| **ValidWhen** | 忽略条件判断；只要字段物理存在就必须解析（即使逻辑上无业务意义） |
| **Padding/Reserved** | 保留，为了保持内存布局与协议一致 |
| **Arrays** | 存储为原始数组或 `std::vector`，处理长度前缀或定长逻辑（视目标约束而定） |

---

## 生成能力

### 结构体

```cpp
struct {Protocol}_Raw {
    // 与二进制流 1:1 映射的字段
};
```

### 方法

| 方法 | 职责 |
|------|------|
| `deserialize_from(buffer)` | 从二进制缓冲区读取数据填充 Raw 结构体；实现上应通过运行时框架完成读写与字节序处理 |
| `serialize_to(buffer)` | 将 Raw 结构体写入二进制缓冲区；实现上应通过运行时框架完成读写与字节序处理 |

---

## 修改指南

### 添加新的字段类型支持

1. 创建新的字段 Builder 文件 `raw_{type}_builder.js`，包含验证和构建函数
2. 在 `raw_viewmodel_builder.js` 中导入并注册新的 Builder
3. 根据需要在对应的 Filter 模块中添加映射：
   - 类型映射 → `raw_type_mapping.js`
   - 序列化 API → `raw_serialization_api.js`
   - 命名转换 → `raw_naming.js`
   - Checksum 相关 → `raw_checksum.js`
4. 在 `templates/fields/` 中添加对应的生成模板

### 修改现有字段类型的 ViewModel 逻辑

1. 找到对应的 `raw_{type}_builder.js` 文件
2. 修改验证函数或构建函数
3. 无需修改 `raw_viewmodel_builder.js`（主入口会自动使用更新后的逻辑）

### 修改序列化/反序列化逻辑

1. 查看 `templates/raw_serialize.cpp.njk` 或 `raw_deserialize.cpp.njk`
2. 修改对应的模板逻辑
