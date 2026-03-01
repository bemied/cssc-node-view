// test_newmessage_string_8_codec.cpp
// 小端序下，对变长字符串进行有效性条件设置测试，这里借用无符号整型作为有效条件进行测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_string_8_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_4byte = 4 (应该解析变长UTF8字符串)
 */
bool test_newmessage_string_8_uint_equals_4() {
    test_utils::test_begin("newmessage_string_8_uint_equals_4 (Little Endian)");
    
    // 准备测试数据：0x04000000 (unsignedInt_4byte) + "Hello\0" (UTF8字符串，变长)
    std::vector<uint8_t> test_data = {
        0x04, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 4 (小端序)
        'H', 'e', 'l', 'l', 'o', 0x00,  // UTF8字符串 "Hello" + 终止符
        0x00, 
        0x00, 
        0x00
    };
    
    NewMessage_string_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 4);
    ASSERT_EQ(result.string_fixed_length_UTF8, "Hello");  // 应该解析UTF8字符串
    ASSERT_EQ(result.string_fixed_length_GBK, "");       // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, "");     // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, "");    // 不应该解析
    
    // 验证序列化
    uint8_t buffer[100] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 序列化大小：4字节(unsignedInt_4byte) + 6字节("Hello" + 终止符) + 其他字符串的终止符
    // 总大小 = 4 + (5+1) + (0+1) + (0+1) + (0+1) = 4 + 6 + 1 + 1 + 1 = 13
    ASSERT_EQ(serialize_result.bytes_written, 13);
    
    // 验证序列化后的数据
    // 前4字节：unsignedInt_4byte = 4 (小端序)
    ASSERT_EQ(buffer[0], 0x04);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    // 接下来6字节：UTF8字符串 "Hello\0"
    ASSERT_EQ(memcmp(&buffer[4], "Hello\0", 6), 0);
    
    // 其他字符串字段应该有终止符
    ASSERT_EQ(buffer[10], 0x00);  // GBK字符串终止符
    ASSERT_EQ(buffer[11], 0x00);  // ASCLL字符串终止符
    ASSERT_EQ(buffer[12], 0x00);  // GB2312字符串终止符
    
    test_utils::test_pass("newmessage_string_8_uint_equals_4");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 10 (应该解析变长GBK字符串)
 */
bool test_newmessage_string_8_uint_equals_10() {
    test_utils::test_begin("newmessage_string_8_uint_equals_10 (Little Endian)");
    
    // 准备测试数据：0x0A000000 (unsignedInt_4byte) + "TestGBK\0" (GBK字符串，变长)
    std::vector<uint8_t> test_data = {
        0x0A, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 10 (小端序)
        0x00,
        'T', 'e', 's', 't', 'G', 'B', 'K', 0x00,  // GBK字符串 "TestGBK" + 终止符
        0x00, 
        0x00
    };
    
    NewMessage_string_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 10);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");      // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "TestGBK");  // 应该解析GBK字符串
    ASSERT_EQ(result.string_fixed_length_ASCLL, "");     // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, "");    // 不应该解析
    
    // 验证序列化
    uint8_t buffer[100] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 总大小 = 4 + (0+1) + (7+1) + (0+1) + (0+1) = 4 + 1 + 8 + 1 + 1 = 15
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x0A);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    // UTF8字符串终止符
    ASSERT_EQ(buffer[4], 0x00);
    
    // GBK字符串 "TestGBK\0"
    ASSERT_EQ(memcmp(&buffer[5], "TestGBK\0", 8), 0);
    
    test_utils::test_pass("newmessage_string_8_uint_equals_10");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 15 (应该解析变长ASCII字符串)
 */
bool test_newmessage_string_8_uint_equals_15() {
    test_utils::test_begin("newmessage_string_8_uint_equals_15 (Little Endian)");
    
    // 准备测试数据：0x0F000000 (unsignedInt_4byte) + "ASCII_Test\0" (ASCII字符串，变长)
    std::vector<uint8_t> test_data = {
        0x0F, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 15 (小端序)
        0x00, 
        0x00,         
        'A', 'S', 'C', 'I', 'I', '_', 'T', 'e', 's', 't', 0x00,  // ASCII字符串 + 终止符
        0x00
    };
    
    NewMessage_string_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 15);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");      // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "");       // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, "ASCII_Test");  // 应该解析ASCII字符串
    ASSERT_EQ(result.string_fixed_length_GB2312, "");    // 不应该解析
    
    // 验证序列化
    uint8_t buffer[100] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 总大小 = 4 + (0+1) + (0+1) + (10+1) + (0+1) = 4 + 1 + 1 + 11 + 1 = 18
    ASSERT_EQ(serialize_result.bytes_written, 18);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x0F);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    // ASCII字符串 "ASCII_Test\0" (从buffer[6]开始)
    ASSERT_EQ(memcmp(&buffer[6], "ASCII_Test\0", 11), 0);
    
    test_utils::test_pass("newmessage_string_8_uint_equals_15");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 20 (应该解析变长GB2312字符串)
 */
