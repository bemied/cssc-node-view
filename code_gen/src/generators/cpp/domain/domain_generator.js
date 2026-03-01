/**
 * Domain Generator
 *
 * 职责：Domain 阶段入口，接收 Domain Model，输出 Domain 层代码文件
 *
 * 输出文件：
 * - {Protocol}_struct.h      - Domain 结构体头文件（纯数据定义，公开）
 * - {Protocol}_domain.h      - 内部转换函数声明（全局函数，内部使用）
 * - {Protocol}_domain.cpp    - 内部转换函数实现
 */

import nunjucks from 'nunjucks';
import path from 'path';
import fs from 'fs';
import { fileURLToPath } from 'url';
import { buildDomainViewModel } from './domain_viewmodel_builder.js';
import { registerDomainFilters } from './domain_filters.js';

// 获取当前模块目录
const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

/**
 * 创建并配置 Nunjucks 环境
 *
 * @param {Array} protocolFields - 原始协议字段定义数组
 * @returns {Object} 配置好的 Nunjucks 环境
 */
function createNunjucksEnv(protocolFields) {
    const templatesDir = path.join(__dirname, 'templates');

    const env = nunjucks.configure(templatesDir, {
        autoescape: false,
        trimBlocks: true,
        lstripBlocks: true
    });

    // 注册 Domain Filters（传入协议字段定义，供 validWhen 路径解析使用）
    registerDomainFilters(env, protocolFields);

    return env;
}

/**
 * 生成 Domain 层代码
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @param {Object} options - 生成选项
 * @param {string} options.outputDir - 输出目录
 * @returns {Object} 生成结果，包含文件路径和内容
 */
function generateDomainCode(domainModel, options = {}) {
    const { outputDir = '.' } = options;

    // 构建 ViewModel
    const viewModel = buildDomainViewModel(domainModel);

    // 创建 Nunjucks 环境（传入原始字段定义，供 validWhen 路径解析使用）
    const env = createNunjucksEnv(domainModel.fields);

    // 生成文件名
    const protocolNameSnake = viewModel.protocolName
        .replace(/[-\s]/g, '_')
        .toLowerCase();

    const headerFileName = `${protocolNameSnake}_struct.h`;
    const convertHeaderFileName = `${protocolNameSnake}_domain.h`;
    const implFileName = `${protocolNameSnake}_domain.cpp`;

    // 渲染结构体头文件（纯数据定义）
    const headerContent = env.render('domain_header.h.njk', viewModel);

    // 渲染内部转换函数声明头文件
    const convertHeaderContent = env.render('domain_convert_header.h.njk', viewModel);

    // 渲染转换函数实现文件
    const implContent = env.render('domain_impl.cpp.njk', viewModel);

    return {
        files: [
            {
                fileName: headerFileName,
                filePath: path.join(outputDir, headerFileName),
                content: headerContent
            },
            {
                fileName: convertHeaderFileName,
                filePath: path.join(outputDir, convertHeaderFileName),
                content: convertHeaderContent
            },
            {
                fileName: implFileName,
                filePath: path.join(outputDir, implFileName),
                content: implContent
            }
        ],
        viewModel
    };
}

/**
 * 生成并写入 Domain 层代码文件
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @param {Object} options - 生成选项
 * @returns {Object} 生成结果
 */
function generateAndWriteDomainCode(domainModel, options = {}) {
    const result = generateDomainCode(domainModel, options);

    // 确保输出目录存在
    const { outputDir = '.' } = options;
    if (!fs.existsSync(outputDir)) {
        fs.mkdirSync(outputDir, { recursive: true });
    }

    // 写入文件
    for (const file of result.files) {
        fs.writeFileSync(file.filePath, file.content, 'utf-8');
        console.log(`[Domain Generator] 已生成: ${file.filePath}`);
    }

    return result;
}

export {
    createNunjucksEnv,
    generateDomainCode,
    generateAndWriteDomainCode
};
