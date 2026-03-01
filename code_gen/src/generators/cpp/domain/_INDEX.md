# Target: C++ — Phase 2: Domain (Application Layer)

版本: 1.0
创建日期: 2026-01-22

---

## 职责

生成 **对开发者友好** 的业务结构体，专注于数据的**逻辑语义（Semantics）**。

本阶段遵循 **Thin Glue Code / Runtime Decoupling**：生成产物应尽量通过运行时框架提供的通用能力完成“校验/换算/位域解包”等操作，生成代码负责组装调用链与传递参数。

---

## 文件清单

| 文件名 | 职责 |
|--------|------|
| `domain_generator.js` | 阶段入口，接收 Domain Model，输出代码文件 |
| `domain_viewmodel_builder.js` | ViewModel 主入口 + 辅助函数，聚合各字段 Builder 并提供统一 API |
| `domain_filters.js` | Nunjucks Filter 聚合注册入口 |
| `bitfield_expander.js` | 位域展开逻辑（本阶段特有） |
| `templates/` | 代码生成模板目录 |

### Filter 模块（按职责拆分）

| 文件名 | 职责 |
|--------|------|
| `domain_type_mapping.js` | 类型映射（byteLength/precision → C++ 类型） |
| `domain_naming.js` | 命名规则转换（协议名/字段名 → C++ 命名） |
| `domain_api_binding.js` | 运行时框架 API 绑定（校验/填充 API） |

### 字段类型 Builder（按类型拆分，每个 ~80-120 行）

| 文件名 | 职责 |
|--------|------|
| `domain_unsigned_int_builder.js` | UnsignedInt 字段的验证与 ViewModel 构建 |
| `domain_encode_builder.js` | Encode 字段的验证与 ViewModel 构建 |
| `domain_bitfield_builder.js` | Bitfield 字段的验证与 ViewModel 构建 |
| `domain_signed_int_builder.js` | SignedInt 字段的验证与 ViewModel 构建 |
| `domain_float_builder.js` | Float 字段的验证与 ViewModel 构建 |
| `domain_message_id_builder.js` | MessageId 字段的验证与 ViewModel 构建 |
| `domain_bcd_builder.js` | Bcd 字段的验证与 ViewModel 构建 |
| `domain_timestamp_builder.js` | Timestamp 字段的验证与 ViewModel 构建 |
| `domain_string_builder.js` | String 字段的验证与 ViewModel 构建 |
| `domain_struct_builder.js` | Struct 字段的验证与 ViewModel 构建 |
| `domain_array_builder.js` | Array 字段的验证与 ViewModel 构建 |
| `domain_command_builder.js` | Command 字段的验证与 ViewModel 构建 |
| `domain_checksum_builder.js` | Checksum 字段的验证与 ViewModel 构建 |
| `domain_padding_builder.js` | Padding 字段的验证与 ViewModel 构建 |
| `domain_reserved_builder.js` | Reserved 字段的验证与 ViewModel 构建 |

### Templates 目录

#### 主模板

| 模板文件 | 用途 |
|----------|------|
| `domain_header.h.njk` | 业务结构体头文件（纯数据定义，不含转换函数） |
| `domain_convert_header.h.njk` | 内部转换函数声明头文件（全局函数） |
| `domain_impl.cpp.njk` | 转换函数实现（全局函数） |

#### 字段微模板（fields/）

每个字段类型包含以下模板：
- `{type}_field.h.njk` - 字段定义（部分类型有）
- `{type}_from_raw.cpp.njk` - Raw → Domain 转换逻辑
- `{type}_to_raw.cpp.njk` - Domain → Raw 转换逻辑

| 字段类型 | 模板文件 |
|----------|----------|
| **Array** | `array_field.h.njk`、`array_from_raw.cpp.njk`、`array_to_raw.cpp.njk` |
| **Bcd** | `bcd_field.h.njk`、`bcd_from_raw.cpp.njk`、`bcd_to_raw.cpp.njk` |
| **Bitfield** | `bitfield_field.h.njk`、`bitfield_from_raw.cpp.njk`、`bitfield_to_raw.cpp.njk` |
| **Checksum** | `checksum_field.h.njk`、`checksum_from_raw.cpp.njk`、`checksum_to_raw.cpp.njk` |
| **Command** | `command_field.h.njk`、`command_from_raw.cpp.njk`、`command_to_raw.cpp.njk` |
| **Encode** | `encode_field.h.njk`、`encode_from_raw.cpp.njk`、`encode_to_raw.cpp.njk` |
| **Float** | `float_field.h.njk`、`float_from_raw.cpp.njk`、`float_to_raw.cpp.njk` |
| **MessageId** | `message_id_field.h.njk`、`message_id_from_raw.cpp.njk`、`message_id_to_raw.cpp.njk` |
| **Padding** | `padding_from_raw.cpp.njk`、`padding_to_raw.cpp.njk` |
| **Reserved** | `reserved_from_raw.cpp.njk`、`reserved_to_raw.cpp.njk` |
| **SignedInt** | `signed_int_field.h.njk`、`signed_int_from_raw.cpp.njk`、`signed_int_to_raw.cpp.njk` |
| **String** | `string_field.h.njk`、`string_from_raw.cpp.njk`、`string_to_raw.cpp.njk` |
| **Struct** | `struct_definition.h.njk`、`struct_field.h.njk`、`struct_from_raw.cpp.njk`、`struct_to_raw.cpp.njk` |
| **Timestamp** | `timestamp_field.h.njk`、`timestamp_from_raw.cpp.njk`、`timestamp_to_raw.cpp.njk` |
| **UnsignedInt** | `unsigned_int_field.h.njk`、`unsigned_int_from_raw.cpp.njk`、`unsigned_int_to_raw.cpp.njk` |

