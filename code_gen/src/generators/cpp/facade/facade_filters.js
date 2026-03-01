/**
 * Facade Filters
 *
 * 职责：为 Nunjucks 模板提供类型映射和命名转换
 *
 * 约束（来自 AGENTS.md）：
 * - 负责类型映射
 * - 负责命名转换
 * - 禁止生成控制流代码
 */

/**
 * 将协议名称转换为 C++ Domain 结构体名称
 *
 * @param {string} protocolName - 协议名称
 * @returns {string} Domain 结构体名称
 */
function toDomainStructName(protocolName) {
    const normalizedProtocolName = protocolName.replace(/[-\s]/g, '_');
    return `${normalizedProtocolName}_Result`;
}

/**
 * 将协议名称转换为 C++ Raw 结构体名称
 *
 * @param {string} protocolName - 协议名称
 * @returns {string} Raw 结构体名称
 */
function toRawStructName(protocolName) {
    const normalizedProtocolName = protocolName.replace(/[-\s]/g, '_');
    return `${normalizedProtocolName}_Raw`;
}

/**
 * 将协议名称转换为函数前缀
 *
 * @param {string} protocolName - 协议名称
 * @returns {string} 函数前缀
 */
function toFunctionPrefix(protocolName) {
    // 转换为 lower_case，并保留原有下划线分隔（不拆分 CamelCase）
    // 例：NewMessage_struct_7 -> newmessage_struct_7
    return protocolName
        .replace(/[-\s]/g, '_')
        .toLowerCase();
}

/**
 * 将抽象字节序映射为 C++ 枚举值
 *
 * @param {string} byteOrder - 字节序
 * @returns {string} C++ 枚举值
 */
function byteOrderToEnum(byteOrder) {
    return byteOrder === 'little' ? 'ByteOrder::Little' : 'ByteOrder::Big';
}

/**
 * 将字段类型转换为模板文件名（PascalCase -> snake_case）
 *
 * @param {string} fieldType - 字段类型 (UnsignedInt, SignedInt, etc.)
 * @returns {string} 模板文件名（不含扩展名）
 */
function fieldTypeToTemplate(fieldType) {
    return fieldType
        .replace(/([a-z])([A-Z])/g, '$1_$2')
        .toLowerCase();
}

/**
 * 计算字段的固定序列化大小（无法确定则返回 null）
 *
 * @param {Object} field - 字段定义
 * @returns {number|null} 固定大小（字节）
 */
function getFixedFieldSize(field) {
    if (!field || !field.type) {
        return null;
    }

    switch (field.type) {
        case 'UnsignedInt':
        case 'SignedInt':
        case 'MessageId':
        case 'Bitfield':
        case 'Encode':
        case 'Bcd':
        case 'Timestamp':
            return Number.isInteger(field.byteLength) ? field.byteLength : null;

        case 'Float':
            return field.precision === 'double' ? 8 : 4;

        case 'String':
            return Number.isInteger(field.length) && field.length > 0 ? field.length : null;

        case 'Padding':
        case 'Reserved':
            if (Number.isInteger(field.byteLength) && field.byteLength > 0) {
                return field.byteLength;
            }
            if (Number.isInteger(field.bitLength) && field.bitLength > 0) {
                return Math.ceil(field.bitLength / 8);
            }
            return null;

        case 'Struct': {
            if (!Array.isArray(field.fields)) {
                return null;
            }
            let total = 0;
            for (const subField of field.fields) {
                const subSize = getFixedFieldSize(subField);
                if (!Number.isInteger(subSize)) {
                    return null;
                }
                total += subSize;
            }
            return total;
        }

        case 'Array': {
            if (!field.element) {
                return null;
            }
            const elementSize = getFixedFieldSize(field.element);
            if (!Number.isInteger(elementSize)) {
                return null;
            }
            if (Number.isInteger(field.count)) {
                return elementSize * field.count;
            }
            return null;
        }

        case 'Command':
            return null;

        default:
            return null;
    }
}

/**
 * 注册 Facade Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 */
function registerFacadeFilters(env) {
    env.addFilter('toDomainStructName', toDomainStructName);
    env.addFilter('toRawStructName', toRawStructName);
    env.addFilter('toFunctionPrefix', toFunctionPrefix);
    env.addFilter('byteOrderToEnum', byteOrderToEnum);
    env.addFilter('fieldTypeToTemplate', fieldTypeToTemplate);
}

export {
    toDomainStructName,
    toRawStructName,
    toFunctionPrefix,
    byteOrderToEnum,
    fieldTypeToTemplate,
    getFixedFieldSize,
    registerFacadeFilters
};
