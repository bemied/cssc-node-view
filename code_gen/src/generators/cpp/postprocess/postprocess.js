/**
 * C++ Postprocess
 *
 * 职责：
 * - C++ 生成完成后的统一后处理入口
 * - 按目录安装运行时框架头文件（protocol_*.h）
 * - 使用项目内置 clang-format 对本次生成的 .h/.cpp 原地格式化（K&R）
 *
 * 支持单目录和多目录场景：
 * - 单协议：所有文件在同一 outputDir
 * - 多协议：文件分布在多个子目录，按目录安装运行时头文件
 */

import path from 'path';
import { installProtocolParserFramework } from './install_runtime_headers.js';
import { formatGeneratedCppFiles } from './clang_format.js';

/**
 * C++ 生成后处理统一入口
 *
 * @param {Object} params
 * @param {Array<{fileName?: string, filePath?: string, content?: string}>} params.generatedFiles
 * @param {boolean} params.verbose
 * @param {Object} [params.format]
 * @param {boolean} [params.format.enabled]
 * @param {boolean} [params.format.required]
 * @returns {{
 *   success: boolean,
 *   runtimeFramework: { success: boolean, files: Array, error: string|null },
 *   formatting: { success: boolean, skipped: boolean, formattedFiles: string[], error: string|null },
 *   error: string|null
 * }}
 */
function postprocessOutput(params) {
    const {
        generatedFiles = [],
        verbose = false,
        format = { enabled: true, required: true }
    } = params || {};

    // ── 1. 按目录分组，安装运行时框架头文件 ──
    const filesByDir = new Map();
    for (const file of generatedFiles) {
        if (!file || !file.filePath) {
            continue;
        }
        const dir = path.dirname(file.filePath);
        if (!filesByDir.has(dir)) {
            filesByDir.set(dir, []);
        }
        filesByDir.get(dir).push(file);
    }

    const runtimeFiles = [];
    for (const [dir, files] of filesByDir.entries()) {
        const runtimeResult = installProtocolParserFramework({
            outputDir: dir,
            generatedFiles: files,
            verbose
        });

        if (!runtimeResult.success) {
            return {
                success: false,
                runtimeFramework: runtimeResult,
                formatting: { success: false, skipped: true, formattedFiles: [], error: '跳过：运行时框架复制失败' },
                error: runtimeResult.error
            };
        }

        if (runtimeResult.files && runtimeResult.files.length > 0) {
            runtimeFiles.push(...runtimeResult.files);
        }
    }

    // ── 2. 格式化所有生成文件 ──
    const formatting = formatGeneratedCppFiles({
        generatedFiles: [...generatedFiles, ...runtimeFiles],
        verbose,
        enabled: format.enabled !== false,
        required: format.required !== false
    });

    if (!formatting.success) {
        return {
            success: false,
            runtimeFramework: { success: true, files: runtimeFiles },
            formatting,
            error: formatting.error
        };
    }

    return {
        success: true,
        runtimeFramework: { success: true, files: runtimeFiles },
        formatting,
        error: null
    };
}

export { postprocessOutput, formatGeneratedCppFiles };
