// test_newmessage_struct_8_codec.cpp
// 小端序下，对结构体字段进行有效性条件设置测试。
// 结构体内部字段：数组、结构体、报文标识、填充、保留字。
// 将结构体struct_condition中的无符号整数作为有效性条件。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include "newmessage_struct_8_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 1 (应该解析 struct_1)
 */
bool test_newmessage_struct_8_condition_equals_1() {
    test_utils::test_begin("newmessage_struct_8_condition_equals_1 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // 1字节条件字段: 0x01
    // struct_1: 5个uint8_t数组（单字节，字节序不影响）
    std::vector<uint8_t> test_data = {
        0x01,           // struct_condition.unsignedInt_1byte
        0x01, 0x02, 0x03, 0x04, 0x05,  // struct_1.array_uint (5个元素)
        0x00, 0x00, 0x00, 0x00, 0x00,  // 补充struct_2.struct_2_1
        0x04, 0x00, 0x00// 补充struct_3 (messageId + padding + reserved)
    };
    
    NewMessage_struct_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_8_serialized_size(result));  // 1 + 5 = 6字节
    
    // 验证条件字段值
    ASSERT_EQ(result.struct_condition.unsignedInt_1byte, 0x01);
    
    // 验证 struct_1: array_uint
    ASSERT_EQ(result.struct_1.array_uint.size(), 5);
    ASSERT_EQ(result.struct_1.array_uint[0], 0x01);
    ASSERT_EQ(result.struct_1.array_uint[1], 0x02);
    ASSERT_EQ(result.struct_1.array_uint[2], 0x03);
    ASSERT_EQ(result.struct_1.array_uint[3], 0x04);
    ASSERT_EQ(result.struct_1.array_uint[4], 0x05);
    
    // 验证其他结构体应为默认值（因为条件不满足，不解析）
    ASSERT_EQ(result.struct_2.struct_2_1.unsignedInt_1byte, 0);
    ASSERT_EQ(result.struct_2.struct_2_1.signedInt_1byte, 0);
    ASSERT_EQ(result.struct_2.struct_2_1.string_3byte, "");
    ASSERT_EQ(result.struct_3.messageId_1byte, 4);  // 默认构造函数设置为4
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 序列化总是写入所有字段，总长度为1+5+5+3=14字节
    ASSERT_EQ(serialize_result.bytes_written, 14);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x01);  // struct_condition.unsignedInt_1byte
    // struct_1.array_uint
    ASSERT_EQ(buffer[1], 0x01);
    ASSERT_EQ(buffer[2], 0x02);
    ASSERT_EQ(buffer[3], 0x03);
    ASSERT_EQ(buffer[4], 0x04);
    ASSERT_EQ(buffer[5], 0x05);
    // struct_2（使用默认值序列化）
    ASSERT_EQ(buffer[6], 0x00);  // struct_2.struct_2_1.unsignedInt_1byte
    ASSERT_EQ(buffer[7], 0x00);  // struct_2.struct_2_1.signedInt_1byte
    ASSERT_EQ(buffer[8], 0x00);  // struct_2.struct_2_1.string_3byte (第一个字符)
    ASSERT_EQ(buffer[9], 0x00);  // 第二个字符
    ASSERT_EQ(buffer[10], 0x00); // 第三个字符
    // struct_3
    ASSERT_EQ(buffer[11], 0x04);  // struct_3.messageId_1byte
    ASSERT_EQ(buffer[12], 0x00);  // padding_1byte
    ASSERT_EQ(buffer[13], 0x00);  // reserved_1byte
    
    test_utils::test_pass("newmessage_struct_8_condition_equals_1");
    return true;
}

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 2 (应该解析 struct_2)
 */
