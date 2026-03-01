/**
 * Index Entry - 流程编排入口
 *
 * 职责：
 * 1. 接收输入文件路径和输出目录
 * 2. 调用 config_parser.js 获取 Domain Model
 * 3. 动态发现并调度 src/generators/<language>/ 下的生成器
 *
 * 管线结构（统一单协议与多协议）：
 * - Step 1: Per-Protocol Generation（raw → domain → facade）
 * - Step 2: Software Aggregation（仅多协议，动态发现）
 * - Step 3: Postprocess（动态发现，语言级后处理）
 */

import fs from 'fs';
import path from 'path';
import { fileURLToPath } from 'url';
import { parseConfig } from './config_parser.js';

// 获取当前模块目录
const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

// ============================================================================
// 常量定义
// ============================================================================

/**
 * 支持的目标语言列表
 * 按优先级排序，新语言在此添加
 */
const SUPPORTED_LANGUAGES = ['cpp', 'python'];

/**
 * 生成阶段定义（按执行顺序）
 * 每个阶段对应 generators/<language>/<phase>/ 目录
 */
const GENERATION_PHASES = [
    {
        name: 'raw',
        description: 'Phase 1: Raw / Protocol Layer - 二进制物理映射',
        generatorFile: 'raw_generator.js',
        exportFunction: 'generateAndWriteRawCode'
    },
    {
        name: 'domain',
        description: 'Phase 2: Domain / Application Layer - 业务语义',
        generatorFile: 'domain_generator.js',
        exportFunction: 'generateAndWriteDomainCode'
    },
    {
        name: 'facade',
        description: 'Phase 3: Facade / Interface Layer - 统一入口',
        generatorFile: 'facade_generator.js',
        exportFunction: 'generateAndWriteFacadeCode'
    }
];

// ============================================================================
// 配置类型判定
// ============================================================================

function isSoftwareConfig(domainModel) {
    return domainModel && Array.isArray(domainModel.connections);
}

// ============================================================================
// 生成器发现与调度
// ============================================================================

/**
 * 检查生成器是否存在
 *
 * @param {string} language - 目标语言
 * @param {string} phase - 生成阶段
 * @returns {string|null} 生成器文件路径，不存在则返回 null
 */
function findGeneratorPath(language, phase) {
    const phaseConfig = GENERATION_PHASES.find(p => p.name === phase);
    if (!phaseConfig) {
        return null;
    }

    const generatorPath = path.join(
        __dirname,
        'generators',
        language,
        phase,
        phaseConfig.generatorFile
    );

    return fs.existsSync(generatorPath) ? generatorPath : null;
}

/**
 * 动态加载生成器模块
 *
 * @param {string} generatorPath - 生成器文件路径
 * @param {string} exportFunction - 导出的函数名
 * @returns {Function|null} 生成器函数，加载失败返回 null
 */
async function loadGenerator(generatorPath, exportFunction) {
    try {
        // 将 Windows 路径转换为 file:// URL
        const fileUrl = `file:///${generatorPath.replace(/\\/g, '/')}`;
        const module = await import(fileUrl);

        if (typeof module[exportFunction] !== 'function') {
            console.warn(`[Index] 警告: ${generatorPath} 未导出 ${exportFunction} 函数`);
            return null;
        }

        return module[exportFunction];
    } catch (err) {
        console.error(`[Index] 加载生成器失败: ${generatorPath}`);
        console.error(`  原因: ${err.message}`);
        return null;
    }
}

/**
 * 动态加载语言级模块（software/postprocess 等）
 *
 * @param {string} language - 目标语言
 * @param {string} modulePath - 相对于 generators/<language>/ 的模块路径
 * @param {string} exportFunction - 导出的函数名
 * @returns {Function|null} 模块函数，不存在或加载失败返回 null
 */
async function loadLanguageModule(language, modulePath, exportFunction) {
    const fullPath = path.join(__dirname, 'generators', language, modulePath);
    if (!fs.existsSync(fullPath)) {
        return null;
    }
    return loadGenerator(fullPath, exportFunction);
}

/**
 * 执行单个阶段的代码生成
 * 代码生成的核心过程，执行生成器函数，生成代码
 *
 * @param {string} language - 目标语言
 * @param {Object} phaseConfig - 阶段配置
 * @param {Object} domainModel - Domain Model
 * @param {Object} options - 生成选项
 * @returns {Object} 执行结果 { success: boolean, files: Array, error: string|null }
 */
async function executePhase(language, phaseConfig, domainModel, options) {
    const { name: phase, description, generatorFile, exportFunction } = phaseConfig;

    // 查找生成器
    const generatorPath = findGeneratorPath(language, phase);
    if (!generatorPath) {
        return {
            success: false,
            skipped: true,
            files: [],
            error: `生成器不存在: generators/${language}/${phase}/${generatorFile}`
        };
    }

    // 加载生成器
    const generateFunction = await loadGenerator(generatorPath, exportFunction);
    if (!generateFunction) {
        return {
            success: false,
            skipped: false,
            files: [],
            error: `无法加载生成器函数: ${exportFunction}`
        };
    }

    // 执行生成
    try {
        console.log(`[Index] 执行 ${language.toUpperCase()} ${description}`);
        const result = await generateFunction(domainModel, options);

        return {
            success: true,
            skipped: false,
            files: result.files || [],
            error: null
        };
    } catch (err) {
        return {
            success: false,
            skipped: false,
            files: [],
            error: err.message
        };
    }
}

