/**
 * Facade Generator
 *
 * 职责：Facade 阶段入口，提供一键式编解码接口
 *
 * 输出文件：
 * - {Protocol}_codec.h   - 编解码接口头文件（Umbrella Header，包含 struct 定义）
 * - {Protocol}_codec.cpp - 编解码接口实现文件
 */

import nunjucks from 'nunjucks';
import path from 'path';
import fs from 'fs';
import { fileURLToPath } from 'url';
import { registerFacadeFilters } from './facade_filters.js';
import { buildFacadeViewModel } from './facade_viewmodel_builder.js';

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
        autoescape: false,
        trimBlocks: true,
        lstripBlocks: true
    });

    registerFacadeFilters(env);

    return env;
}

/**
 * 生成 Facade 层代码
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @param {Object} options - 生成选项
 * @param {string} options.outputDir - 输出目录
 * @returns {Object} 生成结果
 */
function generateFacadeCode(domainModel, options = {}) {
    const { outputDir = '.' } = options;

    // 构建 ViewModel
    const viewModel = buildFacadeViewModel(domainModel);

    // 创建 Nunjucks 环境
    const env = createNunjucksEnv();

    // 生成文件名
    const protocolNameSnake = viewModel.protocolName
        .replace(/[-\s]/g, '_')
        .toLowerCase();

    const headerFileName = `${protocolNameSnake}_codec.h`;
    const implFileName = `${protocolNameSnake}_codec.cpp`;

    // 渲染头文件（Umbrella Header）
    const headerContent = env.render('codec_header.h.njk', viewModel);

    // 渲染实现文件
    const implContent = env.render('codec_impl.cpp.njk', viewModel);

    return {
        files: [
            {
                fileName: headerFileName,
                filePath: path.join(outputDir, headerFileName),
                content: headerContent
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
 * 生成并写入 Facade 层代码文件
 *
 * @param {Object} domainModel - 解析后的 Domain Model
 * @param {Object} options - 生成选项
 * @returns {Object} 生成结果
 */
function generateAndWriteFacadeCode(domainModel, options = {}) {
    const result = generateFacadeCode(domainModel, options);

    // 确保输出目录存在
    const { outputDir = '.' } = options;
    if (!fs.existsSync(outputDir)) {
        fs.mkdirSync(outputDir, { recursive: true });
    }

    // 写入文件
    for (const file of result.files) {
        fs.writeFileSync(file.filePath, file.content, 'utf-8');
        console.log(`[Facade Generator] 已生成: ${file.filePath}`);
    }

    return result;
}

export {
    createNunjucksEnv,
    buildFacadeViewModel,
    generateFacadeCode,
    generateAndWriteFacadeCode
};