bool test_newmessage_struct_8_condition_equals_2() {
    test_utils::test_begin("newmessage_struct_8_condition_equals_2 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // 1字节条件字段: 0x02
    // struct_2: struct_2_1 (uint8_t, int8_t, 3字节字符串)
    std::vector<uint8_t> test_data = {
        0x02,           // struct_condition.unsignedInt_1byte
        0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_1.array_uint
        0x7F,           // struct_2.struct_2_1.unsignedInt_1byte (127)
        0x80,           // struct_2.struct_2_1.signedInt_1byte (-128的补码)
        'a', 'b', 'c',   // struct_2.struct_2_1.string_3byte
        0x04, 0x00, 0x00// 填充struct_3 (messageId + padding + reserved)
    };
    
    NewMessage_struct_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_8_serialized_size(result));  // 1 + 1 + 1 + 3 = 6字节
    
    // 验证条件字段值
    ASSERT_EQ(result.struct_condition.unsignedInt_1byte, 0x02);
    
    // 验证 struct_2: struct_2_1
    ASSERT_EQ(result.struct_2.struct_2_1.unsignedInt_1byte, 0x7F);  // 127
    ASSERT_EQ(result.struct_2.struct_2_1.signedInt_1byte, -128);    // -128
    ASSERT_EQ(result.struct_2.struct_2_1.string_3byte, "abc");
    
    // 验证其他结构体应为默认值（因为条件不满足，不解析）
    ASSERT_EQ(result.struct_1.array_uint.size(), 5);  // 默认构造函数初始化为5个0
    for (int i = 0; i < 5; i++) {
        ASSERT_EQ(result.struct_1.array_uint[i], 0);
    }
    ASSERT_EQ(result.struct_3.messageId_1byte, 4);  // 默认构造函数设置为4
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 序列化总是写入所有字段，总长度为1+5+5+3=14字节
    ASSERT_EQ(serialize_result.bytes_written, 14);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x02);  // struct_condition.unsignedInt_1byte
    // struct_1.array_uint (默认值)
    for (int i = 1; i <= 5; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    // struct_2
    ASSERT_EQ(buffer[6], 0x7F);  // struct_2.struct_2_1.unsignedInt_1byte
    ASSERT_EQ(buffer[7], 0x80);  // struct_2.struct_2_1.signedInt_1byte
    ASSERT_EQ(buffer[8], 'a');   // struct_2.struct_2_1.string_3byte
    ASSERT_EQ(buffer[9], 'b');
    ASSERT_EQ(buffer[10], 'c');
    // struct_3
    ASSERT_EQ(buffer[11], 0x04);  // struct_3.messageId_1byte
    ASSERT_EQ(buffer[12], 0x00);  // padding_1byte
    ASSERT_EQ(buffer[13], 0x00);  // reserved_1byte
    
    test_utils::test_pass("newmessage_struct_8_condition_equals_2");
    return true;
}

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 3 (应该解析 struct_3)
 */
