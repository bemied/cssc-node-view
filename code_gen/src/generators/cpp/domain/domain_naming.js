/**
 * Domain Naming
 *
 * 职责：命名规则转换（协议名/字段名 → C++ 命名）
 *
 * 约束（来自 AGENTS.md）：
 * - 负责命名转换
 * - 禁止生成控制流代码
 */

/**
 * 规范化结构体字段名（保留下划线，仅首字母大写）
 * 注意：Raw/Domain 各自保留副本以满足阶段自包含，修改需同步
 *
 * @param {string} fieldName - 结构体字段名
 * @returns {string} 规范化后的名称
 */
function normalizeStructFieldName(fieldName) {
    if (!fieldName || typeof fieldName !== 'string') {
        return '';
    }

    const normalized = fieldName.replace(/[-\s]/g, '_');
    return normalized.replace(/^(.)/, (_, c) => c.toUpperCase());
}

/**
 * 生成 Domain 层嵌套结构体类型名
 *
 * @param {string} protocolName - 协议名称
 * @param {string} fieldName - 结构体字段名
 * @returns {string} Domain 结构体类型名
 */
function toStructDomainTypeName(protocolName, fieldName) {
    const normalizedProtocolName = protocolName.replace(/[-\s]/g, '_');
    return `${normalizedProtocolName}_${normalizeStructFieldName(fieldName)}`;
}

/**
 * 生成 Raw 层嵌套结构体类型名
 *
 * @param {string} protocolName - 协议名称
 * @param {string} fieldName - 结构体字段名
 * @returns {string} Raw 结构体类型名
 */
function toStructRawTypeName(protocolName, fieldName) {
    const normalizedProtocolName = protocolName.replace(/[-\s]/g, '_');
    return `${normalizedProtocolName}_${normalizeStructFieldName(fieldName)}_Raw`;
}

/**
 * 将协议名称转换为 C++ Domain 结构体名称（PascalCase + Result 后缀）
 *
 * @param {string} protocolName - 协议名称
 * @returns {string} Domain 结构体名称
 */
function toDomainStructName(protocolName) {
    // 保留协议名称原样（仅替换空格/连字符），添加 _Result 后缀
    // 例：NewMessage_struct_7 -> NewMessage_struct_7_Result
    const normalizedProtocolName = protocolName.replace(/[-\s]/g, '_');
    return `${normalizedProtocolName}_Result`;
}

/**
 * 将协议名称转换为 C++ Raw 结构体名称（PascalCase + _Raw 后缀）
 *
 * @param {string} protocolName - 协议名称
 * @returns {string} Raw 结构体名称
 */
function toRawStructName(protocolName) {
    const normalizedProtocolName = protocolName.replace(/[-\s]/g, '_');
    return `${normalizedProtocolName}_Raw`;
}

/**
 * 将协议名称转换为 C++ 函数名称前缀（snake_case）
 *
 * @param {string} protocolName - 协议名称
 * @returns {string} 函数名称前缀
 */
function toFunctionPrefix(protocolName) {
    // 转换为 lower_case，并保留原有下划线分隔（不拆分 CamelCase）
    // 例：NewMessage_struct_7 -> newmessage_struct_7
    return protocolName
        .replace(/[-\s]/g, '_')
        .toLowerCase();
}

/**
 * 生成字段的 valid 标志名称
 *
 * @param {string} fieldName - 字段名称
 * @returns {string} valid 标志名称
 */
function toValidFlagName(fieldName) {
    return `${fieldName}_valid`;
}

/**
 * 将字段类型转换为模板文件名（PascalCase -> snake_case）
 *
 * @param {string} fieldType - 字段类型 (UnsignedInt, SignedInt, etc.)
 * @returns {string} 模板文件名（不含扩展名）
 * @example
 *   'UnsignedInt' -> 'unsigned_int'
 *   'MessageId' -> 'message_id'
 */
function fieldTypeToTemplate(fieldType) {
    return fieldType
        .replace(/([a-z])([A-Z])/g, '$1_$2')
        .toLowerCase();
}

/**
 * 注册 Domain Naming Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 */
function registerDomainNamingFilters(env) {
    env.addFilter('toStructDomainTypeName', toStructDomainTypeName);
    env.addFilter('toStructRawTypeName', toStructRawTypeName);
    env.addFilter('toDomainStructName', toDomainStructName);
    env.addFilter('toRawStructName', toRawStructName);
    env.addFilter('toFunctionPrefix', toFunctionPrefix);
    env.addFilter('toValidFlagName', toValidFlagName);
    env.addFilter('fieldTypeToTemplate', fieldTypeToTemplate);
}

export {
    normalizeStructFieldName,
    toStructDomainTypeName,
    toStructRawTypeName,
    toDomainStructName,
    toRawStructName,
    toFunctionPrefix,
    toValidFlagName,
    fieldTypeToTemplate,
    registerDomainNamingFilters
};
