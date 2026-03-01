/**
 * MessageId 字段的 Raw ViewModel 构建器
 *
 * 职责：将 MessageId 类型的 Domain Model 字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构变换，输入已在 config_parser 中完成校验
 */

/**
 * 构建单个 MessageId 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Raw ViewModel，不包含任何 C++ 关键字
 */
function buildMessageIdRawViewModel(field) {
    return {
        fieldName: field.fieldName,
        fieldType: 'MessageId',
        byteLength: field.byteLength,
        baseType: field.baseType,
        description: field.description || '',

        // MessageId 的默认值强制来自 messageIdValue（Spec 中不支持 defaultValue）
        hasDefaultValue: field.messageIdValue !== undefined,
        defaultValue: field.messageIdValue ?? 0,

        _meta: {
            hasValidWhen: !!field.validWhen,
            hasValueRange: Array.isArray(field.valueRange) && field.valueRange.length > 0,
            messageIdValue: field.messageIdValue
        }
    };
}

export {
    buildMessageIdRawViewModel
};
