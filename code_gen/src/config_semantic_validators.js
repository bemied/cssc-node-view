/**
 * Config Semantic Validators
 *
 * 职责：所有语义校验函数
 *
 * 约束（来自 AGENTS.md）：
 * - 语言无关
 * - 不包含目标语言特定逻辑
 *
 * 文件大小说明：
 * 本文件略超 300 行阈值，原因如下：
 * 1. 语义校验逻辑高度内聚，包含相互关联的校验函数
 * 2. 这些函数共享 throwSemanticError 和递归调度逻辑
 * 3. 进一步拆分会增加模块间耦合，降低可维护性
 * 4. 所有校验函数遵循相同的签名模式 (field, fieldPath, scopeFields)
 * 如需进一步拆分，可考虑将复杂类型校验（Bitfield/Encode/Array/Checksum）
 * 独立为 config_field_validators.js，但目前判断收益不大。
 */

import {
    isNonEmptyString,
    shouldRequireFieldName,
    buildFieldMap,
    findFieldIndexInScope,
    resolveFieldPathInScope,
    resolveCountFieldPath,
    isCountFieldTypeAllowed,
    getFixedByteLength
} from './config_semantic_helpers.js';

// ============================================================================
// 错误处理
// ============================================================================

/**
 * 抛出语义校验错误
 *
 * @param {string} message - 错误信息
 * @param {string} fieldPath - 字段路径
 * @throws {Error} 语义校验错误
 */
function throwSemanticError(message, fieldPath) {
    const pathInfo = fieldPath ? ` 路径: ${fieldPath}` : '';
    throw new Error(`[Config Parser] 语义校验失败: ${message}${pathInfo}`);
}

// ============================================================================
// 基础校验函数
// ============================================================================

