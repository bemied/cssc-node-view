/**
 * Facade ViewModel Builder
 *
 * 职责：构建 Facade 阶段的 ViewModel
 *
 * 约束（来自 AGENTS.md）：
 * - ViewModel 负责结构变换、上下文注入
 * - 禁止生成代码字符串
 * - 禁止包含目标语言关键字/语法片段
 */

import { getFixedFieldSize } from './facade_filters.js';

/**
 * 构建单个字段的 Facade ViewModel（递归支持 Struct/Array/Command）
 *
 * @param {Object} field - 字段定义
 * @returns {Object|null} Facade ViewModel
 */
function buildFacadeFieldViewModel(field) {
    if (!field || !field.type) {
        return null;
    }

    const fieldViewModel = {
        fieldName: field.fieldName,
        fieldType: field.type,
        byteLength: field.byteLength || 0
    };

    // Padding/Reserved 类型特殊处理
    if (field.type === 'Padding' || field.type === 'Reserved') {
        const hasBitLength = Number.isInteger(field.bitLength) && field.bitLength > 0;
        fieldViewModel.bitLength = hasBitLength ? field.bitLength : 0;
        fieldViewModel.hasBitLength = hasBitLength;
        fieldViewModel.storageByteLength = hasBitLength
            ? Math.ceil(field.bitLength / 8)
            : (field.byteLength || 0);
    }

    // String 类型特殊处理
    if (field.type === 'String') {
        fieldViewModel.length = field.length || 0;
        fieldViewModel.isVariableLength = (field.length === 0 || field.length === undefined);
    }

    // Array 类型特殊处理
    if (field.type === 'Array' && field.element) {
        fieldViewModel.lengthMode = field.count !== undefined
            ? 'static'
            : (field.countFromField !== undefined ? 'dynamic' : 'greedy');
        fieldViewModel.count = field.count;
        fieldViewModel.countFromField = field.countFromField;
        fieldViewModel.bytesInTrailer = field.bytesInTrailer;
        fieldViewModel.element = buildFacadeFieldViewModel(field.element);

        const elementFixedSize = getFixedFieldSize(field.element);
        fieldViewModel.elementFixedSize = elementFixedSize;
        fieldViewModel.elementIsFixed = Number.isInteger(elementFixedSize);
    }

    // Struct 类型递归处理子字段
    if (field.type === 'Struct' && Array.isArray(field.fields)) {
        fieldViewModel.fields = field.fields
            .map(buildFacadeFieldViewModel)
            .filter(Boolean);
        fieldViewModel.fieldCount = fieldViewModel.fields.length;
    }

    // Command 类型特殊处理：收集分支字段
    if (field.type === 'Command' && field.cases && typeof field.cases === 'object') {
        fieldViewModel.commandFieldName = `${field.fieldName}_command`;
        fieldViewModel.cases = Object.entries(field.cases)
            .map(([caseValue, caseConfig]) => {
                const caseViewModel = buildFacadeFieldViewModel(caseConfig);
                return caseViewModel
                    ? { value: caseValue, field: caseViewModel }
                    : null;
            })
            .filter(Boolean);
    }

    fieldViewModel.fixedSize = getFixedFieldSize(field);

    return fieldViewModel;
}

/**
 * 构建 Facade ViewModel
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @returns {Object} Facade ViewModel
 */
function buildFacadeViewModel(domainModel) {
    if (!domainModel) {
        throw new Error('[Facade Generator] domainModel 不能为空');
    }

    if (!domainModel.name || typeof domainModel.name !== 'string') {
        throw new Error('[Facade Generator] domainModel 必须包含有效的 name 属性');
    }

    // 构建简化的字段列表，用于计算序列化大小
    const fields = Array.isArray(domainModel.fields)
        ? domainModel.fields.map(buildFacadeFieldViewModel).filter(Boolean)
        : [];

    // 方向控制标志
    const direction = domainModel.direction || 'both';

    return {
        protocolName: domainModel.name,
        description: domainModel.description || '',
        version: domainModel.version || '1.0',
        byteOrder: domainModel.defaultByteOrder || 'big',
        fields: fields,

        // 方向控制：决定是否生成 serialize_* / deserialize_*
        canSerialize: direction === 'send' || direction === 'both',
        canDeserialize: direction === 'receive' || direction === 'both'
    };
}

export {
    buildFacadeFieldViewModel,
    buildFacadeViewModel
};
