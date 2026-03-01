// test_newmessage_signedint_2_codec.cpp
// 小端序下，对有符号整数1、2、4、8字节进行测试。
#include <iostream>
#include <vector>
#include <limits>
#include "test_framework.h"
#include "newmessage_signedint_2_codec.h"
using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_signedInt_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_signedint_2_normal_values() {
    test_utils::test_begin("newmessage_signedint_2_normal_values (Little Endian)");
    
    // 准备测试数据：使用小端序
    // 结构体顺序：signedInt_1byte, signedInt_2byte, signedInt_4byte, signedInt_8byte
    std::vector<uint8_t> test_data = {
        0x7F,                           // signedInt_1byte = 127 (max positive int8)
        0x34, 0x12,                     // signedInt_2byte = 0x1234 = 4660 (little endian: 0x34 0x12)
        0x78, 0x56, 0x34, 0x12,         // signedInt_4byte = 0x12345678 = 305419896 (little endian)
        0xF0, 0xDE, 0xBC, 0x9A, 0x78, 0x56, 0x34, 0x12  // signedInt_8byte = 0x123456789ABCDEF0 (little endian)
    };
    
    NewMessage_signedInt_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_2(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, 15);
    
    // 验证字段值（小端序）
    ASSERT_EQ(result.signedInt_1byte, 127);
    ASSERT_EQ(result.signedInt_2byte, 0x1234);      // 小端序：0x34 0x12 = 0x1234
    ASSERT_EQ(result.signedInt_4byte, 0x12345678);  // 小端序：0x78 0x56 0x34 0x12 = 0x12345678
    ASSERT_EQ(result.signedInt_8byte, 0x123456789ABCDEF0LL);  // 小端序
    
    // 测试负数（小端序）
    std::vector<uint8_t> test_data_negative = {
        0x80,                           // signedInt_1byte = -128 (min negative int8)
        0x00, 0x80,                     // signedInt_2byte = -32768 (little endian: 0x00 0x80)
        0x00, 0x00, 0x00, 0x80,         // signedInt_4byte = -2147483648 (little endian)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80  // signedInt_8byte = -9223372036854775808 (little endian)
    };
    
    NewMessage_signedInt_2_Result result_negative;
    ParseResult deserialize_result_negative = deserialize_NewMessage_signedInt_2(
        test_data_negative.data(), test_data_negative.size(), result_negative, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result_negative.is_success());
    ASSERT_EQ(deserialize_result_negative.bytes_consumed, 15);
    
    ASSERT_EQ(result_negative.signedInt_1byte, -128);
    ASSERT_EQ(result_negative.signedInt_2byte, -32768);
    ASSERT_EQ(result_negative.signedInt_4byte, -2147483648);
    ASSERT_EQ(result_negative.signedInt_8byte, -9223372036854775808LL);
    
    // 验证序列化（小端序）
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_2(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（应与原始测试数据相同）
    ASSERT_MEM_EQ(buffer, test_data.data(), 15);
    
    // 验证负数的序列化
    uint8_t buffer_negative[20] = {0};
    WriteResult serialize_result_negative = serialize_NewMessage_signedInt_2(
        result_negative, buffer_negative, sizeof(buffer_negative), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result_negative.is_success());
    ASSERT_EQ(serialize_result_negative.bytes_written, 15);
    
    ASSERT_MEM_EQ(buffer_negative, test_data_negative.data(), 15);
    
    // 测试混合正负数
    std::vector<uint8_t> test_data_mixed = {
        0xFF,                           // signedInt_1byte = -1
        0x00, 0x80,                     // signedInt_2byte = -32768
        0x78, 0x56, 0x34, 0x12,         // signedInt_4byte = 0x12345678
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80  // signedInt_8byte = -9223372036854775808
    };
    
    NewMessage_signedInt_2_Result result_mixed;
    ParseResult deserialize_result_mixed = deserialize_NewMessage_signedInt_2(
        test_data_mixed.data(), test_data_mixed.size(), result_mixed, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result_mixed.is_success());
    ASSERT_EQ(result_mixed.signedInt_1byte, -1);
    ASSERT_EQ(result_mixed.signedInt_2byte, -32768);
    ASSERT_EQ(result_mixed.signedInt_4byte, 0x12345678);
    ASSERT_EQ(result_mixed.signedInt_8byte, -9223372036854775808LL);
    
    test_utils::test_pass("newmessage_signedint_2_normal_values");
    return true;
}
/**
 * @brief 测试 NewMessage_signedInt_2 的边界值测试
 * 
 * 验证在各数据类型的最大值和最小值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_signedint_2_boundary_values() {
    test_utils::test_begin("newmessage_signedint_2_boundary_values (Little Endian)");
    
    // 获取各类型的最大值和最小值
    int8_t max_int8 = std::numeric_limits<int8_t>::max();
    int8_t min_int8 = std::numeric_limits<int8_t>::min();
    int16_t max_int16 = std::numeric_limits<int16_t>::max();
    int16_t min_int16 = std::numeric_limits<int16_t>::min();
    int32_t max_int32 = std::numeric_limits<int32_t>::max();
    int32_t min_int32 = std::numeric_limits<int32_t>::min();
    int64_t max_int64 = std::numeric_limits<int64_t>::max();
    int64_t min_int64 = std::numeric_limits<int64_t>::min();
    
    // 测试最大值（小端序）
    NewMessage_signedInt_2_Result max_result;
    max_result.signedInt_1byte = max_int8;
    max_result.signedInt_2byte = max_int16;
    max_result.signedInt_4byte = max_int32;
    max_result.signedInt_8byte = max_int64;
    
    uint8_t max_buffer[20] = {0};
    WriteResult max_serialize_result = serialize_NewMessage_signedInt_2(
        max_result, max_buffer, sizeof(max_buffer), ByteOrder::Little);
    
    ASSERT_TRUE(max_serialize_result.is_success());
    ASSERT_EQ(max_serialize_result.bytes_written, 15);
    
    NewMessage_signedInt_2_Result max_deserialized;
    ParseResult max_deserialize_result = deserialize_NewMessage_signedInt_2(
        max_buffer, max_serialize_result.bytes_written, max_deserialized, ByteOrder::Little);
    
    ASSERT_TRUE(max_deserialize_result.is_success());
    ASSERT_EQ(max_deserialize_result.bytes_consumed, 15);
    
    ASSERT_EQ(max_result.signedInt_1byte, max_deserialized.signedInt_1byte);
    ASSERT_EQ(max_result.signedInt_2byte, max_deserialized.signedInt_2byte);
    ASSERT_EQ(max_result.signedInt_4byte, max_deserialized.signedInt_4byte);
    ASSERT_EQ(max_result.signedInt_8byte, max_deserialized.signedInt_8byte);
    
    // 测试最小值（小端序）
    NewMessage_signedInt_2_Result min_result;
    min_result.signedInt_1byte = min_int8;
    min_result.signedInt_2byte = min_int16;
    min_result.signedInt_4byte = min_int32;
    min_result.signedInt_8byte = min_int64;
    
    uint8_t min_buffer[20] = {0};
    WriteResult min_serialize_result = serialize_NewMessage_signedInt_2(
        min_result, min_buffer, sizeof(min_buffer), ByteOrder::Little);
    
    ASSERT_TRUE(min_serialize_result.is_success());
    ASSERT_EQ(min_serialize_result.bytes_written, 15);
    
    NewMessage_signedInt_2_Result min_deserialized;
    ParseResult min_deserialize_result = deserialize_NewMessage_signedInt_2(
        min_buffer, min_serialize_result.bytes_written, min_deserialized, ByteOrder::Little);
    
    ASSERT_TRUE(min_deserialize_result.is_success());
    ASSERT_EQ(min_deserialize_result.bytes_consumed, 15);
    
    ASSERT_EQ(min_result.signedInt_1byte, min_deserialized.signedInt_1byte);
    ASSERT_EQ(min_result.signedInt_2byte, min_deserialized.signedInt_2byte);
    ASSERT_EQ(min_result.signedInt_4byte, min_deserialized.signedInt_4byte);
    ASSERT_EQ(min_result.signedInt_8byte, min_deserialized.signedInt_8byte);
    
    // 测试混合值（最大和最小混合）
    NewMessage_signedInt_2_Result mixed_result;
    mixed_result.signedInt_1byte = max_int8;
    mixed_result.signedInt_2byte = min_int16;
    mixed_result.signedInt_4byte = max_int32;
    mixed_result.signedInt_8byte = min_int64;
    
    uint8_t mixed_buffer[20] = {0};
    WriteResult mixed_serialize_result = serialize_NewMessage_signedInt_2(
        mixed_result, mixed_buffer, sizeof(mixed_buffer), ByteOrder::Little);
    
    ASSERT_TRUE(mixed_serialize_result.is_success());
    
    NewMessage_signedInt_2_Result mixed_deserialized;
    ParseResult mixed_deserialize_result = deserialize_NewMessage_signedInt_2(
        mixed_buffer, mixed_serialize_result.bytes_written, mixed_deserialized, ByteOrder::Little);
    
    ASSERT_TRUE(mixed_deserialize_result.is_success());
    
    ASSERT_EQ(mixed_result.signedInt_1byte, mixed_deserialized.signedInt_1byte);
    ASSERT_EQ(mixed_result.signedInt_2byte, mixed_deserialized.signedInt_2byte);
    ASSERT_EQ(mixed_result.signedInt_4byte, mixed_deserialized.signedInt_4byte);
    ASSERT_EQ(mixed_result.signedInt_8byte, mixed_deserialized.signedInt_8byte);
    
    // 测试零值
    NewMessage_signedInt_2_Result zero_result;
    zero_result.signedInt_1byte = 0;
    zero_result.signedInt_2byte = 0;
    zero_result.signedInt_4byte = 0;
    zero_result.signedInt_8byte = 0;
    
    uint8_t zero_buffer[20] = {0};
    WriteResult zero_serialize_result = serialize_NewMessage_signedInt_2(
        zero_result, zero_buffer, sizeof(zero_buffer), ByteOrder::Little);
    
    ASSERT_TRUE(zero_serialize_result.is_success());
    
    NewMessage_signedInt_2_Result zero_deserialized;
    ParseResult zero_deserialize_result = deserialize_NewMessage_signedInt_2(
        zero_buffer, zero_serialize_result.bytes_written, zero_deserialized, ByteOrder::Little);
    
    ASSERT_TRUE(zero_deserialize_result.is_success());
    
    ASSERT_EQ(zero_result.signedInt_1byte, zero_deserialized.signedInt_1byte);
    ASSERT_EQ(zero_result.signedInt_2byte, zero_deserialized.signedInt_2byte);
    ASSERT_EQ(zero_result.signedInt_4byte, zero_deserialized.signedInt_4byte);
    ASSERT_EQ(zero_result.signedInt_8byte, zero_deserialized.signedInt_8byte);
    
    test_utils::test_pass("newmessage_signedint_2_boundary_values");
    return true;
}
/**
 * @brief 测试 NewMessage_signedInt_2 的错误处理测试
 * 
 * 验证在各种错误情况下，序列化和反序列化功能的错误处理是否正确
 */
bool test_newmessage_signedint_2_error_handling() {
    test_utils::test_begin("newmessage_signedint_2_error_handling");
    
    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_signedInt_2_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_signedInt_2(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_signedInt_2(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试序列化时长度为0的情况
    NewMessage_signedInt_2_Result original_data;
    original_data.signedInt_1byte = 0x01;
    original_data.signedInt_2byte = 0x0203;
    original_data.signedInt_4byte = 0x04050607;
    original_data.signedInt_8byte = 0x08090A0B0C0D0E0F;

    uint8_t small_buffer[15];

    WriteResult small_buffer_result = serialize_NewMessage_signedInt_2(
        original_data,
        small_buffer,
        0,  // 缓冲区大小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_signedInt_2(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
    
    test_utils::test_pass("newmessage_signedint_2_error_handling");
    return true;
}

bool test_newmessage_signedint_2_round_trip() {
    test_utils::test_begin("newmessage_signedint_2_round_trip (Little Endian)");
    
    // 测试多组随机值的序列化/反序列化往返一致性
    for (int test_num = 0; test_num < 5; ++test_num) {
        NewMessage_signedInt_2_Result original;
        
        // 生成测试值（使用简单算法，避免引入随机库）
        // 使用不同的模式生成测试值
        switch (test_num) {
            case 0:
                // 全正数
                original.signedInt_1byte = 42;
                original.signedInt_2byte = 12345;
                original.signedInt_4byte = 123456789;
                original.signedInt_8byte = 123456789012345LL;
                break;
            case 1:
                // 全负数
                original.signedInt_1byte = -42;
                original.signedInt_2byte = -12345;
                original.signedInt_4byte = -123456789;
                original.signedInt_8byte = -123456789012345LL;
                break;
            case 2:
                // 混合正负数
                original.signedInt_1byte = 127;
                original.signedInt_2byte = -32768;
                original.signedInt_4byte = 2147483647;
                original.signedInt_8byte = -9223372036854775808LL;
                break;
            case 3:
                // 边界值
                original.signedInt_1byte = -128;
                original.signedInt_2byte = 32767;
                original.signedInt_4byte = -2147483648;
                original.signedInt_8byte = 9223372036854775807LL;
                break;
            case 4:
                // 零值
                original.signedInt_1byte = 0;
                original.signedInt_2byte = 0;
                original.signedInt_4byte = 0;
                original.signedInt_8byte = 0;
                break;
        }
        
        // 序列化
        uint8_t buffer[20] = {0};
        WriteResult serialize_result = serialize_NewMessage_signedInt_2(
            original, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 15);
        
        // 反序列化
        NewMessage_signedInt_2_Result deserialized;
        ParseResult deserialize_result = deserialize_NewMessage_signedInt_2(
            buffer, serialize_result.bytes_written, deserialized, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, 15);
        
        // 比较结果
        ASSERT_EQ(original.signedInt_1byte, deserialized.signedInt_1byte);
        ASSERT_EQ(original.signedInt_2byte, deserialized.signedInt_2byte);
        ASSERT_EQ(original.signedInt_4byte, deserialized.signedInt_4byte);
        ASSERT_EQ(original.signedInt_8byte, deserialized.signedInt_8byte);
    }
    
    test_utils::test_pass("newmessage_signedint_2_round_trip");
    return true;
}