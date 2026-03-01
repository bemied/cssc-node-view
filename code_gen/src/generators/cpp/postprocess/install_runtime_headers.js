/**
 * Install Runtime Headers (C++ Runtime Framework Headers)
 *
 * 职责：
 * - 递归遍历输出目录下的所有文件夹
 * - 扫描每个文件夹中的 .h/.cpp 文件是否有 `#include "protocol_*.h"` 引用
 * - 将被引用到的运行时框架头文件从 `protocol_parser_framework/` 复制到该文件夹
 *
 * 设计动机：
 * - 生成产物模板中使用 `#include "protocol_*.h"`（无子目录），因此需要这些头文件在同一目录可见
 * - "按需"通过扫描生成内容来自动推导依赖，避免把头文件列表硬编码在入口流程里
 * - 与文件移动前后无关，完全基于实际的文件内容和位置来决定安装位置
 */

import fs from 'fs';
import path from 'path';
import { fileURLToPath } from 'url';

// 获取当前模块目录（ESM）
const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const DEFAULT_FRAMEWORK_DIR = path.join(__dirname, '..', 'protocol_parser_framework');

/**
 * 从文件内容中提取 `protocol_*.h` include 依赖
 *
 * @param {string} content
 * @returns {Set<string>} 头文件名集合（如 protocol_types.h, protocol_raw.h）
 */
function extractProtocolHeaderIncludes(content) {
    const headers = new Set();
    if (!content || typeof content !== 'string') {
        return headers;
    }

    const includeRegex = /#include\s+"(protocol_[A-Za-z0-9_]+\.h)"/g;
    let match;
    while ((match = includeRegex.exec(content)) !== null) {
        headers.add(match[1]);
    }
    return headers;
}

/**
 * 扫描单个目录中的 .h/.cpp 文件，提取 protocol_*.h 依赖
 *
 * @param {string} dir - 目录路径
 * @returns {Set<string>} 该目录需要的头文件集合
 */
function scanDirectoryForHeaders(dir) {
    const requiredHeaders = new Set();

    if (!fs.existsSync(dir)) {
        return requiredHeaders;
    }

    const entries = fs.readdirSync(dir);
    for (const entry of entries) {
        const fullPath = path.join(dir, entry);
        const stat = fs.statSync(fullPath);

        if (stat.isFile() && (entry.endsWith('.h') || entry.endsWith('.cpp'))) {
            try {
                const content = fs.readFileSync(fullPath, 'utf-8');
                const headers = extractProtocolHeaderIncludes(content);
                for (const h of headers) {
                    requiredHeaders.add(h);
                }
            } catch {
                // 忽略读取失败
            }
        }
    }

    return requiredHeaders;
}

/**
 * 递归遍历目录，为每个需要的子目录安装 runtime headers
 *
 * @param {string} rootDir - 根目录
 * @param {string} frameworkDir - 运行时框架源目录
 * @param {boolean} verbose - 是否输出详细日志
 * @returns {{ copiedFiles: Array, errors: Array }}
 */
function installHeadersRecursively(rootDir, frameworkDir, verbose) {
    const copiedFiles = [];
    const errors = [];

    function processDirectory(dir) {
        if (!fs.existsSync(dir)) {
            return;
        }

        // 扫描当前目录的依赖
        const requiredHeaders = scanDirectoryForHeaders(dir);

        // 复制需要的头文件到当前目录
        for (const headerName of requiredHeaders) {
            const srcPath = path.join(frameworkDir, headerName);
            const destPath = path.join(dir, headerName);

            // 如果目标已存在，跳过
            if (fs.existsSync(destPath)) {
                continue;
            }

            if (!fs.existsSync(srcPath)) {
                errors.push(`运行时头文件不存在: ${srcPath}`);
                continue;
            }

            try {
                const buf = fs.readFileSync(srcPath);
                fs.writeFileSync(destPath, buf);
                copiedFiles.push({
                    fileName: headerName,
                    filePath: destPath,
                    content: buf.toString('utf-8')
                });

                if (verbose) {
                    console.log(`[CPP Runtime] 已复制: ${destPath}`);
                }
            } catch (err) {
                errors.push(`复制运行时头文件失败: ${headerName} (${err.message})`);
            }
        }

        // 递归处理子目录
        const entries = fs.readdirSync(dir);
        for (const entry of entries) {
            const fullPath = path.join(dir, entry);
            if (fs.statSync(fullPath).isDirectory()) {
                processDirectory(fullPath);
            }
        }
    }

    processDirectory(rootDir);
    return { copiedFiles, errors };
}

/**
 * 将 C++ 运行时框架头文件按需复制到输出目录（递归遍历所有子目录）
 *
 * @param {Object} params
 * @param {string} params.outputDir - 输出根目录
 * @param {Array<{fileName?: string, filePath?: string, content?: string}>} params.generatedFiles - 本次 C++ 生成文件列表（用于确定根目录）
 * @param {boolean} params.verbose - 是否输出详细日志
 * @param {string} [params.frameworkDir] - 运行时框架源目录（默认使用内置目录）
 * @returns {Object} 复制结果 { success, skipped, files, error }
 */
function installProtocolParserFramework(params) {
    const {
        outputDir,
        generatedFiles = [],
        verbose = false,
        frameworkDir = DEFAULT_FRAMEWORK_DIR
    } = params || {};

    if (!outputDir || typeof outputDir !== 'string') {
        return {
            success: false,
            skipped: false,
            files: [],
            error: 'outputDir 无效'
        };
    }

    if (!fs.existsSync(outputDir)) {
        return {
            success: true,
            skipped: true,
            files: [],
            error: null
        };
    }

    const { copiedFiles, errors } = installHeadersRecursively(outputDir, frameworkDir, verbose);

    if (errors.length > 0) {
        return {
            success: false,
            skipped: false,
            files: copiedFiles,
            error: errors.join('; ')
        };
    }

    if (copiedFiles.length === 0) {
        if (verbose) {
            console.log('[CPP Runtime] 未发现 protocol_*.h 依赖，跳过复制');
        }
        return {
            success: true,
            skipped: true,
            files: [],
            error: null
        };
    }

    return {
        success: true,
        skipped: false,
        files: copiedFiles,
        error: null
    };
}

export { installProtocolParserFramework };