/**
 * 校验字段名
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validateFieldName(field, fieldPath) {
    if (!isNonEmptyString(field.fieldName)) {
        if (field.fieldName !== undefined || shouldRequireFieldName(field.type)) {
            throwSemanticError(`字段 fieldName 不能为空 (type=${field.type || 'Unknown'})`, fieldPath);
        }
    }
}

/**
 * 校验值范围
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validateValueRange(field, fieldPath) {
    if (!Array.isArray(field.valueRange)) {
        return;
    }

    const expectsString = field.type === 'Bcd';

    field.valueRange.forEach((range, index) => {
        const rangePath = `${fieldPath}.valueRange[${index}]`;
        if (expectsString) {
            if (typeof range.min !== 'string' || typeof range.max !== 'string') {
                throwSemanticError('valueRange 的 min/max 必须是字符串', rangePath);
            }
            if (range.min > range.max) {
                throwSemanticError(`valueRange 的 min (${range.min}) 不能大于 max (${range.max})`, rangePath);
            }
            return;
        }

        if (typeof range.min !== 'number' || typeof range.max !== 'number' ||
            !Number.isFinite(range.min) || !Number.isFinite(range.max)) {
            throwSemanticError('valueRange 的 min/max 必须是有效数字', rangePath);
        }
        if (range.min > range.max) {
            throwSemanticError(`valueRange 的 min (${range.min}) 不能大于 max (${range.max})`, rangePath);
        }
    });
}

/**
 * 校验 Padding/Reserved 的 fillValue
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validatePaddingReservedFillValue(field, fieldPath) {
    if (!field || (field.type !== 'Padding' && field.type !== 'Reserved')) {
        return;
    }

    if (field.fillValue === undefined) {
        return;
    }

    if (typeof field.fillValue !== 'string') {
        throwSemanticError('fillValue 必须是十六进制字符串', `${fieldPath}.fillValue`);
    }

    const normalized = field.fillValue.trim();
    if (!/^[0-9A-Fa-f]{1,2}$/.test(normalized)) {
        throwSemanticError('fillValue 只能为 1~2 位十六进制字符', `${fieldPath}.fillValue`);
    }
}

/**
 * 校验 Float 的 byteLength 与 precision 一致性
 *
 * 规则：
 * - 若 byteLength 未提供：不校验（通常由 preprocessor 补齐）
 * - 若 byteLength 提供：必须是 4 或 8，且与 precision 匹配（float=4, double=8）
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validateFloatByteLength(field, fieldPath) {
    if (!field || field.type !== 'Float') {
        return;
    }
    if (field.byteLength === undefined) {
        return;
    }

    if (!Number.isInteger(field.byteLength) || (field.byteLength !== 4 && field.byteLength !== 8)) {
        throwSemanticError('Float.byteLength 必须为 4 或 8', `${fieldPath}.byteLength`);
    }

    if (field.precision === 'float' && field.byteLength !== 4) {
        throwSemanticError(`Float.byteLength (${field.byteLength}) 与 precision (float) 不一致`, fieldPath);
    }
    if (field.precision === 'double' && field.byteLength !== 8) {
        throwSemanticError(`Float.byteLength (${field.byteLength}) 与 precision (double) 不一致`, fieldPath);
    }
}

/**
 * 校验 Timestamp 的 unit
 *
 * 说明：
 * - Schema 层已对 Timestamp.unit 做枚举约束
 * - 这里作为语义校验补充，提供更明确的错误信息，并作为“转换函数可用性”的前置保障
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validateTimestampUnit(field, fieldPath) {
    if (!field || field.type !== 'Timestamp') {
        return;
    }

    const supportedUnits = new Set([
        'seconds',
        'milliseconds',
        'microseconds',
        'nanoseconds',
        'day-milliseconds',
        'day-0.1milliseconds'
    ]);

    if (!isNonEmptyString(field.unit)) {
        throwSemanticError('Timestamp.unit 必须是非空字符串', `${fieldPath}.unit`);
    }

    if (!supportedUnits.has(field.unit)) {
        const supportedList = Array.from(supportedUnits).join(', ');
        throwSemanticError(`Timestamp.unit 不支持: ${field.unit}，支持单位: ${supportedList}`, `${fieldPath}.unit`);
    }
}

/**
 * 校验缩放因子字段（LSB）
 *
 * 说明：
 * - lsb 仅对 SignedInt/UnsignedInt 生效，其它类型即使出现也应被 preprocessor 静默清理
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validateLsbAndNoScale(field, fieldPath) {
    if (!field || typeof field !== 'object') {
        return;
    }

    if (field.type !== 'SignedInt' && field.type !== 'UnsignedInt') {
        return;
    }

    if (field.lsb === undefined) {
        return;
    }

    if (typeof field.lsb !== 'number' || !Number.isFinite(field.lsb)) {
        throwSemanticError('lsb 必须是有效数字', `${fieldPath}.lsb`);
    }

    if (field.lsb <= 0) {
        throwSemanticError(`lsb 必须大于 0，当前为 ${field.lsb}`, `${fieldPath}.lsb`);
    }
}

/**
 * 校验 validWhen 条件
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 * @param {Array} rootFields - 顶层字段列表（validWhen 引用始终从顶层解析）
 */
function validateValidWhen(field, fieldPath, rootFields) {
    if (field.validWhen === undefined) {
        return;
    }

    const refField = field.validWhen.field;
    if (!isNonEmptyString(refField)) {
        throwSemanticError('validWhen.field 必须是非空字符串', fieldPath);
    }

    const pathSegments = refField.split('.');
    if (!resolveFieldPathInScope(rootFields, pathSegments)) {
        throwSemanticError(`validWhen.field 引用不存在: ${refField}`, fieldPath);
    }
}

// ============================================================================
// 复杂类型校验
// ============================================================================

