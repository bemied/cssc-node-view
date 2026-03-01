/**
 * 位域扩展器
 *
 * 职责：将 Bitfield subFields 扩展为模板元数据。
 *
 * 约束（来自 AGENTS.md）：
 * - 无 C++ 关键字或语法
 * - 纯数据转换
 * - 输入已在 config_parser 中完成校验
 */

/**
 * 扩展 Bitfield subFields。
 *
 * @param {Object} field - Bitfield 字段定义
 * @returns {Array} 扩展后的 subFields
 */
function expandBitfieldSubFields(field) {
    return field.subFields.map(subField => {
        const maps = Array.isArray(subField.maps) ? subField.maps.map(mapEntry => ({
            value: mapEntry.value,
            meaning: mapEntry.meaning
        })) : [];

        return {
            name: subField.name,
            startBit: subField.startBit,
            endBit: subField.endBit,
            bitLength: subField.endBit - subField.startBit + 1,
            hasMaps: maps.length > 0,
            maps,
            meaningFieldName: `${subField.name}_meaning`,
            hasUnit: !!subField.unit,
            unit: subField.unit || ''
        };
    });
}

export { expandBitfieldSubFields };
