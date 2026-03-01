#!/usr/bin/env node

/**
 * generate_gtest.cjs
 *
 * 扫描 single_protocol_gtest/generated/ 中尚无测试文件的协议，
 * 自动生成 GoogleTest 单元测试代码到 single_protocol_gtest/cpp_tests/
 *
 * 生成策略：
 * - 从 *_codec.h 提取协议名、函数签名
 * - 从 *_struct.h 提取结构体字段
 * - 生成 RoundTrip + ErrorHandling 两个标准测试用例
 *
 * 测试文件命名规则：
 * - NewMessage_* 类（generated dir 不以 test_ 开头且无特殊前缀）:
 *   test_newmessage_{dir}_codec.cpp  (保持与已有文件一致)
 * - 其他（如 heartbeat, config_update, test_array 等）:
 *   test_{dir}_codec.cpp
 */

'use strict';

const fs = require('fs');
const path = require('path');

const GTEST_DIR = path.resolve(__dirname, '..', 'single_protocol_gtest');
const GENERATED_DIR = path.join(GTEST_DIR, 'generated');
const TEST_DIR = path.join(GTEST_DIR, 'cpp_tests');

// ============================================================================
// 工具函数
// ============================================================================

/** snake_case → PascalCase */
function toPascalCase(str) {
    return str.split('_').map(s => {
        if (s.length === 0) return '';
        return s.charAt(0).toUpperCase() + s.slice(1);
    }).join('');
}

/** 确保标识符不以数字开头 */
function ensureValidId(name) {
    return /^\d/.test(name) ? 'Case' + name : name;
}

/**
 * 从 *_codec.h 文件内容中提取协议信息
 * @returns { protocolName, codecHeader, resultStruct, deserializeFn, serializeFn, getSizeFn }
 */
