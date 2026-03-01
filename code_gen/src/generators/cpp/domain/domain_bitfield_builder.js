/**
 * Bitfield 领域视图模型构建器
 *
 * 职责：将 Bitfield 领域模型字段转换为领域视图模型。
 *
 * 约束（来自 AGENTS.md）：
 * - 无 C++ 关键字或语法
 * - 处理 validWhen 和 subField 元数据
 * - 输入已在 config_parser 中完成校验
 */

import { buildValidWhenViewModel } from './domain_viewmodel_builder.js';
import { expandBitfieldSubFields } from './bitfield_expander.js';

/**
 * 为 Bitfield 字段构建领域视图模型。
 *
 * @param {Object} field - 字段定义
 * @returns {Object} 领域视图模型
 */
function buildBitfieldDomainViewModel(field) {
    const validWhenVM = buildValidWhenViewModel(field.validWhen);
    const subFields = expandBitfieldSubFields(field);

    return {
        fieldName: field.fieldName,
        fieldType: 'Bitfield',
        byteLength: field.byteLength,
        totalBits: field.byteLength * 8,
        description: field.description || '',

        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM,

        subFields,
        subFieldCount: subFields.length
    };
}

export {
    buildBitfieldDomainViewModel
};
