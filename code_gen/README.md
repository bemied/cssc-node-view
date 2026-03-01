# C++ 协议解析与序列化代码生成系统

## 项目简介

基于 JSON 协议定义的 C++ 代码生成系统。输入 JSON 配置文件,自动生成高性能的 C++ 协议解析和序列化代码。

当前作为 [cssc-node-view](https://gitee.com/alphasinger/cssc-node-view/tree/develop/) 项目的子项目。

## 核心特性

- **双向转换**: 自动生成解析（二进制→结构体）和序列化（结构体→二进制）代码
- **模块化设计**: 框架层与生成层分离,易于维护和扩展
- **高性能**: 生成的代码直接使用函数调用,编译器友好,易于内联优化,零分配
- **数据驱动**: 解析和序列化逻辑完全由 JSON 配置驱动,无需手写代码
- **类型丰富**: 支持 10 种基础类型 + 6 种复合类型(详见下文)
- **协议分发**: 支持基于 MessageID / Topic 的多协议分发器生成（switch 路由，零堆分配）
- **多层级架构**: 支持软件 → 连接 → 调度 → 协议的层级结构
- **C++11 标准**: 符合 C++11 标准,无第三方依赖

## 支持的配置类型

| 配置类型 | 适用场景 | 顶层字段特征 | 输出结构 |
|---------|---------|------------|---------|
| **单协议** | 单一固定格式的协议 | `name`, `fields` | 1个 .h + 1个 .cpp |
| **分发器** | 多种报文类型的协议簇 | `protocolName`, `dispatch`, `messages` | 1个分发器 + N个子协议 |
| **软件配置** | 完整软件系统，多层级结构 | `softwareName`, `connections` | 软件根目录 + 连接子目录 + 接口聚合 |

## 目录结构

```
lc_code_gen_test/
│
├── bin/
│   └── cli.js                          # CLI 入口
│
├── src/
│   ├── index.js                        # 入口：流程编排
│   ├── config_parser.js                # 配置解析
│   ├── config_semantic_validators.js   # 语义校验
│   └── generators/
│       └── cpp/
│           ├── raw/                    # Phase 1: Raw / Protocol
│           ├── domain/                 # Phase 2: Domain / Application
│           ├── facade/                 # Phase 3: Facade / Interface
│           ├── dispatcher/             # 调度层生成器
│           ├── connection/             # 连接层生成器
│           ├── software/               # 软件层生成器
│           └── protocol_parser_framework/ # 运行时框架
│
├── docs/json spec.md                   # JSON 配置格式规范
├── tests/configs/                      # 测试配置
├── tests/generated/                    # 生成产物示例
├── openspec/                           # 变更与规范
└── oldversion/                         # 旧版实现（参考）
```

## 支持的数据类型

| 类型分类 | 类型名称 | 说明 |
|---------|---------|------|
| **基础类型** | UnsignedInt | 无符号整数(1/2/4/8字节),支持字节序、LSB缩放、范围验证 |
| | SignedInt | 有符号整数(1/2/4/8字节),支持补码表示 |
| | MessageId | 报文标识(1/2/4/8字节),用于协议分发,支持值匹配验证 |
| | Float | 浮点数(4/8字节),支持 float/double |
| | Bcd | BCD 编码,压缩十进制表示 |
| | Timestamp | 时间戳,支持秒/毫秒/微秒/纳秒/当天毫秒等多种单位 |
| | String | 字符串,支持定长/变长、ASCII/UTF-8/GBK编码 |
| | Padding | 填充字段,跳过指定字节数 |
| | Reserved | 保留字段(Padding别名) |
| | Checksum | 校验和,支持Sum8/16/32、XOR8、CRC8/16/32 |
| **复合类型** | Bitfield | 位域,支持子字段提取和值映射 |
| | Encode | 编码映射,字节数组到枚举值映射 |
| | Bytes | 编码映射(Encode别名) |
| | Struct | 嵌套结构体,递归解析/序列化 |
| | Array | 数组,支持固定长度/动态长度(基于前置长度字段) |
| | Command | 命令字分支,根据命令值路由到不同协议处理 |

## 快速开始

### 1. 安装依赖

```bash
npm install
```

### 2. 生成协议代码

```bash
# 基础用法:从JSON配置生成C++代码(解析+序列化)
node bin/cli.js -i <config.json> -o ./output

# 指定输出目录
node bin/cli.js -i <config.json> -o ./output

# 示例:生成无符号整数测试协议（单协议模式）
node bin/cli.js -i tests/configs/test_unsigned_int.json \
  -o tests/generated/unsigned_int

# 示例:生成分发器协议（分发器模式）
node bin/cli.js -i tests/configs/dispatcher_test2/iot_dispatcher.json \
  -o tests/generated/dispatcher2

# 示例:生成完整软件配置（多层级模式）
node bin/cli.js -i tests/configs/test_software.json \
  -o tests/generated/software
```

### 3. 使用生成的代码

#### 解析报文

```cpp
#include "testunsignedintprotocol_parser.h"

int main() {
    // 准备二进制数据
    uint8_t data[] = { 0x12, 0x34 };  // deviceId = 0x1234

    // 反序列化协议（二进制 → 结构体）
    protocol_parser::TestUnsignedIntProtocolResult result;
    auto parse_result = protocol_parser::deserialize_TestUnsignedIntProtocol(
        data, sizeof(data), result
    );

    // 检查结果
    if (parse_result.is_success()) {
        std::cout << "Device ID: " << result.deviceId << std::endl;
    } else {
        std::cerr << "Parse error: " << parse_result.error_message << std::endl;
        return 1;
    }

    return 0;
}
```

#### 序列化报文

```cpp
#include "testunsignedintprotocol_parser.h"

int main() {
    // 准备数据结构
    protocol_parser::TestUnsignedIntProtocolResult data;
    data.deviceId = 0x1234;
    // ... 设置其他字段

    // 序列化为二进制
    uint8_t buffer[1024];
    auto serialize_result = protocol_parser::serialize_TestUnsignedIntProtocol(
        data, buffer, sizeof(buffer)
    );

    // 检查结果
    if (serialize_result.is_success()) {
        std::cout << "序列化成功,字节数: " << serialize_result.bytes_written << std::endl;
        // 使用 buffer 发送数据...
    } else {
        std::cerr << "Serialize error: " << serialize_result.error_message << std::endl;
        return 1;
    }

    return 0;
}
```

#### 使用分发器

```cpp
#include "iotprotocol_dispatcher.h"

int main() {
    // 准备包含 MessageID 的报文数据
    uint8_t data[] = {
        0x55, 0xAA, 0x55, 0xAA,  // syncWord
        0x00, 0x1C,              // packetLength
        0x01, 0x00,              // messageId = 0x0100 (SensorData)
        // ... 后续字段
    };

    // 分发器自动识别报文类型并解析
    protocol_parser::IotProtocolDispatcherResult result;
    auto parse_result = protocol_parser::deserialize_IotProtocolDispatcher(
        data, sizeof(data), result
    );

    if (parse_result.is_success()) {
        // 根据报文类型处理
        switch (result.messageType) {
            case protocol_parser::MSG_SENSOR_DATA:
                // 使用 as<T>() 获取具体类型指针
                auto sensor = result.as<protocol_parser::SensorDataResult>();
                std::cout << "Sensor ID: " << sensor->sensorId << std::endl;
                std::cout << "Temperature: " << sensor->temperature << std::endl;
                break;
            // ... 其他类型
        }
    }

    return 0;
}
```

#### 往返转换验证

```cpp
// 完整的往返测试：deserialize → serialize → deserialize
uint8_t original[] = { 0x12, 0x34, /* ... */ };

// 1. 反序列化（二进制 → 结构体）
TestUnsignedIntProtocolResult data;
deserialize_TestUnsignedIntProtocol(original, sizeof(original), data);

// 2. 序列化（结构体 → 二进制）
uint8_t buffer[1024];
auto ser_result = serialize_TestUnsignedIntProtocol(data, buffer, sizeof(buffer));

// 3. 再次反序列化验证
TestUnsignedIntProtocolResult data2;
deserialize_TestUnsignedIntProtocol(buffer, ser_result.bytes_written, data2);

// 4. 验证字节级精确匹配
assert(memcmp(original, buffer, sizeof(original)) == 0);
```

## 使用方式

### CLI（文件模式）

```bash
# 单协议配置
node bin/cli.js -i config.json -o ./output

# 分发器配置（messages 内联）
node bin/cli.js -i dispatcher.json -o ./output

# 软件配置（software -> connections）
node bin/cli.js -i tests/configs/test_software.json -o tests/generated/software
```

**说明**：
- CLI 当前仅支持文件输入（`-i/--input`），输出目录由 `-o/--output` 指定。
- 软件配置的输出结构为 `<output>/<softwareName>/`，连接目录位于 `<output>/<softwareName>/<connectionId>/`。

## 命令行选项

```bash
node bin/cli.js -i <config.json> -o <output_dir> [options]

必填参数:
  -i, --input <path>      输入配置文件路径 (JSON)
  -o, --output <path>     输出目录路径

可选参数:
  -l, --language <lang>   目标语言 (cpp, python)，默认 cpp
  -p, --phases <phases>   生成阶段，逗号分隔 (raw,domain,facade)
  --no-format             C++：生成完成后不执行 clang-format
  -q, --quiet             静默模式，仅输出错误信息
  --discover              发现可用的生成器
  -h, --help              显示帮助信息
```

## 技术架构

### 代码生成器（src/）

| 模块 | 职责 |
|------|------|
| `src/index.js` | 入口流程编排 |
| `src/config_parser.js` | 配置解析与 Schema 校验 |
| `src/config_preprocessor.js` | 默认值补全与清洗 |
| `src/config_semantic_validators.js` | 语义校验 |
| `src/generators/cpp/raw/` | 协议层（Raw）生成器 |
| `src/generators/cpp/domain/` | 业务层（Domain）生成器 |
| `src/generators/cpp/facade/` | 接口层（Facade）生成器 |
| `src/generators/cpp/dispatcher/` | 调度层生成器 |
| `src/generators/cpp/connection/` | 连接层生成器 |
| `src/generators/cpp/software/` | 软件层生成器 |
| `src/generators/cpp/protocol_parser_framework/` | C++ 运行时框架 |

## JSON 配置格式

详细配置规范见 [docs/json spec.md](docs/json%20spec.md)

简单示例:

```json
{
    "name": "SimpleProtocol",
    "version": "1.0",
    "description": "简单协议示例",
    "defaultByteOrder": "big",
    "fields": [
        {
            "type": "UnsignedInt",
            "fieldName": "deviceId",
            "byteLength": 2,
            "description": "设备ID"
        },
        {
            "type": "SignedInt",
            "fieldName": "temperature",
            "byteLength": 2,
            "lsbValue": 0.1,
            "description": "温度(单位:0.1°C)"
        }
    ]
}
```

分发器配置示例:

```json
{
    "protocolName": "IotProtocol",
    "description": "IoT设备通信协议分发器",
    "dispatch": {
        "field": "messageId",
        "type": "UnsignedInt",
        "byteOrder": "big",
        "offset": 6,
        "size": 2
    },
    "messages": {
        "0x0100": { "name": "SensorData", "fields": [...] },
        "0x0101": { "name": "DeviceStatus", "fields": [...] }
    }
}
```

## 生成的代码结构

### 单协议模式

```
output/
├── <protocol>_parser.h           # 头文件
│   ├── 结构体定义（解析/序列化数据载体）
│   ├── deserialize_<Protocol>() 声明
│   └── serialize_<Protocol>() 声明
│
├── <protocol>_parser.cpp         # 实现文件
│   ├── 解析辅助函数
│   ├── deserialize_<Protocol>() 实现
│   ├── 序列化辅助函数
│   └── serialize_<Protocol>() 实现
│
└── protocol_parser_framework/
    ├── protocol_common.h         # 框架层(自动复制)
    ├── protocol_checksum.h       # 校验和算法(按需复制)
    └── protocol_timestamp.h      # 时间戳函数(按需复制)
```

### 分发器模式

```
output/
├── <dispatcher>_dispatcher.h     # 分发器头文件
│   ├── MessageType 枚举
│   ├── DispatcherResult 结构体（按值存储子协议结果）
│   └── deserialize/serialize 函数声明
│
├── <dispatcher>_dispatcher.cpp   # 分发器实现
│   └── 基于 MessageID 的路由逻辑
│
├── <subprotocol1>_parser.h/cpp   # 子协议1
├── <subprotocol2>_parser.h/cpp   # 子协议2
│
└── protocol_parser_framework/
    └── protocol_common.h
```

### 软件配置模式（多层级）

```
output/{softwareName}/
├── {softwareName}_interface.h        # 软件级接口聚合文件
│                                     # 包含所有连接入口头文件
│
├── {connectionId1}/                  # 连接1目录
│   ├── connection_context.h/.cpp     # 连接上下文
│   ├── xxx_dispatcher.h/.cpp         # 调度器（multiprotocal/dds）
│   ├── sub1_raw.h/.cpp               # 子协议1 Raw
│   ├── sub1_struct.h/.cpp            # 子协议1 Domain
│   ├── sub1_parser.h/.cpp            # 子协议1 Facade
│   └── protocol_common.h             # 运行时头文件（按需复制）
│
└── {connectionId2}/                  # 连接2目录
    ├── connection_context.h/.cpp
    ├── xxx_dispatcher.h/.cpp
    ├── sub2_raw.h/.cpp
    ├── sub2_struct.h/.cpp
    ├── sub2_parser.h/.cpp
    └── protocol_common.h
```

**关键特性**:
- **运行时就近**: 运行时头文件按需复制到各连接目录，减少跨目录依赖
- **层级清晰**: 软件 → 连接 → 调度 → 协议的目录结构清晰可见
- **接口聚合**: `{softwareName}_interface.h` 提供统一入口，包含所有连接入口头文件
- **并置产物**: 调度器与子协议产物在同一连接目录内便于协作与排查

## 参考文档

- [docs/json spec.md](docs/json%20spec.md) - JSON 配置格式完整规范
- [src/AGENTS.md](src/AGENTS.md) - AI 行为指南
- [src/GLOSSARY.md](src/GLOSSARY.md) - 术语表
- [CLAUDE.md](CLAUDE.md) - AI 上下文文档
- [tests/test_runner/README.md](tests/test_runner/README.md) - 测试套件说明
- [tests/configs/README.md](tests/configs/README.md) - 配置文件说明

## 许可证

MIT License

---

**版本**: 2.3 (新增软件/连接/调度层输出)
**最后更新**: 2026-02-02
