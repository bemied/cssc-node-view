# AI 行为指南 (AGENTS.md)

版本: 1.1
创建日期: 2026-01-22
更新日期: 2026-02-11

## 1. 项目概述

本项目是一个基于 JSON 配置的代码生成器，采用 **M-V-VM** 分层架构，并以 **Language-Phase Matrix（语言 > 阶段）** 作为代码组织方式。

### 核心设计理念

- **JS 只是胶水，模板承载实现**
- **按目标语言隔离上下文，再按业务阶段（Phase）组织**
- **生成的是对运行时框架的调用（Thin Glue Code / Runtime Decoupling）**
- **各阶段完全自包含，使用 _INDEX.md 文档描述本文件夹的代码结构与约束**

---

## 2. 目录结构

```
src/
├── index.js                       # 入口：统一管线编排
├── config_parser.js               # 配置解析：聚合入口（JSON → Domain Model）
├── config_preprocessor.js         # 配置预处理：清洗无效节点 + 默认值补全
├── config_semantic_helpers.js     # 语义校验辅助：路径解析 + 纯函数
├── config_semantic_validators.js  # 语义校验：所有校验函数
├── domain_model_schema.js         # Domain Model 契约：JSON Schema 定义
├── AGENTS.md                      # 本文件：AI 行为指南
├── GLOSSARY.md                    # 术语表
│
└── generators/                    # 生成器根目录（按语言隔离）
    ├── cpp/                       # ═══ Target: C++ ═══
    │   ├── _INDEX.md              # C++ 语言级入口索引
    │   ├── protocol_parser_framework/  # C++ 运行时框架
    │   ├── tools/                 # C++ 工具链（如 clang-format）
    │   ├── raw/                   # Phase 1: Raw / Protocol
    │   ├── domain/                # Phase 2: Domain / Application
    │   ├── facade/                # Phase 3: Facade / Interface
    │   ├── software/              # Step 2: Software Aggregation（多协议聚合）
    │   └── postprocess/           # Step 3: Postprocess（运行时头文件 + 代码格式化）
    │
    └── python/                    # ═══ Target: Python ═══
        ├── _INDEX.md              # Python 语言级入口索引
        ├── raw/                   # Phase 1: Raw / Protocol
        ├── domain/                # Phase 2: Domain / Application
        └── facade/                # Phase 3: Facade / Interface
```

### 2.1 管线（Pipeline）结构

`index.js` 使用统一管线编排代码生成，单协议与多协议共享同一条管线：

| 步骤 | 名称 | 粒度 | 说明 |
|------|------|------|------|
| **Step 1** | Per-Protocol Generation | 每个协议报文 | 依次执行 raw → domain → facade 三个 Phase |
| **Step 2** | Software Aggregation | 整个 software（仅多协议） | 生成 software 相关的聚合代码 |
| **Step 3** | Postprocess | 整个语言输出（可选） | 安装运行时头文件 + 代码格式化（如 clang-format） |

管线中的三个 Step 均通过**动态发现**加载，`index.js` 不包含对特定语言模块的硬编码 import。新语言只需在 `generators/<language>/` 下提供对应模块即可。

### 2.2 混合扁平化（Hybrid Flattening）

为提升 AI 修改效率，本项目在每个 Phase 目录采用"扁平 + 归类"的混合结构：

- **JS 代码**：应放在 Phase 根目录（文件数量少、修改频繁 → 扁平暴露）
- **模板文件**：必须集中在 `templates/` 子目录（文件数量多、修改较少 → 归类整理）

---

## 3. 修改代码的入口点

### 3.1 按阶段定位

| 如果需要修改... | 请查看目录 |
|----------------|-----------|
| C++ Raw（协议/物理层） | `generators/cpp/raw/` |
| C++ Domain（业务/语义层） | `generators/cpp/domain/` |
| C++ Facade（门面接口层） | `generators/cpp/facade/` |
| C++ Software Aggregation（多协议聚合） | `generators/cpp/software/` |
| C++ Postprocess（后处理） | `generators/cpp/postprocess/` |
| Python Raw（协议/物理层） | `generators/python/raw/` |
| Python Domain（业务/语义层） | `generators/python/domain/` |
| Python Facade（门面接口层） | `generators/python/facade/` |
| JSON 配置解析（入口） | `config_parser.js` |
| 配置预处理/默认值补全 | `config_preprocessor.js` |
| 配置语义校验 | `config_semantic_validators.js` + `config_semantic_helpers.js` |
| Domain Model 结构契约 | `domain_model_schema.js` |
| 整体流程编排 | `index.js` |

### 3.2 按职责定位

