# 术语表 (GLOSSARY.md)

版本: 1.2
创建日期: 2026-01-22
更新日期: 2026-02-11

## 架构术语

| 术语 | 英文 | 定义 |
|------|------|------|
| **Domain Model** | Domain Model | 配置解析层产出的领域模型，包含完整的、自洽的字段定义和元数据 |
| **ViewModel** | ViewModel | 为特定生成目标准备的数据结构，专门为模板消费设计的纯 JSON 对象 |
| **Filter** | Adapter/Filter | Nunjucks 过滤器，负责将抽象类型映射到具体语言类型 |
| **Template** | View/Template | Nunjucks 模板，定义生成代码的物理结构 |
| **Phase** | Phase | 业务阶段，代码按阶段组织（Protocol / Application / Facade），属于 Per-Protocol 粒度 |
| **Step（步骤）** | Pipeline Step | 管线中的高层级执行单元。与 Phase 不同，Step 不一定是 per-protocol 的 |
| **Pipeline（管线）** | Pipeline | `index.js` 中的统一代码生成流程，单协议与多协议共享同一条管线 |
| **Software Aggregation** | Software Aggregation | 管线 Step 2：仅多协议场景执行，生成 software 相关聚合代码 |
| **Postprocess（后处理）** | Postprocess | 管线 Step 3：语言级后处理，如安装运行时头文件、代码格式化。通过动态发现加载 |
| **Dynamic Discovery（动态发现）** | Dynamic Discovery | `index.js` 通过 `loadLanguageModule()` 动态加载语言级模块，避免硬编码 import |
| **Dispatcher Configuration** | Dispatcher Configuration | 协议分发器配置：用于定义同一连接上多个子协议如何被识别与路由（见 `docs/json spec.md` 的"协议分发器配置"章节）。 |
| **Dispatch Key** | Dispatch Key | 分发键：用于在 `messages` 映射表中定位子协议的键；在 `multiprotocal` 模式下为报文内 MessageID，在 `dds` 模式下为连接元数据中的 Topic。 |

---

## 协议分发术语

| 术语 | 英文 | 定义 |
|------|------|------|
| **dispatch.mode** | Dispatch Mode | 分发模式：控制分发键来源与校验规则。当前合法值为 `singleprotocal` / `multiprotocal` / `dds`。 |
| **singleprotocal** | Single Protocol | 单协议模式：连接上只有一种协议报文，不做路由；与 MessageID 解析相关的 `dispatch` 字段（如 `type/byteOrder/offset/size`）不生效，应忽略。 |
| **multiprotocal** | Multi Protocol | 多协议模式（TCP/UDP）：连接上存在多种协议报文；需要先从报文固定位置解析 MessageID（受 `dispatch.type/byteOrder/offset/size` 约束），再根据 `messages` 映射选择子协议解析器。 |
| **dds** | DDS Mode | DDS 多协议模式：连接上存在多种 Topic；报文内可以没有 MessageID；分发器根据连接元数据中的 Topic 在 `messages` 中选择子协议解析器。 |
| **MessageID** | Message ID | 协议字段类型 `MessageId`（即 `type: "MessageId"`）在分发器场景下的概念称呼；在 `multiprotocal` 场景下用于在 `messages` 映射表中定位子协议。 |
| **Topic** | DDS Topic | 分发键的一种：在 `dds` 场景下，来自 DDS 连接/中间件元数据的主题字符串，用于在 `messages` 映射表中定位子协议。 |

---

## 阶段术语

| 术语 | 英文 | 定义 |
|------|------|------|
| **协议层** | Protocol Layer | Phase 1，生成与二进制流 1:1 物理映射的 Raw 结构体 |
| **业务层** | Application Layer | Phase 2，生成对开发者友好的业务结构体 |
| **接口层** | Facade Layer | Phase 3，提供简单易用的门面模式接口 |
| **Raw 结构体** | Raw Struct | 协议层产出的结构体，保持与网络报文相同的内存布局 |
| **Domain 结构体** | Domain Struct | 业务层产出的结构体，包含语义化的字段和类型 |

---

## 字段类型术语

| 术语 | 英文 | 定义 |
|------|------|------|
| **UnsignedInt** | Unsigned Integer | 无符号整数类型 |
| **SignedInt** | Signed Integer | 有符号整数类型 |
| **Float** | Float | 浮点数类型 |
| **String** | String | 字符串类型（定长或变长） |
| **Array** | Array | 数组类型（定长或变长） |
| **Struct** | Struct | 嵌套结构体类型（递归处理子字段） |
| **Bitfield** | Bitfield | 位域类型，多个字段共享同一字节 |
| **Encode** | Encode | 枚举编码类型 |
| **Command** | Command | 命令分发类型，根据标识字段选择不同分支 |
| **Padding** | Padding | 填充字节，用于对齐 |
| **Checksum** | Checksum | 校验和字段 |
| **Timestamp** | Timestamp | 时间戳字段 |
| **BCD** | Binary-Coded Decimal | BCD 编码类型 |
| **MessageId** | Message ID | 消息标识字段（`type: "MessageId"`），用于多协议分发器（`multiprotocal`）识别报文类型；单个协议 JSON 文件内部递归唯一。 |

---

## 字段属性术语

| 术语 | 英文 | 定义 |
|------|------|------|
| **byteLength** | Byte Length | 字段占用的字节数 |
| **bitLength** | Bit Length | 位域字段占用的位数 |
| **countFromField** | Count From Field | 数组长度由其他字段值决定 |
| **validWhen** | Valid When | 字段有效性条件。**语义**：字段总是被物理解析，但当条件不满足时，在业务层标记为无效，并跳过范围校验、最低有效位换算、时间转换等业务逻辑。 |
| **ValueRange** | Value Range | 字段值的有效范围（仅在 ValidWhen 满足时校验） |
| **Unit** | Unit | 字段的物理单位（仅在 ValidWhen 满足时转换） |
| **LSB** | LSB (Least Significant Bit) | 最低有效位：用于原始整数值与 double 实际值之间的线性换算。应用层（Domain）在解析时将原始整数乘以 `lsb` 得到 double 实际值；在逆过程中将 double 实际值除以 `lsb` 并向 0 截断得到原始整数。|

---

## 生成相关术语

| 术语 | 英文 | 定义 |
|------|------|------|
| **序列化** | Serialize | 将结构体数据转换为二进制流 |
| **反序列化** | Deserialize | 将二进制流解析为结构体数据 |
| **位域展开** | Bitfield Expansion | 将原始整数解包为独立的业务字段 |
| **位域打包** | Bitfield Packing | 将独立字段打包为原始整数 |

---

## M-V-VM 层级术语

| 层级 | 职责 | 本项目对应 |
|------|------|-----------|
| **Model** | 数据来源 | `config-parser.js` 产出的 Domain Model |
| **ViewModel** | 数据变换 | `*-viewmodel-builder.js` |
| **View** | 数据呈现 | `templates/` 目录中的 Nunjucks 模板 |
| **Adapter** | 类型适配 | `*-filters.js` |
