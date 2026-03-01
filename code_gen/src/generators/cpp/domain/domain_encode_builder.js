/**
 * Encode 字段的 Domain ViewModel 构建器
 *
 * 职责：将 Encode 类型的 Domain Model 字段转换为 Domain ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 必须处理 validWhen、valueRange、maps 等业务属性
 * - 输入已在 config_parser 中完成校验
 */

import { buildValidWhenViewModel, buildValueRangeViewModel } from './domain_viewmodel_builder.js';

/**
 * 构建单个 Encode 字段的 Domain ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Domain ViewModel，不包含任何 C++ 关键字
 */
function buildEncodeDomainViewModel(field) {
    const validWhenVM = buildValidWhenViewModel(field.validWhen);
    const valueRangeVM = buildValueRangeViewModel(field.valueRange);
    const maps = Array.isArray(field.maps) ? field.maps.map(mapEntry => ({
        value: mapEntry.value,
        meaning: mapEntry.meaning
    })) : [];

    return {
        // 基础信息
        fieldName: field.fieldName,
        fieldType: 'Encode',
        baseType: field.baseType,
        isSigned: field.baseType === 'SignedInt',
        byteLength: field.byteLength,
        description: field.description || '',

        // 展示字段名称
        valueFieldName: `${field.fieldName}_value`,
        meaningFieldName: `${field.fieldName}_meaning`,

        // validWhen 条件
        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM,

        // valueRange 范围校验
        ...valueRangeVM,

        // 映射表
        hasMaps: maps.length > 0,
        maps
    };
}

export {
    buildEncodeDomainViewModel
};
