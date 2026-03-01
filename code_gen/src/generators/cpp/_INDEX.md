# Target: C++ — Generators Index

版本: 1.1
创建日期: 2026-01-22
更新日期: 2026-02-11

---

## 核心原则（必须遵守）

- **Thin Glue Code**：本目录下 `raw/`、`domain/`、`facade/` 阶段生成的代码应尽量是"连接/装配/参数传递"的胶水代码。
- **Runtime Decoupling**：真实的底层算法与通用逻辑不在生成代码里实现，而在运行时框架中实现；生成代码只负责调用它。
- **Centralized Validation**：所有配置数据的合法性（结构 + 语义）由 `config_parser.js` 统一负责。各阶段的 Generator/Builder **假设输入数据完全合法**，不进行冗余校验。

---

## 目录说明

### `raw/`（Phase 1：Protocol/Raw）

生成与二进制流 1:1 映射的 Raw 层胶水代码，详细约束见 `raw/_INDEX.md`。

### `domain/`（Phase 2：Domain/Application）

生成业务语义层胶水代码（Raw↔Domain 转换、校验/单位换算的"调用链"），详细约束见 `domain/_INDEX.md`。

### `facade/`（Phase 3：Facade/Interface）

生成对外入口（Facade API），屏蔽内部两阶段细节，详细约束见 `facade/_INDEX.md`。

### `software/`（Software Aggregation / 多协议聚合）

多协议（软件级配置）场景下的统一代码生成器。

由于这部分代码不是很稳定，目前没有更细节的描述。

| 子模块 | 粒度 | 职责 |
|--------|------|------|
| Software Interface | per-software | 生成软件级统一对外接口 |

`software_generator.js` 作为编排器，对整个 software 执行一次，最后生成 software 接口。

**动态发现：** `index.js` 通过 `loadLanguageModule()` 动态加载 `software/software_generator.js`。

### `postprocess/`（后处理 / Post-Processing）

C++ 代码生成完成后的统一后处理入口。该目录包含以下三个脚本：

| 脚本 | 职责 |
|------|------|
| `postprocess.js` | 后处理统一入口，协调调用下列子模块 |
| `install_runtime_headers.js` | 扫描生成代码中的 `#include "protocol_*.h"` 引用，按需将运行时框架头文件复制到输出目录 |
| `clang_format.js` | 根据 OS/CPU 选择内置 clang-format 可执行文件，对生成的 `.h/.cpp` 执行原地格式化（K&R 风格） |

**执行顺序：**
1. 按目录分组，安装运行时框架头文件（`install_runtime_headers.js`）
2. 格式化所有生成代码（`clang_format.js`）

若步骤 1 失败，则跳过步骤 2 并返回错误。

**动态发现：** `index.js` 通过 `loadLanguageModule()` 动态加载 `postprocess/postprocess.js`，不存在硬编码依赖。

### `protocol_parser_framework/`（运行时框架 / Runtime Framework）

该目录是 C++ 侧的**运行时框架**（公共头文件/库），提供通用能力，例如：
- 缓冲区读写（read/write primitives）
- 字节序处理（endianness）
- 位操作原语（bit operations）
- 校验和/时间戳等通用算法

生成产物（如 `{Protocol}_codec.cpp/.h`）应当**依赖/调用**这里的能力，而不是把这些逻辑复制进每个协议的生成代码里。

### `tools/`（生成工具链 / Tooling）

该目录用于存放 C++ 生成流程依赖的"项目内置工具"，用于生成后处理，例如：

- `clang-format`：对生成的 `.h/.cpp` 进行自动格式化（K&R 风格），规整空行与缩进

详细说明见 `generators/cpp/tools/_INDEX.md`。
