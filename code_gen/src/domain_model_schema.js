/**
 * Domain Model Schema
 *
 * 职责：定义 Domain Model 的 JSON Schema 契约
 *
 * 约束（来自 AGENTS.md 4.2）：
 * - 作为单一事实来源（Single Source of Truth）
 * - 禁止包含任何运行时逻辑，只定义数据结构
 * - 需覆盖 docs/json spec.md 中提到的核心字段
 * 
 * 所有的 JSON Schema 的 additionalProperties 都设置为 true，可以包含任何其他属性
 * 用于支持未来的扩展
 */

/**
 * 通用属性：validWhen 条件校验
 * 用于指定字段的有效性依赖于其他字段的值
 * 
 */
const validWhenSchema = {
    type: 'object',
    properties: {
        field: {    
            type: 'string',
            description: '引用字段名，支持 field.subfield 格式引用位域'
        },
        value: {
            type: 'integer',
            description: '期望值，当引用字段等于此值时本字段有效'
        }
    },
    required: ['field', 'value'],
    additionalProperties: true
};

/**
 * 通用属性：valueRange 取值范围
 * 用于数据校验，确保解析出的值在指定范围内
 */
const valueRangeSchema = {
    type: 'array',
    items: {
        type: 'object',
        properties: {
            min: { type: ['number', 'string'] },
            max: { type: ['number', 'string'] }
        },
        required: ['min', 'max'],
        additionalProperties: true
    },
    minItems: 1
};

/**
 * 位域子字段定义
 */
const bitfieldSubFieldSchema = {
    type: 'object',
    properties: {
        name: {
            type: 'string',
            description: '位字段名称，用于 Business 结构体中的字段命名'
        },
        startBit: {
            type: 'integer',
            minimum: 0,
            description: '起始位，从 0 开始计数'
        },
        endBit: {
            type: 'integer',
            minimum: 0,
            description: '结束位，包含此位'
        },
        maps: {
            type: 'array',
            items: {
                type: 'object',
                properties: {
                    value: { type: 'integer' },
                    meaning: { type: 'string' }
                },
                required: ['value', 'meaning'],
                additionalProperties: false
            },
            description: '值映射表，用于将位段数值映射为有意义的字符串'
        },
        unit: {
            type: 'string',
            description: '位段的物理单位'
        }
    },
    required: ['name', 'startBit', 'endBit'],
    additionalProperties: true
};

/**
 * 编码映射定义
 */
const encodeMapsSchema = {
    type: 'array',
    items: {
        type: 'object',
        properties: {
            value: { type: 'integer' },
            meaning: { type: 'string' }
        },
        required: ['value', 'meaning'],
        additionalProperties: true
    },
    minItems: 1
};

/**
 * 校验和参数定义
 */
const checksumParametersSchema = {
    type: 'object',
    properties: {
        byteOrder: { enum: ['big', 'little'] },
        poly: { type: 'integer' },
        init: { type: 'integer' },
        xorOut: { type: 'integer' },
        refIn: { type: 'boolean' },
        refOut: { type: 'boolean' },
        check: { type: 'integer' }
    },
    additionalProperties: true
};

// ============================================================================
// 字段类型定义
// ============================================================================

/**
 * 1. 有符号整数 (SignedInt)
 */
