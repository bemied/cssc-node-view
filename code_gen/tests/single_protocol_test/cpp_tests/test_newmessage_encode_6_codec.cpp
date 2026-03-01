// newmessage_encode_6_parser_test.cpp
// 小端序下，对1字节、2字节、4字节、8字节的编码字段进行有效性条件设置测试，编码属性为无符号整数。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_encode_6_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：encode_condition = 1 (should parse 1-byte field)
 */
bool test_newmessage_encode_6_condition_equals_1() {
    test_utils::test_begin("newmessage_encode_6_condition_equals_1 (Little Endian)");
    
    // 准备测试数据：0x01 (encode_condition) + 0x02 (encode_1byte = "end")
    // 小端序：多字节字段低字节在前，但1字节字段不受影响
    std::vector<uint8_t> test_data = {
        0x01, 
        0x02,
        0x00, 0x00, // 补充 encode_2byte 2字节空数据
        0x00, 0x00, 0x00, 0x00, // 补充 encode_4byte 4字节空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 // 补充 encode_8byte 8字节空数据
    };
    
    NewMessage_encode_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_encode_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_encode_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.encode_condition_value, 0x01);
    ASSERT_EQ(result.encode_condition_meaning, "1byte");
    
    ASSERT_EQ(result.encode_1byte_value, 0x02);
    ASSERT_EQ(result.encode_1byte_meaning, "end");
    
    // 其他字段应该保持默认值
    ASSERT_EQ(result.encode_2byte_value, 0);
    ASSERT_EQ(result.encode_2byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_4byte_value, 0);
    ASSERT_EQ(result.encode_4byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_8byte_value, 0);
    ASSERT_EQ(result.encode_8byte_meaning, "Unknown");
    
    // 验证序列化
    uint8_t buffer[32] = {0};
    WriteResult serialize_result = serialize_NewMessage_encode_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x01);  // encode_condition
    ASSERT_EQ(buffer[1], 0x02);  // encode_1byte
    // 其他字段都是0
    
    test_utils::test_pass("newmessage_encode_6_condition_equals_1");
    return true;
}

/**
 * 测试用例：encode_condition = 2 (should parse 2-byte field)
 */
bool test_newmessage_encode_6_condition_equals_2() {
    test_utils::test_begin("newmessage_encode_6_condition_equals_2 (Little Endian)");
    
    // 准备测试数据：0x02 (encode_condition) + 0x0100 (encode_2byte = "offline" 小端序)
    // 值0x0001在小端序中存储为0x01 0x00
    std::vector<uint8_t> test_data = {
        0x02, 
        0x00,// 填充 encode_1byte 1字节空数据
        0x01, 0x00,
        0x00, 0x00, 0x00, 0x00, // 补充 encode_4byte 4字节空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 // 补充 encode_8byte 8字节空数据
    };
    
    NewMessage_encode_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_encode_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_encode_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.encode_condition_value, 0x02);
    ASSERT_EQ(result.encode_condition_meaning, "2byte");
    
    ASSERT_EQ(result.encode_2byte_value, 0x0001);  // 小端序解析后应为0x0001
    ASSERT_EQ(result.encode_2byte_meaning, "offline");
    
    // 其他字段应该保持默认值
    ASSERT_EQ(result.encode_1byte_value, 0);
    ASSERT_EQ(result.encode_1byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_4byte_value, 0);
    ASSERT_EQ(result.encode_4byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_8byte_value, 0);
    ASSERT_EQ(result.encode_8byte_meaning, "Unknown");
    
    // 验证序列化
    uint8_t buffer[32] = {0};
    WriteResult serialize_result = serialize_NewMessage_encode_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据 - 小端序
    ASSERT_EQ(buffer[0], 0x02);  // encode_condition
    ASSERT_EQ(buffer[2], 0x01);  // encode_2byte low byte (小端序)
    ASSERT_EQ(buffer[3], 0x00);  // encode_2byte high byte (小端序)
    
    test_utils::test_pass("newmessage_encode_6_condition_equals_2");
    return true;
}

