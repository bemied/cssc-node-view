# 软件JSON数据格式规范 v2.0

**版本**: 2.0
**更新日期**: 2026-02-02
**变更**: 简化配置结构，去掉多余的nodeList层

---

## 1. 概述

本规范定义了软件级协议配置的JSON格式。一个软件可能维护多个连接，一个连接中可能有多个协议报文。

### 1.1 层级关系

```
软件(Software)
  └─ 连接(Connection) - 一个TCP连接、一个UDP连接、一个DDS连接等
      └─ 协议(Protocol) - 这个连接上的多个协议报文
```

### 1.2 核心概念

- **软件(Software)**: 顶层容器，包含多个连接
- **连接(Connection)**: 一个通信连接（TCP/UDP/DDS），可以包含单个或多个协议
- **协议(Protocol)**: 具体的报文格式定义
- **分发器(Dispatcher)**: 当一个连接包含多个协议时，需要根据MessageID或Topic进行分发

---

## 2. 数据结构

### 2.1 根对象

```json
{
  "softwareName": "软件名称",
  "description": "软件描述（可选）",
  "version": "1.0（可选）",
  "connections": [
    // 连接列表
  ]
}
```

#### 根对象属性

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| `softwareName` | string | ✅ | 软件名称，用于生成目录和接口文件名 |
| `description` | string | ❌ | 软件描述 |
| `version` | string | ❌ | 软件版本号 |
| `connections` | array | ✅ | 连接列表，至少包含一个连接 |

---

### 2.2 连接对象(Connection)

```json
{
  "id": "tcp-conn-001",
  "name": "TCP通信连接",
  "type": "TCP",
  "description": "设备通信连接（可选）",
  "protocolName": "DeviceProtocol",
  "dispatch": {
    "mode": "multiple",
    "field": "messageId",
    "type": "UnsignedInt",
    "byteOrder": "big",
    "offset": 0,
    "size": 2
  },
  "messages": {
    "1": { /* 协议配置 */ },
    "2": { /* 协议配置 */ }
  }
}
```

#### 连接对象属性

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| `id` | string | ✅ | 连接唯一标识，用于生成目录名（建议使用kebab-case） |
| `name` | string | ❌ | 连接名称，用于注释和文档 |
| `type` | string | ❌ | 连接类型：`"TCP"` / `"UDP"` / `"DDS"` / `"CAN"` 等，用于注释 |
| `description` | string | ❌ | 连接描述 |
| `protocolName` | string | ✅ | 协议名称，用于生成类名（PascalCase） |
| `dispatch` | object | ✅ | 分发配置，定义如何识别和路由协议 |
| `messages` | object | ✅ | 协议映射表，key为分发键，value为协议配置 |

---

### 2.3 分发配置(Dispatch)

分发配置定义了如何从接收到的数据中识别协议类型。

#### 2.3.1 单协议模式(Single Protocol)

当连接上只有一个协议时，使用单协议模式：

```json
{
  "dispatch": {
    "mode": "single"
  },
  "messages": {
    "0": { /* 唯一的协议配置 */ }
  }
}
```

**说明**：
- `mode`: 必须为 `"single"`
- `messages`: 只能包含一个协议，key固定为 `"0"`
- 不需要MessageID提取和分发逻辑

#### 2.3.2 多协议模式(Multi Protocol) - TCP/UDP

当连接上有多个协议时，使用多协议模式，通过MessageID进行分发：

```json
{
  "dispatch": {
    "mode": "multiple",
    "field": "messageId",
    "type": "UnsignedInt",
    "byteOrder": "big",
    "offset": 0,
    "size": 2
  },
  "messages": {
    "1": { /* 协议1配置 */ },
    "2": { /* 协议2配置 */ },
    "0x0A": { /* 协议3配置 */ }
  }
}
```

**分发配置属性**：

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| `mode` | string | ✅ | 必须为 `"multiple"` |
| `field` | string | ✅ | MessageID字段名，用于生成代码中的变量名 |
| `type` | string | ✅ | MessageID字段类型：`"UnsignedInt"` / `"SignedInt"` |
| `byteOrder` | string | ✅ | 字节序：`"big"` / `"little"` |
| `offset` | number | ✅ | MessageID在报文中的起始字节偏移（从0开始） |
| `size` | number | ✅ | MessageID占用的字节数：1, 2, 4, 8 |

**messages映射表**：
- key: MessageID的字符串表示（十进制或十六进制，如 `"1"` 或 `"0x01"`）
- value: 协议配置对象（符合单协议JSON规范）