/**
 * 校验 Bitfield 子字段
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validateBitfieldSubFields(field, fieldPath) {
    if (field.type !== 'Bitfield' || !Array.isArray(field.subFields)) {
        return;
    }

    const totalBits = field.byteLength * 8;

    field.subFields.forEach((subField, index) => {
        const subFieldPath = `${fieldPath}.subFields[${index}]`;
        if (!Number.isInteger(subField.startBit) || !Number.isInteger(subField.endBit)) {
            throwSemanticError('Bitfield 子字段的 startBit/endBit 必须为整数', subFieldPath);
        }
        if (subField.startBit > subField.endBit) {
            throwSemanticError(`startBit (${subField.startBit}) 不能大于 endBit (${subField.endBit})`, subFieldPath);
        }
        if (subField.endBit >= totalBits) {
            throwSemanticError(`endBit (${subField.endBit}) 超出最大位 ${totalBits - 1}`, subFieldPath);
        }
    });
}

/**
 * 校验 Encode 映射
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 */
function validateEncodeMaps(field, fieldPath) {
    if (field.type !== 'Encode' || !Array.isArray(field.maps)) {
        return;
    }

    const seenValues = new Set();
    field.maps.forEach((mapEntry, index) => {
        const mapPath = `${fieldPath}.maps[${index}]`;
        if (seenValues.has(mapEntry.value)) {
            throwSemanticError(`maps.value 重复: ${mapEntry.value}`, mapPath);
        }
        seenValues.add(mapEntry.value);
    });
}

/**
 * 校验 Checksum 范围引用
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 * @param {Array} scopeFields - 作用域内的字段
 */
function validateChecksumRangeRefs(field, fieldPath, scopeFields) {
    if (!field || field.type !== 'Checksum') {
        return;
    }

    const fieldMap = buildFieldMap(scopeFields);
    const references = [
        { key: 'rangeStartRef', value: field.rangeStartRef },
        { key: 'rangeEndRef', value: field.rangeEndRef }
    ];

    references.forEach(ref => {
        if (ref.value === undefined || ref.value === null || ref.value === '') {
            return;
        }
        if (!isNonEmptyString(ref.value)) {
            throwSemanticError(`${ref.key} 必须是非空字符串`, fieldPath);
        }
        if (ref.value.includes('.')) {
            throwSemanticError(`${ref.key} 仅支持顶层字段名: ${ref.value}`, fieldPath);
        }
        if (!fieldMap.has(ref.value)) {
            throwSemanticError(`${ref.key} 引用不存在: ${ref.value}`, fieldPath);
        }
    });
}

/**
 * 校验 Array 字段
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 * @param {Array} scopeFields - 作用域内的字段
 * @param {number} fieldIndex - 字段在数组中的索引
 */
function validateArrayField(field, fieldPath, scopeFields, fieldIndex) {
    if (field.type !== 'Array') {
        return;
    }

    if (field.countFromField !== undefined) {
        if (!isNonEmptyString(field.countFromField)) {
            throwSemanticError('countFromField 必须是非空字符串', fieldPath);
        }

        const pathSegments = field.countFromField.split('.');
        const headFieldName = pathSegments[0];
        const headIndex = findFieldIndexInScope(scopeFields, headFieldName);
        if (headIndex < 0) {
            throwSemanticError(`countFromField 引用不存在: ${field.countFromField}`, fieldPath);
        }
        if (typeof fieldIndex === 'number' && headIndex >= fieldIndex) {
            throwSemanticError(`countFromField 必须引用当前字段之前的字段: ${field.countFromField}`, fieldPath);
        }

        const resolved = resolveCountFieldPath(scopeFields, pathSegments);
        if (!resolved || !resolved.field) {
            throwSemanticError(`countFromField 引用路径无效: ${field.countFromField}`, fieldPath);
        }
        if (!isCountFieldTypeAllowed(resolved.field)) {
            throwSemanticError(`countFromField 引用字段类型必须为整数类: ${field.countFromField}`, fieldPath);
        }
    }

    if (field.bytesInTrailer !== undefined) {
        const elementSize = getFixedByteLength(field.element);
        if (!Number.isInteger(elementSize) || elementSize <= 0) {
            throwSemanticError('bytesInTrailer 模式要求数组元素为固定字节长度', fieldPath);
        }
    }
}

