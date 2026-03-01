/**
 * UnsignedInt 字段的 Raw ViewModel 构建器
 *
 * 职责：将 UnsignedInt 类型的 Domain Model 字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构变换，输入已在 config_parser 中完成校验
 */

/**
 * 构建单个 UnsignedInt 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Raw ViewModel，不包含任何 C++ 关键字
 */
function buildUnsignedIntRawViewModel(field) {
    return {
        // 基础信息
        fieldName: field.fieldName,
        fieldType: 'UnsignedInt',
        byteLength: field.byteLength,
        description: field.description || '',

        // 默认值（Raw 层使用，用于结构体初始化）
        hasDefaultValue: field.defaultValue !== undefined,
        defaultValue: field.defaultValue !== undefined ? field.defaultValue : 0,

        // Raw 层不处理以下属性，但保留元数据供参考
        // 这些属性将在 Domain 层处理
        _meta: {
            hasValidWhen: !!field.validWhen,
            hasValueRange: Array.isArray(field.valueRange) && field.valueRange.length > 0,
            hasUnit: !!field.unit,
            hasLsb: field.lsb !== undefined
        }
    };
}

export {
    buildUnsignedIntRawViewModel
};