**校验规则**：
1. 所有子协议的MessageID字段**位置(offset)**和**类型(type)**必须与dispatch配置一致
2. 所有子协议的MessageID**数值(value)**必须唯一，不能重复
3. messages中的key必须与对应协议配置中的MessageID值匹配

#### 2.3.3 DDS模式(DDS)

当使用DDS通信时，通过Topic进行分发：

```json
{
  "dispatch": {
    "mode": "dds",
    "field": "topicName"
  },
  "messages": {
    "Sensor/Camera/Front": { /* 协议1配置 */ },
    "Vehicle/Chassis/Status": { /* 协议2配置 */ }
  }
}
```

**分发配置属性**：

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| `mode` | string | ✅ | 必须为 `"dds"` |
| `field` | string | ✅ | Topic字段名，建议使用 `"topicName"` |

**messages映射表**：
- key: DDS Topic字符串（非空字符串）
- value: 协议配置对象（符合单协议JSON规范）

**说明**：
- DDS场景下，报文内可以没有MessageID字段
- 分发由DDS中间件完成，生成的代码只需要提供Topic到解析器的映射
- 用户需要自行实现DDS订阅和回调

---

### 2.4 协议配置(Protocol)

`messages`中的每个协议配置必须符合单协议JSON规范（参见`docs/json spec.md`）。

**示例**：

```json
{
  "name": "LoginRequest",
  "version": "1.0",
  "description": "登录请求协议",
  "defaultByteOrder": "big",
  "structAlignment": 1,
  "fields": [
    {
      "type": "UnsignedInt",
      "fieldName": "messageId",
      "byteLength": 2,
      "description": "消息ID",
      "defaultValue": 1
    },
    {
      "type": "UnsignedInt",
      "fieldName": "userId",
      "byteLength": 4,
      "description": "用户ID"
    },
    {
      "type": "String",
      "fieldName": "username",
      "length": 32,
      "encoding": "UTF-8",
      "description": "用户名"
    }
  ]
}
```

---

## 3. 完整示例

### 3.1 多连接、多协议示例

```json
{
  "softwareName": "VehicleCommSystem",
  "description": "车载通信系统",
  "version": "1.0",
  "connections": [
    {
      "id": "tcp-device-conn",
      "name": "设备TCP连接",
      "type": "TCP",
      "protocolName": "DeviceProtocol",
      "dispatch": {
        "mode": "multiple",
        "field": "messageId",
        "type": "UnsignedInt",
        "byteOrder": "big",
        "offset": 0,
        "size": 2
      },
      "messages": {
        "1": {
          "name": "LoginRequest",
          "version": "1.0",
          "defaultByteOrder": "big",
          "fields": [
            {
              "type": "UnsignedInt",
              "fieldName": "messageId",
              "byteLength": 2,
              "defaultValue": 1
            },
            {
              "type": "String",
              "fieldName": "username",
              "length": 32
            }
          ]
        },
        "2": {
          "name": "Heartbeat",
          "version": "1.0",
          "defaultByteOrder": "big",
          "fields": [
            {
              "type": "UnsignedInt",
              "fieldName": "messageId",
              "byteLength": 2,
              "defaultValue": 2
            },
            {
              "type": "UnsignedInt",
              "fieldName": "sequence",
              "byteLength": 4
            }
          ]
        }
      }
    },
    {
      "id": "udp-sensor-conn",
      "name": "传感器UDP连接",
      "type": "UDP",
      "protocolName": "SensorData",
      "dispatch": {
        "mode": "single"
      },
      "messages": {
        "0": {
          "name": "SensorReading",
          "version": "1.0",
          "defaultByteOrder": "little",
          "fields": [
            {
              "type": "UnsignedInt",
              "fieldName": "sensorId",
              "byteLength": 2
            },
            {
              "type": "Float",
              "fieldName": "temperature",
              "precision": "float",
              "unit": "°C"
            }
          ]
        }
      }
    },
    {
      "id": "dds-camera-conn",
      "name": "摄像头DDS连接",
      "type": "DDS",
      "protocolName": "CameraData",
      "dispatch": {
        "mode": "dds",
        "field": "topicName"
      },
      "messages": {
        "Sensor/Camera/Front": {
          "name": "FrontCameraFrame",
          "version": "1.0",
          "defaultByteOrder": "little",
          "fields": [
            {
              "type": "UnsignedInt",
              "fieldName": "frameId",
              "byteLength": 4
            },
            {
              "type": "Timestamp",
              "fieldName": "timestamp",
              "byteLength": 8,
              "unit": "nanoseconds"
            }
          ]
        }
      }
    }
  ]
}
```