// ============================================================================
// 协议任务扁平化
// ============================================================================

/**
 * 将 softwareConfig 扁平化为 per-protocol 任务列表
 *
 * @param {Object} softwareConfig - 软件级配置
 * @param {string} baseOutputDir - 基础输出目录
 * @returns {Array<{protocolConfig: Object, outputDir: string}>}
 */
function flattenToProtocolJobs(softwareConfig, baseOutputDir) {
    const jobs = [];
    const softwareDir = path.join(baseOutputDir, softwareConfig.softwareName);

    // 所有协议统一输出到 softwareDir，不按 connection 分目录
    for (const connection of softwareConfig.connections || []) {
        for (const protocolConfig of Object.values(connection.messages || {})) {
            jobs.push({ protocolConfig, outputDir: softwareDir });
        }
    }

    return jobs;
}

// ============================================================================
// 主生成流程（统一管线）
// ============================================================================

/**
 * 执行完整的代码生成流程
 *
 * 管线：
 * - Step 1: Per-Protocol Generation（raw → domain → facade）
 * - Step 2: Software Aggregation（仅多协议）
 * - Step 3: Postprocess（运行时头文件 + 代码格式化）
 *
 * @param {string} inputPath - 输入配置文件路径
 * @param {string} outputDir - 输出目录
 * @param {Object} options - 生成选项
 * @param {string[]} options.languages - 要生成的语言列表，默认 ['cpp']
 * @param {string[]} options.phases - 要执行的阶段列表，默认全部
 * @param {string} [options.platform] - 目标平台 (格式: <os>-<arch>，如 linux-x86_64)
 * @param {boolean} options.verbose - 是否输出详细日志
 * @param {boolean} options.formatCpp - 是否执行 clang-format
 * @returns {Object} 生成结果汇总
 */
