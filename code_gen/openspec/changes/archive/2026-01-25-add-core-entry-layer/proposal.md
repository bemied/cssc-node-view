# Change: Add Core Entry Layer (Domain Model Schema, Config Parser, Index, CLI)

## Why

当前代码生成器缺少核心入口层，无法作为完整的工具链运行。根据 `src/AGENTS.md` 的架构定义，需要从零构建代码生成器的核心入口层，包括：配置读取、Schema 校验、Domain Model 生成，以及对后续生成器的调度能力。

## What Changes

- **ADDED**: `src/domain_model_schema.js` - Domain Model 的 JSON Schema 定义，作为单一事实来源 (Single Source of Truth)
- **ADDED**: `src/config_parser.js` - 配置解析器，负责读取原始 JSON、验证 Schema、补全默认值、输出纯净的 Domain Model
- **ADDED**: `src/index.js` - 流程编排入口，负责接收输入路径、调用解析器、动态发现并调度生成器
- **ADDED**: `bin/cli.js` - CLI 测试程序，提供命令行接口用于测试和使用代码生成器

### 核心约束 (来自 AGENTS.md 4.2)

| 文件 | 允许 | 禁止 |
|------|------|------|
| `domain_model_schema.js` | 定义 Domain Model 的 JSON Schema 契约 | 包含运行时校验逻辑 |
| `config_parser.js` | 验证、补全、解析 JSON | 包含目标语言（如 C++/Python）逻辑 |
| `index.js` | 流程编排、生成器调度 | 包含具体生成逻辑 |

## Impact

- **Affected specs**: `core-entry-layer` (新增)
- **Affected code**:
  - `src/domain_model_schema.js` (新增)
  - `src/config_parser.js` (新增)
  - `src/index.js` (新增)
  - `bin/cli.js` (新增)
- **Dependencies**:
  - `ajv` (JSON Schema 验证)
  - `commander` (CLI 参数解析，可选)
  - 现有的 `generators/cpp/` 生成器模块
