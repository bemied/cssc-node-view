/**
 * Array 字段的 Raw ViewModel 构建器
 *
 * 职责：将 Array 类型字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字或语法片段
 * - 只负责数据结构转换，输入已在 config_parser 中完成校验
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

function cloneWithFieldName(viewModel, fieldName) {
    const cloned = JSON.parse(JSON.stringify(viewModel));
    cloned.fieldName = fieldName;
    return cloned;
}

/**
 * 构建单个 Array 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @param {Function} buildRawFieldViewModel - 递归构建子字段的回调
 * @param {Object} namingContext - Padding/Reserved 命名上下文
 * @returns {Object} Raw ViewModel
 */
function buildArrayRawViewModel(field, buildRawFieldViewModel, namingContext) {
    const elementViewModel = buildRawFieldViewModel(field.element, namingContext);
    const elementVarName = 'elem';
    const elementAccess = elementViewModel ? cloneWithFieldName(elementViewModel, elementVarName) : null;

    let lengthMode = 'static';
    if (field.countFromField !== undefined) {
        lengthMode = 'dynamic';
    } else if (field.bytesInTrailer !== undefined) {
        lengthMode = 'greedy';
    }

    const elementFixedSize = getFixedByteLength(field.element);

    return {
        fieldName: field.fieldName,
        fieldType: 'Array',
        description: field.description || '',

        lengthMode,
        count: field.count,
        countFromField: field.countFromField,
        bytesInTrailer: field.bytesInTrailer,

        element: elementViewModel,
        elementAccess,
        elementVarName,

        elementFixedSize,
        elementIsFixed: Number.isInteger(elementFixedSize),

        _meta: {
            hasValidWhen: !!field.validWhen,
            hasValueRange: false
        }
    };
}

export {
    buildArrayRawViewModel
};