bool test_newmessage_string_8_uint_equals_20() {
    test_utils::test_begin("newmessage_string_8_uint_equals_20 (Little Endian)");
    
    // 准备测试数据：0x14000000 (unsignedInt_4byte) + "GB2312_Test\0" (GB2312字符串，变长)
    std::vector<uint8_t> test_data = {
        0x14, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 20 (小端序)
        0x00,
        0x00,
        0x00,        
        'G', 'B', '2', '3', '1', '2', '_', 'T', 'e', 's', 't', 0x00  // GB2312字符串 + 终止符
    };
    
    NewMessage_string_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 20);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");      // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "");       // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, "");     // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, "GB2312_Test");  // 应该解析GB2312字符串
    
    // 验证序列化
    uint8_t buffer[100] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 总大小 = 4 + (0+1) + (0+1) + (0+1) + (11+1) = 4 + 1 + 1 + 1 + 12 = 19
    ASSERT_EQ(serialize_result.bytes_written, 19);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x14);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    // GB2312字符串 "GB2312_Test\0" (从buffer[7]开始)
    ASSERT_EQ(memcmp(&buffer[7], "GB2312_Test\0", 12), 0);
    
    test_utils::test_pass("newmessage_string_8_uint_equals_20");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 0 (不应该解析任何字符串字段)
 */
bool test_newmessage_string_8_uint_equals_0() {
    test_utils::test_begin("newmessage_string_8_uint_equals_0 (Little Endian)");
    
    // 准备测试数据：0x00000000 (unsignedInt_4byte)
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x00, 0x00,   // unsignedInt_4byte = 0 (小端序)
        0x00,
        0x00,
        0x00,
        0x00        
    };
    
    NewMessage_string_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");  // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "");   // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, ""); // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, ""); // 不应该解析
    
    // 验证序列化
    uint8_t buffer[100] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 总大小 = 4 + (0+1) + (0+1) + (0+1) + (0+1) = 4 + 1 + 1 + 1 + 1 = 8
    ASSERT_EQ(serialize_result.bytes_written, 8);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x00);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    // 所有字符串字段都应该有终止符
    ASSERT_EQ(buffer[4], 0x00);  // UTF8终止符
    ASSERT_EQ(buffer[5], 0x00);  // GBK终止符
    ASSERT_EQ(buffer[6], 0x00);  // ASCLL终止符
    ASSERT_EQ(buffer[7], 0x00);  // GB2312终止符
    
    test_utils::test_pass("newmessage_string_8_uint_equals_0");
    return true;
}

/**
 * 测试用例：空字符串的情况
 */
bool test_newmessage_string_8_empty_string() {
    test_utils::test_begin("newmessage_string_8_empty_string (Little Endian)");
    
    // 准备测试数据：0x04000000 + 仅终止符
    std::vector<uint8_t> test_data = {
        0x04, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 4
        0x00,  // 空字符串，只有终止符
        0x00,  
        0x00,
        0x00
    };
    
    NewMessage_string_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 4);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");  // 空字符串
    ASSERT_EQ(result.string_fixed_length_GBK, "");   // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, ""); // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, ""); // 不应该解析
    
    test_utils::test_pass("newmessage_string_8_empty_string");
    return true;
}

/**
 * 测试用例：缺少终止符的情况（应该失败）
 */
bool test_newmessage_string_8_missing_terminator() {
    test_utils::test_begin("newmessage_string_8_missing_terminator (Little Endian)");
    
    // 准备测试数据：0x04000000 + 字符串但没有终止符
    std::vector<uint8_t> test_data = {
        0x04, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 4
        'H', 'e', 'l', 'l', 'o',   // 没有终止符
        0x00, 
        0x00, 
        0x00        
    };
    
    NewMessage_string_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化应该失败
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidFormat);
    
    test_utils::test_pass("newmessage_string_8_missing_terminator");
    return true;
}

/**
 * @brief 测试 NewMessage_string_8 的错误处理
 */
bool test_newmessage_string_8_error_handling()
{
    test_utils::test_begin("newmessage_string_8_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_string_8_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_string_8(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_string_8(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化数据不足的情况（只有unsignedInt_4byte，没有字符串）
    std::vector<uint8_t> incomplete_data = {0x04, 0x00, 0x00, 0x00};  // 只有4字节
    ParseResult insufficient_result = deserialize_NewMessage_string_8(
        incomplete_data.data(),
        incomplete_data.size(),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InvalidFormat);  // 缺少终止符

    // 测试序列化时缓冲区为空的情况
    NewMessage_string_8_Result original_data;
    original_data.unsignedInt_4byte = 4;
    original_data.string_fixed_length_UTF8 = "Hello";
    original_data.string_fixed_length_GBK = "TestGBK";
    original_data.string_fixed_length_ASCLL = "ASCII";
    original_data.string_fixed_length_GB2312 = "GB2312";
    
    uint8_t small_buffer[100];
    WriteResult null_buffer_result = serialize_NewMessage_string_8(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    WriteResult small_buffer_result = serialize_NewMessage_string_8(
        original_data,
        small_buffer,
        10,  // 缓冲区太小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_string_8_error_handling");
    return true;
}