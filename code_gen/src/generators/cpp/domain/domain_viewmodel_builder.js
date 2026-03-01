/**
 * Domain ViewModel Builder - 主入口
 *
 * 职责：
 * 1. 提供共享辅助函数（buildValidWhenViewModel, buildValueRangeViewModel）
 * 2. 聚合各字段类型的 Builder，提供统一的 buildDomainViewModel 入口
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 必须处理 validWhen、valueRange、defaultValue 等业务属性
 * - 输入已在 config_parser 中完成校验
 */

// ============================================================================
// 辅助函数（供各字段 Builder 导入使用，必须在导入之前定义）
// ============================================================================

/**
 * 构建 validWhen ViewModel
 *
 * @param {Object} validWhen - validWhen 配置对象
 * @returns {Object|null} validWhen ViewModel
 */
export function buildValidWhenViewModel(validWhen) {
    if (!validWhen) return null;

    // 兼容测试 JSON 里的占位 validWhen: { field: "", value: null }
    // 语义：空/无效的 validWhen 等价于“没有 validWhen”
    if (typeof validWhen.field !== 'string' || validWhen.field.trim() === '') {
        return null;
    }
    if (validWhen.value === null || validWhen.value === undefined) {
        return null;
    }

    // 解析引用字段路径（支持 field.subfield 格式）
    const fieldPath = validWhen.field.split('.');

    return {
        // 引用字段路径
        refFieldPath: fieldPath,
        refFieldName: fieldPath[fieldPath.length - 1],
        isNestedRef: fieldPath.length > 1,

        // 期望值
        expectedValue: validWhen.value
    };
}

/**
 * 构建 valueRange ViewModel
 *
 * @param {Array} valueRange - valueRange 数组
 * @returns {Object} valueRange ViewModel
 */
export function buildValueRangeViewModel(valueRange) {
    if (!valueRange || !Array.isArray(valueRange) || valueRange.length === 0) {
        return {
            hasValueRange: false,
            isSingleRange: false,
            ranges: []
        };
    }

    return {
        hasValueRange: true,
        isSingleRange: valueRange.length === 1,
        ranges: valueRange.map(range => ({
            min: range.min,
            max: range.max
        }))
    };
}

// ============================================================================
// 导入各字段类型的 Builder
// ============================================================================

import {
    buildUnsignedIntDomainViewModel
} from './domain_unsigned_int_builder.js';

import {
    buildEncodeDomainViewModel
} from './domain_encode_builder.js';

import {
    buildBitfieldDomainViewModel
} from './domain_bitfield_builder.js';

import {
    buildSignedIntDomainViewModel
} from './domain_signed_int_builder.js';

import {
    buildFloatDomainViewModel
} from './domain_float_builder.js';

import {
    buildMessageIdDomainViewModel
} from './domain_message_id_builder.js';

import {
    buildBcdDomainViewModel
} from './domain_bcd_builder.js';

import {
    buildTimestampDomainViewModel
} from './domain_timestamp_builder.js';

import {
    buildStringDomainViewModel
} from './domain_string_builder.js';

import {
    buildDomainFieldViewModel,
    buildStructDomainViewModel
} from './domain_struct_builder.js';

import {
    buildArrayDomainViewModel
} from './domain_array_builder.js';

import {
    buildCommandDomainViewModel
} from './domain_command_builder.js';

import {
    buildPaddingDomainViewModel
} from './domain_padding_builder.js';

import {
    buildReservedDomainViewModel
} from './domain_reserved_builder.js';

import {
    buildChecksumDomainViewModel
} from './domain_checksum_builder.js';

/**
 * 递归收集 Struct 字段 ViewModel（后序，保证子结构体先定义）
 * 说明：必须保持后序遍历（Post-order Traversal）以满足 C++ 类型定义顺序（被依赖类型先定义）
 *
 * @param {Array} fields - 字段 ViewModel 列表
 * @returns {Array} Struct ViewModel 列表
 */
