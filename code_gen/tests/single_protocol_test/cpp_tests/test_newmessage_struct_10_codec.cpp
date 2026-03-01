// test_newmessage_struct_10_codec.cpp
// 小端序下，对结构体进行多层嵌套测试。这里测试结构体1嵌套结构体2，结构体2嵌套结构体3。
// 结构体内部字段：无符号整数、有符号整数、字符串。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include "newmessage_struct_10_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_struct_10 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_10_normal_values()
{
    test_utils::test_begin("newmessage_struct_10_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 结构体大小计算：
    // struct_1_1_1: uint16_t(2) + int16_t(2) + string(3) = 7字节
    // struct_1_1: struct_1_1_1(7) + int32_t(4) = 11字节
    // struct_1: struct_1_1(11) + uint16_t(2) = 13字节
    uint8_t test_data[13] = {0};
    
    // 手动构造测试数据（小端序）
    size_t offset = 0;
    
    // 1. struct_1_1_1.unsignedInt_1_1_1_2byte: 0x1234 (小端序: 0x34, 0x12)
    write_with_byte_order(&test_data[offset], static_cast<uint16_t>(0x1234), ByteOrder::Little);
    offset += 2;
    
    // 2. struct_1_1_1.signedInt_1_1_1_2byte: 0x8000 (-32768) (小端序: 0x00, 0x80)
    write_with_byte_order(&test_data[offset], static_cast<int16_t>(-32768), ByteOrder::Little);
    offset += 2;
    
    // 3. struct_1_1_1.string_1_1_1_3byte: "ABC" (字符串没有字节序，直接写入)
    test_data[offset++] = 'A';
    test_data[offset++] = 'B';
    test_data[offset++] = 'C';
    
    // 4. struct_1_1.signedInt_1_1_2byte: 0x7FFFFFFF (2147483647) (小端序)
    write_with_byte_order(&test_data[offset], static_cast<int32_t>(2147483647), ByteOrder::Little);
    offset += 4;
    
    // 5. struct_1.unsignedInt_1_2byte: 0xFFFF (65535) (小端序: 0xFF, 0xFF)
    write_with_byte_order(&test_data[offset], static_cast<uint16_t>(65535), ByteOrder::Little);
    offset += 2;
    
    // 2. 执行反序列化
    NewMessage_struct_10_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_10(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.struct_1.struct_1_1.struct_1_1_1.unsignedInt_1_1_1_2byte, 0x1234);
    ASSERT_EQ(result.struct_1.struct_1_1.struct_1_1_1.signedInt_1_1_1_2byte, -32768);
    ASSERT_EQ(result.struct_1.struct_1_1.struct_1_1_1.string_1_1_1_3byte, "ABC");
    ASSERT_EQ(result.struct_1.struct_1_1.signedInt_1_1_2byte, 2147483647);
    ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, 65535);
    
    // 4. 执行序列化
    uint8_t output_buffer[13] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_10(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_struct_10_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_10 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_10_boundary_values()
{
    test_utils::test_begin("newmessage_struct_10_boundary_values (Little Endian)");

    // 准备多组测试用例
    struct TestCase {
        const char* name;
        uint16_t unsignedInt_1_1_1;
        int16_t signedInt_1_1_1;
        std::string string_1_1_1;
        int32_t signedInt_1_1;
        uint16_t unsignedInt_1;
    };
    
    TestCase test_cases[] = {
        // 测试1：最小值边界
        {"Min values",
            0x0000,               // unsignedInt_1_1_1: 最小值
            static_cast<int16_t>(-32768),  // signedInt_1_1_1: 最小值
            "",                   // string_1_1_1: 空字符串
            static_cast<int32_t>(-2147483647 - 1),  // signedInt_1_1: 最小值
            0x0000},              // unsignedInt_1: 最小值
        
        // 测试2：最大值边界
        {"Max values",
            0xFFFF,               // unsignedInt_1_1_1: 最大值
            32767,                // signedInt_1_1_1: 最大值
            "XYZ",                // string_1_1_1: 正好3字符
            2147483647,           // signedInt_1_1: 最大值
            0xFFFF},              // unsignedInt_1: 最大值
        
        // 测试3：中间值
        {"Middle values",
            0x7FFF,               // unsignedInt_1_1_1: 中间值
            0,                    // signedInt_1_1_1: 0
            "123",                // string_1_1_1: 数字字符串
            0,                    // signedInt_1_1: 0
            0x7FFF},              // unsignedInt_1: 中间值
        
        // 测试4：特殊值
        {"Special values",
            0x8000,               // unsignedInt_1_1_1: 0x8000
            static_cast<int16_t>(0x8000),  // signedInt_1_1_1: -32768
            "\xff\xfe\xfd",       // string_1_1_1: 非ASCII字符
            -1,                   // signedInt_1_1: -1
            0x8000},              // unsignedInt_1: 0x8000
        
        // 测试5：字符串特殊字符
        {"String special chars",
            0x1111,               // unsignedInt_1_1_1
            2222,                 // signedInt_1_1_1
            "a\x00" "b",          // string_1_1_1: 包含空字符
            3333,                 // signedInt_1_1
            4444},                // unsignedInt_1
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        uint8_t test_data[13] = {0};
        size_t offset = 0;
        
        // 填充测试数据（小端序）
        // unsignedInt_1_1_1_2byte
        write_with_byte_order(&test_data[offset], tc.unsignedInt_1_1_1, ByteOrder::Little);
        offset += 2;
        
        // signedInt_1_1_1_2byte
        write_with_byte_order(&test_data[offset], tc.signedInt_1_1_1, ByteOrder::Little);
        offset += 2;
        
        // string_1_1_1_3byte（填充或截断到3字节）
        std::string padded_string = tc.string_1_1_1;
        if (padded_string.length() > 3) {
            padded_string = padded_string.substr(0, 3);
        }
        while (padded_string.length() < 3) {
            padded_string += '\0';
        }
        std::memcpy(&test_data[offset], padded_string.data(), 3);
        offset += 3;
        
        // signedInt_1_1_2byte (小端序)
        write_with_byte_order(&test_data[offset], tc.signedInt_1_1, ByteOrder::Little);
        offset += 4;
        
        // unsignedInt_1_2byte (小端序)
        write_with_byte_order(&test_data[offset], tc.unsignedInt_1, ByteOrder::Little);
        offset += 2;
        
        // 2. 反序列化
        NewMessage_struct_10_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_struct_10(
            test_data, sizeof(test_data), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
        
        // 3. 验证反序列化结果
        ASSERT_EQ(result.struct_1.struct_1_1.struct_1_1_1.unsignedInt_1_1_1_2byte, tc.unsignedInt_1_1_1);
        ASSERT_EQ(result.struct_1.struct_1_1.struct_1_1_1.signedInt_1_1_1_2byte, tc.signedInt_1_1_1);
        
        // 字符串验证（去除空字符填充）
        std::string result_string = result.struct_1.struct_1_1.struct_1_1_1.string_1_1_1_3byte;
        std::string expected_string = tc.string_1_1_1;
        if (expected_string.length() > 3) {
            expected_string = expected_string.substr(0, 3);
        }
        
        // 去除末尾的空字符
        size_t null_pos = result_string.find('\0');
        if (null_pos != std::string::npos) {
            result_string = result_string.substr(0, null_pos);
        }
        
        // 如果期望字符串包含空字符，我们需要特殊处理
        size_t expected_null_pos = expected_string.find('\0');
        if (expected_null_pos != std::string::npos) {
            expected_string = expected_string.substr(0, expected_null_pos);
        }
        
        ASSERT_EQ(result_string, expected_string);
        
        ASSERT_EQ(result.struct_1.struct_1_1.signedInt_1_1_2byte, tc.signedInt_1_1);
        ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, tc.unsignedInt_1);
        
        // 4. 序列化
        uint8_t output_buffer[13] = {0};
        WriteResult serialize_result = serialize_NewMessage_struct_10(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
        
        // 5. 验证序列化结果
        // 重新构造期望的输出数据
        uint8_t expected_output[13] = {0};
        offset = 0;
        
        write_with_byte_order(&expected_output[offset], tc.unsignedInt_1_1_1, ByteOrder::Little);
        offset += 2;
        
        write_with_byte_order(&expected_output[offset], tc.signedInt_1_1_1, ByteOrder::Little);
        offset += 2;
        
        // 使用处理后的字符串
        std::string final_string = result_string;
        if (final_string.length() > 3) {
            final_string = final_string.substr(0, 3);
        }
        while (final_string.length() < 3) {
            final_string += '\0';
        }
        std::memcpy(&expected_output[offset], final_string.data(), 3);
        offset += 3;
        
        write_with_byte_order(&expected_output[offset], tc.signedInt_1_1, ByteOrder::Little);
        offset += 4;
        
        write_with_byte_order(&expected_output[offset], tc.unsignedInt_1, ByteOrder::Little);
        offset += 2;
        
        ASSERT_MEM_EQ(expected_output, output_buffer, sizeof(expected_output));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_struct_10_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_10 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_struct_10_error_handling()
{
    test_utils::test_begin("newmessage_struct_10_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_struct_10_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_struct_10(
            short_buffer,
            0,  // 长度为0
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_struct_10_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_struct_10(
            nullptr,
            13,  // 需要13字节
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况
    {
        // 只有5字节，不够13字节
        uint8_t insufficientData[5] = {0};
        NewMessage_struct_10_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_struct_10(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 4. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_struct_10_Result original_data;
        // 设置一些数据
        original_data.struct_1.struct_1_1.struct_1_1_1.unsignedInt_1_1_1_2byte = 0x1234;
        original_data.struct_1.struct_1_1.struct_1_1_1.signedInt_1_1_1_2byte = 1000;
        original_data.struct_1.struct_1_1.struct_1_1_1.string_1_1_1_3byte = "ABC";
        original_data.struct_1.struct_1_1.signedInt_1_1_2byte = 50000;
        original_data.struct_1.unsignedInt_1_2byte = 30000;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_struct_10(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区为空的情况
    {
        NewMessage_struct_10_Result original_data;
        original_data.struct_1.struct_1_1.struct_1_1_1.unsignedInt_1_1_1_2byte = 0x1234;
        
        WriteResult null_buffer_result = serialize_NewMessage_struct_10(
            original_data,
            nullptr,
            30,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区不足的情况
    {
        NewMessage_struct_10_Result original_data;
        original_data.struct_1.struct_1_1.struct_1_1_1.unsignedInt_1_1_1_2byte = 0x1234;
        
        // 需要缓冲区大小: 13字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_struct_10(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }
    test_utils::test_pass("newmessage_struct_10_error_handling");
    return true;
}