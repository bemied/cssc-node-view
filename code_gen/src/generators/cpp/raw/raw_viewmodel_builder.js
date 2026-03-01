/**
 * Raw ViewModel Builder - 主入口
 *
 * 职责：聚合各字段类型的 Builder，提供统一的 buildRawViewModel 入口
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构转换，输入已由 config_parser 校验
 */

// 导入各字段类型的 Builder
import {
    buildUnsignedIntRawViewModel
} from './raw_unsigned_int_builder.js';

import {
    buildEncodeRawViewModel
} from './raw_encode_builder.js';

import {
    buildBitfieldRawViewModel
} from './raw_bitfield_builder.js';

import {
    buildSignedIntRawViewModel
} from './raw_signed_int_builder.js';

import {
    buildFloatRawViewModel
} from './raw_float_builder.js';

import {
    buildMessageIdRawViewModel
} from './raw_message_id_builder.js';

import {
    buildBcdRawViewModel
} from './raw_bcd_builder.js';

import {
    buildTimestampRawViewModel
} from './raw_timestamp_builder.js';

import {
    buildStringRawViewModel
} from './raw_string_builder.js';

import {
    buildRawFieldViewModel,
    buildStructRawViewModel
} from './raw_struct_builder.js';

import {
    buildArrayRawViewModel
} from './raw_array_builder.js';

import {
    buildCommandRawViewModel
} from './raw_command_builder.js';

import {
    buildPaddingRawViewModel
} from './raw_padding_builder.js';

import {
    buildReservedRawViewModel
} from './raw_reserved_builder.js';

import {
    buildChecksumRawViewModel
} from './raw_checksum_builder.js';

function collectChecksumRangeRefs(fields) {
    const rangeStartRefs = new Set();
    const rangeEndRefs = new Set();
    if (!Array.isArray(fields)) {
        return { rangeStartRefs, rangeEndRefs };
    }
    for (const field of fields) {
        if (field && field.type === 'Checksum') {
            if (field.rangeStartRef) {
                rangeStartRefs.add(field.rangeStartRef);
            }
            if (field.rangeEndRef) {
                rangeEndRefs.add(field.rangeEndRef);
            }
        }
    }
    return { rangeStartRefs, rangeEndRefs };
}

function applyChecksumRangeMarkers(viewModels, rangeStartRefs, rangeEndRefs) {
    if (!Array.isArray(viewModels)) {
        return;
    }
    for (const viewModel of viewModels) {
        if (!viewModel || !viewModel.fieldName) {
            continue;
        }
        if (rangeStartRefs && rangeStartRefs.has(viewModel.fieldName)) {
            viewModel.isRangeStartRef = true;
        }
        if (rangeEndRefs && rangeEndRefs.has(viewModel.fieldName)) {
            viewModel.isRangeEndRef = true;
        }
    }
}

function containsChecksumField(fieldViewModel) {
    if (!fieldViewModel) {
        return false;
    }
    if (fieldViewModel.fieldType === 'Checksum') {
        return true;
    }
    if (fieldViewModel.fieldType === 'Struct' && Array.isArray(fieldViewModel.fields)) {
        return fieldViewModel.fields.some(containsChecksumField);
    }
    if (fieldViewModel.fieldType === 'Array' && fieldViewModel.element) {
        return containsChecksumField(fieldViewModel.element);
    }
    if (fieldViewModel.fieldType === 'Command' && fieldViewModel.cases) {
        return Object.values(fieldViewModel.cases).some(containsChecksumField);
    }
    return false;
}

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
 * 构建协议的完整 Raw ViewModel
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @returns {Object} 完整的 Raw ViewModel
 */
function buildRawViewModel(domainModel) {
    // 构建字段 ViewModel 列表
    const fieldViewModels = [];
    const namingContext = {
        paddingIndex: 0,
        reservedIndex: 0
    };


    for (const field of domainModel.fields) {
        const fieldViewModel = buildRawFieldViewModel(field, namingContext);
        if (fieldViewModel) {
            fieldViewModels.push(fieldViewModel);
        }
    }

    const { rangeStartRefs, rangeEndRefs } = collectChecksumRangeRefs(domainModel.fields);
    applyChecksumRangeMarkers(fieldViewModels, rangeStartRefs, rangeEndRefs);

    // 方向控制标志
    const direction = domainModel.direction || 'both';

    return {
        // 协议基础信息
        protocolName: domainModel.name,
        description: domainModel.description || '',
        version: domainModel.version || '1.0',

        // 默认字节序（C++ 枚举）
        byteOrder: domainModel.defaultByteOrder || 'big',

        // 结构体对齐
        structAlignment: domainModel.structAlignment || 1,

        // 字段列表
        fields: fieldViewModels,

        // 结构体列表（后序遍历收集）
        structs: collectStructViewModels(fieldViewModels),

        // 统计信息
        fieldCount: fieldViewModels.length,
        hasChecksum: fieldViewModels.some(containsChecksumField),

        // 方向控制：决定是否生成 serialize_to / parse_from
        canSerialize: direction === 'send' || direction === 'both',
        canDeserialize: direction === 'receive' || direction === 'both'
    };
}

// 导出主入口
export { buildRawViewModel };

// 重导出各字段 Builder 函数（保持向后兼容）
export {
    buildUnsignedIntRawViewModel,
    buildEncodeRawViewModel,
    buildBitfieldRawViewModel,
    buildSignedIntRawViewModel,
    buildFloatRawViewModel,
    buildMessageIdRawViewModel,
    buildBcdRawViewModel,
    buildTimestampRawViewModel,
    buildStringRawViewModel,
    buildStructRawViewModel,
    buildArrayRawViewModel,
    buildCommandRawViewModel,
    buildPaddingRawViewModel,
    buildReservedRawViewModel,
    buildChecksumRawViewModel
};
