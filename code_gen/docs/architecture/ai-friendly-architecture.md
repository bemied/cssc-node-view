# 面向AI的架构设计模式 (AI-Friendly Architecture)

版本: 2.2
创建日期: 2026-01-22
更新日期: 2026-01-22

## 1. 设计背景

随着 AI 编程助手（如 Claude、Cursor）成为开发流程的重要组成部分，代码库的组织方式需要考虑一个新的维度：**如何让大模型能够更快速、更准确地获取恰当的上下文**。特别是当项目需要支持多种目标语言（C++, Python 等）时，结构清晰度直接决定了 AI 的生成质量。

**核心前提**：本项目的代码主要面向 AI 理解和修改，而非人类阅读。

### 运行时框架优先（Thin Glue Code）

本项目的“代码生成”并不是把复杂的 C++/Python 逻辑直接展开在生成产物里，而是遵循 **运行时解耦 (Runtime Decoupling)**：

- **生成的代码**：尽量是**胶水代码**（连接/装配/参数传递），负责把“协议定义中的偏移、长度、掩码、字节序、校验配置”等信息，映射成对运行时框架 API 的调用。
- **运行时框架（Runtime Framework）**：承载真实的底层算法与通用逻辑（如字节序处理、位操作原语、校验和计算、缓冲区读写等）。以 C++ 为例，这类能力集中在类似 `protocol_parser_framework` 的公共头文件/库中，并在生成产物中以“拷贝/依赖”的形式被使用。

### AI友好
AI 助手面临的独特挑战：

| 挑战 | 描述 |
|------|------|
| **上下文窗口有限** | 无法一次性读取整个项目，需要选择性加载。 |
| **定位成本高** | 如果 C++ 和 Python 的生成逻辑混在一起，AI 容易产生幻觉。 |
| **语言干扰** | 在处理 C++ 内存布局时，不应看到 Python 的动态特性逻辑。 |
| **隐式依赖** | 文件间的依赖关系应尽可能显式，最好是目录包含关系。 |

---

## 2. 核心设计原则

### 原则 1：语言-阶段 矩阵组织 (Language-Phase Matrix)

代码首先按**目标语言 (Language)** 隔离，然后在语言内部按**业务阶段 (Phase)** 组织。

**反模式（按功能混排）**：
```
src/
├── raw_generator/       # 混杂了 C++ 和 Python 的逻辑
├── domain_generator/    # 也就是所谓的 "Universal Generator"
└── templates/           # 包含 .cpp.njk, .py.njk
```

**推荐模式（语言 > 阶段）**：
```
generators/
├── cpp/                 # C++ 专区：AI 加载此目录即可掌握 C++ 全部生成逻辑
│   ├── raw/             # Phase 1: 物理层
│   ├── domain/          # Phase 2: 逻辑层
│   └── facade/          # Phase 3: 对外门面
└── python/              # Python 专区：与 C++ 完全隔离
    ├── raw/
    ├── domain/
    └── facade/
```

**价值**：
*   **上下文纯净**：当 AI 编写 C++ 生成器时，不会被 Python 的逻辑干扰。
*   **独立演进**：Python 生成器的重构不会意外破坏 C++ 生成器。

---

### 原则 2：混合扁平化 (Hybrid Flattening)

根据**修改频率**和**文件数量**决定扁平化程度：

| 文件类型 | 放置位置 | 理由 |
|----------|----------|------|
| JS 代码 | Phase 根目录 | 数量少，修改频繁 → 扁平暴露 |
| 模板文件 | `templates/` 子目录 | 数量较多，修改较少 → 归类整理 |

**推荐结构**：
```
generators/cpp/raw/
├── _INDEX.md                  # 阶段文档
├── generator.js               # 阶段入口
├── viewmodel.js               # ViewModel 构建 (C++ Specific)
├── filters.js                 # 语言特性/类型映射 (C++ Specific)
└── templates/                 # 模板归类
    ├── header.njk
    └── impl.njk
```

---

### 原则 3：无共享 Core (No Shared Core)

运用**奥卡姆剃刀原则**：除了最顶层的配置解析外，**禁止在不同语言生成器之间共享代码**。

**传统做法**（共享 utils）：
```
common/
├── string_utils.js    # CamelCase, SnakeCase 转换
└── type_mapper.js     # 试图统一所有语言的类型映射
```

