/**
 * Config Preprocessor
 *
 * 职责：数据清洗 + 默认值补全
 *
 * 约束（来自 AGENTS.md）：
 * - 语言无关
 * - 不包含目标语言特定逻辑
 */

// ============================================================================
// 清洗函数
// ============================================================================

/**
 * 清洗字段中的无效节点
 *
 * 处理以下情况：
 * - validWhen.value 为 null 时，删除整个 validWhen 节点
 * - valueRange 为空数组时，删除整个 valueRange 节点
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径（用于日志输出）
 * @returns {Object} 清洗后的字段定义
 */
function sanitizeField(field, fieldPath = '') {
    const result = { ...field };

    // 处理 validWhen：如果 value 为 null，删除整个 validWhen 节点
    if (result.validWhen !== undefined) {
        if (result.validWhen.value === null || result.validWhen.value === undefined) {
            console.log(`[Config Parser] 警告: ${fieldPath || result.fieldName} 的 validWhen.value 为 null，已移除 validWhen 节点`);
            delete result.validWhen;
        }
    }

    // 处理 valueRange：如果是空数组，删除整个 valueRange 节点
    if (result.valueRange !== undefined) {
        if (Array.isArray(result.valueRange) && result.valueRange.length === 0) {
            console.log(`[Config Parser] 警告: ${fieldPath || result.fieldName} 的 valueRange 为空数组，已移除 valueRange 节点`);
            delete result.valueRange;
        }
    }

    // 处理 maps：如果是空数组，删除整个 maps 节点（用于 Encode 类型）
    if (result.maps !== undefined) {
        if (Array.isArray(result.maps) && result.maps.length === 0) {
            console.log(`[Config Parser] 警告: ${fieldPath || result.fieldName} 的 maps 为空数组，已移除 maps 节点`);
            delete result.maps;
        }
    }

    // 处理 Array 字段的长度属性：清理无效的 count/countFromField/bytesInTrailer
    // 业务上三选一，预处理阶段先移除无效值，再由 Schema 校验是否恰好剩余一个
    if (result.type === 'Array') {
        // count: null/undefined/非正整数 视为无效
        if (result.count !== undefined) {
            if (result.count === null || !Number.isInteger(result.count) || result.count < 1) {
                console.log(`[Config Parser] 警告: ${fieldPath || result.fieldName} 的 count 值无效 (${result.count})，已移除`);
                delete result.count;
            }
        }

        // countFromField: null/undefined/空字符串 视为无效
        if (result.countFromField !== undefined) {
            if (result.countFromField === null || result.countFromField === '') {
                console.log(`[Config Parser] 警告: ${fieldPath || result.fieldName} 的 countFromField 值无效，已移除`);
                delete result.countFromField;
            }
        }

        // bytesInTrailer: null/undefined/非非负整数 视为无效
        if (result.bytesInTrailer !== undefined) {
            if (result.bytesInTrailer === null || !Number.isInteger(result.bytesInTrailer) || result.bytesInTrailer < 0) {
                console.log(`[Config Parser] 警告: ${fieldPath || result.fieldName} 的 bytesInTrailer 值无效 (${result.bytesInTrailer})，已移除`);
                delete result.bytesInTrailer;
            }
        }
    }

    return result;
}

// ============================================================================
// 默认值补全
// ============================================================================

/**
 * 深度补全字段的默认值
 *
 * 注意：Ajv 的 useDefaults 已处理大部分情况，
 * 此函数用于处理 Ajv 无法自动处理的复杂场景
 *
 * @param {Object} field - 字段定义
 * @param {string} fieldPath - 字段路径（用于日志输出）
 * @returns {Object} 补全后的字段定义
 */
