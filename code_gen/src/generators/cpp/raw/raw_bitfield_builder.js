/**
 * Bitfield 原始视图模型构建器
 *
 * 职责：将 Bitfield 领域模型字段转换为原始视图模型。
 *
 * 约束（来自 AGENTS.md）：
 * - 无 C++ 关键字或语法
 * - 仅数据转换，输入已在 config_parser 中完成校验
 */

/**
 * 为 Bitfield 字段构建原始视图模型。
 *
 * @param {Object} field - 字段定义
 * @returns {Object} 原始视图模型
 */
function buildBitfieldRawViewModel(field) {
    return {
        fieldName: field.fieldName,
        fieldType: 'Bitfield',
        byteLength: field.byteLength,
        description: field.description || '',

        hasDefaultValue: field.defaultValue !== undefined,
        defaultValue: field.defaultValue !== undefined ? field.defaultValue : 0,

        _meta: {
            hasValidWhen: !!field.validWhen,
            subFieldCount: field.subFields.length
        }
    };
}

export {
    buildBitfieldRawViewModel
};
