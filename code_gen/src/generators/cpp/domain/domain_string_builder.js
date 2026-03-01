/**
 * String 字段的 Domain ViewModel 构建器
 *
 * 职责：将 String 类型的 Domain Model 字段转换为 Domain ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 必须处理 validWhen、defaultValue 等业务属性
 * - 输入已在 config_parser 中完成校验
 */

// 从主入口导入辅助函数
import { buildValidWhenViewModel } from './domain_viewmodel_builder.js';

/**
 * 构建单个 String 字段的 Domain ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Domain ViewModel，不包含任何 C++ 关键字
 */
function buildStringDomainViewModel(field) {
    const validWhenVM = buildValidWhenViewModel(field.validWhen);

    return {
        fieldName: field.fieldName,
        fieldType: 'String',
        length: field.length,
        isVariableLength: field.length === 0,
        description: field.description || '',

        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM,

        // String 不支持 valueRange
        hasValueRange: false,
        ranges: [],

        // String 默认值为字符串
        hasDefaultValue: field.defaultValue !== undefined,
        defaultValue: field.defaultValue !== undefined ? `"${field.defaultValue}"` : '""',

        // encoding 元数据
        encoding: field.encoding || 'utf-8'
    };
}

export {
    buildStringDomainViewModel
};
