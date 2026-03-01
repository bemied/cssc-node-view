/**
 * Software Filters
 *
 * 职责：为 Nunjucks 模板提供类型映射和命名转换
 *
 * 约束（来自 AGENTS.md）：
 * - 负责类型映射、命名转换、API 绑定
 * - 禁止生成控制流代码
 */

/**
 * dispatch.size → C++ 无符号整数类型
 *
 * @param {number} size - 字节数
 * @returns {string} C++ 类型名
 */
function messageIdCType(size) {
    switch (size) {
        case 1: return 'uint8_t';
        case 2: return 'uint16_t';
        case 4: return 'uint32_t';
        default: return 'uint16_t';
    }
}

/**
 * 抽象字节序 → C++ ByteOrder 枚举
 *
 * @param {string} byteOrder - 'big' | 'little'
 * @returns {string} C++ 枚举值
 */
function byteOrderToEnum(byteOrder) {
    return byteOrder === 'little' ? 'ByteOrder::Little' : 'ByteOrder::Big';
}

/**
 * 消息名称 → 短名称（全部小写，移除下划线/连字符/空格）
 *
 * @param {string} name - 消息名称
 * @returns {string} 短名称
 */
function toShortName(name) {
    return name.replace(/[-_\s]/g, '').toLowerCase();
}

/**
 * 注册 Software Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 */
function registerSoftwareFilters(env) {
    env.addFilter('messageIdCType', messageIdCType);
    env.addFilter('byteOrderToEnum', byteOrderToEnum);
    env.addFilter('toShortName', toShortName);
}

export {
    messageIdCType,
    byteOrderToEnum,
    toShortName,
    registerSoftwareFilters
};
