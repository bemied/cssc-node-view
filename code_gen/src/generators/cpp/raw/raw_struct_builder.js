/**
 * Struct 字段的 Raw ViewModel 构建器
 *
 * 职责：将 Struct 类型字段递归转换为 Raw ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 只负责数据结构转换，输入已由 config_parser 校验
 */

import { buildUnsignedIntRawViewModel } from './raw_unsigned_int_builder.js';
import { buildEncodeRawViewModel } from './raw_encode_builder.js';
import { buildBitfieldRawViewModel } from './raw_bitfield_builder.js';
import { buildSignedIntRawViewModel } from './raw_signed_int_builder.js';
import { buildFloatRawViewModel } from './raw_float_builder.js';
import { buildMessageIdRawViewModel } from './raw_message_id_builder.js';
import { buildBcdRawViewModel } from './raw_bcd_builder.js';
import { buildTimestampRawViewModel } from './raw_timestamp_builder.js';
import { buildStringRawViewModel } from './raw_string_builder.js';
import { buildArrayRawViewModel } from './raw_array_builder.js';
import { buildCommandRawViewModel } from './raw_command_builder.js';
import { buildPaddingRawViewModel } from './raw_padding_builder.js';
import { buildReservedRawViewModel } from './raw_reserved_builder.js';
import { buildChecksumRawViewModel } from './raw_checksum_builder.js';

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

/**
 * 构建单个字段的 Raw ViewModel（递归支持 Struct）
 *
 * @param {Object} field - 字段定义
 * @returns {Object|null} Raw ViewModel
 */
function buildRawFieldViewModel(field, namingContext) {
    if (!field || !field.type) {
        return null;
    }

    switch (field.type) {
        case 'UnsignedInt':
            return buildUnsignedIntRawViewModel(field);
        case 'Encode':
            return buildEncodeRawViewModel(field);
        case 'Bitfield':
            return buildBitfieldRawViewModel(field);
        case 'SignedInt':
            return buildSignedIntRawViewModel(field);
        case 'Float':
            return buildFloatRawViewModel(field);
        case 'MessageId':
            return buildMessageIdRawViewModel(field);
        case 'Bcd':
            return buildBcdRawViewModel(field);
        case 'Timestamp':
            return buildTimestampRawViewModel(field);
        case 'String':
            return buildStringRawViewModel(field);
        case 'Struct':
            return buildStructRawViewModel(field, namingContext);
        case 'Array':
            return buildArrayRawViewModel(field, buildRawFieldViewModel, namingContext);
        case 'Command':
            return buildCommandRawViewModel(field, buildRawFieldViewModel, namingContext);
        case 'Padding':
            return buildPaddingRawViewModel(field, namingContext);
        case 'Reserved':
            return buildReservedRawViewModel(field, namingContext);
        case 'Checksum':
            return buildChecksumRawViewModel(field);
        default:
            return null;
    }
}

/**
 * 构建单个 Struct 字段的 Raw ViewModel
 *
 * @param {Object} field - 字段定义
 * @returns {Object} Raw ViewModel
 */
function buildStructRawViewModel(field, namingContext) {
    const childViewModels = [];

    if (Array.isArray(field.fields)) {
        for (const childField of field.fields) {
            const childViewModel = buildRawFieldViewModel(childField, namingContext);
            if (childViewModel) {
                childViewModels.push(childViewModel);
            }
        }
    }

    const { rangeStartRefs, rangeEndRefs } = collectChecksumRangeRefs(field.fields);
    applyChecksumRangeMarkers(childViewModels, rangeStartRefs, rangeEndRefs);

    return {
        fieldName: field.fieldName,
        fieldType: 'Struct',
        description: field.description || '',
        fields: childViewModels,
        fieldCount: childViewModels.length
    };
}

export {
    buildRawFieldViewModel,
    buildStructRawViewModel
};
