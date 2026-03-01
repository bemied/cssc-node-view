/**
 * Raw Filters
 *
 * 职责：聚合注册入口，为 Nunjucks 模板提供类型映射和 API 绑定
 *
 * 约束（来自 AGENTS.md）：
 * - 负责类型映射（如 1 → uint8_t）
 * - 负责 API 绑定（抽象操作 → 运行时框架 API）
 * - 禁止生成控制流代码
 */

// 从子模块导入
import {
    byteLengthToCppType,
    precisionToCppType,
    formatFloatLiteral,
    rawFieldToCppType,
    byteOrderToEnum,
    registerRawTypeMappingFilters
} from './raw_type_mapping.js';

import {
    deserializeApi,
    serializeApi,
    paddingDeserializeApi,
    paddingSerializeApi,
    encodeDeserializeApi,
    encodeSerializeApi,
    registerRawSerializationApiFilters
} from './raw_serialization_api.js';

import {
    checksumReturnType,
    checksumCppClass,
    checksumConstructorArgs,
    checksumSetterCalls,
    registerRawChecksumFilters
} from './raw_checksum.js';

import {
    normalizeStructFieldName,
    toStructRawTypeName,
    toRawStructName,
    toFunctionPrefix,
    fieldTypeToTemplate,
    registerRawNamingFilters
} from './raw_naming.js';

/**
 * 注册所有 Raw Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 */
function registerRawFilters(env) {
    registerRawTypeMappingFilters(env);
    registerRawSerializationApiFilters(env);
    registerRawChecksumFilters(env);
    registerRawNamingFilters(env);
}

// 统一导出所有函数（保持向后兼容）
export {
    // Type Mapping
    byteLengthToCppType,
    precisionToCppType,
    formatFloatLiteral,
    rawFieldToCppType,
    byteOrderToEnum,
    // Serialization API
    deserializeApi,
    serializeApi,
    paddingDeserializeApi,
    paddingSerializeApi,
    encodeDeserializeApi,
    encodeSerializeApi,
    // Checksum
    checksumReturnType,
    checksumCppClass,
    checksumConstructorArgs,
    checksumSetterCalls,
    // Naming
    normalizeStructFieldName,
    toStructRawTypeName,
    toRawStructName,
    toFunctionPrefix,
    fieldTypeToTemplate,
    // Register
    registerRawFilters
};