---

## 4. 生成的目录结构

基于上述配置，生成的目录结构如下：

```
VehicleCommSystem/
├── protocol_parser_framework/
│   ├── protocol_common.h
│   ├── protocol_timestamp.h
│   └── protocol_checksum.h
│
├── tcp-device-conn/                    # 连接1：TCP设备连接
│   ├── deviceprotocol_dispatcher.h     # 多协议分发器
│   ├── deviceprotocol_dispatcher.cpp
│   ├── loginrequest_parser.h           # 子协议1
│   ├── loginrequest_parser.cpp
│   ├── heartbeat_parser.h              # 子协议2
│   └── heartbeat_parser.cpp
│
├── udp-sensor-conn/                    # 连接2：UDP传感器连接
│   ├── sensorreading_parser.h          # 单协议
│   └── sensorreading_parser.cpp
│
├── dds-camera-conn/                    # 连接3：DDS摄像头连接
│   ├── frontcameraframe_parser.h       # DDS协议
│   └── frontcameraframe_parser.cpp
│
└── VehicleCommSystem_interface.h       # 软件级接口头文件
```

---

## 5. 与旧版本的差异

### 5.1 v1.0 结构（已废弃）

```json
{
  "softwareName": "TestSoftware",
  "commNodeList": [
    {
      "id": "comm-node-001",
      "nodeList": [              // ❌ 多余的一层
        {
          "id": "node-001",
          "protocolName": "...",
          "dispatch": { ... },
          "messages": { ... }
        }
      ]
    }
  ]
}
```

### 5.2 v2.0 结构（当前版本）

```json
{
  "softwareName": "TestSoftware",
  "connections": [               // ✅ 重命名为connections
    {
      "id": "tcp-conn-001",      // ✅ 直接包含dispatch和messages
      "protocolName": "...",
      "dispatch": { ... },
      "messages": { ... }
    }
  ]
}
```

### 5.3 主要变更

1. **去掉nodeList层**：从四层简化为三层（Software -> Connection -> Protocol）
2. **重命名字段**：`commNodeList` → `connections`（更清晰的语义）
3. **简化结构**：连接对象直接包含`dispatch`和`messages`

---

## 6. 校验规则

### 6.1 结构校验

- [ ] `softwareName`必须非空
- [ ] `connections`必须是数组且至少包含一个连接
- [ ] 每个连接的`id`必须唯一
- [ ] 每个连接的`protocolName`必须非空

### 6.2 分发配置校验

**单协议模式**：
- [ ] `dispatch.mode`必须为`"single"`
- [ ] `messages`只能包含一个协议，key必须为`"0"`

**多协议模式**：
- [ ] `dispatch.mode`必须为`"multiple"`
- [ ] `dispatch.field/type/byteOrder/offset/size`必须全部存在
- [ ] 所有子协议的MessageID位置和类型必须一致
- [ ] 所有子协议的MessageID数值必须唯一
- [ ] `messages`至少包含两个协议

**DDS模式**：
- [ ] `dispatch.mode`必须为`"dds"`
- [ ] `dispatch.field`必须存在
- [ ] `messages`的key必须是非空字符串（Topic名称）

### 6.3 协议配置校验

- [ ] 每个协议配置必须符合单协议JSON规范（`docs/json spec.md`）
- [ ] 协议名称（`name`字段）必须唯一

---

## 7. 迁移指南

如果您有旧版本（v1.0）的配置文件，请按以下步骤迁移：

1. **重命名根字段**：`commNodeList` → `connections`
2. **提升nodeList内容**：将`nodeList`数组中的对象直接放入`connections`数组
3. **更新连接ID**：建议使用更清晰的命名（如`tcp-device-conn`而不是`comm-node-001`）
4. **验证配置**：使用新的校验规则检查配置文件

**迁移示例**：

```javascript
// 旧版本 v1.0
{
  "commNodeList": [
    {
      "id": "comm-node-001",
      "nodeList": [
        {
          "id": "node-001",
          "protocolName": "DeviceProtocol",
          "dispatch": { ... },
          "messages": { ... }
        }
      ]
    }
  ]
}

// 新版本 v2.0
{
  "connections": [
    {
      "id": "tcp-device-conn",  // 合并了comm-node-001和node-001
      "protocolName": "DeviceProtocol",
      "dispatch": { ... },
      "messages": { ... }
    }
  ]
}
```

---

**文档版本**: 2.0
**最后更新**: 2026-02-02
