// test_newmessage_float_8_codec.cpp
// 小端序下，对浮点数4字节和8字节进行有效条件设置和取值范围测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "newmessage_float_8_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

// 添加浮点数比较宏，因为test_framework.h中没有定义ASSERT_FLOAT_EQ
#define ASSERT_FLOAT_EQ(a, b) do { \
    float _a_val = (a); \
    float _b_val = (b); \
    if (fabs(_a_val - _b_val) > 1e-6f) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                  << " - Expected " << _a_val \
                  << " == " << _b_val << std::endl; \
        return false; \
    } \
} while(0)

#define ASSERT_DOUBLE_EQ(a, b) do { \
    double _a_val = (a); \
    double _b_val = (b); \
    if (fabs(_a_val - _b_val) > 1e-9) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                  << " - Expected " << _a_val \
                  << " == " << _b_val << std::endl; \
        return false; \
    } \
} while(0)

/**
 * 测试用例：float_4byte = 8.0 (在范围内且等于8，应该解析float_4byte和float_8byte)
 */
bool test_newmessage_float_8_float_4byte_equals_8_in_range() {
    test_utils::test_begin("newmessage_float_8_float_4byte_equals_8_in_range (Little Endian)");
    
    // float_4byte范围：[0,50] 和 [80,200]
    // 我们使用8.0（在第一个范围且等于8，会解析float_8byte）
    // float 8.0 的小端序表示：0x00000041
    // double 16.0 的小端序表示：0x0000000000003040
    
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x00, 0x41,  // float_4byte = 8.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x40  // float_8byte = 16.0 (小端序)
    };
    
    NewMessage_float_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, 12);
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 8.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 16.0);
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 12);
    
    // 验证序列化后的数据
    // float_4byte 应该为 8.0 (小端序)
    ASSERT_EQ(buffer[0], 0x00);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x41);
    
    // float_8byte 应该为 16.0 (小端序)
    ASSERT_EQ(buffer[4], 0x00);
    ASSERT_EQ(buffer[5], 0x00);
    ASSERT_EQ(buffer[6], 0x00);
    ASSERT_EQ(buffer[7], 0x00);
    ASSERT_EQ(buffer[8], 0x00);
    ASSERT_EQ(buffer[9], 0x00);
    ASSERT_EQ(buffer[10], 0x30);
    ASSERT_EQ(buffer[11], 0x40);
    
    test_utils::test_pass("newmessage_float_8_float_4byte_equals_8_in_range");
    return true;
}

/**
 * 测试用例：float_4byte = 25.0 (在第一个范围内但不等于8，只解析float_4byte)
 */
bool test_newmessage_float_8_float_4byte_in_range_not_8() {
    test_utils::test_begin("newmessage_float_8_float_4byte_in_range_not_8 (Little Endian)");
    
    // float_4byte范围：[0,50] 和 [80,200]
    // 我们使用25.0（在第一个范围内，但不等于8，不会解析float_8byte）
    // float 25.0 的小端序表示：0x00C0C841
    
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0xC8, 0x41,  // float_4byte = 25.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 25.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);  // 不应该解析，应该为0
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 12);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x00);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0xC8);
    ASSERT_EQ(buffer[3], 0x41);
    
    test_utils::test_pass("newmessage_float_8_float_4byte_in_range_not_8");
    return true;
}

/**
 * 测试用例：float_4byte = 150.0 (在第二个范围内，只解析float_4byte)
 */
bool test_newmessage_float_8_float_4byte_in_second_range() {
    test_utils::test_begin("newmessage_float_8_float_4byte_in_second_range (Little Endian)");
    
    // float_4byte范围：[0,50] 和 [80,200]
    // 我们使用150.0（在第二个范围内）
    // float 150.0 的小端序表示：0x00164343
    
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x16, 0x43,  // float_4byte = 150.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 150.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);  // 不应该解析，应该为0
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 12);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x00);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x16);
    ASSERT_EQ(buffer[3], 0x43);
    
    test_utils::test_pass("newmessage_float_8_float_4byte_in_second_range");
    return true;
}

/**
 * 测试用例：float_4byte = 0.0 (在第一个范围边界值)
 */
bool test_newmessage_float_8_float_4byte_lower_boundary() {
    test_utils::test_begin("newmessage_float_8_float_4byte_lower_boundary (Little Endian)");
    
    // float_4byte范围：[0,50] 和 [80,200]
    // 我们使用0.0（第一个范围的下边界）
    // float 0.0 的小端序表示：0x00000000
    
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x00, 0x00,  // float_4byte = 0.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 0.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);
    
    test_utils::test_pass("newmessage_float_8_float_4byte_lower_boundary");
    return true;
}

/**
 * 测试用例：float_4byte = 50.0 (在第一个范围边界值)
 */
bool test_newmessage_float_8_float_4byte_upper_boundary_first_range() {
    test_utils::test_begin("newmessage_float_8_float_4byte_upper_boundary_first_range (Little Endian)");
    
    // float_4byte范围：[0,50] 和 [80,200]
    // 我们使用50.0（第一个范围的上边界）
    // float 50.0 的小端序表示：0x00484242
    
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x48, 0x42,  // float_4byte = 50.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 50.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);
    
    test_utils::test_pass("newmessage_float_8_float_4byte_upper_boundary_first_range");
    return true;
}