/**
 * 测试用例：encode_condition = 4 (should parse 4-byte field)
 */
bool test_newmessage_encode_6_condition_equals_4() {
    test_utils::test_begin("newmessage_encode_6_condition_equals_4 (Little Endian)");
    
    // 准备测试数据：0x04 (encode_condition) + 0x02000000 (encode_4byte = "operate" 小端序)
    // 值0x00000002在小端序中存储为0x02 0x00 0x00 0x00
    std::vector<uint8_t> test_data = {
        0x04, 
        0x00,// 填充 encode_1byte 1字节空数据
        0x00, 0x00, // 填充 encode_2byte   2字节空数据
        0x02, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0X00, 0X00, 0X00, 0X00// 填充 encode_8byte 8字节空数据
    };
    
    // 初始化结构体，确保所有字段为0或空
    NewMessage_encode_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_encode_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_encode_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.encode_condition_value, 0x04);
    ASSERT_EQ(result.encode_condition_meaning, "4byte");
    
    ASSERT_EQ(result.encode_4byte_value, 0x00000002);  // 小端序解析后应为0x00000002
    ASSERT_EQ(result.encode_4byte_meaning, "operate");
    
    // 其他字段应该保持默认值
    ASSERT_EQ(result.encode_1byte_value, 0);
    ASSERT_EQ(result.encode_1byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_2byte_value, 0);
    ASSERT_EQ(result.encode_2byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_8byte_value, 0);
    ASSERT_EQ(result.encode_8byte_meaning, "Unknown");
    
    // 验证序列化
    uint8_t buffer[32] = {0};
    WriteResult serialize_result = serialize_NewMessage_encode_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据 - 小端序
    ASSERT_EQ(buffer[0], 0x04);  // encode_condition
    ASSERT_EQ(buffer[4], 0x02);  // encode_4byte byte 0 (小端序)
    ASSERT_EQ(buffer[5], 0x00);  // encode_4byte byte 1
    ASSERT_EQ(buffer[6], 0x00);  // encode_4byte byte 2
    ASSERT_EQ(buffer[7], 0x00);  // encode_4byte byte 3
    
    test_utils::test_pass("newmessage_encode_6_condition_equals_4");
    return true;
}

/**
 * 测试用例：encode_condition = 8 (should parse 8-byte field)
 */
bool test_newmessage_encode_6_condition_equals_8() {
    test_utils::test_begin("newmessage_encode_6_condition_equals_8 (Little Endian)");
    
    // 准备测试数据：0x08 (encode_condition) + 0x0300000000000000 (encode_8byte = "white" 小端序)
    // 值0x0000000000000003在小端序中存储为0x03 0x00 0x00 0x00 0x00 0x00 0x00 0x00
    std::vector<uint8_t> test_data = {
        0x08,                    // encode_condition
        0x00,// 填充 encode_1byte 1字节空数据
        0x00, 0x00,              // 填充 encode_2byte 2字节空数据
        0x00, 0x00, 0x00, 0x00,  // 填充 encode_4byte 4字节空数据
        0x03, 0x00, 0x00, 0x00, // encode_8byte low part (小端序)
        0x00, 0x00, 0x00, 0x00  // encode_8byte high part
    };
    
    // 初始化结构体，确保所有字段为0或空
    NewMessage_encode_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_encode_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_encode_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.encode_condition_value, 0x08);
    ASSERT_EQ(result.encode_condition_meaning, "8byte");
    
    ASSERT_EQ(result.encode_8byte_value, 0x0000000000000003ULL);  // 小端序解析后应为0x0000000000000003
    ASSERT_EQ(result.encode_8byte_meaning, "white");
    
    // 其他字段应该保持默认值
    ASSERT_EQ(result.encode_1byte_value, 0);
    ASSERT_EQ(result.encode_1byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_2byte_value, 0);
    ASSERT_EQ(result.encode_2byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_4byte_value, 0);
    ASSERT_EQ(result.encode_4byte_meaning, "Unknown");
    
    // 验证序列化
    uint8_t buffer[32] = {0};
    WriteResult serialize_result = serialize_NewMessage_encode_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据 - 小端序
    ASSERT_EQ(buffer[0], 0x08);  // encode_condition
    // 验证encode_8byte的值 - 小端序
    ASSERT_EQ(buffer[8], 0x03);  // encode_8byte byte 0 (小端序)
    ASSERT_EQ(buffer[9], 0x00);  // byte 1
    ASSERT_EQ(buffer[10], 0x00);  // byte 2
    ASSERT_EQ(buffer[11], 0x00);  // byte 3
    ASSERT_EQ(buffer[12], 0x00);  // byte 4
    ASSERT_EQ(buffer[13], 0x00);  // byte 5
    ASSERT_EQ(buffer[14], 0x00);  // byte 6
    ASSERT_EQ(buffer[15], 0x00);  // byte 7
    
    test_utils::test_pass("newmessage_encode_6_condition_equals_8");
    return true;
}