| 如果需要修改... | 请查看文件 |
|----------------|-----------|
| 运行时框架能力（C++） | `generators/cpp/protocol_parser_framework/` |
| 语言级导航入口 | `generators/cpp/_INDEX.md`、`generators/python/_INDEX.md` |
| ViewModel 数据结构 | 各语言各阶段目录内的 ViewModel 构建文件 |
| 类型映射 / 命名转换 / API 绑定 | 各语言各阶段目录内的 filters/formatters |
| 生成的代码结构 | `templates/` 目录 |

---

## 4. 修改规范

### 4.1 文件大小限制

- 理想：50-150 行
- 可接受：150-300 行
- 需要拆分：>300 行

### 4.2 职责边界

| 层级 | 允许 | 禁止 |
|------|------|------|
| **config_parser.js** | 验证、补全、解析 JSON | 包含目标语言（如 C++/Python）逻辑 |
| **domain_model_schema.js** | 定义 Domain Model 的 JSON Schema 契约 | 包含运行时校验逻辑（校验调用在 parser 中） |
| **ViewModel** | 结构变换、上下文注入 | 生成代码字符串 |
| **Filter** | 类型映射、命名转换 | 生成控制流代码 |
| **Template** | 定义代码物理结构、组装对运行时框架的调用 | 复杂逻辑运算/通用算法实现 |
| **Runtime Framework** | 通用算法/底层操作（字节序、位操作、校验等） | 出现协议特有的业务语义 |

#### 4.2.1 ViewModel 反模式（必须显式禁止）

- ❌ 禁止在 ViewModel 中出现任何目标语言关键字/语法片段（例如 `virtual`、`__slots__`、`std::vector<int>`、`List[int]` 等）。
- ❌ 禁止在单一 ViewModel 构建器中通过大量 `if (lang == 'cpp')` 混杂多语言逻辑；必须按"语言 > 阶段"拆分为独立实现。

#### 4.2.2 ViewModel 健壮性要求（集中式校验策略）

- ✅ **信任上游（Trust Upstream）**：ViewModel 构建器**不应**重复校验基础数据结构（如 `fieldName` 非空、`byteLength` 合法性、`type` 匹配等）。所有数据的结构与语义合法性由 `config_parser.js` 统一保证（Single Source of Truth）。
- ✅ **仅保留内部断言**：仅在生成器内部实现受到限制（例如“当前生成器暂不支持 128 位整数”或“不支持特定的位域跨度”）时，才在 Builder 中抛出错误。
- ✅ **防御性编程（仅限转换逻辑）**：在数据转换过程中（而非数据输入检查时）处理边界情况。

#### 4.2.3 Runtime-First 强约束（必须固化）

- **Traits/Filters 必须覆盖 API 绑定（API Binding）**：除类型映射/命名规则外，Filter/Formatter 必须能将 ViewModel 中的"抽象操作"映射为运行时框架 API（例如某种字段的 read/write、某种校验策略入口、某种单位转换入口等）。但仍遵守：❌ 禁止在 Filter 中生成复杂控制流语句。
- **生成物必须体现 runtime + glue 分离**：生成产物必须能清晰区分"运行时框架代码（拷贝/依赖）"与"协议专用生成代码"。❌ 禁止把通用算法/通用逻辑散落到每个协议文件或每个模板中重复实现。

#### 4.2.4 Template 反模式（必须显式禁止）

- ❌ 禁止 Template 修改传入的 ViewModel 数据（Template 输入只读）；Template 只负责"组装/选择代码结构"，不负责改变模型。

### 4.3 阶段自包含原则 (绝对隔离)

- ✅ **零共享依赖**：每个阶段（Raw/Domain/Facade）必须包含该阶段所需的**全部代码**。
- ✅ **拥抱重复 (WET)**：如果两个阶段需要相同的辅助逻辑（如字符串格式化），**请复制两份**。不要试图提取公共库。
    - *理由*：代码复用的决策成本高于代码复制的存储成本。物理隔离能最大程度降低 AI 的上下文推理负担。
- ✅ **各阶段可独立理解**：阅读某一阶段目录代码时（如raw阶段），不需要去查找任何父级或兄弟级目录的文件。
- ❌ **严禁**创建 `core/`、`common/` 或 `utils/` 等跨阶段共享目录。

---

## 5. Two-Phase / Three-Phase 语义约束（必须遵守）

本项目的 Phase 不只是"目录划分"，更是**语义边界**。以下规则是生成行为的硬约束，必须在 ViewModel / Template / Runtime 之间严格落实。

### 5.1 Phase 1: Raw / Protocol Layer（协议层/物理形态）

目标：生成与二进制流**严格映射**的 Raw 访问层（Raw DTO / Raw Accessor），只关注数据的物理形态（Physical Layout）。

- **Serialization/Deserialization**：✅ Raw 层的序列化/反序列化应体现为"字段 → framework raw read/write 调用列表"的装配与映射；❌ 禁止在生成物中实现通用读写算法。

