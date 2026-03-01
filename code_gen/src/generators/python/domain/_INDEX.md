# Target: Python — Phase 2: Domain (Application Layer)

版本: 1.0
创建日期: 2026-01-22

---

## 职责

生成 **对开发者友好** 的业务对象表示，专注于数据的**逻辑语义（Logical Semantics）**。

---

## 本阶段约束

### ✅ 必须遵守

- **信任 Parser**：不重复校验基础字段属性
- 位域必须展开为独立的业务字段（Unpack）
- Encode 必须映射为高层语义表示（如数值 + 含义字符串）
- ValidWhen 必须应用，生成“可选/无效”语义（例如 Optional/Nullable 或等价结构）
- ValueRange/Unit 必须处理：范围校验与单位换算
- Padding/Reserved 不应暴露给业务对象

### ❌ 禁止的行为

- 禁止保留物理层的 Padding/Reserved 细节给调用者
- 禁止忽略 ValidWhen 或语义校验

---

## 依赖关系

### 输入

- Config Parser（待实现）产出的 Domain Model（语言无关）
- `src/generators/python/raw/` 阶段产出的 Raw 层能力

### 输出

- Python Domain/Result 对象表示及 Raw↔Domain 的双向转换能力
- 被 `src/generators/python/facade/` 阶段消费

