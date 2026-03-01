/**
 * Padding 字段的 Raw ViewModel 构建器
 *
 * 职责：将 Padding 类型字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构变换，输入已在 config_parser 中完成校验
 */

function resolvePaddingFieldName(field, namingContext) {
    if (field.fieldName && typeof field.fieldName === 'string' && field.fieldName.trim() !== '') {
        return field.fieldName;
    }
    const index = namingContext.paddingIndex++;
    return `padding_${index}`;
}

function buildPaddingRawViewModel(field, namingContext) {
    const hasBitLength = Number.isInteger(field.bitLength) && field.bitLength > 0;
    const byteLength = Number.isInteger(field.byteLength) && field.byteLength > 0 ? field.byteLength : null;
    const storageByteLength = hasBitLength ? Math.ceil(field.bitLength / 8) : byteLength;

    return {
        fieldName: resolvePaddingFieldName(field, namingContext),
        fieldType: 'Padding',
        description: field.description || 'Padding 字段',

        byteLength,
        bitLength: hasBitLength ? field.bitLength : null,
        hasBitLength,
        storageByteLength,
        isScalar: storageByteLength === 1,

        hasFillValue: field.fillValue !== undefined,
        fillValue: field.fillValue !== undefined ? field.fillValue : '',

        _meta: {
            hasValidWhen: !!field.validWhen
        }
    };
}

export { buildPaddingRawViewModel };
