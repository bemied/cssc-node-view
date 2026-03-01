## Context

本项目需要构建代码生成器的核心入口层。根据 `src/AGENTS.md` 的架构定义和 `openspec/project.md` 的技术栈要求：

- **技术栈**: Node.js >= 18.17, ES Module (import/export), Ajv 8.12+ (JSON Schema 验证)
- **分层约束**: M-V-VM 分层，JS 只是胶水，禁止在 config_parser 中包含目标语言逻辑
- **阶段架构**: 语言 > 阶段 (Language-Phase Matrix)，生成器位于 `src/generators/<language>/{raw,domain,facade}/`

## Goals / Non-Goals

**Goals:**
- 定义完整的 Domain Model JSON Schema，覆盖 `docs/json spec.md` 中的所有字段类型
- 实现语言无关的配置解析器，输出纯净的 Domain Model
- 实现流程编排入口，支持动态发现和调度各语言/阶段的生成器
- 提供可用的 CLI 工具进行测试

**Non-Goals:**
- 不实现具体的生成器逻辑（已在 `generators/cpp/` 中实现）
- 不处理分发器配置（Dispatcher Configuration）
- 不实现 Python 生成器

## Decisions

### Decision 1: Schema 设计策略

**What:** 使用 Ajv JSON Schema Draft-07 定义 Domain Model 契约

**Why:**
- 项目已依赖 Ajv 8.12+
- JSON Schema 是业界标准，可自动生成文档
- 支持复杂的嵌套结构和条件校验

**Alternatives considered:**
- Zod/Yup: 运行时类型系统，但不如 JSON Schema 标准化
- TypeScript 接口: 仅编译时检查，无运行时校验能力

### Decision 2: 生成器调度策略

**What:** 使用动态 import 机制发现并调度生成器

**Why:**
- ES Module 支持动态 import
- 支持按需加载，提升启动性能
- 便于扩展新语言支持

**Pattern:**
```javascript
// 动态发现并调用生成器
const phases = ['raw', 'domain', 'facade'];
for (const phase of phases) {
    const generatorPath = `./generators/${language}/${phase}/${phase}_generator.js`;
    const { generateAndWrite*Code } = await import(generatorPath);
    await generateAndWrite*Code(domainModel, options);
}
```

### Decision 3: CLI 设计

**What:** 使用原生 `process.argv` 解析参数，保持简单

**Why:**
- 测试用途为主，无需复杂的参数解析
- 减少依赖，保持轻量
- 如需扩展，可后续引入 Commander.js

## Risks / Trade-offs

| Risk | Mitigation |
|------|------------|
| Schema 定义不完整导致校验漏洞 | 按 `docs/json spec.md` 逐项检查，添加完整的测试用例 |
| 动态 import 路径错误 | 添加路径存在性检查，提供清晰的错误信息 |
| 默认值补全逻辑过于复杂 | 将默认值定义在 Schema 中，利用 Ajv 的 `useDefaults` 特性 |

## Migration Plan

1. 创建 `src/domain_model_schema.js`，定义 JSON Schema
2. 创建 `src/config_parser.js`，实现解析和校验
3. 创建 `src/index.js`，实现流程编排
4. 创建 `bin/cli.js`，实现 CLI 入口
5. 使用现有测试配置验证功能

## Open Questions

- [ ] 是否需要支持从 stdin 读取配置？（当前计划仅支持文件路径）
- [ ] 生成器调度失败时的回滚策略？（当前计划记录错误并继续）
