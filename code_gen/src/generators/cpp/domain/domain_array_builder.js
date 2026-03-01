/**
 * Array 字段的 Domain ViewModel 构建器
 *
 * 职责：将 Array 类型字段转换为 Domain ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - 禁止包含任何 C++ 关键字或语法片段
 * - 处理 validWhen 等业务属性（数组本身）
 * - 输入已在 config_parser 中完成校验
 */

import { buildValidWhenViewModel } from './domain_viewmodel_builder.js';

const WRAPPER_ELEMENT_TYPES = new Set(['Encode', 'Bitfield']);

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
 * 构建单个 Array 字段的 Domain ViewModel
 *
 * @param {Object} field - 字段定义对象
 * @param {Function} buildDomainFieldViewModel - 递归构建子字段的回调
 * @param {Object} namingContext - Padding/Reserved 命名上下文
 * @returns {Object} Domain ViewModel
 */
function buildArrayDomainViewModel(field, buildDomainFieldViewModel, namingContext) {
    const validWhenVM = buildValidWhenViewModel(field.validWhen);
    const elementViewModel = buildDomainFieldViewModel(field.element, namingContext);
    const elementNoLogic = elementViewModel ? cloneWithoutBusinessLogic(elementViewModel) : null;

    let lengthMode = 'static';
    if (field.countFromField !== undefined) {
        lengthMode = 'dynamic';
    } else if (field.bytesInTrailer !== undefined) {
        lengthMode = 'greedy';
    }

    return {
        fieldName: field.fieldName,
        fieldType: 'Array',
        description: field.description || '',

        hasValidWhen: validWhenVM !== null,
        validWhen: validWhenVM,

        lengthMode,
        count: field.count,
        countFromField: field.countFromField,
        bytesInTrailer: field.bytesInTrailer,

        element: elementViewModel,
        elementNoLogic,
        elementUsesWrapper: elementViewModel ? WRAPPER_ELEMENT_TYPES.has(elementViewModel.fieldType) : false
    };
}

export {
    buildArrayDomainViewModel
};