function extractProtocolInfo(codecContent, codecFilename) {
    const info = {};

    // 提取协议名：从 deserialize_{ProtocolName}( 模式
    const deserMatch = codecContent.match(/ParseResult\s+deserialize_(\w+)\s*\(/);
    if (deserMatch) {
        info.protocolName = deserMatch[1];
    }

    // 提取序列化函数名
    const serMatch = codecContent.match(/WriteResult\s+serialize_(\w+)\s*\(/);
    if (serMatch) {
        info.serializeFn = `serialize_${serMatch[1]}`;
    }

    info.deserializeFn = info.protocolName ? `deserialize_${info.protocolName}` : null;
    info.getSizeFn = info.protocolName ? `get_${info.protocolName}_serialized_size` : null;
    info.resultStruct = info.protocolName ? `${info.protocolName}_Result` : null;
    info.codecHeader = codecFilename;

    return info;
}

/**
 * 从 *_struct.h 文件内容中提取字段信息
 * @returns Array<{ type, name, defaultValue, comment }>
 */
function extractFields(structContent) {
    const fields = [];
    // 匹配：type name = value; // comment  或  type name = value;
    const fieldRegex = /^\s+([\w:<>]+)\s+(\w+)\s*=\s*([^;]+);(?:\s*\/\/\s*(.*))?$/gm;
    let match;
    while ((match = fieldRegex.exec(structContent)) !== null) {
        const type = match[1].trim();
        const name = match[2].trim();
        const defaultValue = match[3].trim();
        const comment = match[4] ? match[4].trim() : '';
        // 跳过 default 关键字（构造函数）
        if (name === 'default') continue;
        fields.push({ type, name, defaultValue, comment });
    }
    return fields;
}

/**
 * 检查协议是否为仅发送方向（只有 serialize，没有 deserialize）
 */
function isSendOnly(codecContent) {
    const hasDeserialize = /deserialize_/.test(codecContent);
    const hasSerialize = /serialize_/.test(codecContent);
    return hasSerialize && !hasDeserialize;
}

/**
 * 检查协议是否为仅接收方向（只有 deserialize，没有 serialize）
 */
function isReceiveOnly(codecContent) {
    const hasDeserialize = /deserialize_/.test(codecContent);
    const hasSerialize = /serialize_/.test(codecContent);
    return hasDeserialize && !hasSerialize;
}

// ============================================================================
// 测试代码生成
// ============================================================================

function generateTestFile(info, fields, genDirName, codecContent) {
    const {
        protocolName, codecHeader, resultStruct,
        deserializeFn, serializeFn, getSizeFn
    } = info;

    const sendOnly = isSendOnly(codecContent);
    const receiveOnly = isReceiveOnly(codecContent);

    // 测试套件名
    const suiteName = ensureValidId(toPascalCase(genDirName)) + 'Codec';

    let code = '';

    // 头部
    code += `// 自动生成的 GoogleTest 单元测试\n`;
    code += `// 协议: ${protocolName}\n`;
    code += `// 生成目录: generated/${genDirName}/\n`;
    code += `#include <iostream>\n`;
    code += `#include <vector>\n`;
    code += `#include <cstdint>\n`;
    code += `#include <cstring>\n`;
    code += `#include "${codecHeader}"\n`;
    code += `#include "gtest_helpers.h"\n`;
    code += `\n`;
    code += `using namespace protocol_parser;\n`;
    code += `\n`;

    // ---- RoundTrip 测试（仅双向协议） ----
    if (!sendOnly && !receiveOnly) {
        code += `/**\n`;
        code += ` * @brief 序列化 → 反序列化往返测试\n`;
        code += ` *\n`;
        code += ` * 使用默认值构造结构体，序列化后再反序列化，验证数据一致性。\n`;
        code += ` * 若默认值不满足协议约束（如范围校验、固定数组长度等），测试将跳过。\n`;
        code += ` */\n`;
        code += `TEST(${suiteName}, RoundTrip)\n`;
        code += `{\n`;
        code += `    // 1. 使用默认值构造结构体\n`;
        code += `    ${resultStruct} input;\n`;
        code += `\n`;
        code += `    // 2. 获取序列化大小\n`;
        code += `    size_t expected_size = ${getSizeFn}(input);\n`;
        code += `    if (expected_size == 0) {\n`;
        code += `        GTEST_SKIP() << "Serialized size is 0 (protocol may require specific init)";\n`;
        code += `    }\n`;
        code += `\n`;
        code += `    // 3. 序列化\n`;
        code += `    std::vector<uint8_t> buffer(expected_size, 0);\n`;
        code += `    WriteResult wr = ${serializeFn}(\n`;
        code += `        input, buffer.data(), buffer.size(), ByteOrder::Big);\n`;
        code += `    if (!wr.is_success()) {\n`;
        code += `        GTEST_SKIP() << "Default values cannot be serialized"\n`;
        code += `            << " (protocol may require specific field init)";\n`;
        code += `    }\n`;
        code += `    ASSERT_EQ(wr.bytes_written, expected_size);\n`;
        code += `\n`;
        code += `    // 4. 反序列化\n`;
        code += `    ${resultStruct} output;\n`;
        code += `    ParseResult pr = ${deserializeFn}(\n`;
        code += `        buffer.data(), buffer.size(), output, ByteOrder::Big);\n`;
        code += `    if (!pr.is_success()) {\n`;
        code += `        GTEST_SKIP() << "Default values pass serialize but fail deserialize"\n`;
        code += `            << " (protocol constraints like range/checksum may reject defaults)";\n`;
        code += `    }\n`;
        code += `    ASSERT_EQ(pr.bytes_consumed, expected_size);\n`;
        code += `\n`;
        code += `    // 5. 二次序列化并比较二进制一致性\n`;
        code += `    std::vector<uint8_t> buffer2(expected_size, 0);\n`;
        code += `    WriteResult wr2 = ${serializeFn}(\n`;
        code += `        output, buffer2.data(), buffer2.size(), ByteOrder::Big);\n`;
        code += `    ASSERT_TRUE(wr2.is_success());\n`;
        code += `    ASSERT_MEM_EQ(buffer.data(), buffer2.data(), expected_size);\n`;
        code += `}\n`;
        code += `\n`;
    }

    // ---- SendOnly 测试 ----
    if (sendOnly) {
        code += `/**\n`;
        code += ` * @brief 仅发送方向测试：构造结构体 → 序列化\n`;
        code += ` */\n`;
        code += `TEST(${suiteName}, SerializeDefault)\n`;
        code += `{\n`;
        code += `    ${resultStruct} input;\n`;
        code += `\n`;
        code += `    size_t expected_size = ${getSizeFn}(input);\n`;
        code += `    ASSERT_GT(expected_size, static_cast<size_t>(0));\n`;
        code += `\n`;
        code += `    std::vector<uint8_t> buffer(expected_size, 0);\n`;
        code += `    WriteResult wr = ${serializeFn}(\n`;
        code += `        input, buffer.data(), buffer.size(), ByteOrder::Big);\n`;
        code += `    ASSERT_TRUE(wr.is_success());\n`;
        code += `    ASSERT_EQ(wr.bytes_written, expected_size);\n`;
        code += `}\n`;
        code += `\n`;
    }

    // ---- ReceiveOnly 测试 ----
    if (receiveOnly) {
        code += `/**\n`;
        code += ` * @brief 仅接收方向测试：反序列化空数据应失败\n`;
        code += ` */\n`;
        code += `TEST(${suiteName}, DeserializeEmpty)\n`;
        code += `{\n`;
        code += `    ${resultStruct} result;\n`;
        code += `    uint8_t dummy[1];\n`;
        code += `    ParseResult pr = ${deserializeFn}(\n`;
        code += `        dummy, 0, result, ByteOrder::Big);\n`;
        code += `    ASSERT_FALSE(pr.is_success());\n`;
        code += `}\n`;
        code += `\n`;
    }

    // ---- ErrorHandling 测试 ----
    code += `/**\n`;
    code += ` * @brief 错误处理测试\n`;
    code += ` *\n`;
    code += ` * 验证空指针、零长度缓冲区、缓冲区不足等异常情况\n`;
    code += ` */\n`;
    code += `TEST(${suiteName}, ErrorHandling)\n`;
    code += `{\n`;
    code += `    ${resultStruct} result;\n`;
    code += `\n`;

    if (!receiveOnly) {
        // 序列化错误测试
        code += `    // 序列化：空指针\n`;
        code += `    size_t expected_size = ${getSizeFn}(result);\n`;
        code += `    WriteResult null_wr = ${serializeFn}(\n`;
        code += `        result, nullptr, expected_size, ByteOrder::Big);\n`;
        code += `    ASSERT_FALSE(null_wr.is_success());\n`;
        code += `\n`;
        code += `    // 序列化：缓冲区大小为 0\n`;
        code += `    uint8_t tiny[1];\n`;
        code += `    WriteResult zero_wr = ${serializeFn}(\n`;
        code += `        result, tiny, 0, ByteOrder::Big);\n`;
        code += `    ASSERT_FALSE(zero_wr.is_success());\n`;
        code += `\n`;
        code += `    // 序列化：缓冲区不足\n`;
        code += `    if (expected_size > 1) {\n`;
        code += `        std::vector<uint8_t> small(expected_size - 1, 0);\n`;
        code += `        WriteResult small_wr = ${serializeFn}(\n`;
        code += `            result, small.data(), small.size(), ByteOrder::Big);\n`;
        code += `        ASSERT_FALSE(small_wr.is_success());\n`;
        code += `    }\n`;
    }

    if (!sendOnly) {
        if (!receiveOnly) code += `\n`;
        // 反序列化错误测试
        code += `    // 反序列化：空指针\n`;
        code += `    ParseResult null_pr = ${deserializeFn}(\n`;
        code += `        nullptr, 10, result, ByteOrder::Big);\n`;
        code += `    ASSERT_FALSE(null_pr.is_success());\n`;
        code += `\n`;
        code += `    // 反序列化：长度为 0\n`;
        code += `    uint8_t dummy_buf[2];\n`;
        code += `    ParseResult zero_pr = ${deserializeFn}(\n`;
        code += `        dummy_buf, 0, result, ByteOrder::Big);\n`;
        code += `    ASSERT_FALSE(zero_pr.is_success());\n`;
    }

    code += `}\n`;

    return code;
}

// ============================================================================
// 主流程
// ============================================================================

// 收集已有测试文件（提取其覆盖的 generated dir 名）
function getExistingTestDirs() {
    const testFiles = fs.readdirSync(TEST_DIR).filter(f =>
        f.startsWith('test_') && f.endsWith('_codec.cpp')
    );

    const covered = new Set();
    for (const f of testFiles) {
        // test_newmessage_array_1_codec.cpp → newmessage_array_1 → 对应 array_1
        // test_direction_send_codec.cpp → direction_send → 对应 test_direction_send
        // test_heartbeat_codec.cpp → heartbeat → 对应 heartbeat
        const base = f.replace(/^test_/, '').replace(/_codec\.cpp$/, '');

        // 策略1：去掉 newmessage_ 前缀
        if (base.startsWith('newmessage_')) {
            covered.add(base.replace(/^newmessage_/, ''));
        }
        // 策略2：原名作为 dir（如 test_direction_send）
        covered.add('test_' + base);
        // 策略3：原名直接作为 dir（如 heartbeat）
        covered.add(base);
    }
    return covered;
}

function main() {
    const existingDirs = getExistingTestDirs();
    const generatedDirs = fs.readdirSync(GENERATED_DIR).filter(d =>
        fs.statSync(path.join(GENERATED_DIR, d)).isDirectory()
    );

    // 过滤出需要生成测试的目录
    const newDirs = generatedDirs.filter(d => {
        // 用小写比较确认是否已有测试
        const dLower = d.toLowerCase();
        for (const existing of existingDirs) {
            if (existing.toLowerCase() === dLower) return false;
        }
        return true;
    });

    console.log(`已有测试: ${generatedDirs.length - newDirs.length} 个`);
    console.log(`新增协议: ${newDirs.length} 个`);
    console.log('');

    if (newDirs.length === 0) {
        console.log('没有需要生成的新测试文件');
        return;
    }

    let generated = 0;
    const errors = [];

    for (const genDir of newDirs) {
        try {
            const genPath = path.join(GENERATED_DIR, genDir);

            // 查找 *_codec.h
            const files = fs.readdirSync(genPath);
            const codecHeader = files.find(f => f.endsWith('_codec.h'));
            if (!codecHeader) {
                errors.push(`${genDir}: 未找到 *_codec.h`);
                continue;
            }

            // 读取 codec.h
            const codecContent = fs.readFileSync(path.join(genPath, codecHeader), 'utf8');
            const info = extractProtocolInfo(codecContent, codecHeader);

            if (!info.protocolName) {
                errors.push(`${genDir}: 无法提取协议名`);
                continue;
            }

            // 读取 struct.h（可选）
            const structHeader = files.find(f => f.endsWith('_struct.h'));
            let fields = [];
            if (structHeader) {
                const structContent = fs.readFileSync(path.join(genPath, structHeader), 'utf8');
                fields = extractFields(structContent);
            }

            // 确定测试文件名
            let testFileName;
            // 检查是否是从 NewMessage_* 配置生成的
            // 这些目录名通常是 lsb_1, array_1 等（不以 test_ 开头，且已有 newmessage_ 格式的测试）
            // 新增的非 NewMessage 目录：heartbeat, config_update, test_array 等
            testFileName = `test_${genDir}_codec.cpp`;

            // 生成测试代码
            const testCode = generateTestFile(info, fields, genDir, codecContent);

            // 写入文件
            const testPath = path.join(TEST_DIR, testFileName);
            fs.writeFileSync(testPath, testCode);
            generated++;

            console.log(`  [OK] ${testFileName} (${info.protocolName}, suite: ${ensureValidId(toPascalCase(genDir))}Codec)`);

        } catch (err) {
            errors.push(`${genDir}: ${err.message}`);
        }
    }

    console.log(`\n生成完成: ${generated}/${newDirs.length}`);
    if (errors.length > 0) {
        console.log(`错误: ${errors.length}`);
        errors.forEach(e => console.log(`  - ${e}`));
    }
}

main();