// ============================================================================
// Protocol-level semantic rules
// ============================================================================

/**
 * 收集全协议范围内所有 MessageId 的出现位置（递归）
 *
 * 递归规则：
 * - Struct.fields
 * - Array.element
 * - Command.cases[*]
 *
 * @param {Array} fields - 字段数组
 * @param {string} path - 当前路径（用于错误信息）
 * @param {Array<{path: string, fieldName: string|null}>} out - 收集结果
 */
function collectMessageIdInField(field, fieldPath, out) {
    if (!field || typeof field !== 'object') {
        return;
    }

    const name = isNonEmptyString(field.fieldName) ? field.fieldName : null;
    const currentPath = name ? `${fieldPath}(${name})` : fieldPath;

    if (field.type === 'MessageId') {
        out.push({ path: currentPath, fieldName: name });
        return;
    }

    if (field.type === 'Struct' && Array.isArray(field.fields)) {
        collectMessageIdOccurrences(field.fields, `${currentPath}.fields`, out);
        return;
    }

    if (field.type === 'Array' && field.element && typeof field.element === 'object') {
        const elementPath = `${currentPath}.element`;
        collectMessageIdInField(field.element, elementPath, out);
        return;
    }

    if (field.type === 'Command' && field.cases && typeof field.cases === 'object') {
        Object.entries(field.cases).forEach(([caseKey, caseField]) => {
            if (!caseField || typeof caseField !== 'object') {
                return;
            }
            const casePath = `${currentPath}.cases[${caseKey}]`;
            collectMessageIdInField(caseField, casePath, out);
        });
    }
}

function collectMessageIdOccurrences(fields, path, out) {
    if (!Array.isArray(fields)) {
        return;
    }

    fields.forEach((field, index) => {
        if (!field || typeof field !== 'object') {
            return;
        }

        const basePath = `${path}[${index}]`;
        collectMessageIdInField(field, basePath, out);
    });
}

/**
 * 协议级规则：一个协议只能有一个报文标识（全协议递归唯一）
 *
 * @param {Object} domainModel - Domain Model
 */
function validateProtocolMessageIdUniqueness(domainModel, basePath = 'fields') {
    if (!domainModel || !Array.isArray(domainModel.fields)) {
        return;
    }

    const occurrences = [];
    collectMessageIdOccurrences(domainModel.fields, basePath, occurrences);

    if (occurrences.length <= 1) {
        return;
    }

    const locations = occurrences.map(o => o.path).join(', ');
    throwSemanticError(
        `一个协议只能有一个报文标识（全协议递归唯一），当前找到 ${occurrences.length} 个: ${locations}`,
        basePath
    );
}

// ============================================================================
// Software-level semantic rules
// ============================================================================

function isSoftwareConfig(domainModel) {
    return domainModel && Array.isArray(domainModel.connections);
}

function parseMessageIdKey(key, fieldPath) {
    if (!isNonEmptyString(key)) {
        throwSemanticError('MessageID key 必须为非空字符串', fieldPath);
    }
    const normalized = key.trim();
    let value;
    if (normalized.startsWith('0x') || normalized.startsWith('0X')) {
        value = parseInt(normalized, 16);
    } else {
        value = parseInt(normalized, 10);
    }
    if (!Number.isFinite(value)) {
        throwSemanticError(`MessageID key 无法解析为数字: ${key}`, fieldPath);
    }
    return value;
}

function findMessageIdFieldInProtocol(protocol, dispatchField, basePath) {
    if (!protocol || !Array.isArray(protocol.fields)) {
        throwSemanticError('协议字段列表无效', basePath);
    }

    let offset = 0;
    for (let i = 0; i < protocol.fields.length; i += 1) {
        const field = protocol.fields[i];
        const fieldPath = `${basePath}.fields[${i}]`;
        if (!field || typeof field !== 'object') {
            continue;
        }

        const isMessageId = field.type === 'MessageId' ||
            (isNonEmptyString(dispatchField) && field.fieldName === dispatchField);

        if (isMessageId) {
            return { field, offset, fieldPath };
        }

        const size = getFixedByteLength(field);
        if (!Number.isInteger(size)) {
            throwSemanticError('MessageID 偏移无法确定（存在可变长度字段）', fieldPath);
        }
        offset += size;
    }

    throwSemanticError('未找到 MessageID 字段', basePath);
}

