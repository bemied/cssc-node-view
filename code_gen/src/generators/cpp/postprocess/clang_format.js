/**
 * clang-format runner (C++ generated files)
 *
 * 职责：
 * - 根据 OS/CPU 选择项目内置 clang-format 可执行文件
 * - 对本次生成的 C++ 文件（.h/.cpp 等）执行原地格式化（-i）
 */

import fs from 'fs';
import path from 'path';
import { fileURLToPath } from 'url';
import { spawnSync } from 'child_process';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

function resolveClangFormatPath() {
    const platform = process.platform;
    const arch = process.arch;

    const toolsDir = path.join(__dirname, '..', 'tools');

    // 仅支持：Windows + x86_64 / Linux + x86_64 / macOS + arm64
    if (platform === 'win32' && arch === 'x64') {
        return path.join(toolsDir, 'win_x64', 'clang-format.exe');
    }
    if (platform === 'linux' && arch === 'x64') {
        return path.join(toolsDir, 'Linux_x64', 'clang-format');
    }
    if (platform === 'darwin' && arch === 'arm64') {
        return path.join(toolsDir, 'mac_arm64', 'clang-format');
    }

    return null;
}

function chunkArray(arr, chunkSize) {
    const out = [];
    for (let i = 0; i < arr.length; i += chunkSize) {
        out.push(arr.slice(i, i + chunkSize));
    }
    return out;
}

function isCppLikeSourceFile(filePath) {
    const ext = path.extname(filePath || '').toLowerCase();
    return ext === '.h' || ext === '.hh' || ext === '.hpp' || ext === '.hxx' ||
        ext === '.c' || ext === '.cc' || ext === '.cpp' || ext === '.cxx';
}

/**
 * 对本次生成的 C++ 文件执行 clang-format（原地 -i）
 *
 * @param {Object} params
 * @param {Array<{fileName?: string, filePath?: string}>} params.generatedFiles
 * @param {boolean} params.verbose
 * @param {boolean} params.enabled
 * @param {boolean} params.required
 * @returns {{success: boolean, skipped: boolean, formattedFiles: string[], error: string|null}}
 */
function formatGeneratedCppFiles(params) {
    const {
        generatedFiles = [],
        verbose = false,
        enabled = true,
        required = true
    } = params || {};

    if (!enabled) {
        return { success: true, skipped: true, formattedFiles: [], error: null };
    }

    const clangFormatPath = resolveClangFormatPath();
    if (!clangFormatPath) {
        const msg = `未支持的平台/架构组合: ${process.platform}/${process.arch}`;
        if (required) return { success: false, skipped: false, formattedFiles: [], error: msg };
        if (verbose) console.log(`[CPP Format] 警告: ${msg}，已跳过 clang-format`);
        return { success: true, skipped: true, formattedFiles: [], error: null };
    }

    if (!fs.existsSync(clangFormatPath)) {
        const msg = `clang-format 不存在: ${clangFormatPath}`;
        if (required) return { success: false, skipped: false, formattedFiles: [], error: msg };
        if (verbose) console.log(`[CPP Format] 警告: ${msg}，已跳过 clang-format`);
        return { success: true, skipped: true, formattedFiles: [], error: null };
    }

    // 尝试确保可执行权限（Linux/macOS）
    try {
        if (process.platform !== 'win32') {
            fs.chmodSync(clangFormatPath, 0o755);
        }
    } catch {
        // 忽略：若不可 chmod，后续执行会给出更明确错误
    }

    const files = (generatedFiles || [])
        .map(f => f && f.filePath)
        .filter(Boolean)
        .filter(isCppLikeSourceFile)
        .filter(fp => fs.existsSync(fp));

    const uniqueFiles = Array.from(new Set(files));
    if (uniqueFiles.length === 0) {
        if (verbose) console.log('[CPP Format] 未发现需要格式化的 C++ 文件，已跳过 clang-format');
        return { success: true, skipped: true, formattedFiles: [], error: null };
    }

    // K&R：BreakBeforeBraces: Attach
    const styleArg = `-style={BasedOnStyle: LLVM, BreakBeforeBraces: Attach}`;

    // 避免命令行参数过长，分批处理
    const chunks = chunkArray(uniqueFiles, 50);
    for (const chunk of chunks) {
        const args = ['-i', styleArg, ...chunk];
        const r = spawnSync(clangFormatPath, args, { encoding: 'utf-8' });

        if (r.status !== 0) {
            const stderr = (r.stderr || '').trim();
            const stdout = (r.stdout || '').trim();
            const msg = `clang-format 执行失败（exit=${r.status}）${stderr ? `: ${stderr}` : ''}${stdout ? `\n${stdout}` : ''}`;
            if (required) {
                return { success: false, skipped: false, formattedFiles: [], error: msg };
            }
            if (verbose) console.log(`[CPP Format] 警告: ${msg}，已跳过后续格式化`);
            return { success: true, skipped: false, formattedFiles: [], error: null };
        }
    }

    if (verbose) {
        console.log(`[CPP Format] 已格式化文件数: ${uniqueFiles.length}`);
    }

    return { success: true, skipped: false, formattedFiles: uniqueFiles, error: null };
}

export { formatGeneratedCppFiles };