**极简做法**（Copy is better than Dependency）：
*   ✅ **C++ Generator** 有自己的 `filters.js` 实现命名转换。
*   ✅ **Python Generator** 有自己的 `filters.js` 实现命名转换。
*   即使 `toPascalCase` 函数完全一样，也允许代码重复。

**理由**：
*   AI 复制粘贴代码的成本为零。
*   维护共享依赖的认知成本极高（修改一处影响所有语言）。
*   解耦了 C++ 和 Python 的开发生命周期。

---

### 原则 4：单一事实来源 (Single Source of Truth)

整个系统只有一个共享点：**Config Parser** + **Domain Model Schema**。

| 文件 | 职责 | 特点 |
|------|------|------|
| `config_parser.js` | **数据转换**：JSON → Universal Domain Model | **语言无关**。只产出纯粹的业务模型。 |
| `domain_model_schema.js` | **契约定义**：Domain Model 的 JSON Schema | **单一事实来源**。定义 parser 输出形状，供校验与文档。 |
| `index.js` | **流程编排**：调用 Parser → 分发给各语言 Generator | 协调者。 |

**数据流**：
```
JSON → [config_parser.js] → Domain Model (validated by domain_model_schema.js)
                                  ↓
                   ┌──────────────┴──────────────┐
                   ↓                             ↓
            [cpp/index.js]                [python/index.js]
             ↓          ↓                  ↓           ↓
          [cpp/raw] [cpp/domain]      [python/raw] [python/domain]
```

---

### 原则 5：阶段完全自包含 (Self-Contained Phases)

每个阶段目录包含完成该阶段生成的**全部知识**。

```
generators/cpp/raw/
├── _INDEX.md                # 告诉我 C++ Raw 层的所有约束（如：必须保留 Padding）
├── viewmodel.js             # 包含 C++ 内存布局计算逻辑
├── filters.js               # 包含 C++ 类型映射 (uint32_t)
└── templates/               # 包含 C++ 语法模板
```

**价值**：AI 可以在一个目录下完成所有工作，无需跨目录查找定义。

---

### 原则 6：运行时优先（Runtime-First Generation）

为了保证生成代码长期可维护、可复用，并与运行时框架能力保持一致，必须固化以下约束：

- **模板（Template）只负责“组装调用”**：模板应优先生成对运行时框架的调用，而不是在模板中实现算法（例如：不要在模板里写 CRC 的循环，不要手写字节序交换，不要手写复杂的位域提取逻辑）。
- **Traits/Filters 需要覆盖“API 绑定”**：除了类型映射与命名规则之外，还需要能把“抽象操作”映射到“运行时框架 API”（例如某种整数的 read/write、某种校验策略的调用入口等）。
- **生成物结构要体现 runtime + glue 的分离**：生成物应明确区分“拷贝/依赖的 runtime 框架代码”和“协议专用的生成代码”，避免把通用逻辑散落到每个协议文件中。

---

## 3. 推荐项目结构

```
src/
│
├── 📄 index.js                     # 全局入口：流程编排（可选/待实现）
├── 📄 config_parser.js             # 核心模型：JSON → Domain Model (通用)
├── 📄 domain_model_schema.js       # Domain Model 契约：JSON Schema 定义
├── 📄 AGENTS.md                    # AI 行为指南
│
├── 📁 generators/                  # 生成器根目录
│   │
│   ├── 📁 cpp/                     # ═══ Target: C++ ═══
│   │   ├── 📄 _INDEX.md            # C++ 语言级入口索引（阶段地图）
│   │   ├── 📄 index.js             # C++ 生成流程编排
│   │   │
│   │   ├── 📁 protocol_parser_framework/  # C++ 运行时框架（Runtime Framework，公共头文件/库）
│   │   │   └── ...
│   │   │
│   │   ├── 📁 raw/                 # Phase 1: 物理层 (Memory Layout)
│   │   │   ├── 📄 _INDEX.md        # 约束：Padding, Endianness
│   │   │   ├── generator.js
│   │   │   ├── viewmodel.js        # C++ 特有布局计算
│   │   │   ├── filters.js          # C++ 类型映射
│   │   │   └── 📁 templates/
│   │   │
│   │   ├── 📁 domain/              # Phase 2: 逻辑层 (User Friendly)
│   │   │   ├── 📄 _INDEX.md        # 约束：Unpack, Validation
│   │   │   ├── generator.js
│   │   │   ├── viewmodel.js
│   │   │   ├── filters.js
│   │   │   └── 📁 templates/
│   │   │
│   │   └── 📁 facade/              # Phase 3: 门面层 (Facade API)
│   │       ├── 📄 _INDEX.md
│   │       ├── generator.js
│   │       └── 📁 templates/
│   │
│   └── 📁 python/                  # ═══ Target: Python ═══
│       ├── 📄 _INDEX.md            # Python 语言级入口索引（阶段地图）
│       ├── 📄 index.js
│       │
│       ├── 📁 raw/                 # Phase 1: 结构层 (Struct Packing)
│       │   ├── 📄 _INDEX.md        # 约束：struct.pack format
│       │   ├── generator.js
│       │   └── ...
│       │
│       ├── 📁 domain/              # Phase 2: 逻辑层 (Dataclasses)
│       │   └── ...
│       │
│       └── 📁 facade/              # Phase 3: 门面层 (Facade API)
│           ├── 📄 _INDEX.md
│           └── ...
```

