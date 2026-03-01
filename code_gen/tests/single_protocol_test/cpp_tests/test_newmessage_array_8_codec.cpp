// test_newmessage_array_8_codec.cpp
// 小端序下，对数组字段进行有效性条件设置测试。此次测试的数据类型：无符号整数、有符号整数、浮点数。数组属性为固定5个元素。这里使用无符号整数作为有效性条件。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_8_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_1byte = 1 (应该解析 array_uint 数组)
 */
bool test_newmessage_array_8_1byte_equals_1() {
    test_utils::test_begin("newmessage_array_8_1byte_equals_1 (Little Endian)");
    
    // 准备测试数据：0x01 (unsignedInt_1byte) + 5个 uint8_t 值
    // 对于 uint8_t，字节序没有影响
    uint8_t test_data[] = {
        0x01,                    // unsignedInt_1byte = 1
        0x01, 0x02, 0x03, 0x04, 0x05,  // array_uint: 5个 uint8_t 值
        0x00, 0x00, 0x00, 0x00, 0x00,  // array_int: 默认值占位
        0x00, 0x00, 0x00, 0x00, // array_float: 默认值占位
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
    };
    
    NewMessage_array_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_8(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    
    // 验证 array_uint 数组（应该被解析）
    ASSERT_EQ(result.array_uint.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_uint[i], static_cast<uint8_t>(i + 1));
    }
    
    // 验证其他数组（应该保持默认值）
    ASSERT_EQ(result.array_int.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_int[i], 0);  // 默认值
    }
    
    ASSERT_EQ(result.array_float.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_float[i], 0.0f);  // 默认值
    }
    
    // 验证序列化
    uint8_t buffer[31] = {0};  // 1 + 5 + 5 + 5*4 = 31字节
    WriteResult serialize_result = serialize_NewMessage_array_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 31);
    
    // 验证序列化后的数据
    // 注意：序列化会写入所有三个数组，即使 unsignedInt_1byte = 1
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x01);
    
    // array_uint (5个字节)
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(buffer[1 + i], static_cast<uint8_t>(i + 1));
    }
    
    // array_int (5个字节，应该是默认值0)
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(buffer[6 + i], 0);
    }
    
    // array_float (20个字节，应该是默认值0.0f)
    for (int i = 0; i < 5 * 4; ++i) {
        ASSERT_EQ(buffer[11 + i], 0);
    }
    
    test_utils::test_pass("newmessage_array_8_1byte_equals_1");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 2 (应该解析 array_int 数组)
 */
bool test_newmessage_array_8_1byte_equals_2() {
    test_utils::test_begin("newmessage_array_8_1byte_equals_2 (Little Endian)");
    
    // 准备测试数据：0x02 (unsignedInt_1byte) + 5个 int8_t 值
    uint8_t test_data[] = {
        0x02,                    // unsignedInt_1byte = 2
        0x00, 0x00, 0x00, 0x00, 0x00,  // array_uint: 默认值占位
        0xFE, 0xFF, 0x00, 0x01, 0x7F,  // array_int: -2, -1, 0, 1, 127
        0x00, 0x00, 0x00, 0x00, // array_float: 默认值占位
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
    };
    
    NewMessage_array_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_8(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x02);
    
    // 验证 array_int 数组（应该被解析）
    ASSERT_EQ(result.array_int.size(), 5);
    ASSERT_EQ(result.array_int[0], -2);
    ASSERT_EQ(result.array_int[1], -1);
    ASSERT_EQ(result.array_int[2], 0);
    ASSERT_EQ(result.array_int[3], 1);
    ASSERT_EQ(result.array_int[4], 127);
    
    // 验证其他数组（应该保持默认值）
    ASSERT_EQ(result.array_uint.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_uint[i], 0);  // 默认值
    }
    
    ASSERT_EQ(result.array_float.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_float[i], 0.0f);  // 默认值
    }
    
    // 验证序列化
    uint8_t buffer[31] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 31);
    
    // 验证序列化后的数据
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x02);
    
    // array_uint (5个字节，应该是默认值0)
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(buffer[1 + i], 0);
    }
    
    // array_int (5个字节)
    ASSERT_EQ(buffer[6], 0xFE);  // -2
    ASSERT_EQ(buffer[7], 0xFF);  // -1
    ASSERT_EQ(buffer[8], 0x00);  // 0
    ASSERT_EQ(buffer[9], 0x01);  // 1
    ASSERT_EQ(buffer[10], 0x7F); // 127
    
    // array_float (20个字节，应该是默认值0.0f)
    for (int i = 0; i < 5 * 4; ++i) {
        ASSERT_EQ(buffer[11 + i], 0);
    }
    
    test_utils::test_pass("newmessage_array_8_1byte_equals_2");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 3 (应该解析 array_float 数组)
 */
