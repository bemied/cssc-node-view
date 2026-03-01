# Target: Python — Phase 1: Raw (Protocol Layer)

版本: 1.0
创建日期: 2026-01-22

---

## 职责

生成与二进制流 **严格映射** 的“原始数据访问层”（Raw Accessor / Packing Layer），专注于数据的**物理形态（Physical Layout）**。

---

## 本阶段约束

### ✅ 必须遵守

- **信任 Parser**：不重复校验基础字段属性
- 必须 1:1 表达协议中物理存在的字节序列（包括保留字节/填充语义）
- 必须处理字节序（Endianness）
- 位域保持为“打包状态”（不做语义展开）
- 不应用 ValidWhen（协议层只负责读取物理上存在的字节）

### ❌ 禁止的行为

- 禁止进行单位换算 / 范围校验 / 语义转换
- 禁止剔除任何物理存在的字段

---

## 依赖关系

### 输入

- Config Parser（待实现）产出的 Domain Model（语言无关）

### 输出

- Python Raw 层的打包/解包能力（例如格式描述、读写函数或等价实现）
- 被 `src/generators/python/domain/` 阶段消费

