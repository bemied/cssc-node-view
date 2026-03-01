# 代码生成器架构设计文档 (M-V-VM)

## 1. 核心设计理念

本项目采用 **M-V-VM (Model - View - ViewModel)** 分层架构思想，旨在解决代码生成器中常见的“逻辑与模板耦合”及“硬编码目标语言”等维护性问题。

核心原则：**逻辑层 (JS/TS) 处理“做什么”，模板层 (Template) 处理“怎么做”。** 逻辑层应保持对具体目标语言语法的**不可知性**。

## 2. 整体分层架构 (Architectural Layers)

系统从配置输入到代码输出分为四个逻辑层级，每一层都有严格的职责边界。

### 2.1 配置解析层 (Parsing Layer / Model)
*   **输入**：原始配置文件 (JSON)。
*   **职责**：
    *   **验证 (Validation)**：确保配置符合 Schema 约束。
    *   **补全 (Normalization)**：填充默认值，推导隐式属性。
    *   **解析 (Resolution)**：解析字段间的引用关系（如 `countFromField`）、计算相对偏移量等通用属性。
*   **输出**：**Domain Model (领域模型)** —— 一个完整的、自洽的、富含信息的对象树，**完全独立于任何目标编程语言**。
*   **边界 (Anti-Patterns)**：
    *   🚫 **禁止**包含任何目标语言的特性标记（如 C++ 的 `virtual` 或 Python 的 `__slots__`）。
    *   🚫 **禁止**为了生成方便而破坏数据的逻辑结构。

### 2.2 视图模型层 (ViewModel Layer / Glue) —— *多态胶水层*
*   **输入**：Domain Model + **Target Language Context** (目标语言上下文)。
*   **职责**：**为特定的生成目标准备数据结构**。此层应根据目标语言（C++ vs Python）提供不同的实现策略。
    *   **结构变换**：根据目标语言的最佳实践调整数据结构（例如：C++ 可能需要扁平化以匹配内存布局，Python 可能保留树状字典结构）。
    *   **上下文注入**：计算特定于语言的辅助信息（如 C++ 的 Padding 字节，Python 的 struct 格式字符串）。
    *   **业务逻辑判断**：决定“做什么”（What），如 `shouldGenerateValidation: true`。
    *   **运行时绑定 (Runtime Binding)**：决定调用运行时库的哪些函数（如 `framework_method: "write_uint32"`）。
*   **输出**：**Target-Specific ViewModel (目标专用视图模型)** —— 专门为特定模板消费设计的纯 JSON 对象。
*   **边界 (Anti-Patterns)**：
    *   🚫 **禁止**生成代码字符串（如 `"std::vector<int>"` 或 `"List[int]"`）。
    *   🚫 **禁止**包含目标语言的关键字。类型信息应以抽象形式存在（如 `{ kind: "Integer", width: 32 }`）。
    *   🚫 **禁止**在单一 ViewModel 中通过大量的 `if (lang == 'cpp')` 混杂不同语言的逻辑。应分离为不同的 ViewModel 构建器。

### 2.3 语言特性层 (Language Traits / Formatters) —— *类型系统与 API 绑定*
*   **输入**：ViewModel 中的抽象类型元数据。
*   **职责**：**将抽象类型映射到具体语言的类型系统和运行时 API**。
    *   **Type Mapping**: `Integer(32)` -> `uint32_t` (C++) / `int` (Python)。
    *   **Naming Convention**: `my_field` -> `MyField` (PascalCase) / `my_field` (snake_case)。
    *   **API Binding**: 将操作映射为运行时库调用。
*   **形式**：模板引擎的 Filters、Helpers 或格式化函数库。
*   **边界 (Anti-Patterns)**：
    *   🚫 **禁止**生成复杂的控制流代码。只负责“词汇”（单词），不负责“造句”（语句）。

### 2.4 模板层 (Template Layer / View) —— *代码组装工厂*
*   **输入**：ViewModel + Language Traits。
*   **职责**：**定义代码的物理结构**。
    *   **语法结构**: 定义类、结构体、函数的具体语法写法。
    *   **控制流**: 使用循环、条件判断决定代码路径。
    *   **代码复用**: 使用 **Macro (宏)** 封装常见模式（如序列化逻辑）。
    *   **代码选择**: 决定“怎么做”（How），主要是组装对运行时库的调用。
*   **输出**：最终源代码文件。
*   **边界 (Anti-Patterns)**：
    *   🚫 **禁止**做复杂的业务逻辑运算。
    *   🚫 **禁止**修改传入的数据。

### 2.5 运行时支持 (Runtime Support) —— *瘦代码，胖库*
遵循 **"Thin Glue Code" (瘦胶水代码)** 原则，生成的代码应尽量轻量。
*   **Complex Logic**: 复杂的算法（CRC计算、字节序交换、位操作）应实现在静态库 (如 C++ 的`protocol_parser_framework`) 中。
*   **Generated Code**: 仅充当**胶水代码**，负责将配置中的偏移量、类型参数传递给运行时库函数。

---

## 3. 数据流转视图 (Data Flow)

以“生成整数字段序列化代码”为例，展示多语言差异：

1.  **Model (Parsing)**
    *   输入：`{ "name": "speed", "type": "UnsignedInt", "byteLength": 4 }`
    *   状态：通用领域模型。

2.  **ViewModel (Target Specific)**
    *   **C++ 构建器**: 确定调用框架的写入函数 `framework_method: "write_with_byte_order"`。
    *   **Python 构建器**: 生成 struct 格式字符 `{ structChar: "I" }`。

3.  **View (Template + Traits)**
    *   **C++ 模板**:
        *   模板逻辑：调用框架 API。
        *   生成: `ctx.write_with_byte_order(this->speed);` (调用 Framework)
    *   **Python 模板**:
        *   模板逻辑：使用 struct 库。
        *   生成: `struct.pack('<I', self.speed)` (调用 Standard Lib)

---

## 4. 逻辑归属判定原则 (Decision Tree)

在开发中遇到逻辑判断时，依据以下原则决定放在哪一层：

### 4.1 业务条件判断 -> ViewModel (JS)
*   **问题**：这个逻辑改变的是 **“做什么” (What)** 吗？
*   **特征**：由业务规则决定，通常与具体语言实现细节无关。
*   **例子**：“是否需要生成校验逻辑？”
*   **做法**：JS 计算出 Boolean 标记（`enableValidation`），模板只读取标记。

### 4.2 代码结构选择 -> Template (View)
*   **问题**：这个逻辑改变的是 **“怎么做” (How)** 吗？
*   **特征**：决定代码的具体的语法写法。
*   **例子**：“生成函数调用还是内联代码？”
*   **做法**：模板根据 ViewModel 的标记，选择不同的代码块。

### 4.3 运行时逻辑 -> Framework (Runtime Library)
*   **问题**：这是通用的 **算法或底层操作** 吗？
*   **特征**：与具体协议无关，是通用的工具逻辑。
*   **例子**：“如何高效地交换字节序？”、“CRC32 算法实现”。
*   **做法**：在静态库中实现，生成的代码仅调用它。