bool test_newmessage_array_8_1byte_equals_3() {
    test_utils::test_begin("newmessage_array_8_1byte_equals_3 (Little Endian)");
    
    // 准备测试数据：0x03 (unsignedInt_1byte) + 5个 float 值（小端序）
    uint8_t test_data[] = {
        0x03,                    // unsignedInt_1byte = 3
        0x00, 0x00, 0x00, 0x00, 0x00,  // array_uint: 默认值占位
        0x00, 0x00, 0x00, 0x00, 0x00,  // array_int: 默认值占位
        // float 1.0f = 0x3F800000 (小端序: 00 00 80 3F)
        0x00, 0x00, 0x80, 0x3F,
        // float 2.5f = 0x40200000 (小端序: 00 00 20 40)
        0x00, 0x00, 0x20, 0x40,
        // float -1.0f = 0xBF800000 (小端序: 00 00 80 BF)
        0x00, 0x00, 0x80, 0xBF,
        // float 0.0f = 0x00000000 (小端序: 00 00 00 00)
        0x00, 0x00, 0x00, 0x00,
        // float 3.14159f = 0x40490FDA (小端序: DA 0F 49 40)
        0xDA, 0x0F, 0x49, 0x40
    };
    
    NewMessage_array_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_8(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x03);
    
    // 验证 array_float 数组（应该被解析）
    ASSERT_EQ(result.array_float.size(), 5);
    ASSERT_TRUE(fabs(result.array_float[0] - 1.0f) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[1] - 2.5f) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[2] - (-1.0f)) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[3] - 0.0f) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[4] - 3.14159f) < 0.0001f);
    
    // 验证其他数组（应该保持默认值）
    ASSERT_EQ(result.array_uint.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_uint[i], 0);  // 默认值
    }
    
    ASSERT_EQ(result.array_int.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_int[i], 0);  // 默认值
    }
    
    // 验证序列化
    uint8_t buffer[31] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 31);
    
    // 验证序列化后的数据
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x03);
    
    // array_uint (5个字节，应该是默认值0)
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(buffer[1 + i], 0);
    }
    
    // array_int (5个字节，应该是默认值0)
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(buffer[6 + i], 0);
    }
    
    // array_float (20个字节)
    // 验证第一个float (1.0f) 的小端序表示
    ASSERT_EQ(buffer[11], 0x00);  // 小端序：最低字节
    ASSERT_EQ(buffer[12], 0x00);
    ASSERT_EQ(buffer[13], 0x80);
    ASSERT_EQ(buffer[14], 0x3F);  // 小端序：最高字节
    
    test_utils::test_pass("newmessage_array_8_1byte_equals_3");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 其他值 (不解析任何数组)
 */
bool test_newmessage_array_8_1byte_other_value() {
    test_utils::test_begin("newmessage_array_8_1byte_other_value (Little Endian)");
    
    // 准备测试数据：只有 unsignedInt_1byte
        uint8_t test_data[] = {
        0x00,   // 或者其他不是1、2、3的值
        0x00, 0x00, 0x00, 0x00, 0x00,  // array_uint: 默认值占位
        0x00, 0x00, 0x00, 0x00, 0x00,  // array_int: 默认值占位
        0x00, 0x00, 0x00, 0x00, // array_float: 默认值占位
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,        
    }; 
    
    NewMessage_array_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_8(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_array_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x00);
    
    // 验证所有数组（应该保持默认值）
    ASSERT_EQ(result.array_uint.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_uint[i], 0);
    }
    
    ASSERT_EQ(result.array_int.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_int[i], 0);
    }
    
    ASSERT_EQ(result.array_float.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_float[i], 0.0f);
    }
    
    // 验证序列化
    uint8_t buffer[31] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 31);
    
    // 验证序列化后的数据
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x00);
    
    // 所有数组都应该是默认值0
    for (int i = 1; i < 31; ++i) {
        ASSERT_EQ(buffer[i], 0);
    }
    
    test_utils::test_pass("newmessage_array_8_1byte_other_value");
    return true;
}

/**
 * @brief 测试 NewMessage_array_8 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_8_error_handling()
{
    test_utils::test_begin("newmessage_array_8_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_8_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_8(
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
        NewMessage_array_8_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_8(
            nullptr,
            30,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（对于需要解析数组的情况）
    {
        // unsignedInt_1byte = 1，但只有3个uint8_t值，不够5个
        uint8_t incomplete_data[] = {0x01, 0x01, 0x02, 0x03};
        NewMessage_array_8_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_8(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for array_uint test passed" << std::endl;
    }

    // 4. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_8_Result original_data;
        original_data.unsignedInt_1byte = 1;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_array_8(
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
        NewMessage_array_8_Result original_data;
        original_data.unsignedInt_1byte = 2;
        
        WriteResult null_buffer_result = serialize_NewMessage_array_8(
            original_data,
            nullptr,
            31,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_8_Result original_data;
        original_data.unsignedInt_1byte = 3;
        
        // 需要31字节，只分配20字节
        uint8_t tiny_buffer[20];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_8(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 7. 测试序列化时数组大小不匹配的情况
    {
        NewMessage_array_8_Result original_data;
        original_data.unsignedInt_1byte = 1;
        
        // array_uint 大小不是5，应该失败
        original_data.array_uint = {1, 2, 3, 4};  // 只有4个元素
        
        uint8_t buffer[31];
        WriteResult size_mismatch_result = serialize_NewMessage_array_8(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(size_mismatch_result.is_success());
        ASSERT_EQ(size_mismatch_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array size mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_8_error_handling");
    return true;
}