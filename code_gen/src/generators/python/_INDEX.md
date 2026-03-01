# Target: Python — Generators Index

版本: 1.0
创建日期: 2026-01-22

---

## 核心原则（必须遵守）

- **Thin Glue Code**：生成的 Python 代码应尽量是“连接/装配/参数传递”的胶水代码。
- **Runtime Decoupling**：复杂的通用逻辑应优先复用 Python 运行时能力（标准库或项目内运行时模块）；生成代码只负责把协议元数据映射到调用。
- **Centralized Validation**：所有配置数据的合法性（结构 + 语义）由 `config_parser.js` 统一负责。各阶段的 Generator/Builder **假设输入数据完全合法**，不进行冗余校验。

---

## 目录说明

### `raw/`（Phase 1：Protocol/Raw）

Raw 层负责二进制层面的解析/打包（例如基于 `struct` 的 packing/unpacking 或等价实现），详细约束见 `raw/_INDEX.md`。

### `domain/`（Phase 2：Domain/Application）

Domain 层负责语义化表示与转换逻辑（ValidWhen、范围校验、单位换算等以“调用/组合”为主），详细约束见 `domain/_INDEX.md`。

### `facade/`（Phase 3：Facade/Interface）

Facade 层对外提供简单入口，隐藏 Raw/Domain 细节，详细约束见 `facade/_INDEX.md`。

