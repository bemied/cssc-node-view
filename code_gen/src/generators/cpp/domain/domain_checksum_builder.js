/**
 * Checksum 字段的 Domain ViewModel 构建器
 *
 * 职责：将 Checksum 类型的 Domain Model 字段转换为 Domain ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 必须处理 validWhen 条件（生成有效性标志）
 * - 输入已在 config_parser 中完成校验
 */

import { buildValidWhenViewModel } from './domain_viewmodel_builder.js';
import { getChecksumAlgorithm } from './checksum_registry.js';

/**
 * 构建单个 Checksum 字段的 Domain ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Domain ViewModel，不包含任何 C++ 关键字
 */
function buildChecksumDomainViewModel(field) {
    const algorithmConfig = getChecksumAlgorithm(field.algorithm);
    if (!algorithmConfig) {
        throw new Error(`[Domain][Checksum] Unsupported algorithm: ${field.algorithm}`);
    }

    const effectiveByteLength = Number.isInteger(field.byteLength) && field.byteLength > 0
        ? field.byteLength
        : algorithmConfig.byteLength;

    const validWhenVM = buildValidWhenViewModel(field.validWhen);

    return {
        fieldName: field.fieldName,
        fieldType: 'Checksum',
        description: field.description || '',

        algorithm: field.algorithm,
        byteLength: effectiveByteLength,

        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM
    };
}

export {
    buildChecksumDomainViewModel
};
