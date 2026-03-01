/**
 * Domain Type Mapping
 *
 * 职责：C++ 类型映射（byteLength/precision → C++ 类型）
 *
 * 约束（来自 AGENTS.md）：
 * - 负责类型映射
 * - 禁止生成控制流代码
 */

import {
    toStructDomainTypeName,
    toStructRawTypeName
} from './domain_naming.js';

/**
 * 将 byteLength 映射为 C++ 无符号整数类型
 *
 * @param {number} byteLength - 字节长度 (1, 2, 4, 8)
 * @param {boolean} isSigned - 是否为有符号整数（默认 false）
 * @returns {string} C++ 类型名称
 */
function byteLengthToCppType(byteLength, isSigned = false) {
    const typeMap = {
        1: 'uint8_t',
        2: 'uint16_t',
        4: 'uint32_t',
        8: 'uint64_t'
    };

    const cppType = typeMap[byteLength];
    if (!cppType) {
        return isSigned ? 'int64_t' : 'uint64_t';
    }

    if (isSigned) {
        return cppType.replace('uint', 'int');
    }
    return cppType;
}

/**
 * 将 precision 映射为 C++ 浮点类型
 *
 * @param {string} precision - 精度 ('float' 或 'double')
 * @returns {string} C++ 类型名称
 */
function precisionToCppType(precision) {
    const typeMap = {
        'float': 'float',
        'double': 'double'
    };

    return typeMap[precision] || 'float';
}

/**
 * 将数值格式化为正确的 C++ 浮点数字面量
 *
 * 避免整数字面量（如 0）赋值给 float/double 时的隐式类型转换，
 * 并为 float 类型追加 'f' 后缀以区分 double 字面量。
 *
 * @param {number} value - 数值
 * @param {string} precision - 精度 ('float' 或 'double')
 * @returns {string} C++ 浮点数字面量（如 "0.0f"、"3.14"）
 */
function formatFloatLiteral(value, precision) {
    let str = String(value);
    // 如果不包含小数点（整数形式），追加 .0
    if (!str.includes('.')) {
        str += '.0';
    }
    // float 类型追加 f 后缀
    if (precision === 'float') {
        str += 'f';
    }
    return str;
}

/**
 * Encode 字段值类型映射（基于 baseType）
 *
 * @param {number} byteLength - 字节长度 (1, 2, 4, 8)
 * @param {string} baseType - 基础类型 ('SignedInt' 或 'UnsignedInt')
 * @returns {string} C++ 类型名称
 */
function encodeValueType(byteLength, baseType) {
    return byteLengthToCppType(byteLength, baseType === 'SignedInt');
}

/**
 * 将 Domain 字段 ViewModel 映射为 C++ 类型（支持 Array 递归）
 *
 * @param {Object} field - Domain 字段 ViewModel
 * @param {string} protocolName - 协议名称
 * @returns {string} C++ 类型名称
 */
function domainFieldToCppType(field, protocolName) {
    if (!field || !field.fieldType) {
        return 'uint8_t';
    }

    switch (field.fieldType) {
        case 'UnsignedInt':
        case 'Timestamp':
            // 启用 lsb 时：Domain 语义值为 double（Raw 仍是整数）
            if (field.fieldType === 'UnsignedInt' && field.hasLsb) {
                return 'double';
            }
            return byteLengthToCppType(field.byteLength);

        case 'Checksum':
            return byteLengthToCppType(field.byteLength);

        case 'SignedInt':
            // 启用 lsb 时：Domain 语义值为 double（Raw 仍是整数）
            if (field.hasLsb) {
                return 'double';
            }
            return byteLengthToCppType(field.byteLength, true);

        case 'MessageId':
            return field.baseType === 'SignedInt'
                ? byteLengthToCppType(field.byteLength, true)
                : byteLengthToCppType(field.byteLength);

        case 'Float':
            return precisionToCppType(field.precision);

        case 'String':
        case 'Bcd':
            return 'std::string';

        case 'Encode':
        case 'Bitfield':
        case 'Struct':
            return toStructDomainTypeName(protocolName, field.fieldName);

        case 'Array':
            if (field.element) {
                return `std::vector<${domainFieldToCppType(field.element, protocolName)}>`;
            }
            return 'std::vector<uint8_t>';

        case 'Command':
            return byteLengthToCppType(field.byteLength, !!field.isSigned);

        default:
            return 'uint8_t';
    }
}

/**
 * 将 Domain 字段 ViewModel 映射为 Raw 层 C++ 类型（用于包装转换）
 *
 * @param {Object} field - Domain 字段 ViewModel
 * @param {string} protocolName - 协议名称
 * @returns {string} Raw 层 C++ 类型名称
 */
function domainFieldToRawCppType(field, protocolName) {
    if (!field || !field.fieldType) {
        return 'uint8_t';
    }

    switch (field.fieldType) {
        case 'UnsignedInt':
        case 'Bitfield':
        case 'Timestamp':
            return byteLengthToCppType(field.byteLength);

        case 'Checksum':
            return byteLengthToCppType(field.byteLength);

        case 'SignedInt':
            return byteLengthToCppType(field.byteLength, true);

        case 'MessageId':
            return field.baseType === 'SignedInt'
                ? byteLengthToCppType(field.byteLength, true)
                : byteLengthToCppType(field.byteLength);

        case 'Float':
            return precisionToCppType(field.precision);

        case 'String':
        case 'Bcd':
            return 'std::string';

        case 'Encode':
            return byteLengthToCppType(field.byteLength, !!field.isSigned);

        case 'Struct':
            return toStructRawTypeName(protocolName, field.fieldName);

        case 'Array':
            if (field.element) {
                return `std::vector<${domainFieldToRawCppType(field.element, protocolName)}>`;
            }
            return 'std::vector<uint8_t>';

        case 'Command':
            return byteLengthToCppType(field.byteLength, !!field.isSigned);

        default:
            return 'uint8_t';
    }
}

/**
 * 注册 Domain Type Mapping Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 */
function registerDomainTypeMappingFilters(env) {
    env.addFilter('byteLengthToCppType', byteLengthToCppType);
    env.addFilter('precisionToCppType', precisionToCppType);
    env.addFilter('formatFloatLiteral', formatFloatLiteral);
    env.addFilter('encodeValueType', encodeValueType);
    env.addFilter('domainFieldToCppType', domainFieldToCppType);
    env.addFilter('domainFieldToRawCppType', domainFieldToRawCppType);
}

export {
    byteLengthToCppType,
    precisionToCppType,
    formatFloatLiteral,
    encodeValueType,
    domainFieldToCppType,
    domainFieldToRawCppType,
    registerDomainTypeMappingFilters
};
