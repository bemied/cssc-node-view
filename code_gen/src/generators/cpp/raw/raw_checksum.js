/**
 * Raw Checksum
 *
 * 职责：Checksum 算法配置与 API 绑定
 *
 * 约束（来自 AGENTS.md）：
 * - 负责 API 绑定（抽象操作 → 运行时框架 API）
 * - 禁止生成控制流代码
 */

import { getChecksumAlgorithm } from './checksum_registry.js';

/**
 * 获取 Checksum 算法配置
 *
 * @param {string} algorithm - 算法名称
 * @returns {Object} 算法配置
 * @throws {Error} 不支持的算法
 */
function getChecksumAlgorithmConfig(algorithm) {
    const config = getChecksumAlgorithm(algorithm);
    if (!config) {
        throw new Error(`[Raw][Checksum] Unsupported algorithm: ${algorithm}`);
    }
    return config;
}

/**
 * 获取 Checksum 返回类型
 *
 * @param {string} algorithm - 算法名称
 * @returns {string} C++ 返回类型
 */
function checksumReturnType(algorithm) {
    return getChecksumAlgorithmConfig(algorithm).returnType;
}

/**
 * 获取 Checksum C++ 类名
 *
 * @param {string} algorithm - 算法名称
 * @returns {string} C++ 类名
 */
function checksumCppClass(algorithm) {
    return getChecksumAlgorithmConfig(algorithm).cppClass;
}

/**
 * 构建 Checksum 构造函数参数
 *
 * @param {string} algorithm - 算法名称
 * @param {Object} parameters - 用户提供的参数
 * @returns {string} C++ 构造函数参数字符串
 * @throws {Error} 缺少必需参数
 */
function checksumConstructorArgs(algorithm, parameters = {}) {
    const config = getChecksumAlgorithmConfig(algorithm);
    if (!Array.isArray(config.required) || config.required.length === 0) {
        return '';
    }

    const args = [];
    for (const req of config.required) {
        const name = req.name;
        let value;
        if (config.fixedParams && config.fixedParams[name] !== undefined) {
            value = config.fixedParams[name];
        } else if (parameters && parameters[name] !== undefined) {
            value = parameters[name];
        } else {
            throw new Error(`[Raw][Checksum] Missing required parameter "${name}" for algorithm "${algorithm}"`);
        }
        args.push(value);
    }
    return args.join(', ');
}

/**
 * 构建 Checksum setter 调用
 *
 * @param {string} algorithm - 算法名称
 * @param {Object} parameters - 用户提供的参数
 * @returns {string} C++ setter 调用代码
 */
function checksumSetterCalls(algorithm, parameters = {}) {
    const config = getChecksumAlgorithmConfig(algorithm);
    const optional = config.optional || {};
    const lines = [];

    for (const [name, meta] of Object.entries(optional)) {
        let value;
        if (config.fixedParams && config.fixedParams[name] !== undefined) {
            value = config.fixedParams[name];
        } else if (parameters && parameters[name] !== undefined) {
            value = parameters[name];
        } else {
            value = meta.default;
        }

        if (value !== undefined && value !== null) {
            lines.push(`checker.${meta.setter}(${value});`);
        }
    }

    return lines.join('\n');
}

/**
 * 注册 Raw Checksum Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 */
function registerRawChecksumFilters(env) {
    env.addFilter('checksumReturnType', checksumReturnType);
    env.addFilter('checksumCppClass', checksumCppClass);
    env.addFilter('checksumConstructorArgs', checksumConstructorArgs);
    env.addFilter('checksumSetterCalls', checksumSetterCalls);
}

export {
    getChecksumAlgorithmConfig,
    checksumReturnType,
    checksumCppClass,
    checksumConstructorArgs,
    checksumSetterCalls,
    registerRawChecksumFilters
};
