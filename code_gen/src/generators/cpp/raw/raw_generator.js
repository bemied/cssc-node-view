/**
 * Raw Generator
 *
 * 职责：Raw 阶段入口，接收 Domain Model，输出 Raw 层代码文件
 *
 * 输出文件：
 * - {Protocol}_raw.h  - Raw 结构体头文件
 * - {Protocol}_raw.cpp - 序列化/反序列化实现（可选）
 */

import nunjucks from 'nunjucks';
import path from 'path';
import fs from 'fs';
import { fileURLToPath } from 'url';
import { buildRawViewModel } from './raw_viewmodel_builder.js';
import { registerRawFilters } from './raw_filters.js';

// 获取当前模块目录
const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

/**
 * 创建并配置 Nunjucks 环境
 *
 * @returns {Object} 配置好的 Nunjucks 环境
 */
function createNunjucksEnv() {
    const templatesDir = path.join(__dirname, 'templates');

    const env = nunjucks.configure(templatesDir, {
        autoescape: false,  // 生成代码不需要 HTML 转义
        trimBlocks: true,
        lstripBlocks: true
    });

    // 注册 Raw Filters
    registerRawFilters(env);

    return env;
}

/**
 * 生成 Raw 层代码
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @param {Object} options - 生成选项
 * @param {string} options.outputDir - 输出目录
 * @param {boolean} options.generateImpl - 是否生成实现文件（默认 true）
 * @returns {Object} 生成结果，包含文件路径和内容
 */
function generateRawCode(domainModel, options = {}) {
    const { outputDir = '.', generateImpl = true } = options;

    // 构建 ViewModel
    const viewModel = buildRawViewModel(domainModel);

    // 创建 Nunjucks 环境
    const env = createNunjucksEnv();

    // 生成文件名
    const protocolNameSnake = viewModel.protocolName
        .replace(/[-\s]/g, '_')
        .toLowerCase();

    const headerFileName = `${protocolNameSnake}_raw.h`;
    const implFileName = `${protocolNameSnake}_raw.cpp`;

    // 渲染头文件
    const headerContent = env.render('raw_header.h.njk', viewModel);

    const result = {
        files: [
            {
                fileName: headerFileName,
                filePath: path.join(outputDir, headerFileName),
                content: headerContent
            }
        ],
        viewModel
    };

    // 渲染实现文件（如果需要）
    if (generateImpl) {
        const implContent = env.render('raw_impl.cpp.njk', viewModel);
        result.files.push({
            fileName: implFileName,
            filePath: path.join(outputDir, implFileName),
            content: implContent
        });
    }

    return result;
}

/**
 * 生成并写入 Raw 层代码文件
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @param {Object} options - 生成选项
 * @returns {Object} 生成结果
 */
function generateAndWriteRawCode(domainModel, options = {}) {
    const result = generateRawCode(domainModel, options);

    // 确保输出目录存在
    const { outputDir = '.' } = options;
    if (!fs.existsSync(outputDir)) {
        fs.mkdirSync(outputDir, { recursive: true });
    }

    // 写入文件
    for (const file of result.files) {
        fs.writeFileSync(file.filePath, file.content, 'utf-8');
        console.log(`[Raw Generator] 已生成: ${file.filePath}`);
    }

    return result;
}

export {
    createNunjucksEnv,
    generateRawCode,
    generateAndWriteRawCode
};
