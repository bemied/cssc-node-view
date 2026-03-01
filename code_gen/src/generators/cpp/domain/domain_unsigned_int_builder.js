/**
 * UnsignedInt 字段的 Domain ViewModel 构建器
 *
 * 职责：将 UnsignedInt 类型的 Domain Model 字段转换为 Domain ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 必须处理 validWhen、valueRange、defaultValue 等业务属性
 * - 输入已在 config_parser 中完成校验
 */

// 从主入口导入辅助函数
import { buildValidWhenViewModel, buildValueRangeViewModel } from './domain_viewmodel_builder.js';

/**
 * 构建单个 UnsignedInt 字段的 Domain ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Domain ViewModel，不包含任何 C++ 关键字
 */
function buildUnsignedIntDomainViewModel(field) {
    // 构建 validWhen ViewModel
    const validWhenVM = buildValidWhenViewModel(field.validWhen);

    // 构建 valueRange ViewModel
    const valueRangeVM = buildValueRangeViewModel(field.valueRange);

    const hasLsb =
        typeof field.lsb === 'number' &&
        Number.isFinite(field.lsb) &&
        field.lsb !== 1.0;

    return {
        // 基础信息
        fieldName: field.fieldName,
        fieldType: 'UnsignedInt',
        byteLength: field.byteLength,
        description: field.description || '',

        // validWhen 条件
        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM,

        // valueRange 范围校验
        ...valueRangeVM,

        // 默认值
        hasDefaultValue: field.defaultValue !== undefined,
        defaultValue: field.defaultValue !== undefined ? field.defaultValue : 0,

        // 单位（仅用于语义说明，不参与换算）
        hasUnit: !!field.unit,
        unit: field.unit || '',

        // lsb（缩放因子）：Raw 整数 ↔ Domain double 的线性换算
        hasLsb,
        lsb: hasLsb ? field.lsb : 1.0
    };
}

export {
    buildUnsignedIntDomainViewModel
};
