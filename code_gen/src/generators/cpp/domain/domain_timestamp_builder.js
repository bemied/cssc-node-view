/**
 * Timestamp 字段的 Domain ViewModel 构建器
 *
 * 职责：将 Timestamp 类型的 Domain Model 字段转换为 Domain ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 必须处理 validWhen、valueRange、defaultValue 等业务属性
 * - 输入已在 config_parser 中完成校验
 */

// 从主入口导入辅助函数
import { buildValidWhenViewModel, buildValueRangeViewModel } from './domain_viewmodel_builder.js';

/**
 * 构建单个 Timestamp 字段的 Domain ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Domain ViewModel，不包含任何 C++ 关键字
 */
function buildTimestampDomainViewModel(field) {
    const validWhenVM = buildValidWhenViewModel(field.validWhen);
    const valueRangeVM = buildValueRangeViewModel(field.valueRange);

    return {
        fieldName: field.fieldName,
        fieldType: 'Timestamp',
        byteLength: field.byteLength,
        unit: field.unit,
        description: field.description || '',

        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM,

        ...valueRangeVM,

        // 单位换算开关：true 时模板执行 unit → nanoseconds 换算；
        // stripBusinessLogic 会将其设为 false 以跳过换算（validWhen 不满足的容器传播场景）
        hasTimestampConversion: true,

        hasDefaultValue: field.defaultValue !== undefined,
        defaultValue: field.defaultValue !== undefined ? field.defaultValue : 0
    };
}

export {
    buildTimestampDomainViewModel
};
