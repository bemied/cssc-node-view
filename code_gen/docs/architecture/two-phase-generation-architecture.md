# 两阶段代码生成架构设计文档 (Two-Phase Generation)

## 1. 核心设计理念

为了实现“网络报文布局”与“业务领域模型”的解耦，我们将代码生成过程拆分为两个独立的流水线。无论目标语言是 C++、Python 还是其他语言，该架构都遵循统一的 **"物理 vs 逻辑"** 分离原则。

*   **Phase 1: 协议层 (Protocol Layer / Raw)** —— 关注数据的**物理形态 (Physical Layout)**。
*   **Phase 2: 业务层 (Domain Layer / Application)** —— 关注数据的**逻辑语义 (Logical Semantics)**。

**运行时解耦 (Runtime Decoupling)**:
代码生成器不直接生成复杂的运算逻辑，而是生成对特定语言运行时框架 (SDK/Framework) 的调用。
*   C++: 生成对 `protocol_parser_framework` 模板函数的调用。
*   Python: 生成对 `struct` 标准库或专用 `Parser` 类的调用。

## 2. 详细职责定义

### 2.1 公共解析层 (Parsing Layer)
*   **输入**: JSON 配置。
*   **职责**: 产生单一的事实来源 (Single Source of Truth)。无论目标语言是什么，协议的定义（字段、偏移、校验规则）在这一层是唯一的。

### 2.2 Phase 1: 协议层 (Protocol Layer)
此阶段的目标是生成 **与二进制流严格映射** 的代码结构，专注于数据的**物理形态**。

*   **生成目标**: 原始数据访问层 (Raw Accessor / DTO)
*   **数据处理原则 (Raw ViewModel)**:
    *   **Bitfield (位域)**: **保持打包状态**。框架负责提供位操作原语（如 `get_bits<offset, mask>()`），生成的代码仅负责传递偏移量和掩码。
    *   **Encoding**: 映射为底层基础类型（如 Integer），不进行枚举解析或字符串转换。
    *   **ValidWhen**: **忽略**。协议层只负责读取物理上存在的字节。如果字段在物理流中存在，就必须解析，无论逻辑上是否有效。
    *   **Padding/Reserved (保留字段)**: **保留**。为了保持内存布局与协议定义一致，必须显式声明这些字段。
    *   **Arrays**: 适配框架的数组处理接口。
*   **能力 (Capabilities)**:
    *   **Serialization (序列化)**: 生成字段到 `framework::raw::write` 的映射调用列表。
    *   **Deserialization (反序列化)**: 生成字段到 `framework::raw::read` 的映射调用列表。

### 2.3 Phase 2: 业务层 (Domain Layer)
此阶段的目标是生成 **对开发者友好** 的代码，专注于数据的**逻辑语义**和易用性。

*   **生成目标**: 领域对象 (Domain Object / Result Object)。
*   **数据处理原则 (Domain ViewModel)**:
    *   **Bitfield (位域)**: **展开 (Unpack)**。生成的转换代码负责调用框架函数将整数解包为业务字段。
    *   **Encoding**: 映射为高层语义类型（如 Enum、String 常量）。
    *   **ValidWhen**: **应用逻辑**。复杂的条件判断逻辑应封装在框架的 `Validator` 模块中，生成的代码只负责构造 Validator 链。
        *   **语义定义**: 字段总是会被物理解析。但当 ValidWhen 条件不满足时，该字段在业务层被标记为无效，且**跳过后续的业务运算（包括 ValueRange 校验、Unit 伸缩计算等）**。
    *   **ValueRange/Unit**: 调用框架提供的转换模板函数（如 `framework::domain::check_range(...)`）。仅在 ValidWhen 满足时执行。
    *   **Padding/Reserved**: **剔除**。业务层不需要感知填充字节。
*   **能力 (Capabilities)**:
    *   **Conversion (转换)**: 提供 Raw 对象与 Domain 对象之间的双向转换逻辑。
        *   `Raw -> Domain`: 调用框架辅助函数进行解包、校验、计算、单位转换。
        *   `Domain -> Raw`: 调用框架辅助函数进行打包、填充默认值、逆向转换。

### 2.4 Phase 3: 接口层 (Facade Layer / Pipeline)
此阶段的目标是提供 **简单易用的门面模式 (Facade)** 接口，屏蔽两阶段处理的复杂性。

*   **生成目标**: 解析器/构建器入口 (Parser/Builder)。
*   **流程规范**:
    *   **Inbound (接收)**: `Binary Stream` -> `Raw Deserialize` -> `Raw Object` -> `Convert` -> `Domain Object`
        *   **作用**: 一键将二进制数据转为可用的业务对象，自动处理所有底层细节。
        *   **注意**：在高性能场景或动态语言中，Raw Object 可被优化为虚拟视图或直接在解析栈中流转，避免不必要的内存分配。
    *   **Outbound (发送)**: `Domain Object` -> `Convert` -> `Raw Object` -> `Raw Serialize` -> `Binary Stream`
        *   **作用**: 一键将业务对象打包为符合协议规范的二进制数据。