/**
 * 测试用例：encode_condition = 其他值 (should only parse condition field)
 */
bool test_newmessage_encode_6_condition_other_value() {
    test_utils::test_begin("newmessage_encode_6_condition_other_value (Little Endian)");
    
    // 准备测试数据：只有 encode_condition
    std::vector<uint8_t> test_data = {
        0x10,// 0x10 不是1,2,4,8中的任何一个
        0X00,// 填充 encode_1byte 1字节空数据
        0x00, 0x00, // 补充 encode_2byte 2字节空数据
        0x00, 0x00, 0x00, 0x00, // 补充 encode_4byte 4字节空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 // 补充 encode_8byte 8字节空数据
    };  
    
    // 初始化结构体，确保所有字段为0或空
    NewMessage_encode_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_encode_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_encode_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.encode_condition_value, 0x10);
    ASSERT_EQ(result.encode_condition_meaning, "Unknown");  // 未定义的映射
    
    // 其他字段应该保持默认值
    ASSERT_EQ(result.encode_1byte_value, 0);
    ASSERT_EQ(result.encode_1byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_2byte_value, 0);
    ASSERT_EQ(result.encode_2byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_4byte_value, 0);
    ASSERT_EQ(result.encode_4byte_meaning, "Unknown");
    
    ASSERT_EQ(result.encode_8byte_value, 0);
    ASSERT_EQ(result.encode_8byte_meaning, "Unknown");
    
    // 验证序列化
    uint8_t buffer[32] = {0};
    WriteResult serialize_result = serialize_NewMessage_encode_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x10);  // encode_condition
    
    test_utils::test_pass("newmessage_encode_6_condition_other_value");
    return true;
}

/**
 * @brief 测试 NewMessage_encode_6 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_encode_6_error_handling() {
    test_utils::test_begin("newmessage_encode_6_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2] = {0};
    NewMessage_encode_6_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_encode_6(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_encode_6(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化时数据不足的情况（需要condition+1byte但只有condition）
    uint8_t incomplete_data[1] = {0x01};  // 只有condition，没有1byte数据
    ParseResult insufficient_result = deserialize_NewMessage_encode_6(
        incomplete_data,
        sizeof(incomplete_data),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_encode_6_Result original_data;
    original_data.encode_condition_value = 0x01;
    original_data.encode_1byte_value = 0x00;
    original_data.encode_2byte_value = 0x0000;
    original_data.encode_4byte_value = 0x00000000;
    original_data.encode_8byte_value = 0x0000000000000000ULL;
    
    uint8_t small_buffer[16];
    WriteResult small_buffer_result = serialize_NewMessage_encode_6(
        original_data,
        small_buffer,
        0,  // 缓冲区太小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_encode_6(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
    
    test_utils::test_pass("newmessage_encode_6_error_handling");
    return true;
}