function extractMessageIdValue(field) {
    if (!field || typeof field !== 'object') {
        return undefined;
    }
    if (field.type === 'MessageId') {
        return field.messageIdValue;
    }
    return field.defaultValue;
}

function validateDispatchForConnection(connection, connectionPath) {
    const dispatch = connection.dispatch;
    const messages = connection.messages || {};

    if (!dispatch || typeof dispatch !== 'object') {
        throwSemanticError('dispatch 必须为对象', `${connectionPath}.dispatch`);
    }

    const mode = dispatch.mode;
    if (!['singleprotocal', 'multiprotocal', 'dds'].includes(mode)) {
        throwSemanticError(`dispatch.mode 不支持: ${mode}`, `${connectionPath}.dispatch.mode`);
    }

    const messageKeys = Object.keys(messages || {});
    if (messageKeys.length === 0) {
        throwSemanticError('messages 必须包含至少一个协议配置', `${connectionPath}.messages`);
    }

    if (mode === 'singleprotocal') {
        if (messageKeys.length !== 1 || messageKeys[0] !== '0') {
            throwSemanticError('singleprotocal 模式下 messages 只能包含 key="0"', `${connectionPath}.messages`);
        }
        return;
    }

    if (mode === 'dds') {
        const seen = new Set();
        messageKeys.forEach((key) => {
            const trimmed = key.trim();
            if (!trimmed) {
                throwSemanticError('DDS Topic 不能为空', `${connectionPath}.messages`);
            }
            if (seen.has(trimmed)) {
                throwSemanticError(`DDS Topic 重复: ${trimmed}`, `${connectionPath}.messages`);
            }
            seen.add(trimmed);
        });
        return;
    }

    // multiprotocal
    const idValues = new Map();
    messageKeys.forEach((key) => {
        const numVal = parseMessageIdKey(key, `${connectionPath}.messages`);
        const normalized = String(numVal);
        if (idValues.has(normalized)) {
            throwSemanticError(`MessageID 数值重复: ${normalized}`, `${connectionPath}.messages`);
        }
        idValues.set(normalized, key);
    });

    messageKeys.forEach((key) => {
        const protocol = messages[key];
        const protocolPath = `${connectionPath}.messages[${key}]`;
        const { field, offset } = findMessageIdFieldInProtocol(protocol, dispatch.field, protocolPath);

        const fieldType = field.type === 'MessageId' ? field.baseType : field.type;
        if (fieldType !== dispatch.type) {
            throwSemanticError('MessageID 字段类型与 dispatch.type 不一致', `${protocolPath}.fields`);
        }

        if (Number.isInteger(field.byteLength) && field.byteLength !== dispatch.size) {
            throwSemanticError('MessageID 字段长度与 dispatch.size 不一致', `${protocolPath}.fields`);
        }

        if (offset !== dispatch.offset) {
            throwSemanticError('MessageID 字段位置与 dispatch.offset 不一致', `${protocolPath}.fields`);
        }

        const fieldValue = extractMessageIdValue(field);
        if (fieldValue === undefined || fieldValue === null) {
            throwSemanticError('MessageID 字段缺少 messageIdValue/defaultValue', `${protocolPath}.fields`);
        }
        const keyValue = parseMessageIdKey(key, `${connectionPath}.messages`);
        if (Number(fieldValue) !== Number(keyValue)) {
            throwSemanticError(`MessageID key 与字段值不匹配: ${key}`, `${protocolPath}.fields`);
        }
    });
}

