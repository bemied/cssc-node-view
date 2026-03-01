/**
 * Checksum 字段的 Raw ViewModel 构建器
 *
 * 职责：将 Checksum 类型的 Domain Model 字段转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构变换，输入已在 config_parser 中完成校验
 */

import { getChecksumAlgorithm } from './checksum_registry.js';

/**
 * 构建单个 Checksum 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @returns {Object} Raw ViewModel，不包含任何 C++ 关键字
 */
function buildChecksumRawViewModel(field) {
    const algorithmConfig = getChecksumAlgorithm(field.algorithm);
    if (!algorithmConfig) {
        throw new Error(`[Raw][Checksum] Unsupported algorithm: ${field.algorithm}`);
    }

    const effectiveByteLength = Number.isInteger(field.byteLength) && field.byteLength > 0
        ? field.byteLength
        : algorithmConfig.byteLength;

    return {
        // 基础信息
        fieldName: field.fieldName,
        fieldType: 'Checksum',
        description: field.description || '',

        // 校验算法与参数（抽象元数据）
        algorithm: field.algorithm,
        byteLength: effectiveByteLength,
        rangeStartRef: field.rangeStartRef || '',
        rangeEndRef: field.rangeEndRef || '',
        parameters: field.parameters || {},

        // Raw 层无默认值概念，保持字段纯净
        hasDefaultValue: false,
        defaultValue: 0,

        _meta: {
            hasValidWhen: !!field.validWhen
        }
    };
}

export {
    buildChecksumRawViewModel
};
