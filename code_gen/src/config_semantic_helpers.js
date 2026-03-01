/**
 * Config Semantic Helpers
 *
 * 职责：辅助函数 + 路径解析（纯函数，无副作用）
 *
 * 约束（来自 AGENTS.md）：
 * - 语言无关
 * - 纯辅助函数，不抛出错误
 */

// ============================================================================
// 基础辅助函数
// ============================================================================

const OPTIONAL_FIELD_NAME_TYPES = new Set(['Padding', 'Reserved']);

/**
 * 检查是否为非空字符串
 *
 * @param {*} value - 待检查的值
 * @returns {boolean} 是否为非空字符串
 */
function isNonEmptyString(value) {
    return typeof value === 'string' && value.trim() !== '';
}

/**
 * 判断字段类型是否需要 fieldName
 *
 * @param {string} fieldType - 字段类型
 * @returns {boolean} 是否需要 fieldName
 */
function shouldRequireFieldName(fieldType) {
    return !OPTIONAL_FIELD_NAME_TYPES.has(fieldType);
}

/**
 * 构建字段名到字段的映射
 *
 * @param {Array} fields - 字段数组
 * @returns {Map} 字段名映射
 */
function buildFieldMap(fields) {
    const fieldMap = new Map();
    if (!Array.isArray(fields)) {
        return fieldMap;
    }

    for (const field of fields) {
        if (isNonEmptyString(field.fieldName)) {
            fieldMap.set(field.fieldName, field);
        }
    }

    return fieldMap;
}

/**
 * 在作用域内查找字段索引
 *
 * @param {Array} fields - 字段数组
 * @param {string} fieldName - 字段名
 * @returns {number} 字段索引，不存在返回 -1
 */
function findFieldIndexInScope(fields, fieldName) {
    if (!Array.isArray(fields)) {
        return -1;
    }
    for (let i = 0; i < fields.length; i += 1) {
        if (fields[i] && fields[i].fieldName === fieldName) {
            return i;
        }
    }
    return -1;
}

// ============================================================================
// 路径解析函数
// ============================================================================

/**
 * 解析嵌套字段路径
 *
 * @param {Object} field - 字段定义
 * @param {Array} pathSegments - 路径片段
 * @returns {boolean} 路径是否有效
 */
function resolveNestedFieldPath(field, pathSegments) {
    if (pathSegments.length === 0) {
        return true;
    }

    if (field.type === 'Bitfield') {
        if (pathSegments.length !== 1) {
            return false;
        }
        const [subFieldName] = pathSegments;
        return Array.isArray(field.subFields) &&
            field.subFields.some(subField => subField.name === subFieldName);
    }

    if (field.type === 'Struct') {
        return resolveFieldPathInScope(field.fields, pathSegments);
    }

    if (field.type === 'Array') {
        if (field.element && field.element.type === 'Struct') {
            return resolveFieldPathInScope(field.element.fields, pathSegments);
        }
        return false;
    }

    if (field.type === 'Command') {
        const caseFields = field.cases ? Object.values(field.cases) : [];
        return resolveFieldPathInScope(caseFields, pathSegments);
    }

    return false;
}

/**
 * 在作用域内解析字段路径
 *
 * @param {Array} fields - 字段数组
 * @param {Array} pathSegments - 路径片段
 * @returns {boolean} 路径是否有效
 */
function resolveFieldPathInScope(fields, pathSegments) {
    if (!Array.isArray(fields) || pathSegments.length === 0) {
        return false;
    }

    const fieldMap = buildFieldMap(fields);
    const [head, ...tail] = pathSegments;
    const field = fieldMap.get(head);
    if (!field) {
        return false;
    }

    if (tail.length === 0) {
        return true;
    }

    return resolveNestedFieldPath(field, tail);
}

/**
 * 解析 countFromField 路径
 *
 * @param {Array} fields - 字段数组
 * @param {Array} pathSegments - 路径片段
 * @returns {Object|null} 解析结果 { kind: 'field', field } 或 null
 */
function resolveCountFieldPath(fields, pathSegments) {
    if (!Array.isArray(fields) || pathSegments.length === 0) {
        return null;
    }

    const fieldMap = buildFieldMap(fields);
    const [head, ...tail] = pathSegments;
    const field = fieldMap.get(head);
    if (!field) {
        return null;
    }

    if (tail.length === 0) {
        return { kind: 'field', field };
    }

    if (field.type === 'Struct') {
        return resolveCountFieldPath(field.fields, tail);
    }

    if (field.type === 'Bitfield') {
        // countFromField 不允许引用 Bitfield 子字段（Raw 层无法直接解析子字段）
        return null;
    }

    // Command/Array 等复杂类型不允许作为 countFromField 路径
    return null;
}

/**
 * 检查字段类型是否允许作为 countFromField 引用
 *
 * @param {Object} field - 字段定义
 * @returns {boolean} 是否允许
 */
function isCountFieldTypeAllowed(field) {
    if (!field || !field.type) {
        return false;
    }
    return ['UnsignedInt', 'SignedInt', 'MessageId', 'Bitfield', 'Encode'].includes(field.type);
}

/**
 * 计算字段的固定字节长度
 *
 * @param {Object} field - 字段定义
 * @returns {number|null} 固定字节长度，无法确定返回 null
 */
function getFixedByteLength(field) {
    if (!field || !field.type) {
        return null;
    }

    switch (field.type) {
        case 'UnsignedInt':
        case 'SignedInt':
        case 'MessageId':
        case 'Bitfield':
        case 'Encode':
        case 'Timestamp':
        case 'Bcd':
            return Number.isInteger(field.byteLength) ? field.byteLength : null;

        case 'Float':
            if (field.precision === 'double') return 8;
            if (field.precision === 'float') return 4;
            return null;

        case 'String':
            if (Number.isInteger(field.length) && field.length > 0) {
                return field.length;
            }
            return null;

        case 'Padding':
        case 'Reserved':
            if (Number.isInteger(field.byteLength) && field.byteLength > 0) {
                return field.byteLength;
            }
            if (Number.isInteger(field.bitLength) && field.bitLength > 0) {
                return Math.ceil(field.bitLength / 8);
            }
            return null;

        case 'Checksum':
            if (Number.isInteger(field.byteLength) && field.byteLength > 0) {
                return field.byteLength;
            }
            return null;

        case 'Struct': {
            if (!Array.isArray(field.fields)) {
                return null;
            }
            let total = 0;
            for (const subField of field.fields) {
                const subSize = getFixedByteLength(subField);
                if (!Number.isInteger(subSize)) {
                    return null;
                }
                total += subSize;
            }
            return total;
        }

        case 'Array': {
            if (!Number.isInteger(field.count) || !field.element) {
                return null;
            }
            const elementSize = getFixedByteLength(field.element);
            if (!Number.isInteger(elementSize)) {
                return null;
            }
            return elementSize * field.count;
        }

        default:
            return null;
    }
}

// ============================================================================
// 导出
// ============================================================================

export {
    isNonEmptyString,
    shouldRequireFieldName,
    buildFieldMap,
    findFieldIndexInScope,
    resolveFieldPathInScope,
    resolveNestedFieldPath,
    resolveCountFieldPath,
    isCountFieldTypeAllowed,
    getFixedByteLength
};
