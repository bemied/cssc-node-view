/**
 * String 字段的 Raw ViewModel 构建器
 *
 * 职责：将 String 类型的 Domain Model 字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构变换，输入已在 config_parser 中完成校验
 */

/**
 * 构建单个 String 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Raw ViewModel，不包含任何 C++ 关键字
 */
function buildStringRawViewModel(field) {
    return {
        fieldName: field.fieldName,
        fieldType: 'String',
        length: field.length,
        isVariableLength: field.length === 0,
        description: field.description || '',

        // String 默认值为字符串
        hasDefaultValue: field.defaultValue !== undefined,
        defaultValue: field.defaultValue !== undefined ? `"${field.defaultValue}"` : '""',

        // encoding 元数据（当前不参与转换）
        encoding: field.encoding || 'utf-8',

        _meta: {
            hasValidWhen: !!field.validWhen,
            hasValueRange: false  // String 不支持 valueRange
        }
    };
}

export {
    buildStringRawViewModel
};