const signedIntSchema = {
    type: 'object',
    properties: {
        type: { const: 'SignedInt' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        byteLength: { enum: [1, 2, 4, 8] },
        validWhen: validWhenSchema,
        defaultValue: { type: 'integer' },
        valueRange: valueRangeSchema,
        unit: { type: 'string' },
        lsb: { type: 'number' }
    },
    required: ['type', 'fieldName', 'byteLength'],
    additionalProperties: true
};

/**
 * 2. 无符号整数 (UnsignedInt)
 */
const unsignedIntSchema = {
    type: 'object',
    properties: {
        type: { const: 'UnsignedInt' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        byteLength: { enum: [1, 2, 4, 8] },
        validWhen: validWhenSchema,
        defaultValue: { type: 'integer' },
        valueRange: valueRangeSchema,
        unit: { type: 'string' },
        lsb: { type: 'number' }
    },
    required: ['type', 'fieldName', 'byteLength'],
    additionalProperties: true
};

/**
 * 3. 报文标识 (MessageId)
 */
const messageIdSchema = {
    type: 'object',
    properties: {
        type: { const: 'MessageId' },
        fieldName: { type: 'string', default: 'MessageId' },
        description: { type: 'string' },
        byteLength: { enum: [1, 2, 4, 8] },
        baseType: { enum: ['UnsignedInt', 'SignedInt'] },
        messageIdValue: { type: 'integer' },
        valueRange: valueRangeSchema
    },
    required: ['type', 'byteLength', 'baseType', 'messageIdValue'],
    additionalProperties: true
};

/**
 * 4. 浮点数 (Float)
 */
const floatSchema = {
    type: 'object',
    properties: {
        type: { const: 'Float' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        precision: { enum: ['float', 'double'] },
        // 物理字节长度（派生属性）：float=4, double=8
        // 说明：由 preprocessor 基于 precision 补齐；如用户显式提供，语义校验会检查与 precision 一致
        byteLength: { enum: [4, 8] },
        validWhen: validWhenSchema,
        defaultValue: { type: 'number' },
        valueRange: valueRangeSchema,
        unit: { type: 'string' }
    },
    required: ['type', 'fieldName', 'precision'],
    additionalProperties: true
};

/**
 * 5. BCD 码 (Bcd)
 */
const bcdSchema = {
    type: 'object',
    properties: {
        type: { const: 'Bcd' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        byteLength: { enum: [1, 2, 4, 8] },
        validWhen: validWhenSchema,
        defaultValue: { type: 'string' },
        valueRange: valueRangeSchema
    },
    required: ['type', 'fieldName', 'byteLength'],
    additionalProperties: true
};

/**
 * 6. 时间戳 (Timestamp)
 */
const timestampSchema = {
    type: 'object',
    properties: {
        type: { const: 'Timestamp' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        byteLength: { enum: [4, 8] },
        unit: {
            enum: ['seconds', 'milliseconds', 'microseconds', 'nanoseconds',
                   'day-milliseconds', 'day-0.1milliseconds']
        }
    },
    required: ['type', 'fieldName', 'byteLength', 'unit'],
    additionalProperties: true
};

/**
 * 7. 字符串 (String)
 */
const stringSchema = {
    type: 'object',
    properties: {
        type: { const: 'String' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        length: { type: 'integer', minimum: 0 },
        encoding: { type: 'string', default: 'ASCII' },
        validWhen: validWhenSchema,
        defaultValue: { type: 'string' }
    },
    required: ['type', 'fieldName', 'length'],
    additionalProperties: true
};

/**
 * 8. 位域 (Bitfield)
 */
const bitfieldSchema = {
    type: 'object',
    properties: {
        type: { const: 'Bitfield' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        byteLength: { type: 'integer', minimum: 1 },
        validWhen: validWhenSchema,
        subFields: {
            type: 'array',
            items: bitfieldSubFieldSchema,
            minItems: 1
        }
    },
    required: ['type', 'fieldName', 'byteLength', 'subFields'],
    additionalProperties: true
};

/**
 * 9. 编码 (Encode)
 */
const encodeSchema = {
    type: 'object',
    properties: {
        type: { const: 'Encode' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        baseType: { enum: ['UnsignedInt', 'SignedInt'] },
        byteLength: { enum: [1, 2, 4, 8] },
        validWhen: validWhenSchema,
        maps: encodeMapsSchema,
        valueRange: valueRangeSchema
    },
    required: ['type', 'fieldName', 'baseType', 'byteLength'],
    additionalProperties: true
};

/**
 * 13. 填充 (Padding)
 */
const paddingSchema = {
    type: 'object',
    properties: {
        type: { const: 'Padding' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        byteLength: { type: 'integer', minimum: 1 },
        bitLength: { type: 'integer', minimum: 1 },
        fillValue: { type: 'string', pattern: '^[0-9A-Fa-f]{1,2}$' }
    },
    required: ['type'],
    oneOf: [
        { required: ['byteLength'] },
        { required: ['bitLength'] }
    ],
    additionalProperties: true
};

/**
 * 13. 保留字 (Reserved)
 */
const reservedSchema = {
    type: 'object',
    properties: {
        type: { const: 'Reserved' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        byteLength: { type: 'integer', minimum: 1 },
        bitLength: { type: 'integer', minimum: 1 },
        fillValue: { type: 'string', pattern: '^[0-9A-Fa-f]{1,2}$' }
    },
    required: ['type'],
    oneOf: [
        { required: ['byteLength'] },
        { required: ['bitLength'] }
    ],
    additionalProperties: true
};

/**
 * 14. 校验位 (Checksum)
 */
const checksumSchema = {
    type: 'object',
    properties: {
        type: { const: 'Checksum' },
        fieldName: { type: 'string' },
        description: { type: 'string' },
        algorithm: { type: 'string' },
        byteLength: { type: 'integer', minimum: 0 },
        rangeStartRef: { type: 'string' },
        rangeEndRef: { type: 'string' },
        parameters: checksumParametersSchema
    },
    required: ['type', 'fieldName', 'algorithm'],
    additionalProperties: true
};

// ============================================================================
// 递归字段定义（用于 Struct, Array, Command）
// ============================================================================

/**
 * 字段定义（递归引用）
 * 使用 $ref 实现递归，引用 $defs/fieldSchema
 */
const fieldSchema = {
    oneOf: [
        signedIntSchema,
        unsignedIntSchema,
        messageIdSchema,
        floatSchema,
        bcdSchema,
        timestampSchema,
        stringSchema,
        bitfieldSchema,
        encodeSchema,
        paddingSchema,
        reservedSchema,
        checksumSchema,
        // Struct - 递归定义
        {
            type: 'object',
            properties: {
                type: { const: 'Struct' },
                fieldName: { type: 'string' },
                description: { type: 'string' },
                validWhen: validWhenSchema,
                fields: {
                    type: 'array',
                    items: { $ref: '#/$defs/fieldSchema' },
                    minItems: 1
                }
            },
            required: ['type', 'fieldName', 'fields'],
            additionalProperties: true
        },
        // Array - 递归定义
        {
            type: 'object',
            properties: {
                type: { const: 'Array' },
                fieldName: { type: 'string' },
                description: { type: 'string' },
                validWhen: validWhenSchema,
                // 长度定义（三选一）
                count: { type: 'integer', minimum: 1 },
                countFromField: { type: 'string' },
                bytesInTrailer: { type: 'integer', minimum: 0 },
                element: { $ref: '#/$defs/fieldSchema' }
            },
            required: ['type', 'fieldName', 'element'],
            oneOf: [
                { required: ['count'] },
                { required: ['countFromField'] },
                { required: ['bytesInTrailer'] }
            ],
            additionalProperties: true
        },
        // Command - 递归定义
        {
            type: 'object',
            properties: {
                type: { const: 'Command' },
                fieldName: { type: 'string' },
                description: { type: 'string' },
                baseType: { enum: ['UnsignedInt', 'SignedInt'] },
                byteLength: { enum: [1, 2, 4, 8] },
                validWhen: validWhenSchema,
                cases: {
                    type: 'object',
                    additionalProperties: { $ref: '#/$defs/fieldSchema' },
                    minProperties: 1
                }
            },
            required: ['type', 'fieldName', 'baseType', 'byteLength', 'cases'],
            additionalProperties: true
        }
    ]
};

// ============================================================================
// 根 Schema 定义
// ============================================================================

/**
 * 协议配置 Schema（单协议）
 */
const protocolSchema = {
    type: 'object',
    properties: {
        name: {
            type: 'string',
            minLength: 1,
            description: '协议名称，用于生成结构体名和文件名'
        },
        description: {
            type: 'string',
            description: '协议的详细说明'
        },
        version: {
            type: 'string',
            default: '1.0',
            description: '协议版本号'
        },
        defaultByteOrder: {
            enum: ['big', 'little'],
            default: 'big',
            description: '默认字节序，big=大端，little=小端'
        },
        structAlignment: {
            enum: [1, 2, 4, 8, 16],
            description: '结构体字节对齐，仅影响内存布局，不影响协议解析'
        },
        direction: {
            enum: ['send', 'receive', 'both'],
            default: 'both',
            description: '协议方向：send=仅发送，receive=仅接收，both=双向（默认）'
        },
        fields: {
            type: 'array',
            items: fieldSchema,
            minItems: 1,
            description: '协议字段定义数组'
        }
    },
    required: ['name', 'defaultByteOrder', 'structAlignment', 'fields'],
    additionalProperties: true
};

/**
 * 软件配置 Schema（软件 -> 连接 -> 分发 -> 协议映射）
 */
const dispatchSchema = {
    type: 'object',
    properties: {
        mode: { enum: ['singleprotocal', 'multiprotocal', 'dds'] },
        field: { type: 'string' },
        type: { enum: ['UnsignedInt', 'SignedInt'] },
        byteOrder: { enum: ['big', 'little'] },
        offset: { type: 'integer', minimum: 0 },
        size: { enum: [1, 2, 4, 8] }
    },
    required: ['mode'],
    additionalProperties: true,
    allOf: [
        {
            if: { properties: { mode: { const: 'multiprotocal' } } },
            then: { required: ['field', 'type', 'byteOrder', 'offset', 'size'] }
        },
        {
            if: { properties: { mode: { const: 'dds' } } },
            then: { required: ['field'] }
        }
    ]
};

const connectionSchema = {
    type: 'object',
    properties: {
        id: { type: 'string', minLength: 1 },
        name: { type: 'string' },
        type: { type: 'string' },
        description: { type: 'string' },
        protocolName: { type: 'string' },
        dispatch: dispatchSchema,
        messages: {
            type: 'object',
            minProperties: 1,
            additionalProperties: protocolSchema
        }
    },
    required: ['id', 'dispatch', 'messages'],
    additionalProperties: true
};

const softwareSchema = {
    type: 'object',
    properties: {
        softwareName: { type: 'string', minLength: 1 },
        description: { type: 'string' },
        version: { type: 'string' },
        connections: {
            type: 'array',
            minItems: 1,
            items: connectionSchema
        }
    },
    required: ['softwareName', 'connections'],
    additionalProperties: true
};

/**
 * Domain Model 根 Schema
 *
 * 支持两种输入：
 * - 单协议配置（protocolSchema）
 * - 软件配置（softwareSchema）
 */
const domainModelSchema = {
    $schema: 'http://json-schema.org/draft-07/schema#',
    $id: 'domainModelSchema',
    title: 'Domain Model Schema',
    description: '代码生成器的 Domain Model JSON Schema 定义',
    oneOf: [
        { $ref: '#/$defs/protocolSchema' },
        { $ref: '#/$defs/softwareSchema' }
    ],
    additionalProperties: true,
    $defs: {
        fieldSchema: fieldSchema,
        protocolSchema: protocolSchema,
        softwareSchema: softwareSchema
    }
};

// ============================================================================
// 导出
// ============================================================================

export {
    domainModelSchema,
    protocolSchema,
    softwareSchema,
    connectionSchema,
    dispatchSchema,
    fieldSchema,
    // 导出各类型 Schema 供单独使用
    signedIntSchema,
    unsignedIntSchema,
    messageIdSchema,
    floatSchema,
    bcdSchema,
    timestampSchema,
    stringSchema,
    bitfieldSchema,
    encodeSchema,
    paddingSchema,
    reservedSchema,
    checksumSchema,
    // 导出通用 Schema
    validWhenSchema,
    valueRangeSchema
};

export default domainModelSchema;
