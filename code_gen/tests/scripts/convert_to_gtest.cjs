#!/usr/bin/env node

/**
 * convert_to_gtest.js
 *
 * 将 single_protocol_test/cpp_tests/ 下的自定义框架测试文件
 * 转换为 GoogleTest 格式，输出到 single_protocol_gtest/cpp_tests/
 *
 * 转换规则：
 * 1. #include "test_framework.h" → #include "gtest_helpers.h"
 * 2. bool test_{prefix}_{suffix}() → TEST(PascalSuiteName, PascalTestName)
 * 3. test_utils::test_begin(...) → 删除
 * 4. test_utils::test_pass(...) → 删除
 * 5. test_utils::test_fail(...) → 删除
 * 6. return true; → 删除
 * 7. return false; → FAIL();
 * 8. ASSERT_MEM_EQ 保留（由 gtest_helpers.h 提供兼容宏）
 * 9. ASSERT_EQ/TRUE/FALSE/NE 同名保留（GTest 原生支持）
 */

'use strict';

const fs = require('fs');
const path = require('path');

const SRC_DIR = path.resolve(__dirname, '..', 'single_protocol_test', 'cpp_tests');
const DST_DIR = path.resolve(__dirname, '..', 'single_protocol_gtest', 'cpp_tests');

// ============================================================================
// 工具函数
// ============================================================================

/**
 * snake_case 转 PascalCase（按下划线分割，每段首字母大写）
 * 示例：newmessage_unsignedint_1 → NewmessageUnsignedint1
 */
function toPascalCase(str) {
    return str.split('_').map(s => {
        if (s.length === 0) return '';
        return s.charAt(0).toUpperCase() + s.slice(1);
    }).join('');
}

/**
 * 确保标识符是合法的 C++ 标识符（不以数字开头）
 * GoogleTest 要求 TEST(Suite, Name) 中的 Name 是合法标识符
 */
function ensureValidIdentifier(name) {
    if (/^\d/.test(name)) {
        return 'Case' + name;
    }
    return name;
}

// ============================================================================
// 主转换逻辑
// ============================================================================

// 确保输出目录存在
if (!fs.existsSync(DST_DIR)) {
    fs.mkdirSync(DST_DIR, { recursive: true });
}

// 获取所有测试文件（排除 main.cpp、test_framework.h、README.md 等）
const files = fs.readdirSync(SRC_DIR).filter(f =>
    f.startsWith('test_') && f.endsWith('_codec.cpp')
);

console.log(`源目录: ${SRC_DIR}`);
console.log(`目标目录: ${DST_DIR}`);
console.log(`找到 ${files.length} 个测试文件待转换\n`);

let converted = 0;
let funcCount = 0;
const errors = [];

for (const filename of files) {
    try {
        const srcPath = path.join(SRC_DIR, filename);
        let content = fs.readFileSync(srcPath, 'utf8');

        // 从文件名提取前缀：test_{prefix}_codec.cpp → prefix
        const prefixMatch = filename.match(/^test_(.+)_codec\.cpp$/);
        if (!prefixMatch) {
            errors.push(`${filename}: 无法从文件名提取前缀`);
            continue;
        }
        const prefix = prefixMatch[1]; // 例如 "newmessage_unsignedint_1"
        const suiteName = toPascalCase(prefix) + 'Codec';

        // ---- 转换规则 1：替换 include ----
        content = content.replace(
            /#include\s+"test_framework\.h"/g,
            '#include "gtest_helpers.h"'
        );

        // ---- 转换规则 2：替换函数签名 ----
        // bool test_{prefix}_{suffix}() → TEST(SuiteName, PascalSuffix)
        const escapedPrefix = prefix.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
        const funcRegex = new RegExp(
            `bool\\s+test_${escapedPrefix}_(\\w+)\\s*\\(\\s*\\)`,
            'g'
        );

        let fileFuncCount = 0;
        content = content.replace(funcRegex, (match, suffix) => {
            fileFuncCount++;
            const testName = ensureValidIdentifier(toPascalCase(suffix));
            return `TEST(${suiteName}, ${testName})`;
        });
        funcCount += fileFuncCount;

        // ---- 转换规则 3-5：删除 test_utils 调用 ----
        // 使用 .* 匹配整行（参数中可能含括号，如 "(Big Endian)"）
        content = content.replace(/^[ \t]*test_utils::test_begin\(.*\);[ \t]*\r?\n/gm, '');
        content = content.replace(/^[ \t]*test_utils::test_pass\(.*\);[ \t]*\r?\n/gm, '');
        content = content.replace(/^[ \t]*test_utils::test_fail\(.*\);[ \t]*\r?\n/gm, '');

        // ---- 转换规则 6：删除 return true; ----
        content = content.replace(/^[ \t]*return true;[ \t]*\r?\n/gm, '');

        // ---- 转换规则 7：return false; → FAIL(); ----
        // 保留缩进，替换整个 return false; 语句
        content = content.replace(/return false;/g, 'FAIL();');

        // ---- 清理：删除连续空行（超过2个） ----
        content = content.replace(/\n{3,}/g, '\n\n');

        // 写入目标文件
        const dstPath = path.join(DST_DIR, filename);
        fs.writeFileSync(dstPath, content);
        converted++;

        console.log(`  [OK] ${filename} (${fileFuncCount} 个测试函数 → TEST(${suiteName}, ...))`);

    } catch (err) {
        errors.push(`${filename}: ${err.message}`);
    }
}

// ============================================================================
// 输出统计
// ============================================================================
console.log(`\n转换完成:`);
console.log(`  文件: ${converted}/${files.length}`);
console.log(`  测试函数: ${funcCount}`);

if (errors.length > 0) {
    console.log(`  错误: ${errors.length}`);
    errors.forEach(e => console.log(`    - ${e}`));
    process.exit(1);
}

console.log('\n所有文件转换成功!');
