// test_newmessage_bcd_2_codec.cpp
// 小端序下，对BCD编码进行测试
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_bcd_2_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：正常BCD数据解析
 */
bool test_newmessage_bcd_2_normal() {
    test_utils::test_begin("newmessage_bcd_2_normal (Little Endian)");
    
    // 准备测试数据：
    // 1字节BCD: 0x12 -> "12"
    // 2字节BCD: 0x12, 0x34 -> "1234" (小端序：字节顺序不变，因为BCD是逐字节处理的)
    // 4字节BCD: 0x12, 0x34, 0x56, 0x78 -> "12345678"
    // 8字节BCD: 0x12, 0x34, 0x56, 0x78, 0x90, 0x12, 0x34, 0x56 -> "1234567890123456"
    std::vector<uint8_t> test_data = {
        0x12,                       // bcd_1byte = 0x12
        0x12, 0x34,                 // bcd_2byte = 0x1234
        0x12, 0x34, 0x56, 0x78,     // bcd_4byte = 0x12345678
        0x12, 0x34, 0x56, 0x78, 0x90, 0x12, 0x34, 0x56  // bcd_8byte = 0x1234567890123456
    };
    
    NewMessage_bcd_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_2(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, 15);
    
    // 验证字段值
    ASSERT_EQ(result.bcd_1byte, "12");
    ASSERT_EQ(result.bcd_2byte, "1234");
    ASSERT_EQ(result.bcd_4byte, "12345678");
    ASSERT_EQ(result.bcd_8byte, "1234567890123456");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_2(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), 15);
    
    test_utils::test_pass("newmessage_bcd_2_normal");
    return true;
}

/**
 * 测试用例：BCD包含前导零的情况
 */
bool test_newmessage_bcd_2_with_leading_zeros() {
    test_utils::test_begin("newmessage_bcd_2_with_leading_zeros (Little Endian)");
    
    // 准备测试数据：
    // 1字节BCD: 0x01 -> "01"
    // 2字节BCD: 0x00, 0x12 -> "0012"
    // 4字节BCD: 0x00, 0x00, 0x03, 0x45 -> "00000345"
    // 8字节BCD: 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x78 -> "0000000000000678"
    std::vector<uint8_t> test_data = {
        0x01,                       // bcd_1byte = 0x01
        0x00, 0x12,                 // bcd_2byte = 0x0012
        0x00, 0x00, 0x03, 0x45,     // bcd_4byte = 0x00000345
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x78  // bcd_8byte = 0x0000000000000678
    };
    
    NewMessage_bcd_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_2(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, 15);
    
    // 验证字段值
    ASSERT_EQ(result.bcd_1byte, "01");
    ASSERT_EQ(result.bcd_2byte, "0012");
    ASSERT_EQ(result.bcd_4byte, "00000345");
    ASSERT_EQ(result.bcd_8byte, "0000000000000678");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_2(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), 15);
    
    test_utils::test_pass("newmessage_bcd_2_with_leading_zeros");
    return true;
}

/**
 * 测试用例：BCD包含最大值的情况
 */
bool test_newmessage_bcd_2_max_values() {
    test_utils::test_begin("newmessage_bcd_2_max_values (Little Endian)");
    
    // 准备测试数据：
    // 1字节BCD: 0x99 -> "99"
    // 2字节BCD: 0x99, 0x99 -> "9999"
    // 4字节BCD: 0x99, 0x99, 0x99, 0x99 -> "99999999"
    // 8字节BCD: 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99 -> "9999999999999999"
    std::vector<uint8_t> test_data = {
        0x99,                       // bcd_1byte = 0x99
        0x99, 0x99,                 // bcd_2byte = 0x9999
        0x99, 0x99, 0x99, 0x99,     // bcd_4byte = 0x99999999
        0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99  // bcd_8byte = 0x9999999999999999
    };
    
    NewMessage_bcd_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_2(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, 15);
    
    // 验证字段值
    ASSERT_EQ(result.bcd_1byte, "99");
    ASSERT_EQ(result.bcd_2byte, "9999");
    ASSERT_EQ(result.bcd_4byte, "99999999");
    ASSERT_EQ(result.bcd_8byte, "9999999999999999");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_2(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), 15);
    
    test_utils::test_pass("newmessage_bcd_2_max_values");
    return true;
}

/**
 * 测试用例：BCD包含无效值的情况（应该失败）
 */
