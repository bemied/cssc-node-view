/**
 * Float 字段的 Raw ViewModel 构建器
 *
 * 职责：将 Float 类型的 Domain Model 字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构变换，输入已在 config_parser 中完成校验
 */

/**
 * 构建单个 Float 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Raw ViewModel，不包含任何 C++ 关键字
 */
function buildFloatRawViewModel(field) {
    return {
        fieldName: field.fieldName,
        fieldType: 'Float',
        precision: field.precision,
        description: field.description || '',

        hasDefaultValue: field.defaultValue !== undefined,
        defaultValue: field.defaultValue !== undefined ? field.defaultValue : 0.0,

        _meta: {
            hasValidWhen: !!field.validWhen,
            hasValueRange: Array.isArray(field.valueRange) && field.valueRange.length > 0,
            hasUnit: !!field.unit
        }
    };
}

export {
    buildFloatRawViewModel
};
