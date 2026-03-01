/**
 * Domain Filters
 *
 * 职责：聚合注册入口，为 Nunjucks 模板提供类型映射和 API 绑定
 *
 * 约束（来自 AGENTS.md）：
 * - 负责类型映射
 * - 负责 API 绑定（抽象操作 → 运行时框架 API）
 * - 禁止生成控制流代码
 */

// 从子模块导入
import {
    byteLengthToCppType,
    precisionToCppType,
    formatFloatLiteral,
    encodeValueType,
    domainFieldToCppType,
    domainFieldToRawCppType,
    registerDomainTypeMappingFilters
} from './domain_type_mapping.js';

import {
    normalizeStructFieldName,
    toStructDomainTypeName,
    toStructRawTypeName,
    toDomainStructName,
    toRawStructName,
    toFunctionPrefix,
    toValidFlagName,
    fieldTypeToTemplate,
    registerDomainNamingFilters
} from './domain_naming.js';

import {
    validateRangeApi,
    paddingBitFillApi,
    timestampUnitToNanosApi,
    timestampNanosToUnitApi,
    createValidWhenAccessPathBuilder,
    resolveValidWhenPath,
    registerDomainApiBindingFilters
} from './domain_api_binding.js';

/**
 * 注册所有 Domain Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 * @param {Array} protocolFields - 原始协议字段定义数组
 */
function registerDomainFilters(env, protocolFields) {
    registerDomainTypeMappingFilters(env);
    registerDomainNamingFilters(env);
    registerDomainApiBindingFilters(env, protocolFields);
}

// 统一导出所有函数（保持向后兼容）
export {
    // Type Mapping
    byteLengthToCppType,
    precisionToCppType,
    formatFloatLiteral,
    encodeValueType,
    domainFieldToCppType,
    domainFieldToRawCppType,
    // Naming
    normalizeStructFieldName,
    toStructDomainTypeName,
    toStructRawTypeName,
    toDomainStructName,
    toRawStructName,
    toFunctionPrefix,
    toValidFlagName,
    fieldTypeToTemplate,
    // API Binding
    validateRangeApi,
    paddingBitFillApi,
    timestampUnitToNanosApi,
    timestampNanosToUnitApi,
    createValidWhenAccessPathBuilder,
    resolveValidWhenPath,
    // Register
    registerDomainFilters
};