function validateSoftwareConfig(domainModel) {
    if (!Array.isArray(domainModel.connections)) {
        return;
    }

    domainModel.connections.forEach((conn, index) => {
        const connectionPath = `connections[${index}]`;
        validateDispatchForConnection(conn, connectionPath);

        if (conn && conn.messages && typeof conn.messages === 'object') {
            Object.entries(conn.messages).forEach(([key, protocol]) => {
                if (!protocol || !Array.isArray(protocol.fields)) {
                    return;
                }
                const protocolPath = `${connectionPath}.messages[${key}]`;
                validateFields(protocol.fields, `${protocolPath}.fields`, protocol.fields);
                validateProtocolMessageIdUniqueness(protocol, `${protocolPath}.fields`);
            });
        }
    });
}

// ============================================================================
// 递归校验
// ============================================================================

/**
 * 校验单个字段
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径
 * @param {Array} scopeFields - 作用域内的字段（用于 countFromField 等当前作用域引用）
 * @param {number} fieldIndex - 字段在数组中的索引
 * @param {Array} rootFields - 顶层字段列表（用于 validWhen 引用，始终从顶层解析）
 */
function validateField(field, fieldPath, scopeFields, fieldIndex, rootFields) {
    validateFieldName(field, fieldPath);
    validateValidWhen(field, fieldPath, rootFields);
    validateValueRange(field, fieldPath);
    validatePaddingReservedFillValue(field, fieldPath);
    validateLsbAndNoScale(field, fieldPath);
    validateFloatByteLength(field, fieldPath);
    validateTimestampUnit(field, fieldPath);
    validateBitfieldSubFields(field, fieldPath);
    validateEncodeMaps(field, fieldPath);
    validateArrayField(field, fieldPath, scopeFields, fieldIndex);
    validateChecksumRangeRefs(field, fieldPath, scopeFields);

    if (field.type === 'Struct' && Array.isArray(field.fields)) {
        validateFields(field.fields, `${fieldPath}.fields`, rootFields);
    }

    if (field.type === 'Array' && field.element) {
        validateField(field.element, `${fieldPath}.element`, scopeFields, undefined, rootFields);
    }

    if (field.type === 'Command' && field.cases) {
        const caseEntries = Object.entries(field.cases);
        caseEntries.forEach(([caseKey, caseField]) => {
            validateField(caseField, `${fieldPath}.cases[${caseKey}]`, scopeFields, undefined, rootFields);
        });
    }
}

/**
 * 校验字段列表
 *
 * @param {Array} fields - 字段数组
 * @param {string} scopePath - 作用域路径
 * @param {Array} rootFields - 顶层字段列表（用于 validWhen 引用）
 */
function validateFields(fields, scopePath, rootFields) {
    if (!Array.isArray(fields)) {
        return;
    }

    fields.forEach((field, index) => {
        const fieldPath = `${scopePath}[${index}]`;
        validateField(field, fieldPath, fields, index, rootFields);
    });
}

/**
 * 语义校验主入口
 *
 * @param {Object} domainModel - Domain Model
 */
function validateSemanticRules(domainModel) {
    if (!domainModel || typeof domainModel !== 'object') {
        return;
    }

    if (isSoftwareConfig(domainModel)) {
        validateSoftwareConfig(domainModel);
        return;
    }

    if (!Array.isArray(domainModel.fields)) {
        return;
    }

    const rootFields = domainModel.fields;
    validateFields(rootFields, 'fields', rootFields);
    validateProtocolMessageIdUniqueness(domainModel);
}

// ============================================================================
// 导出
// ============================================================================

export {
    validateSemanticRules,
    // 导出单个校验函数供测试使用
    validateFieldName,
    validateValueRange,
    validateValidWhen,
    validateLsbAndNoScale,
    validateTimestampUnit,
    validateBitfieldSubFields,
    validateEncodeMaps,
    validateArrayField,
    validateChecksumRangeRefs,
    // 导出协议级规则供测试使用
    validateProtocolMessageIdUniqueness
};