function collectStructViewModels(fields) {
    const result = [];
    if (!Array.isArray(fields)) {
        return result;
    }

    for (const field of fields) {
        if (field.fieldType === 'Struct' && Array.isArray(field.fields)) {
            result.push(...collectStructViewModels(field.fields));
            result.push(field);
        }
        if (field.fieldType === 'Array' && field.element) {
            if (field.element.fieldType === 'Encode' || field.element.fieldType === 'Bitfield') {
                result.push({
                    fieldName: field.element.fieldName,
                    description: field.element.description || '',
                    fields: [field.element],
                    fieldCount: 1
                });
            }
            result.push(...collectStructViewModels([field.element]));
        }
        if (field.fieldType === 'Command' && field.cases) {
            for (const caseField of Object.values(field.cases)) {
                result.push(...collectStructViewModels([caseField]));
            }
        }
    }

    return result;
}

/**
 * 递归检查字段 ViewModel 树中是否包含 Timestamp 字段
 * （覆盖 Struct / Array / Command 嵌套场景）
 *
 * @param {Object} fieldViewModel - 字段 ViewModel
 * @returns {boolean}
 */
function containsTimestampField(fieldViewModel) {
    if (!fieldViewModel) {
        return false;
    }
    if (fieldViewModel.fieldType === 'Timestamp') {
        return true;
    }
    if (fieldViewModel.fieldType === 'Struct' && Array.isArray(fieldViewModel.fields)) {
        return fieldViewModel.fields.some(containsTimestampField);
    }
    if (fieldViewModel.fieldType === 'Array' && fieldViewModel.element) {
        return containsTimestampField(fieldViewModel.element);
    }
    if (fieldViewModel.fieldType === 'Command' && fieldViewModel.cases) {
        return Object.values(fieldViewModel.cases).some(containsTimestampField);
    }
    return false;
}

// ============================================================================
// 主入口函数
// ============================================================================

/**
 * 构建协议的完整 Domain ViewModel
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @returns {Object} 完整的 Domain ViewModel
 */
function buildDomainViewModel(domainModel) {
    // 构建字段 ViewModel 列表
    const fieldViewModels = [];
    const namingContext = {
        paddingIndex: 0,
        reservedIndex: 0
    };


    for (const field of domainModel.fields) {
        const fieldViewModel = buildDomainFieldViewModel(field, namingContext);
        if (fieldViewModel) {
            fieldViewModels.push(fieldViewModel);
        }
    }

    // 方向控制标志
    const direction = domainModel.direction || 'both';

    return {
        // 协议基础信息
        protocolName: domainModel.name,
        description: domainModel.description || '',
        version: domainModel.version || '1.0',

        // 字段列表
        fields: fieldViewModels,

        // 结构体列表（后序遍历收集）
        structs: collectStructViewModels(fieldViewModels),

        // 统计信息
        fieldCount: fieldViewModels.length,
        hasFieldsWithValidWhen: fieldViewModels.some(f => f.hasValidWhen),
        hasFieldsWithValueRange: fieldViewModels.some(f => f.hasValueRange),
        hasTimestampFields: fieldViewModels.some(containsTimestampField),

        // 方向控制：决定是否生成 from_raw / to_raw
        canSerialize: direction === 'send' || direction === 'both',
        canDeserialize: direction === 'receive' || direction === 'both'
    };
}

// ============================================================================
// 导出
// ============================================================================

// 导出主入口
export { buildDomainViewModel };

// 重导出各字段 Builder 函数（保持向后兼容）
export {
    buildUnsignedIntDomainViewModel,
    buildEncodeDomainViewModel,
    buildBitfieldDomainViewModel,
    buildSignedIntDomainViewModel,
    buildFloatDomainViewModel,
    buildMessageIdDomainViewModel,
    buildBcdDomainViewModel,
    buildTimestampDomainViewModel,
    buildStringDomainViewModel,
    buildStructDomainViewModel,
    buildArrayDomainViewModel,
    buildCommandDomainViewModel,
    buildPaddingDomainViewModel,
    buildReservedDomainViewModel,
    buildChecksumDomainViewModel
};