function preprocessField(field, fieldPath = '') {
    // 先清洗无效节点
    let result = sanitizeField(field, fieldPath);

    // =========================================================================
    // lsb/scale 处理策略（静默）
    // - lsb 仅在 SignedInt/UnsignedInt 生效；其它类型一律静默删除
    // - scale 为历史字段名：仅对 SignedInt/UnsignedInt 做 scale -> lsb 兼容映射
    // =========================================================================
    if (result.type === 'SignedInt' || result.type === 'UnsignedInt') {
        if (result.scale !== undefined) {
            if (result.lsb === undefined) {
                result.lsb = result.scale;
            }
            delete result.scale;
        }

        // lsb 启用策略：
        // - 未显式配置 / 值为空 / 值为 1.0 均视为“未启用”，统一删除 lsb
        //   （由下游基于 hasLsb 决定是否生成缩放换算逻辑）
        if (result.lsb === null || result.lsb === undefined) {
            delete result.lsb;
        } else if (typeof result.lsb === 'number' && Number.isFinite(result.lsb) && result.lsb === 1.0) {
            delete result.lsb;
        }
    } else {
        if (result.lsb !== undefined) {
            delete result.lsb;
        }
        if (result.scale !== undefined) {
            delete result.scale;
        }
    }

    // 某些字段类型不支持 defaultValue（Schema/Spec 要求），如出现则忽略以避免下游引入用户初始值
    if (
        (result.type === 'Timestamp' || result.type === 'Bitfield' || result.type === 'Encode' || result.type === 'Command' || result.type === 'MessageId') &&
        result.defaultValue !== undefined
    ) {
        console.log(`[Config Parser] 警告: ${fieldPath || result.fieldName} 的 defaultValue 不适用于 ${result.type}，已忽略 defaultValue`);
        delete result.defaultValue;
    }

    // 根据字段类型应用特定默认值
    switch (result.type) {
        case 'SignedInt':
        case 'UnsignedInt':
            break;

        case 'Float':
            // Float.byteLength 为派生属性：由 precision 推导
            // - float  -> 4 bytes
            // - double -> 8 bytes
            // 仅在缺失时补齐；如用户显式提供则不覆盖（由语义校验检查一致性）
            if (result.byteLength === undefined) {
                if (result.precision === 'double') {
                    result.byteLength = 8;
                } else if (result.precision === 'float') {
                    result.byteLength = 4;
                }
            }
            break;

        case 'Bcd':
            break;

        case 'String':
            if (result.encoding === undefined) {
                result.encoding = 'ASCII';
            }
            break;

        case 'Bitfield':
            // Bitfield 子字段：lsb/scale 静默删除（LSB 仅适用于整数类型）
            if (result.subFields && Array.isArray(result.subFields)) {
                result.subFields = result.subFields.map(sf => {
                    const cleaned = { ...sf };
                    if (cleaned.lsb !== undefined) {
                        delete cleaned.lsb;
                    }
                    if (cleaned.scale !== undefined) {
                        delete cleaned.scale;
                    }
                    return cleaned;
                });
            }
            break;

        case 'MessageId':
            if (result.fieldName === undefined) {
                result.fieldName = 'MessageId';
            }
            break;

        case 'Checksum':
            if (result.byteLength === undefined) {
                result.byteLength = 0;
            }
            if (result.rangeStartRef === undefined) {
                result.rangeStartRef = '';
            }
            if (result.rangeEndRef === undefined) {
                result.rangeEndRef = '';
            }
            if (result.parameters === undefined) {
                result.parameters = {};
            }
            break;

        case 'Struct':
            // 递归处理嵌套字段
            if (result.fields && Array.isArray(result.fields)) {
                const structPath = fieldPath ? `${fieldPath}.${result.fieldName}` : result.fieldName;
                result.fields = result.fields.map((f, i) => 
                    preprocessField(f, `${structPath}.fields[${i}]`)
                );
            }
            break;

        case 'Array':
            // 递归处理数组元素
            if (result.element) {
                const arrayPath = fieldPath ? `${fieldPath}.${result.fieldName}` : result.fieldName;
                result.element = preprocessField(result.element, `${arrayPath}.element`);
            }
            break;

        case 'Command':
            // 递归处理各分支
            if (result.cases && typeof result.cases === 'object') {
                const cmdPath = fieldPath ? `${fieldPath}.${result.fieldName}` : result.fieldName;
                result.cases = Object.fromEntries(
                    Object.entries(result.cases).map(([key, value]) => [
                        key,
                        preprocessField(value, `${cmdPath}.cases[${key}]`)
                    ])
                );
            }
            break;
    }

    return result;
}

/**
 * 预处理 Domain Model：清洗无效节点 + 补全默认值
 *
 * 清洗规则：
 * - validWhen.value 为 null 时，删除整个 validWhen 节点
 * - valueRange 为空数组时，删除整个 valueRange 节点
 *
 * @param {Object} domainModel - 原始 Domain Model
 * @returns {Object} 预处理后的 Domain Model
 */
function preprocessDomainModel(domainModel) {
    // 创建深拷贝避免修改原对象
    const result = JSON.parse(JSON.stringify(domainModel));

    // 根节点默认值（Ajv 已处理，此处做兜底）
    if (result.version === undefined) {
        result.version = '1.0';
    }
    if (result.defaultByteOrder === undefined) {
        result.defaultByteOrder = 'big';
    }
    if (result.direction === undefined) {
        result.direction = 'both';
    }

    // 递归处理所有字段
    if (result.fields && Array.isArray(result.fields)) {
        result.fields = result.fields.map((f, i) => 
            preprocessField(f, `fields[${i}]`)
        );
    }

    return result;
}

/**
 * 预处理软件级配置：清洗与补全嵌套协议
 *
 * @param {Object} softwareConfig - 软件级配置对象
 * @returns {Object} 预处理后的软件配置
 */
function preprocessSoftwareConfig(softwareConfig) {
    const result = JSON.parse(JSON.stringify(softwareConfig));

    if (result.version === undefined) {
        result.version = '1.0';
    }

    if (Array.isArray(result.connections)) {
        result.connections = result.connections.map((conn) => {
            const connCopy = { ...conn };
            if (connCopy && connCopy.messages && typeof connCopy.messages === 'object') {
                connCopy.messages = Object.fromEntries(
                    Object.entries(connCopy.messages).map(([key, value]) => {
                        if (value && typeof value === 'object') {
                            return [key, preprocessDomainModel(value)];
                        }
                        return [key, value];
                    })
                );
            }
            return connCopy;
        });
    }

    return result;
}

// ============================================================================
// 导出
// ============================================================================

export {
    sanitizeField,
    preprocessField,
    preprocessDomainModel,
    preprocessSoftwareConfig
};