bool test_newmessage_struct_8_condition_equals_3() {
    test_utils::test_begin("newmessage_struct_8_condition_equals_3 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // 1字节条件字段: 0x03
    // struct_3: messageId_1byte (必须为4) + 2字节填充
    std::vector<uint8_t> test_data = {
        0x03,           // struct_condition.unsignedInt_1byte
        0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_1.array_uint
        0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_2.struct_2_1
        0x04,           // struct_3.messageId_1byte (必须为4)
        0x00,           // padding_1byte
        0x00            // reserved_1byte
    };
    
    NewMessage_struct_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_8_serialized_size(result));  // 1 + 5 + 5 + 3 = 14字节
    
    // 验证条件字段值
    ASSERT_EQ(result.struct_condition.unsignedInt_1byte, 0x03);
    
    // 验证 struct_3
    ASSERT_EQ(result.struct_3.messageId_1byte, 0x04);  // 必须为4
    
    // 验证其他结构体应为默认值（因为条件不满足，不解析）
    ASSERT_EQ(result.struct_1.array_uint.size(), 5);  // 默认构造函数初始化为5个0
    for (int i = 0; i < 5; i++) {
        ASSERT_EQ(result.struct_1.array_uint[i], 0);
    }
    ASSERT_EQ(result.struct_2.struct_2_1.unsignedInt_1byte, 0);
    ASSERT_EQ(result.struct_2.struct_2_1.signedInt_1byte, 0);
    ASSERT_EQ(result.struct_2.struct_2_1.string_3byte, "");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 序列化总是写入所有字段，总长度为1+5+5+3=14字节
    ASSERT_EQ(serialize_result.bytes_written, 14);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x03);  // struct_condition.unsignedInt_1byte
    // struct_1.array_uint (默认值)
    for (int i = 1; i <= 5; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    // struct_2 (默认值)
    for (int i = 6; i <= 10; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    // struct_3
    ASSERT_EQ(buffer[11], 0x04);  // struct_3.messageId_1byte
    ASSERT_EQ(buffer[12], 0x00);  // padding_1byte
    ASSERT_EQ(buffer[13], 0x00);  // reserved_1byte
    
    test_utils::test_pass("newmessage_struct_8_condition_equals_3");
    return true;
}

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 0 (不解析任何条件结构体)
 */
bool test_newmessage_struct_8_condition_equals_0() {
    test_utils::test_begin("newmessage_struct_8_condition_equals_0 (Little Endian)");
    
    // 准备测试数据：只有条件字段，值为0
    std::vector<uint8_t> test_data = {
        0x00,
        0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_1.array_uint
        0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_2.struct_2_1
        0x04,           // struct_3.messageId_1byte (必须为4)
        0x00,           // padding_1byte
        0x00            // reserved_1byte
    };
    
    NewMessage_struct_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_8_serialized_size(result));  // 1 + 5 + 5 + 3 = 14字节
    
    // 验证条件字段值
    ASSERT_EQ(result.struct_condition.unsignedInt_1byte, 0x00);
    
    // 验证所有条件结构体应为默认值（因为条件不满足，不解析）
    ASSERT_EQ(result.struct_1.array_uint.size(), 5);  // 默认构造函数初始化为5个0
    for (int i = 0; i < 5; i++) {
        ASSERT_EQ(result.struct_1.array_uint[i], 0);
    }
    ASSERT_EQ(result.struct_2.struct_2_1.unsignedInt_1byte, 0);
    ASSERT_EQ(result.struct_2.struct_2_1.signedInt_1byte, 0);
    ASSERT_EQ(result.struct_2.struct_2_1.string_3byte, "");
    ASSERT_EQ(result.struct_3.messageId_1byte, 4);  // 默认构造函数设置为4
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 序列化总是写入所有字段，总长度为1+5+5+3=14字节
    ASSERT_EQ(serialize_result.bytes_written, 14);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x00);  // struct_condition.unsignedInt_1byte
    // 其余部分都应该是默认值
    // struct_1.array_uint (默认值)
    for (int i = 1; i <= 5; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    // struct_2 (默认值)
    for (int i = 6; i <= 10; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    // struct_3
    ASSERT_EQ(buffer[11], 0x04);  // struct_3.messageId_1byte (默认构造函数设置为4)
    ASSERT_EQ(buffer[12], 0x00);  // padding_1byte
    ASSERT_EQ(buffer[13], 0x00);  // reserved_1byte
    
    test_utils::test_pass("newmessage_struct_8_condition_equals_0");
    return true;
}

/**
 * 测试用例：struct_3的messageId不是4的情况（应该返回错误）
 */
bool test_newmessage_struct_8_invalid_messageId() {
    test_utils::test_begin("newmessage_struct_8_invalid_messageId (Little Endian)");
    
    // 准备测试数据：
    // 条件字段: 0x03
    // 但messageId不为4（应该返回错误）
    std::vector<uint8_t> test_data = {
        0x03,           // struct_condition.unsignedInt_1byte
        0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_1.array_uint
        0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_2.struct_2_1
        0x05,           // struct_3.messageId_1byte (不是4，应该失败)
        0x00,           // padding_1byte
        0x00            // reserved_1byte
    };
    
    NewMessage_struct_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果应该失败
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
    
    test_utils::test_pass("newmessage_struct_8_invalid_messageId");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_8 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_struct_8_error_handling()
{
    test_utils::test_begin("newmessage_struct_8_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2] = {0};
    NewMessage_struct_8_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_struct_8(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_struct_8(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化时数据不足的情况（条件字段为1，但缺少array_uint数据）
    std::vector<uint8_t> insufficientData_1 = {0x01};  // 只有条件字段，缺少5字节数组
    ParseResult insufficient_result_1 = deserialize_NewMessage_struct_8(
        insufficientData_1.data(),
        insufficientData_1.size(),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result_1.is_success());
    ASSERT_EQ(insufficient_result_1.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据不足的情况（条件字段为2，但缺少struct_2数据）
    std::vector<uint8_t> insufficientData_2 = {0x02, 0x7F};  // 只有条件字段和unsignedInt_1byte
    ParseResult insufficient_result_2 = deserialize_NewMessage_struct_8(
        insufficientData_2.data(),
        insufficientData_2.size(),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result_2.is_success());
    ASSERT_EQ(insufficient_result_2.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据不足的情况（条件字段为3，但缺少struct_3数据）
    std::vector<uint8_t> insufficientData_3 = {0x03, 0x04};  // 只有条件字段和messageId，缺少填充字节
    ParseResult insufficient_result_3 = deserialize_NewMessage_struct_8(
        insufficientData_3.data(),
        insufficientData_3.size(),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result_3.is_success());
    ASSERT_EQ(insufficient_result_3.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_struct_8_Result original_data;
    original_data.struct_condition.unsignedInt_1byte = 0x01;
    original_data.struct_1.array_uint = {0x01, 0x02, 0x03, 0x04, 0x05};
    uint8_t small_buffer[14];  // 实际需要14字节
    WriteResult small_buffer_result = serialize_NewMessage_struct_8(
        original_data,
        small_buffer,
        0,  // 缓冲区大小为0
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_struct_8(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t tiny_buffer[10];  // 需要14字节，只有10字节
    WriteResult tiny_buffer_result = serialize_NewMessage_struct_8(
        original_data,
        tiny_buffer,
        sizeof(tiny_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(tiny_buffer_result.is_success());
    ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时array_uint数组大小不正确的情况
    NewMessage_struct_8_Result invalid_array_data;
    invalid_array_data.struct_condition.unsignedInt_1byte = 0x01;
    invalid_array_data.struct_1.array_uint = {0x01, 0x02, 0x03};  // 只有3个元素，应该是5个
    uint8_t buffer[14];
    WriteResult array_error_result = serialize_NewMessage_struct_8(
        invalid_array_data,
        buffer,
        sizeof(buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(array_error_result.is_success());
    ASSERT_EQ(array_error_result.code, ErrorCode::LengthMismatch);

    test_utils::test_pass("newmessage_struct_8_error_handling");
    return true;
}