---

## 4. 根目录文件职责

### `index.js` - 全局编排

```javascript
const { parseConfig } = require('./config_parser');
const cppGenerator = require('./generators/cpp');
const pythonGenerator = require('./generators/python');

function main(input, output) {
  // 1. 产生通用领域模型 (Language Agnostic)
  const model = parseConfig(input);
  
  // 2. 分发给各语言生成器
  cppGenerator.generate(model, output);
  pythonGenerator.generate(model, output);
}
```

### `config_parser.js` - 纯模型构建

```javascript
// 🚫 禁止出现 "isCpp", "structName" 等语言相关字段
// ✅ 只包含 "byteLength", "fields", "references" 等业务字段
function parseConfig(path) { ... }
```

### `domain_model_schema.js` - Domain Model 契约

```javascript
// ✅ 定义 config_parser.js 输出的 Domain Model 形状
// ✅ 使用 JSON Schema (draft-07) 格式，可配合 ajv 进行运行时校验
// 🚫 禁止包含目标语言相关的字段定义
export const domainModelSchemaV1 = {
  $schema: 'http://json-schema.org/draft-07/schema#',
  $id: 'lc-code-gen/domain-model/v1',
  // ... schema 定义
};
```

---

## 5. 阶段索引文件示例

### `generators/cpp/_INDEX.md`（语言级索引）

```markdown
# Target: C++ — Generators Index

## 核心原则（必须遵守）
- Thin Glue Code：生成代码只做连接/装配/参数传递
- Runtime Decoupling：真实算法与通用逻辑在 `protocol_parser_framework/`
```

### `generators/cpp/raw/_INDEX.md`

```markdown
# Target: C++ — Phase 1: Raw (Protocol Layer)

## 职责
生成与二进制流 **严格映射** 的 C++ POD 结构体。

## 关键约束
- ✅ 必须显式生成 Padding 字段
- ✅ 使用 `uint8_t` 等定长类型
- ❌ 禁止使用 `std::string` 或 `std::vector` (除非是 Raw Buffer)
- ❌ 禁止包含业务校验逻辑

## 文件清单
- `viewmodel.js`: 负责计算 C++ 内存对齐和 Padding
- `templates/struct.h.njk`: 生成 `#pragma pack(1)` 结构体
```

### `generators/python/raw/_INDEX.md`

```markdown
# Target: Python — Phase 1: Raw (Packing Layer)

## 职责
生成用于二进制打包/解包的格式描述，而非实体类。

## 关键约束
- ✅ 生成 `struct.Struct` 格式字符串
- ✅ 关注 `big-endian` / `little-endian` 处理
- ❌ 不需要生成 Padding 字段 (由 format string 处理)

## 文件清单
- `viewmodel.js`: 负责生成 Python `struct` 模块所需的 format string
```

---

## 6. 原则对照表

| 原则 | 传统做法 | AI友好做法 (v2.2) |
|------|----------|-------------------|
| **代码组织** | 按 MVVM 层分目录 | **按语言 > 阶段分目录** |
| **多语言支持** | `if (lang == 'cpp')` | 独立的 `generators/cpp/` 目录 |
| **配置解析** | 混杂了代码生成逻辑 | 独立的 `config_parser.js` (纯 Model) |
| **模型契约** | 隐式（散落在 builder 返回值中） | 显式 `domain_model_schema.js` (JSON Schema) |
| **共享代码** | `common/utils.js` | **无共享** (各语言目录自包含) |
| **导航** | 依赖全局搜索 | `_INDEX.md` 局部地图 |
