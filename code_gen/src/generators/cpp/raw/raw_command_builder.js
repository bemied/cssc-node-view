/**
 * Command 字段的 Raw ViewModel 构建器
 *
 * 职责：将 Command 类型的 Domain Model 字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构变换，输入已在 config_parser 中完成校验
 */

/**
 * 构建单个 Command 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @param {Function} buildRawFieldViewModel - 递归构建子字段的回调
 * @param {Object} namingContext - Padding/Reserved 命名上下文
 * @returns {Object} Raw ViewModel，不包含任何 C++ 关键字
 */
function buildCommandRawViewModel(field, buildRawFieldViewModel, namingContext) {
    const cases = {};
    const caseEntries = field.cases && typeof field.cases === 'object'
        ? Object.entries(field.cases)
        : [];

    if (caseEntries.length === 0) {
        console.warn(`[Raw][Command] Field "${field.fieldName}" has no cases; only command word will be generated.`);
    }

    if (caseEntries.length > 0) {
        for (const [caseValue, caseConfig] of caseEntries) {
            const caseViewModel = buildRawFieldViewModel(caseConfig, namingContext);
            if (caseViewModel) {
                cases[caseValue] = caseViewModel;
            }
        }
    }

    return {
        // 基础信息
        fieldName: field.fieldName,
        fieldType: 'Command',
        description: field.description || '',
        baseType: field.baseType || 'UnsignedInt',
        isSigned: field.baseType === 'SignedInt',
        byteLength: field.byteLength,

        // 命令字字段名（Raw 层与 Domain 层保持一致）
        commandFieldName: `${field.fieldName}_command`,

        // 分支定义（值 -> 字段 ViewModel）
        cases,
        caseCount: Object.keys(cases).length,

        _meta: {
            hasValidWhen: !!field.validWhen
        }
    };
}

export {
    buildCommandRawViewModel
};
