#!/usr/bin/env node

/**
 * CLI Tool - 命令行入口
 *
 * 职责：
 * - 解析命令行参数（输入文件、输出目录）
 * - 调用 src/index.js 的主函数
 * - 输出执行日志（Success/Error）
 *
 * 用法：
 *   node bin/cli.js --input <config.json> --output <output_dir> [--language cpp]
 *   node bin/cli.js -i <config.json> -o <output_dir>
 *   node bin/cli.js --help
 */

import path from 'path';
import { fileURLToPath } from 'url';
import { generate, discoverGenerators, getSupportedLanguages } from '../src/index.js';

// 获取当前模块目录
const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

// ============================================================================
// 帮助信息
// ============================================================================

const HELP_TEXT = `
Protocol Code Generator CLI

用法:
  node bin/cli.js --input <config.json> --output <output_dir> [options]
  node bin/cli.js -i <config.json> -o <output_dir> [options]

必填参数:
  -i, --input <path>      输入配置文件路径 (JSON 格式)
  -o, --output <path>     输出目录路径

可选参数:
  -l, --language <lang>       目标语言，默认 cpp (可选: cpp, python)
  -p, --platform <platform>   目标平台 (格式: <os>-<arch>，如 linux-x86_64)
  -h, --help                  显示帮助信息
  --discover                  发现可用的生成器

示例:
  # 基本用法
  node bin/cli.js -i protocol.json -o ./output

  # 指定目标平台
  node bin/cli.js -i protocol.json -o ./output -p linux-x86_64

  # 发现可用生成器
  node bin/cli.js --discover

版本: 1.0.0
`;

// ============================================================================
// 参数解析
// ============================================================================

/**
 * 解析命令行参数
 *
 * @param {string[]} args - 命令行参数数组 (process.argv.slice(2))
 * @returns {Object} 解析后的参数对象
 */
function parseArgs(args) {
    const result = {
        input: null,
        output: null,
        language: 'cpp',
        platform: null,
        help: false,
        discover: false,
        errors: []
    };

    let i = 0;
    while (i < args.length) {
        const arg = args[i];

        switch (arg) {
            case '-i':
            case '--input':
                if (i + 1 >= args.length) {
                    result.errors.push('--input 参数需要指定文件路径');
                } else {
                    result.input = args[++i];
                }
                break;

            case '-o':
            case '--output':
                if (i + 1 >= args.length) {
                    result.errors.push('--output 参数需要指定目录路径');
                } else {
                    result.output = args[++i];
                }
                break;

            case '-l':
            case '--language':
                if (i + 1 >= args.length) {
                    result.errors.push('--language 参数需要指定语言');
                } else {
                    result.language = args[++i];
                }
                break;

            case '-p':
            case '--platform':
                if (i + 1 >= args.length) {
                    result.errors.push('--platform 参数需要指定目标平台');
                } else {
                    result.platform = args[++i];
                }
                break;

            case '-h':
            case '--help':
                result.help = true;
                break;

            case '--discover':
                result.discover = true;
                break;

            default:
                if (arg.startsWith('-')) {
                    result.errors.push(`未知参数: ${arg}`);
                } else {
                    // 可能是位置参数，暂时忽略
                }
        }

        i++;
    }

    return result;
}

/**
 * 验证参数
 *
 * @param {Object} args - 解析后的参数对象
 * @returns {string[]} 错误列表
 */
function validateArgs(args) {
    const errors = [...args.errors];

    // 如果是帮助或发现模式，不需要验证其他参数
    if (args.help || args.discover) {
        return errors;
    }

    // 验证必填参数
    if (!args.input) {
        errors.push('缺少必填参数: --input');
    }
    if (!args.output) {
        errors.push('缺少必填参数: --output');
    }

    // 验证语言
    const supportedLanguages = getSupportedLanguages();
    if (!supportedLanguages.includes(args.language)) {
        errors.push(`不支持的语言: ${args.language} (支持: ${supportedLanguages.join(', ')})`);
    }

    // 验证平台格式 (<os>-<arch>)
    if (args.platform) {
        const platformPattern = /^[a-zA-Z0-9]+-[a-zA-Z0-9_]+$/;
        if (!platformPattern.test(args.platform)) {
            errors.push(`无效的平台格式: ${args.platform} (格式: <os>-<arch>，如 linux-x86_64)`);
        }
    }

    return errors;
}

// ============================================================================
// 主函数
// ============================================================================

/**
 * 显示可用的生成器
 */
function showDiscovery() {
    console.log('\n可用的生成器:');
    console.log('='.repeat(50));

    const available = discoverGenerators();

    for (const [language, phases] of Object.entries(available)) {
        console.log(`\n${language.toUpperCase()}:`);
        for (const [phase, exists] of Object.entries(phases)) {
            const status = exists ? '✓ 可用' : '✗ 未找到';
            console.log(`  ${phase.padEnd(10)} ${status}`);
        }
    }

    console.log('\n');
}

/**
 * CLI 主入口
 */
async function main() {
    // 解析参数
    const args = parseArgs(process.argv.slice(2));

    console.log('import.meta:', import.meta);

    // 显示帮助
    if (args.help) {
        console.log(HELP_TEXT);
        process.exit(0);
    }

    // 发现模式
    if (args.discover) {
        showDiscovery();
        process.exit(0);
    }

    // 验证参数
    const errors = validateArgs(args);
    if (errors.length > 0) {
        console.error('\n参数错误:');
        errors.forEach(err => console.error(`  - ${err}`));
        console.error('\n使用 --help 查看帮助信息\n');
        process.exit(1);
    }

    // 解析路径
    const inputPath = path.resolve(args.input);
    const outputDir = path.resolve(args.output);

    // 构建选项
    const options = {
        languages: [args.language]
    };

    if (args.platform) {
        options.platform = args.platform;
    }

    // 执行生成
    console.log('\n========================================');
    console.log('  Protocol Code Generator');
    console.log('========================================\n');

    try {
        const result = await generate(inputPath, outputDir, options);

        if (result.success) {
            console.log('\n✓ 代码生成成功!');
            console.log(`  生成文件数: ${result.generatedFiles.length}`);
            console.log(`  输出目录: ${outputDir}\n`);
            process.exit(0);
        } else {
            console.error('\n✗ 代码生成失败!');
            console.error('  错误列表:');
            result.errors.forEach(err => console.error(`    - ${err}`));
            console.error('');
            process.exit(1);
        }
    } catch (err) {
        console.error('\n✗ 发生未预期的错误:');
        console.error(`  ${err.message}`);
        console.error('\n堆栈跟踪:');
        console.error(err.stack);
        process.exit(2);
    }
}

// 执行主函数
main().catch(err => {
    console.error('CLI 启动失败:', err.message);
    process.exit(3);
});
