/**
 * Config Parser
 *
 * 职责：读取原始 JSON，验证 Schema，补全默认值，输出纯净的 Domain Model
 *
 * 硬性约束（来自 AGENTS.md 4.2）：
 * - 绝对禁止包含任何目标语言（C++, Python）的特定逻辑
 * - 必须是语言无关的
 * - 必须包含输入校验逻辑（使用 domain_model_schema.js 进行校验）
 */

import fs from 'fs';
import Ajv from 'ajv';
import domainModelSchema from './domain_model_schema.js';
import { preprocessDomainModel, preprocessSoftwareConfig } from './config_preprocessor.js';
import { validateSemanticRules } from './config_semantic_validators.js';

// ============================================================================
// Ajv 实例配置
// ============================================================================

/**
 * 创建并配置 Ajv 实例
 *
 * 配置说明：
 * - allErrors: true  - 收集所有错误，而非遇到第一个就停止
 * - useDefaults: true - 自动填充 Schema 中定义的默认值
 * - strict: false - 关闭严格模式以支持递归 Schema
 */
function createAjvInstance() {
    const ajv = new Ajv({
        allErrors: true,
        useDefaults: true,
        strict: false,
        // 支持递归引用
        allowUnionTypes: true
    });

    return ajv;
}

// 全局 Ajv 实例
const ajv = createAjvInstance();

// 编译 Domain Model Schema
const validateDomainModel = ajv.compile(domainModelSchema);

// ============================================================================
// 文件读取
// ============================================================================

/**
 * 读取 JSON 配置文件
 *
 * @param {string} filePath - JSON 文件路径
 * @returns {Object} 解析后的 JSON 对象
 * @throws {Error} 文件不存在或 JSON 解析失败
 */
function readJsonFile(filePath) {
    // 检查文件是否存在
    if (!fs.existsSync(filePath)) {
        throw new Error(`[Config Parser] 配置文件不存在: ${filePath}`);
    }

    // 读取文件内容
    let content;
    try {
        content = fs.readFileSync(filePath, 'utf-8');
    } catch (err) {
        throw new Error(`[Config Parser] 无法读取配置文件: ${filePath}\n原因: ${err.message}`);
    }

    // 解析 JSON
    let jsonData;
    try {
        jsonData = JSON.parse(content);
    } catch (err) {
        throw new Error(`[Config Parser] JSON 解析失败: ${filePath}\n原因: ${err.message}`);
    }

    return jsonData;
}

// ============================================================================
// Schema 校验
// ============================================================================

/**
 * 格式化 Ajv 校验错误为可读字符串
 *
 * @param {Array} errors - Ajv 错误数组
 * @returns {string} 格式化的错误信息
 */
function formatValidationErrors(errors) {
    if (!errors || errors.length === 0) {
        return '未知校验错误';
    }

    return errors.map((err, index) => {
        const path = err.instancePath || '(根节点)';
        const message = err.message || '校验失败';
        const params = err.params ? JSON.stringify(err.params) : '';

        return `  ${index + 1}. 路径: ${path}\n     错误: ${message}\n     参数: ${params}`;
    }).join('\n\n');
}

/**
 * 校验配置数据是否符合 Domain Model Schema
 *
 * @param {Object} data - 待校验的配置数据
 * @throws {Error} 校验失败时抛出详细错误
 */
function validateConfig(data) {
    const valid = validateDomainModel(data);

    if (!valid) {
        const errorDetails = formatValidationErrors(validateDomainModel.errors);
        throw new Error(
            `[Config Parser] 配置校验失败:\n\n${errorDetails}\n\n` +
            `提示: 请检查配置文件是否符合 Domain Model Schema 定义`
        );
    }
}

// ============================================================================
// 主解析函数
// ============================================================================

/**
 * 解析配置文件并返回 Domain Model
 *
 * 处理流程：
 * 1. 读取 JSON 文件
 * 2. 预处理：清洗无效节点 + 补全默认值
 * 3. 使用 Schema 进行校验
 * 4. 返回纯净的 Domain Model
 *
 * @param {string} filePath - 配置文件路径
 * @returns {Object} 解析后的 Domain Model
 * @throws {Error} 文件读取失败、JSON 解析失败或校验失败
 */
function parseConfig(filePath) {
    // 1. 读取 JSON 文件
    const rawData = readJsonFile(filePath);

    // 2. 预处理：清洗无效节点 + 补全默认值
    const isSoftwareConfig = rawData && typeof rawData === 'object' &&
        (rawData.softwareName !== undefined || Array.isArray(rawData.connections));
    const domainModel = isSoftwareConfig
        ? preprocessSoftwareConfig(rawData)
        : preprocessDomainModel(rawData);

    // 3. Schema 校验
    validateConfig(domainModel);

    // 4. 语义校验
    validateSemanticRules(domainModel);

    // 5. 返回纯净的 Domain Model
    return domainModel;
}

/**
 * 解析配置字符串并返回 Domain Model
 *
 * @param {string} jsonString - JSON 字符串
 * @returns {Object} 解析后的 Domain Model
 * @throws {Error} JSON 解析失败或校验失败
 */
function parseConfigFromString(jsonString) {
    // 解析 JSON
    let rawData;
    try {
        rawData = JSON.parse(jsonString);
    } catch (err) {
        throw new Error(`[Config Parser] JSON 解析失败: ${err.message}`);
    }

    // 预处理：清洗无效节点 + 补全默认值
    const isSoftwareConfig = rawData && typeof rawData === 'object' &&
        (rawData.softwareName !== undefined || Array.isArray(rawData.connections));
    const domainModel = isSoftwareConfig
        ? preprocessSoftwareConfig(rawData)
        : preprocessDomainModel(rawData);

    // Schema 校验
    validateConfig(domainModel);

    // 语义校验
    validateSemanticRules(domainModel);

    return domainModel;
}

/**
 * 验证配置数据（不抛出异常）
 *
 * @param {Object} data - 待校验的配置数据
 * @returns {Object} 校验结果 { valid: boolean, errors: Array|null }
 */
function validateConfigSilent(data) {
    const valid = validateDomainModel(data);
    return {
        valid,
        errors: valid ? null : validateDomainModel.errors
    };
}

// ============================================================================
// 导出
// ============================================================================

export {
    parseConfig,
    parseConfigFromString,
    validateConfig,
    validateConfigSilent,
    preprocessDomainModel,
    readJsonFile,
    formatValidationErrors
};

export default parseConfig;