async function generate(inputPath, outputDir, options = {}) {
    const {
        languages = ['cpp'],
        phases = GENERATION_PHASES.map(p => p.name),
        platform = null,
        verbose = true,
        formatCpp = true
    } = options;

    // 结果收集
    const results = {
        success: true,
        domainModel: null,
        languages: {},
        errors: [],
        generatedFiles: []
    };

    // ========================================================================
    // Step 0: 解析配置文件
    // ========================================================================
    if (verbose) {
        console.log(`\n[Index] ========== 开始代码生成 ==========`);
        console.log(`[Index] 输入文件: ${inputPath}`);
        console.log(`[Index] 输出目录: ${outputDir}`);
        if (platform) {
            console.log(`[Index] 目标平台: ${platform}`);
        }
    }

    let domainModel;
    try {
        domainModel = parseConfig(inputPath);
        results.domainModel = domainModel;

        if (verbose) {
            const displayName = isSoftwareConfig(domainModel) ? domainModel.softwareName : domainModel.name;
            const displayVersion = domainModel.version || '1.0';
            console.log(`[Index] 配置解析成功: ${displayName} v${displayVersion}`);
        }
    } catch (err) {
        results.success = false;
        results.errors.push(`配置解析失败: ${err.message}`);
        console.error(`[Index] 错误: ${err.message}`);
        return results;
    }

    // ========================================================================
    // Step 0.5: 确保输出目录存在
    // ========================================================================
    if (!fs.existsSync(outputDir)) {
        fs.mkdirSync(outputDir, { recursive: true });
        if (verbose) {
            console.log(`[Index] 创建输出目录: ${outputDir}`);
        }
    }

    const isSoftware = isSoftwareConfig(domainModel);

    // 收集协议任务（统一单协议与多协议）
    const protocolJobs = isSoftware
        ? flattenToProtocolJobs(domainModel, outputDir)
        : [{ protocolConfig: domainModel, outputDir }];

    // 确保所有输出子目录存在
    for (const job of protocolJobs) {
        if (!fs.existsSync(job.outputDir)) {
            fs.mkdirSync(job.outputDir, { recursive: true });
        }
    }

    // ========================================================================
    // 遍历目标语言
    // ========================================================================
    for (const language of languages) {
        // 检查语言是否支持
        if (!SUPPORTED_LANGUAGES.includes(language)) {
            const msg = `不支持的目标语言: ${language}`;
            results.errors.push(msg);
            console.warn(`[Index] 警告: ${msg}`);
            continue;
        }

        if (verbose) {
            console.log(`\n[Index] >>> 处理语言: ${language.toUpperCase()}`);
        }

        results.languages[language] = {
            success: true,
            phases: {}
        };

        const allFiles = [];

        // ====================================================================
        // Step 1: Per-Protocol Generation（raw → domain → facade）
        // ====================================================================
        for (const job of protocolJobs) {
            for (const phaseConfig of GENERATION_PHASES) {
                if (!phases.includes(phaseConfig.name)) {
                    continue;
                }

                const phaseResult = await executePhase(
                    language,
                    phaseConfig,
                    job.protocolConfig,
                    { outputDir: job.outputDir }
                );

                // 累积 phase 结果
                if (!results.languages[language].phases[phaseConfig.name]) {
                    results.languages[language].phases[phaseConfig.name] = {
                        success: true,
                        files: []
                    };
                }

                if (phaseResult.success) {
                    allFiles.push(...phaseResult.files);
                    results.languages[language].phases[phaseConfig.name].files.push(
                        ...phaseResult.files
                    );
                } else if (phaseResult.skipped) {
                    if (verbose) {
                        console.log(`[Index] 跳过: ${phaseResult.error}`);
                    }
                } else {
                    results.success = false;
                    results.languages[language].success = false;
                    results.languages[language].phases[phaseConfig.name].success = false;
                    results.errors.push(`${language}/${phaseConfig.name}: ${phaseResult.error}`);
                    console.error(`[Index] 错误: ${phaseResult.error}`);
                }
            }
        }

        // ====================================================================
        // Step 2: Software Aggregation（仅多协议，动态发现）
        // ====================================================================
        if (isSoftware) {
            const softwareOutputDir = path.join(outputDir, domainModel.softwareName);

            const softwareGen = await loadLanguageModule(
                language,
                'software/software_generator.js',
                'generateAndWriteSoftwareCode'
            );
            if (softwareGen) {
                try {
                    const result = softwareGen(domainModel, {
                        outputDir: softwareOutputDir,
                        platform
                    });
                    allFiles.push(...(result.files || []));
                } catch (err) {
                    results.errors.push(`${language}/software: ${err.message}`);
                    results.success = false;
                    results.languages[language].success = false;
                }
            }
        }

        // ====================================================================
        // Step 3: Postprocess（动态发现，语言级后处理）
        // ====================================================================
        const postprocessFn = await loadLanguageModule(
            language,
            'postprocess/postprocess.js',
            'postprocessOutput'
        );

        if (postprocessFn) {
            try {
                const postResult = postprocessFn({
                    generatedFiles: allFiles,
                    verbose,
                    format: {
                        enabled: formatCpp !== false,
                        required: true
                    },
                    platform
                });

                results.languages[language].postprocess = postResult;

                if (postResult.runtimeFramework && postResult.runtimeFramework.files) {
                    allFiles.push(...postResult.runtimeFramework.files);
                }

                if (!postResult.success) {
                    results.success = false;
                    results.languages[language].success = false;
                    results.errors.push(`${language}/postprocess: ${postResult.error}`);
                    console.error(`[Index] 错误: ${postResult.error}`);
                }
            } catch (err) {
                results.success = false;
                results.languages[language].success = false;
                results.errors.push(`${language}/postprocess: ${err.message}`);
                console.error(`[Index] 后处理错误: ${err.message}`);
            }
        }

        results.generatedFiles.push(...allFiles);
    }

    // ========================================================================
    // Step 4: 输出汇总
    // ========================================================================
    if (verbose) {
        console.log(`\n[Index] ========== 生成完成 ==========`);
        console.log(`[Index] 状态: ${results.success ? '成功' : '失败'}`);
        console.log(`[Index] 生成文件数: ${results.generatedFiles.length}`);

        if (results.errors.length > 0) {
            console.log(`[Index] 错误数: ${results.errors.length}`);
            results.errors.forEach((err, i) => {
                console.log(`  ${i + 1}. ${err}`);
            });
        }
    }

    return results;
}

// ============================================================================
// 辅助导出
// ============================================================================

/**
 * 获取支持的语言列表
 *
 * @returns {string[]} 支持的语言列表
 */
function getSupportedLanguages() {
    return [...SUPPORTED_LANGUAGES];
}

/**
 * 获取生成阶段定义
 *
 * @returns {Object[]} 阶段定义列表
 */
function getGenerationPhases() {
    return GENERATION_PHASES.map(p => ({ ...p }));
}

/**
 * 发现可用的生成器
 *
 * @returns {Object} 可用生成器映射 { language: { phase: boolean } }
 */
function discoverGenerators() {
    const available = {};

    for (const language of SUPPORTED_LANGUAGES) {
        available[language] = {};

        for (const phase of GENERATION_PHASES) {
            const generatorPath = findGeneratorPath(language, phase.name);
            available[language][phase.name] = generatorPath !== null;
        }
    }

    return available;
}

// ============================================================================
// 导出
// ============================================================================

export {
    generate,
    getSupportedLanguages,
    getGenerationPhases,
    discoverGenerators,
    // 导出常量供外部使用
    SUPPORTED_LANGUAGES,
    GENERATION_PHASES
};

export default generate;