bool test_newmessage_bcd_2_invalid_bcd() {
    test_utils::test_begin("newmessage_bcd_2_invalid_bcd (Little Endian)");
    
    // 准备测试数据：包含非BCD值0x0A（低4位为0xA，不是有效的BCD数字）
    std::vector<uint8_t> test_data = {
        0x12,                       // bcd_1byte = 0x12 (有效)
        0x12, 0x34,                 // bcd_2byte = 0x1234 (有效)
        0x12, 0x34, 0x56, 0x78,     // bcd_4byte = 0x12345678 (有效)
        0x12, 0x34, 0x56, 0x78, 0x90, 0x12, 0x34, 0x0A  // bcd_8byte最后一个字节0x0A是无效的
    };
    
    NewMessage_bcd_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_2(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化应该失败
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
    
    test_utils::test_pass("newmessage_bcd_2_invalid_bcd");
    return true;
}

/**
 * 测试用例：数据不足的情况
 */
bool test_newmessage_bcd_2_insufficient_data() {
    test_utils::test_begin("newmessage_bcd_2_insufficient_data (Little Endian)");
    
    // 准备测试数据：只有14个字节，缺少1个字节
    std::vector<uint8_t> test_data = {
        0x12,                       // bcd_1byte
        0x12, 0x34,                 // bcd_2byte
        0x12, 0x34, 0x56, 0x78,     // bcd_4byte
        0x12, 0x34, 0x56, 0x78, 0x90, 0x12, 0x34  // 只有7个字节，缺少第8个
    };
    
    NewMessage_bcd_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_2(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化应该失败
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InsufficientData);
    
    test_utils::test_pass("newmessage_bcd_2_insufficient_data");
    return true;
}

/**
 * 测试用例：字符串长度超过BCD容量（应该失败）
 */
bool test_newmessage_bcd_2_string_too_long() {
    test_utils::test_begin("newmessage_bcd_2_string_too_long (Little Endian)");
    
    // 准备测试数据：字符串长度超过BCD容量
    NewMessage_bcd_2_Result original_data;
    original_data.bcd_1byte = "123";      // 3位数字，但1字节BCD只能容纳2位
    original_data.bcd_2byte = "12";       // 正常
    original_data.bcd_4byte = "12345678"; // 正常
    original_data.bcd_8byte = "12345678901234567890"; // 20位数字，但8字节BCD只能容纳16位
    
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_2(
        original_data, buffer, sizeof(buffer), ByteOrder::Little);
    
    // 验证序列化应该失败
    ASSERT_FALSE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.code, ErrorCode::InvalidValue);
    
    test_utils::test_pass("newmessage_bcd_2_string_too_long");
    return true;
}

/**
 * @brief 测试 NewMessage_bcd_2 的错误处理
 */
bool test_newmessage_bcd_2_error_handling()
{
    test_utils::test_begin("newmessage_bcd_2_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_bcd_2_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_bcd_2(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_bcd_2(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区为空的情况
    NewMessage_bcd_2_Result original_data;
    original_data.bcd_1byte = "12";
    original_data.bcd_2byte = "1234";
    original_data.bcd_4byte = "12345678";
    original_data.bcd_8byte = "1234567890123456";
    
    uint8_t small_buffer[20];
    WriteResult null_buffer_result = serialize_NewMessage_bcd_2(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    WriteResult small_buffer_result = serialize_NewMessage_bcd_2(
        original_data,
        small_buffer,
        10,  // 缓冲区太小（需要15字节）
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_bcd_2_error_handling");
    return true;
}

/**
 * 测试用例：空字符串的情况（应该用0填充）
 */
bool test_newmessage_bcd_2_empty_string()
{
    test_utils::test_begin("newmessage_bcd_2_empty_string (Little Endian)");

    // 准备测试数据：空字符串
    NewMessage_bcd_2_Result original_data;
    original_data.bcd_1byte = "";
    original_data.bcd_2byte = "";
    original_data.bcd_4byte = "";
    original_data.bcd_8byte = "";

    // 序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_2(
        original_data, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);

    // 预期的结果应该是全0
    uint8_t expected[15] = {
        0x00,                       // bcd_1byte: "00"
        0x00, 0x00,                 // bcd_2byte: "0000"
        0x00, 0x00, 0x00, 0x00,     // bcd_4byte: "00000000"
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // bcd_8byte: "0000000000000000"
    };
    
    ASSERT_MEM_EQ(buffer, expected, 15);

    // 反序列化验证
    NewMessage_bcd_2_Result result_data;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_2(
        buffer, serialize_result.bytes_written, result_data, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(result_data.bcd_1byte, "00");
    ASSERT_EQ(result_data.bcd_2byte, "0000");
    ASSERT_EQ(result_data.bcd_4byte, "00000000");
    ASSERT_EQ(result_data.bcd_8byte, "0000000000000000");
    
    test_utils::test_pass("newmessage_bcd_2_empty_string");
    return true;
}
