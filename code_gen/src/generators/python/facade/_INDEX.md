# Target: Python — Phase 3: Facade (Interface Layer)

版本: 1.0
创建日期: 2026-01-22

---

## 职责

提供 **简单易用的门面（Facade）** 接口，屏蔽 Raw/Domain 两阶段处理的复杂性。

---

## 本阶段约束

### ✅ 必须遵守

- **信任 Parser**：不重复校验基础输入
- 提供简洁的 API，一键完成序列化/反序列化
- 正确组合并调用 `raw/` 与 `domain/` 阶段的能力
- 隐藏内部两阶段细节（调用者不需要了解 Raw 的存在）

### ❌ 禁止的行为

- 禁止在门面层添加业务逻辑
- 禁止暴露 Raw 结构细节给调用者

---

## 依赖关系

### 输入

- Config Parser（待实现）产出的 Domain Model（语言无关）
- `src/generators/python/raw/` 阶段产出的 Raw 能力
- `src/generators/python/domain/` 阶段产出的 Domain 能力

### 输出

- Python 侧的最终解析/构建入口（Facade API）

