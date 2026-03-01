/**
 * Struct 字段的 Domain ViewModel 构建器
 *
 * 职责：将 Struct 类型字段递归转换为 Domain ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字/语法片段
 * - 处理 validWhen 等业务属性（Struct 本身的有效性）
 * - 输入已由 config_parser 校验
 */

import { buildUnsignedIntDomainViewModel } from './domain_unsigned_int_builder.js';
import { buildEncodeDomainViewModel } from './domain_encode_builder.js';
import { buildBitfieldDomainViewModel } from './domain_bitfield_builder.js';
import { buildSignedIntDomainViewModel } from './domain_signed_int_builder.js';
import { buildFloatDomainViewModel } from './domain_float_builder.js';
import { buildMessageIdDomainViewModel } from './domain_message_id_builder.js';
import { buildBcdDomainViewModel } from './domain_bcd_builder.js';
import { buildTimestampDomainViewModel } from './domain_timestamp_builder.js';
import { buildStringDomainViewModel } from './domain_string_builder.js';
import { buildValidWhenViewModel } from './domain_viewmodel_builder.js';
import { buildArrayDomainViewModel } from './domain_array_builder.js';
import { buildCommandDomainViewModel } from './domain_command_builder.js';
import { buildPaddingDomainViewModel } from './domain_padding_builder.js';
import { buildReservedDomainViewModel } from './domain_reserved_builder.js';
import { buildChecksumDomainViewModel } from './domain_checksum_builder.js';

/**
 * 清除 ViewModel 上的所有 P2 业务逻辑标志，生成 "noLogic" 版本。
 *
 * 维护提醒：当新增字段类型包含 P2 业务逻辑（如单位换算、缩放因子、
 * 值映射等）时，必须在此函数中补充对应属性的清除规则。
 */
function stripBusinessLogic(fieldViewModel) {
    if (!fieldViewModel || typeof fieldViewModel !== 'object') {
        return fieldViewModel;
    }

    if (fieldViewModel.hasValidWhen !== undefined) {
        fieldViewModel.hasValidWhen = false;
        fieldViewModel.validWhen = null;
    }

    if (fieldViewModel.hasValueRange !== undefined) {
        fieldViewModel.hasValueRange = false;
        fieldViewModel.isSingleRange = false;
        fieldViewModel.ranges = [];
    }

    if (fieldViewModel.hasMaps !== undefined) {
        fieldViewModel.hasMaps = false;
        fieldViewModel.maps = [];
    }

    // 清除 LSB 缩放（SignedInt / UnsignedInt）
    if (fieldViewModel.hasLsb !== undefined) {
        fieldViewModel.hasLsb = false;
    }

    // 清除 Timestamp 单位换算
    if (fieldViewModel.hasTimestampConversion !== undefined) {
        fieldViewModel.hasTimestampConversion = false;
    }

    if (fieldViewModel.fieldType === 'Bitfield' && Array.isArray(fieldViewModel.subFields)) {
        fieldViewModel.subFields = fieldViewModel.subFields.map(subField => {
            const cloned = { ...subField };
            if (cloned.hasMaps !== undefined) {
                cloned.hasMaps = false;
                cloned.maps = [];
            }
            return cloned;
        });
    }

    if (fieldViewModel.fieldType === 'Struct' && Array.isArray(fieldViewModel.fields)) {
        fieldViewModel.fields = fieldViewModel.fields.map(child => stripBusinessLogic(child));
        if (fieldViewModel.fieldsNoLogic) {
            delete fieldViewModel.fieldsNoLogic;
        }
    }

    if (fieldViewModel.fieldType === 'Array' && fieldViewModel.element) {
        fieldViewModel.element = stripBusinessLogic(fieldViewModel.element);
        if (fieldViewModel.elementNoLogic) {
            delete fieldViewModel.elementNoLogic;
        }
    }

    if (fieldViewModel.fieldType === 'Command' && fieldViewModel.cases) {
        fieldViewModel.cases = Object.fromEntries(
            Object.entries(fieldViewModel.cases).map(([key, value]) => [key, stripBusinessLogic(value)])
        );
    }

    return fieldViewModel;
}

function cloneWithoutBusinessLogic(fieldViewModel) {
    const cloned = JSON.parse(JSON.stringify(fieldViewModel));
    return stripBusinessLogic(cloned);
}

/**
 * 构建单个字段的 Domain ViewModel（递归支持 Struct）
 *
 * @param {Object} field - 字段定义
 * @returns {Object|null} Domain ViewModel
 */
function buildDomainFieldViewModel(field, namingContext) {
    if (!field || !field.type) {
        return null;
    }

    switch (field.type) {
        case 'UnsignedInt':
            return buildUnsignedIntDomainViewModel(field);
        case 'Encode':
            return buildEncodeDomainViewModel(field);
        case 'Bitfield':
            return buildBitfieldDomainViewModel(field);
        case 'SignedInt':
            return buildSignedIntDomainViewModel(field);
        case 'Float':
            return buildFloatDomainViewModel(field);
        case 'MessageId':
            return buildMessageIdDomainViewModel(field);
        case 'Bcd':
            return buildBcdDomainViewModel(field);
        case 'Timestamp':
            return buildTimestampDomainViewModel(field);
        case 'String':
            return buildStringDomainViewModel(field);
        case 'Struct':
            return buildStructDomainViewModel(field, namingContext);
        case 'Array':
            return buildArrayDomainViewModel(field, buildDomainFieldViewModel, namingContext);
        case 'Command':
            return buildCommandDomainViewModel(field, buildDomainFieldViewModel, namingContext);
        case 'Padding':
            return buildPaddingDomainViewModel(field, namingContext);
        case 'Reserved':
            return buildReservedDomainViewModel(field, namingContext);
        case 'Checksum':
            return buildChecksumDomainViewModel(field);
        default:
            return null;
    }
}

/**
 * 构建单个 Struct 字段的 Domain ViewModel
 *
 * @param {Object} field - 字段定义
 * @returns {Object} Domain ViewModel
 */
function buildStructDomainViewModel(field, namingContext) {
    const validWhenVM = buildValidWhenViewModel(field.validWhen);
    const childViewModels = [];
    const childViewModelsNoLogic = [];

    if (Array.isArray(field.fields)) {
        for (const childField of field.fields) {
            const childViewModel = buildDomainFieldViewModel(childField, namingContext);
            if (childViewModel) {
                childViewModels.push(childViewModel);
                childViewModelsNoLogic.push(cloneWithoutBusinessLogic(childViewModel));
            }
        }
    }

    return {
        fieldName: field.fieldName,
        fieldType: 'Struct',
        description: field.description || '',

        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM,

        fields: childViewModels,
        fieldsNoLogic: childViewModelsNoLogic,
        fieldCount: childViewModels.length
    };
}

export {
    buildDomainFieldViewModel,
    buildStructDomainViewModel
};