/**
 * 测试用例：float_4byte = 80.0 (在第二个范围边界值)
 */
bool test_newmessage_float_8_float_4byte_lower_boundary_second_range() {
    test_utils::test_begin("newmessage_float_8_float_4byte_lower_boundary_second_range (Little Endian)");
    
    // float_4byte范围：[0,50] 和 [80,200]
    // 我们使用80.0（第二个范围的下边界）
    // float 80.0 的小端序表示：0x00A04242
    
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0xA0, 0x42,  // float_4byte = 80.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 80.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);
    
    test_utils::test_pass("newmessage_float_8_float_4byte_lower_boundary_second_range");
    return true;
}

/**
 * 测试用例：float_4byte = 200.0 (在第二个范围边界值)
 */
bool test_newmessage_float_8_float_4byte_upper_boundary_second_range() {
    test_utils::test_begin("newmessage_float_8_float_4byte_upper_boundary_second_range (Little Endian)");
    
    // float_4byte范围：[0,50] 和 [80,200]
    // 我们使用200.0（第二个范围的上边界）
    // float 200.0 的小端序表示：0x00484343
    
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x48, 0x43,  // float_4byte = 200.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 200.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);
    
    test_utils::test_pass("newmessage_float_8_float_4byte_upper_boundary_second_range");
    return true;
}

/**
 * 测试用例：测试超出范围的值
 */
bool test_newmessage_float_8_out_of_range_values() {
    test_utils::test_begin("newmessage_float_8_out_of_range_values (Little Endian)");
    
    // 1. float_4byte 超出范围
    // float_4byte范围：[0,50] 和 [80,200]
    
    // 测试 60.0 (在两个范围之间)
    // float 60.0 的小端序表示：0x00707042
    std::vector<uint8_t> test_data1 = {
        0x00, 0x00, 0x70, 0x42,  // float_4byte = 60.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result1;
    ParseResult deserialize_result1 = deserialize_NewMessage_float_8(
        test_data1.data(), test_data1.size(), result1, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result1.is_success());
    ASSERT_EQ(deserialize_result1.code, ErrorCode::RangeViolation);
    
    // 测试 -10.0 (低于第一个范围)
    // float -10.0 的小端序表示：0x000020C1
    std::vector<uint8_t> test_data2 = {
        0x00, 0x00, 0x20, 0xC1,  // float_4byte = -10.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result2;
    ParseResult deserialize_result2 = deserialize_NewMessage_float_8(
        test_data2.data(), test_data2.size(), result2, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result2.is_success());
    ASSERT_EQ(deserialize_result2.code, ErrorCode::RangeViolation);
    
    // 测试 210.0 (高于第二个范围)
    // float 210.0 的小端序表示：0x00D24343
    std::vector<uint8_t> test_data3 = {
        0x00, 0x00, 0xD2, 0x43,  // float_4byte = 210.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_8_Result result3;
    ParseResult deserialize_result3 = deserialize_NewMessage_float_8(
        test_data3.data(), test_data3.size(), result3, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result3.is_success());
    ASSERT_EQ(deserialize_result3.code, ErrorCode::RangeViolation);
    
    // 2. float_4byte = 8 且在范围内，但float_8byte数据不足
    std::vector<uint8_t> test_data4 = {
        0x00, 0x00, 0x00, 0x41,  // float_4byte = 8.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30  // 只有7字节，需要8字节
    };
    
    NewMessage_float_8_Result result4;
    ParseResult deserialize_result4 = deserialize_NewMessage_float_8(
        test_data4.data(), test_data4.size(), result4, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result4.is_success());
    // 注意：这里应该是ErrorCode::InsufficientData，不是ErrorCode::RangeViolation
    ASSERT_EQ(deserialize_result4.code, ErrorCode::InsufficientData);
    
    test_utils::test_pass("newmessage_float_8_out_of_range_values");
    return true;
}

/**
 * @brief 测试 NewMessage_float_8 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_float_8_error_handling() {
    test_utils::test_begin("newmessage_float_8_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_float_8_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_float_8(
        short_buffer,
        0,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_float_8(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试数据不足的情况
    // float_4byte需要4字节，但只有3字节
    std::vector<uint8_t> test_data = {0x00, 0x00, 0x00};  // 需要4字节，但只有3字节
    
    ParseResult insufficient_result = deserialize_NewMessage_float_8(
        test_data.data(), test_data.size(), result_data, ByteOrder::Little);
    
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
    
    // 测试序列化时缓冲区大小为0的情况
    NewMessage_float_8_Result original_data;
    original_data.float_4byte = 8.0f;
    original_data.float_8byte = 16.0;
    
    uint8_t small_buffer[12];
    WriteResult small_buffer_result = serialize_NewMessage_float_8(
        original_data,
        small_buffer,
        0,
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_float_8(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t too_small_buffer[10] = {0};  // 需要12字节，但只有10字节
    WriteResult result = serialize_NewMessage_float_8(
        original_data,
        too_small_buffer,
        sizeof(too_small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_float_8_error_handling");
    return true;
}