---

## 本阶段约束

### ✅ 必须遵守

- **信任 Parser**：不重复校验基础字段属性（如类型、长度），假设输入已通过 Schema 与语义校验
- 位域字段**必须展开**为独立的业务字段
- Encode 类型**必须映射**为值 + 含义字符串结构
- ValidWhen 条件**必须应用**：字段总会被物理解析；当条件不满足时在业务层标记无效，并**跳过** ValueRange/Unit 等业务运算
- ValueRange/Unit **必须处理**：范围校验和单位换算
- Padding/Reserved 字段**必须剔除**
- 业务层运算应优先调用运行时框架中的通用函数/原语（避免模板内联复杂算法）

### ❌ 禁止的行为

- 禁止保留 Padding 字段
- 禁止使用原始整数表示位域
- 禁止忽略 ValidWhen 条件

---

## 依赖关系

### 输入

- Config Parser 产出的 Domain Model（语言无关）
- `src/generators/cpp/raw/` 阶段产出的 Raw 结构体定义
- `src/generators/cpp/protocol_parser_framework/`（运行时框架能力）

### 输出

- 生成 `{Protocol}_struct.h` 头文件（纯结构体定义，公开）
- 生成 `{Protocol}_domain.h` 头文件（内部转换函数声明，供 Facade 层消费）
- 生成 `{Protocol}_domain.cpp` 实现文件（内部转换函数实现）
- 被 `src/generators/cpp/facade/` 阶段消费

---

## 数据处理规则

| 字段类型 | 业务层处理方式 |
|----------|---------------|
| **Bitfield** | 展开为独立的业务字段（如 `bool power_on`, `int mode`） |
| **Encode** | 映射为值 + 含义字符串结构 |
| **ValidWhen** | 应用条件；字段总会被物理解析，但条件不满足时在业务层标记无效，并跳过后续业务运算 |
| **ValueRange** | 仅在 ValidWhen 满足时执行范围校验（校验失败返回错误） |
| **Unit** | 仅在 ValidWhen 满足时执行单位换算（例如 Timestamp 的单位换算） |
| **LSB** | 仅在 ValidWhen 满足时执行 LSB 转换：Raw 整数 ↔ Domain double |
| **Padding/Reserved** | 剔除，业务层不需要感知填充字节 |

---

## 生成能力

### 结构体

```cpp
struct {Protocol}Result {
    // 语义化的业务字段
    // 位域展开后的独立字段
    // ValidWhen 产生的 _valid 标记
};
```

### 全局转换函数（内部使用）

| 函数 | 职责 |
|------|------|
| `convert_{Protocol}_from_raw(raw, result)` | 将 Raw 结构体转换为业务结构体；实现上应通过运行时框架完成解包/校验/换算等通用操作，并遵循 ValidWhen 的“无效即跳过运算”语义 |
| `convert_{Protocol}_to_raw(result, out_raw)` | 将业务结构体转换为 Raw 结构体；实现上应通过运行时框架完成打包/填充/逆向换算等通用操作 |

---

## 修改指南

### 添加新的字段类型支持

1. 创建新的字段 Builder 文件 `domain_{type}_builder.js`，包含验证和构建函数
2. 在 `domain_viewmodel_builder.js` 中导入并注册新的 Builder
3. 根据需要在对应的 Filter 模块中添加映射：
   - 类型映射 → `domain_type_mapping.js`
   - 命名转换 → `domain_naming.js`
   - API 绑定 → `domain_api_binding.js`
4. 如果涉及位域，更新 `bitfield_expander.js`
5. 在 `templates/fields/` 中添加对应的生成模板

### 修改现有字段类型的 ViewModel 逻辑

1. 找到对应的 `domain_{type}_builder.js` 文件
2. 修改验证函数或构建函数
3. 若需修改共享辅助函数（validWhen/valueRange），在 `domain_viewmodel_builder.js` 中修改

### 修改转换逻辑

1. Raw → Domain：查看 `templates/domain_from_raw.cpp.njk`
2. Domain → Raw：查看 `templates/domain_to_raw.cpp.njk`

### 添加新的验证规则

1. 在对应的 `domain_{type}_builder.js` 中添加验证逻辑
2. 在对应模板中添加验证代码生成