### 5.2 Phase 2: Domain / Application Layer（业务层/逻辑语义）

目标：生成对开发者友好的 Domain 领域对象（Logical Semantics），将 Raw 层的物理形态转换为可用语义。

- **Conversion（Raw ↔ Domain）**：✅ 必须存在双向转换语义边界：Raw->Domain 负责解包/校验/计算/单位转换；Domain->Raw 负责打包/填充默认值/逆向转换与必要的占位处理。生成代码以装配调用为主，复杂逻辑在运行时框架中实现。

### 5.3 Phase 3: Facade / Pipeline（门面接口层/流水线）

目标：提供一键式入口，屏蔽两阶段处理复杂度（Facade Pattern）。

- **Inbound（接收）**：✅ 必须遵循管线：`Binary Stream -> Raw Deserialize -> Raw Object -> Convert -> Domain Object`
- **Outbound（发送）**：✅ 必须遵循管线：`Domain Object -> Convert -> Raw Object -> Raw Serialize -> Binary Stream`
- **性能（可选优化）**：在高性能场景或动态语言中，✅ 允许将 Raw Object 优化为虚拟视图或解析栈中流转以减少不必要的分配，但不得改变上述管线语义。

---

## 6. 逻辑归属判定（Decision Tree）

遇到"这段逻辑应该放哪一层？"时，按以下规则判定：

- **业务条件判断 -> ViewModel（What）**：这段逻辑是否改变"做什么"？例如"是否需要生成校验逻辑/是否启用某类转换"。做法：在 ViewModel 中产出显式标记，Template 只读取标记。
- **代码结构选择 -> Template（How）**：这段逻辑是否改变"怎么写代码结构"？例如"生成函数调用还是内联结构"。做法：Template 根据标记选择不同代码块，但不修改模型、不实现通用算法。
- **通用算法/底层操作 -> Runtime Framework**：这段逻辑是否是协议无关的通用能力（位操作、字节序、校验和、缓冲区读写等）？做法：放在运行时框架中，生成代码只负责调用与参数装配。

---

## 7. 常见任务指南

### 7.1 添加新字段类型

1. 在 `config_parser.js` 中添加类型验证/补全/解析
2. 在对应语言/阶段的 ViewModel 构建逻辑中处理该类型（包括 Runtime Binding 所需元数据）
3. 在对应语言/阶段的 filters/formatters 中添加类型映射与 API 绑定
4. 在对应语言/阶段的 `templates/` 中添加生成逻辑
补充：Struct 属于复合类型，需递归处理子字段并复用已有字段逻辑。

### 7.2 修改生成的代码格式

1. 查看对应阶段的 `_INDEX.md` 了解约束
2. 在 `templates/` 目录中找到相关模板
3. 修改模板文件
补充：C++ 生成物的最终代码风格可以通过生成后处理工具（如 `clang-format`）进行统一规整，避免仅靠模板空白控制导致的空行/缩进不一致问题。

### 7.3 添加新的验证规则

1. 在 `config_parser.js` 中添加验证相关元数据（如 ValueRange/Unit/ValidWhen 等）
2. 如果验证结果影响生成代码，在 ViewModel 中添加对应标记

---

## 8. 阅读顺序建议

1. **理解架构**：先阅读 `docs/architecture/ai-friendly-architecture.md`
2. **了解术语**：查看 `GLOSSARY.md` 了解项目术语
3. **定位阶段**：根据任务找到对应的 Phase 目录
4. **阅读索引**：查看该阶段的 `_INDEX.md`
5. **开始修改**：在该阶段目录内完成所有修改

---

## 9. 实施检查清单（PR/提交前自检）

- [ ] **ViewModel 层**：❌ 禁止生成代码字符串；❌ 禁止包含目标语言关键字/语法片段；✅ 关键输入是否已添加断言/校验逻辑。
- [ ] **Template / Thin Glue Code**：模板是否仅做"装配调用/参数传递/结构选择"，✅ 优先调用运行时/库能力；❌ 未在模板中自行实现通用算法或复杂逻辑。
- [ ] **Phase 完整性**：是否已实现 Raw / Domain / Facade 三个 Phase（至少能通过目录结构与各自 `_INDEX.md` 证明"存在且可导航"）。
- [ ] **AI 友好命名/组织**：是否符合 `generators/<language>/{raw,domain,facade}` 的语言隔离与阶段分层；模板是否集中在 `templates/` 子目录（Hybrid Flattening）；文件命名是否自包含。
- [ ] **Single Source of Truth（保留硬约束）**：`config_parser.js` 中不包含任何目标语言特定逻辑/字段（例如 `isCpp`、`structName` 等）。
- [ ] 代码文件的大小是否小于300行。
