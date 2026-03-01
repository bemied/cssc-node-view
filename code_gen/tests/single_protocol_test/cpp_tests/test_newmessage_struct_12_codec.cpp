// test_newmessage_struct_12_codec.cpp
// 小端序下，对结构体进行嵌套测试。这里测试结构体1嵌套结构体1_1，结构体1_1包含数组字段。
// 结构体内部字段：无符号整数、无符号整数数组、字符串。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include "newmessage_struct_12_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_struct_12 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_12_normal_values()
{
    test_utils::test_begin("newmessage_struct_12_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 结构体大小计算：
    // struct_1: unsignedInt_1_2byte(2) + struct_1_1(array_1_1_uint: 3 * 2 = 6, unsignedInt_1_1_2byte: 2) + string_1_4byte(4) = 14字节
    uint8_t test_data[14] = {0};
    
    // 手动构造测试数据（小端序）
    size_t offset = 0;
    
    // 1. struct_1.unsignedInt_1_2byte: 0x1234
    write_with_byte_order(&test_data[offset], static_cast<uint16_t>(0x1234), ByteOrder::Little);
    offset += 2;
    
    // 2. struct_1.struct_1_1.array_1_1_uint: 三个uint16_t值 [0x0001, 0x0002, 0x0003]
    write_with_byte_order(&test_data[offset], static_cast<uint16_t>(0x0001), ByteOrder::Little);
    offset += 2;
    
    write_with_byte_order(&test_data[offset], static_cast<uint16_t>(0x0002), ByteOrder::Little);
    offset += 2;
    
    write_with_byte_order(&test_data[offset], static_cast<uint16_t>(0x0003), ByteOrder::Little);
    offset += 2;
    
    // 3. struct_1.struct_1_1.unsignedInt_1_1_2byte: 0xABCD
    write_with_byte_order(&test_data[offset], static_cast<uint16_t>(0xABCD), ByteOrder::Little);
    offset += 2;
    
    // 4. struct_1.string_1_4byte: "TEST"
    test_data[offset++] = 'T';
    test_data[offset++] = 'E';
    test_data[offset++] = 'S';
    test_data[offset++] = 'T';
    
    // 2. 执行反序列化
    NewMessage_struct_12_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_12(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, 0x1234);
    
    // 验证数组字段
    ASSERT_EQ(result.struct_1.struct_1_1.array_1_1_uint.size(), 3);
    ASSERT_EQ(result.struct_1.struct_1_1.array_1_1_uint[0], 0x0001);
    ASSERT_EQ(result.struct_1.struct_1_1.array_1_1_uint[1], 0x0002);
    ASSERT_EQ(result.struct_1.struct_1_1.array_1_1_uint[2], 0x0003);
    
    ASSERT_EQ(result.struct_1.struct_1_1.unsignedInt_1_1_2byte, 0xABCD);
    ASSERT_EQ(result.struct_1.string_1_4byte, "TEST");
    
    // 4. 执行序列化
    uint8_t output_buffer[14] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_12(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_struct_12_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_12 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_12_boundary_values()
{
    test_utils::test_begin("newmessage_struct_12_boundary_values (Little Endian)");

    // 准备多组测试用例
    struct TestCase {
        const char* name;
        uint16_t unsignedInt_1;
        std::vector<uint16_t> array_1_1_uint;
        uint16_t unsignedInt_1_1;
        std::string string_1;
    };
    
    TestCase test_cases[] = {
        // 测试1：最小值边界
        {"Min values",
            0x0000,               // unsignedInt_1: 最小值
            {0x0000, 0x0000, 0x0000},  // array_1_1_uint: 三个最小值
            0x0000,              // unsignedInt_1_1: 最小值
            ""},                 // string_1: 空字符串
        
        // 测试2：最大值边界
        {"Max values",
            0xFFFF,               // unsignedInt_1: 最大值
            {0xFFFF, 0xFFFF, 0xFFFF},  // array_1_1_uint: 三个最大值
            0xFFFF,              // unsignedInt_1_1: 最大值
            "XYZ!"},             // string_1: 正好4字符
        
        // 测试3：中间值
        {"Middle values",
            0x7FFF,               // unsignedInt_1: 中间值
            {0x1000, 0x2000, 0x3000},  // array_1_1_uint: 不同值
            0x5555,              // unsignedInt_1_1: 中间值
            "1234"},             // string_1: 数字字符串
        
        // 测试4：特殊值
        {"Special values",
            0x8000,               // unsignedInt_1: 0x8000
            {0x0001, 0x8000, 0xFFFF},  // array_1_1_uint: 混合值
            0xAAAA,              // unsignedInt_1_1: 0xAAAA
            "\xff\xfe\xfd\xfc"}, // string_1: 非ASCII字符
        
        // 测试5：字符串特殊字符
        {"String special chars",
            0x1111,               // unsignedInt_1
            {0x1111, 0x2222, 0x3333},  // array_1_1_uint
            0x4444,              // unsignedInt_1_1
            "a\x00" "bc"},       // string_1: 包含空字符
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据
        uint8_t test_data[14] = {0};
        size_t offset = 0;
        
        // 填充测试数据（小端序）
        // unsignedInt_1_2byte
        write_with_byte_order(&test_data[offset], tc.unsignedInt_1, ByteOrder::Little);
        offset += 2;
        
        // array_1_1_uint (3个uint16_t)
        for (size_t i = 0; i < tc.array_1_1_uint.size(); ++i) {
            write_with_byte_order(&test_data[offset], tc.array_1_1_uint[i], ByteOrder::Little);
            offset += 2;
        }
        
        // unsignedInt_1_1_2byte
        write_with_byte_order(&test_data[offset], tc.unsignedInt_1_1, ByteOrder::Little);
        offset += 2;
        
        // string_1_4byte（填充或截断到4字节）
        std::string padded_string = tc.string_1;
        if (padded_string.length() > 4) {
            padded_string = padded_string.substr(0, 4);
        }
        while (padded_string.length() < 4) {
            padded_string += '\0';
        }
        std::memcpy(&test_data[offset], padded_string.data(), 4);
        offset += 4;
        
        // 2. 反序列化
        NewMessage_struct_12_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_struct_12(
            test_data, sizeof(test_data), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
        
        // 3. 验证反序列化结果
        ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, tc.unsignedInt_1);
        
        // 验证数组字段
        ASSERT_EQ(result.struct_1.struct_1_1.array_1_1_uint.size(), 3);
        for (size_t i = 0; i < 3; ++i) {
            ASSERT_EQ(result.struct_1.struct_1_1.array_1_1_uint[i], tc.array_1_1_uint[i]);
        }
        
        ASSERT_EQ(result.struct_1.struct_1_1.unsignedInt_1_1_2byte, tc.unsignedInt_1_1);
        
        // 字符串验证（去除空字符填充）
        std::string result_string = result.struct_1.string_1_4byte;
        std::string expected_string = tc.string_1;
        if (expected_string.length() > 4) {
            expected_string = expected_string.substr(0, 4);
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
        
        // 4. 序列化
        uint8_t output_buffer[14] = {0};
        WriteResult serialize_result = serialize_NewMessage_struct_12(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
        
        // 5. 验证序列化结果
        // 重新构造期望的输出数据
        uint8_t expected_output[14] = {0};
        offset = 0;
        
        write_with_byte_order(&expected_output[offset], tc.unsignedInt_1, ByteOrder::Little);
        offset += 2;
        
        for (size_t i = 0; i < tc.array_1_1_uint.size(); ++i) {
            write_with_byte_order(&expected_output[offset], tc.array_1_1_uint[i], ByteOrder::Little);
            offset += 2;
        }
        
        write_with_byte_order(&expected_output[offset], tc.unsignedInt_1_1, ByteOrder::Little);
        offset += 2;
        
        // 使用处理后的字符串
        std::string final_string = result_string;
        if (final_string.length() > 4) {
            final_string = final_string.substr(0, 4);
        }
        while (final_string.length() < 4) {
            final_string += '\0';
        }
        std::memcpy(&expected_output[offset], final_string.data(), 4);
        offset += 4;
        
        ASSERT_MEM_EQ(expected_output, output_buffer, sizeof(expected_output));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_struct_12_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_12 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_struct_12_error_handling()
{
    test_utils::test_begin("newmessage_struct_12_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_struct_12_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_struct_12(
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
        NewMessage_struct_12_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_struct_12(
            nullptr,
            14,  // 需要14字节
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况
    {
        // 只有5字节，不够14字节
        uint8_t insufficientData[5] = {0};
        NewMessage_struct_12_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_struct_12(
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
        NewMessage_struct_12_Result original_data;
        // 设置一些数据
        original_data.struct_1.unsignedInt_1_2byte = 0x1234;
        original_data.struct_1.struct_1_1.array_1_1_uint = {0x1111, 0x2222, 0x3333};
        original_data.struct_1.struct_1_1.unsignedInt_1_1_2byte = 0x4444;
        original_data.struct_1.string_1_4byte = "TEST";
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_struct_12(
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
        NewMessage_struct_12_Result original_data;
        original_data.struct_1.unsignedInt_1_2byte = 0x1234;
        
        WriteResult null_buffer_result = serialize_NewMessage_struct_12(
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
        NewMessage_struct_12_Result original_data;
        original_data.struct_1.unsignedInt_1_2byte = 0x1234;
        original_data.struct_1.struct_1_1.array_1_1_uint = {0x1111, 0x2222, 0x3333};
        original_data.struct_1.struct_1_1.unsignedInt_1_1_2byte = 0x4444;
        original_data.struct_1.string_1_4byte = "TEST";
        
        // 需要缓冲区大小: 14字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_struct_12(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 7. 测试数组大小不匹配的情况
    {
        NewMessage_struct_12_Result original_data;
        original_data.struct_1.unsignedInt_1_2byte = 0x1234;
        
        // 数组大小不正确（应该是3个元素，但只设置了2个）
        original_data.struct_1.struct_1_1.array_1_1_uint = {0x1111, 0x2222}; // 只有2个元素
        
        original_data.struct_1.struct_1_1.unsignedInt_1_1_2byte = 0x4444;
        original_data.struct_1.string_1_4byte = "TEST";
        
        uint8_t buffer[14] = {0};
        WriteResult serialize_result = serialize_NewMessage_struct_12(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        
        // 应该失败，因为数组大小不匹配
        ASSERT_FALSE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array size mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_struct_12_error_handling");
    return true;
}
/**
 * @brief 测试字符串编码处理
 * 
 * 验证UTF-8编码的字符串处理是否正确
 */
bool test_newmessage_struct_12_string_encoding()
{
    test_utils::test_begin("newmessage_struct_12_string_encoding (Little Endian)");

    // 测试不同的字符串情况
    struct StringTestCase {
        const char* name;
        std::string input_string;
        std::string expected_after_roundtrip;  // 往返后的期望值
    };
    
    StringTestCase test_cases[] = {
        {"ASCII string", "TEST", "TEST"},
        {"Empty string", "", ""},
        {"Single char", "X", "X"},
        {"Two chars", "AB", "AB"},
        {"Three chars", "ABC", "ABC"},
        {"Mixed chars", "A1B2", "A1B2"},
        {"Special chars", "\x01\x02\x03\x04", "\x01\x02\x03\x04"},
        {"Spaces", "  ", "  "},
    };
    
    for (const auto& tc : test_cases) {
        // 准备原始数据
        NewMessage_struct_12_Result original_data;
        original_data.struct_1.unsignedInt_1_2byte = 0x1111;
        original_data.struct_1.struct_1_1.array_1_1_uint = {0x2222, 0x3333, 0x4444};
        original_data.struct_1.struct_1_1.unsignedInt_1_1_2byte = 0x5555;
        original_data.struct_1.string_1_4byte = tc.input_string;
        
        // 序列化
        uint8_t buffer[14] = {0};
        WriteResult serialize_result = serialize_NewMessage_struct_12(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        
        ASSERT_TRUE(serialize_result.is_success());
        
        // 反序列化
        NewMessage_struct_12_Result deserialized_data;
        ParseResult deserialize_result = deserialize_NewMessage_struct_12(
            buffer,
            sizeof(buffer),
            deserialized_data,
            ByteOrder::Little
        );
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证字符串
        std::string result_string = deserialized_data.struct_1.string_1_4byte;
        
        // 注意：如果输入字符串超过4字节，会被截断
        std::string expected = tc.expected_after_roundtrip;
        if (expected.length() > 4) {
            expected = expected.substr(0, 4);
        }
        
        // 去除可能存在的空字符填充
        size_t null_pos = result_string.find('\0');
        if (null_pos != std::string::npos) {
            result_string = result_string.substr(0, null_pos);
        }
        
        ASSERT_EQ(result_string, expected);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_struct_12_string_encoding");
    return true;
}

/**
 * @brief 测试数组字段
 * 
 * 验证数组字段的各种情况
 */
bool test_newmessage_struct_12_array_fields()
{
    test_utils::test_begin("newmessage_struct_12_array_fields (Little Endian)");

    // 测试不同的数组情况
    struct ArrayTestCase {
        const char* name;
        std::vector<uint16_t> array_values;
    };
    
    ArrayTestCase test_cases[] = {
        {"Increasing values", {0x0001, 0x0002, 0x0003}},
        {"Decreasing values", {0xFFFF, 0xFFFE, 0xFFFD}},
        {"Same values", {0x1234, 0x1234, 0x1234}},
        {"Alternating values", {0xAAAA, 0x5555, 0xAAAA}},
        {"Zero values", {0x0000, 0x0000, 0x0000}},
        {"Max values", {0xFFFF, 0xFFFF, 0xFFFF}},
        {"Mixed values", {0x1234, 0x5678, 0x9ABC}},
    };
    
    for (const auto& tc : test_cases) {
        // 准备原始数据
        NewMessage_struct_12_Result original_data;
        original_data.struct_1.unsignedInt_1_2byte = 0x1111;
        original_data.struct_1.struct_1_1.array_1_1_uint = tc.array_values;
        original_data.struct_1.struct_1_1.unsignedInt_1_1_2byte = 0x2222;
        original_data.struct_1.string_1_4byte = "TEST";
        
        // 序列化
        uint8_t buffer[14] = {0};
        WriteResult serialize_result = serialize_NewMessage_struct_12(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        
        ASSERT_TRUE(serialize_result.is_success());
        
        // 反序列化
        NewMessage_struct_12_Result deserialized_data;
        ParseResult deserialize_result = deserialize_NewMessage_struct_12(
            buffer,
            sizeof(buffer),
            deserialized_data,
            ByteOrder::Little
        );
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证数组字段
        ASSERT_EQ(deserialized_data.struct_1.struct_1_1.array_1_1_uint.size(), tc.array_values.size());
        
        for (size_t i = 0; i < tc.array_values.size(); ++i) {
            ASSERT_EQ(deserialized_data.struct_1.struct_1_1.array_1_1_uint[i], tc.array_values[i]);
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_struct_12_array_fields");
    return true;
}