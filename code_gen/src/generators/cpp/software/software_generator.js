/**
 * Software Generator（统一编排器）
 *
 * 职责：软件级代码生成统一入口
 * - 从所有 connection 子目录收集协议文件到统一的 protocol/ 子目录
 * - 复制静态公共文件（export.h）
 * - 生成 MessageService 架构文件（MessageIDs.h、MessageService.h/cpp、CMakeLists.txt、main.cpp）
 *
 * 输入：完整的 softwareConfig（包含 connections 数组）
 * 执行粒度：整个 software 执行一次
 * 前置条件：所有 per-protocol 代码（raw/domain/facade）已生成完毕
 *
 * 接口契约（来自 src/index.js）：
 *   generateAndWriteSoftwareCode(softwareConfig, { outputDir })
 *   返回 { files: Array<{fileName, filePath, content}> }
 */

import nunjucks from 'nunjucks';
import path from 'path';
import fs from 'fs';
import { fileURLToPath } from 'url';
import { buildSoftwareViewModel } from './software_viewmodel_builder.js';
import { registerSoftwareFilters } from './software_filters.js';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

/** Step 1 生成的协议文件匹配后缀 */
const PROTOCOL_FILE_SUFFIXES = [
    '_raw.h', '_raw.cpp',
    '_struct.h',
    '_domain.h', '_domain.cpp',
    '_domain_internal.h', '_domain_convert.cpp',
    '_codec.h', '_codec.cpp'
];

/** 运行时头文件（protocol_raw.h 等，也需要移入 protocol/） */
const PROTOCOL_STANDALONE_FILES = [
    'protocol_raw.h',
    'protocol_types.h',
    'protocol_timestamp.h'
];

function createNunjucksEnv() {
    const templatesDir = path.join(__dirname, 'templates');
    const env = nunjucks.configure(templatesDir, {
        autoescape: false,
        trimBlocks: true,
        lstripBlocks: true
    });
    registerSoftwareFilters(env);
    return env;
}

/**
 * 判断文件是否为 Step 1 生成的协议文件
 */
function isProtocolFile(fileName) {
    if (PROTOCOL_STANDALONE_FILES.includes(fileName)) {
        return true;
    }
    return PROTOCOL_FILE_SUFFIXES.some(suffix => fileName.endsWith(suffix));
}

/**
 * 从 software 目录收集协议文件到 protocol/ 子目录
 * 包括 Step 1 生成的协议文件和 postprocess 安装的 protocol_*.h
 *
 * @param {string} softwareDir - software 输出根目录
 * @returns {string[]} 移动后的文件路径列表
 */
function collectProtocolFiles(softwareDir) {
    const protocolDir = path.join(softwareDir, 'protocol');
    if (!fs.existsSync(protocolDir)) {
        fs.mkdirSync(protocolDir, { recursive: true });
    }

    const movedFiles = [];
    const entries = fs.readdirSync(softwareDir);

    for (const entry of entries) {
        if (entry === 'protocol') continue;
        if (!isProtocolFile(entry)) continue;

        const srcPath = path.join(softwareDir, entry);
        const destPath = path.join(protocolDir, entry);

        if (fs.statSync(srcPath).isFile()) {
            fs.renameSync(srcPath, destPath);
            movedFiles.push(destPath);
            console.log(`[Software Generator] 移动: ${entry} → protocol/`);
        }
    }

    return movedFiles;
}

/**
 * 最终清理：将根目录的 protocol_*.h 移到 protocol/
 * 这些文件是 postprocess 安装的，需要在最后移动
 *
 * @param {string} softwareDir - software 输出根目录
 */
function finalCleanup(softwareDir) {
    const protocolDir = path.join(softwareDir, 'protocol');

    for (const fileName of PROTOCOL_STANDALONE_FILES) {
        const srcPath = path.join(softwareDir, fileName);
        const destPath = path.join(protocolDir, fileName);

        if (fs.existsSync(srcPath)) {
            fs.renameSync(srcPath, destPath);
            console.log(`[Software Generator] 清理: ${fileName} → protocol/`);
        }
    }
}

/**
 * 生成软件级全部代码
 *
 * @param {Object} softwareConfig - 完整的软件级配置
 * @param {Object} options
 * @param {string} options.outputDir - 软件级输出根目录（已包含 softwareName）
 * @returns {{ files: Array<{fileName, filePath, content}> }}
 */
function generateAndWriteSoftwareCode(softwareConfig, options = {}) {
    const { outputDir = '.' } = options;

    if (!softwareConfig || !softwareConfig.softwareName) {
        throw new Error('[Software Generator] softwareConfig.softwareName 不能为空');
    }

    const env = createNunjucksEnv();
    const allFiles = [];

    if (!fs.existsSync(outputDir)) {
        fs.mkdirSync(outputDir, { recursive: true });
    }

    // Step 2a: 收集协议文件到 protocol/
    collectProtocolFiles(outputDir);

    // Step 2b: 复制静态公共文件（内容固定，无需模板渲染）
    const commonFilesDir = path.join(__dirname, 'common_files');
    const staticFiles = ['export.h'];

    for (const fileName of staticFiles) {
        const srcPath = path.join(commonFilesDir, fileName);
        const destPath = path.join(outputDir, fileName);
        fs.copyFileSync(srcPath, destPath);
        const content = fs.readFileSync(destPath, 'utf-8');
        allFiles.push({ fileName, filePath: destPath, content });
        console.log(`[Software Generator] 已复制: ${destPath}`);
    }

    // Step 2c: 构建整个 software 的 ViewModel 并渲染模板
    const vm = buildSoftwareViewModel(softwareConfig);

    const templates = [
        { template: 'message_ids.h.njk', fileName: 'MessageIDs.h' },
        { template: 'message_service.h.njk', fileName: 'MessageService.h' },
        { template: 'message_service.cpp.njk', fileName: 'MessageService.cpp' },
        { template: 'cmake_lists.txt.njk', fileName: 'CMakeLists.txt' },
        { template: 'main.cpp.njk', fileName: 'main.cpp' }
    ];

    for (const { template, fileName } of templates) {
        const content = env.render(template, vm);
        const filePath = path.join(outputDir, fileName);
        fs.writeFileSync(filePath, content, 'utf-8');
        allFiles.push({ fileName, filePath, content });
        console.log(`[Software Generator] 已生成: ${filePath}`);
    }

    return { files: allFiles };
}

export { generateAndWriteSoftwareCode };
