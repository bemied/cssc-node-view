// test_newmessage_float_6_codec.cpp
// 小端序下，对浮点数4字节和8字节进行条件解析测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "newmessage_float_6_codec.h"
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
 * 测试用例：float_4byte = 8.0 (should parse both float_4byte and float_8byte)
 */
bool test_newmessage_float_6_float_4byte_equals_8() {
    test_utils::test_begin("newmessage_float_6_float_4byte_equals_8 (Little Endian)");
    
    // 准备测试数据：float_4byte = 8.0 + float_8byte = 16.0
    // float 8.0 的小端序表示：0x00000041
    // double 16.0 的小端序表示：0x0000000000003040
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x00, 0x41,  // float_4byte = 8.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x40  // float_8byte = 16.0 (小端序)
    };
    
    NewMessage_float_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, 12);
    
    // 验证字段值（使用浮点数近似比较）
    ASSERT_FLOAT_EQ(result.float_4byte, 8.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 16.0);
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_6(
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
    
    test_utils::test_pass("newmessage_float_6_float_4byte_equals_8");
    return true;
}

/**
 * 测试用例：float_4byte = 4.0 (should only parse float_4byte, not float_8byte)
 */
bool test_newmessage_float_6_float_4byte_not_equals_8() {
    test_utils::test_begin("newmessage_float_6_float_4byte_not_equals_8 (Little Endian)");
    
    // 准备测试数据：float_4byte = 4.0
    // float 4.0 的小端序表示：0x00008040
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x80, 0x40,  // float_4byte = 4.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    
    NewMessage_float_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 4.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);  // 不应该解析，应该为0
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 12);
    
    // 验证序列化后的数据
    // float_4byte 应该为 4.0 (小端序)
    ASSERT_EQ(buffer[0], 0x00);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x80);
    ASSERT_EQ(buffer[3], 0x40);
    
    // float_8byte 应该为 0.0 (小端序)
    for (int i = 4; i < 12; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    test_utils::test_pass("newmessage_float_6_float_4byte_not_equals_8");
    return true;
}

/**
 * 测试用例：float_4byte = 0.0 (zero value, should only parse float_4byte)
 */
bool test_newmessage_float_6_float_4byte_zero() {
    test_utils::test_begin("newmessage_float_6_float_4byte_zero (Little Endian)");
    
    // 准备测试数据：float_4byte = 0.0
    // float 0.0 的小端序表示：0x00000000
    std::vector<uint8_t> test_data = {
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    
    NewMessage_float_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 0.0f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 12);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x00);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    test_utils::test_pass("newmessage_float_6_float_4byte_zero");
    return true;
}

/**
 * 测试用例：数据不足的情况
 */
bool test_newmessage_float_6_insufficient_data() {
    test_utils::test_begin("newmessage_float_6_insufficient_data (Little Endian)");
    
    // 测试数据不足的情况：只有3字节，无法解析float_4byte
    std::vector<uint8_t> test_data = {0x00, 0x00, 0x41};  // 需要4字节
    
    NewMessage_float_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化失败
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InsufficientData);
    
    // 测试 float_4byte = 8 但 float_8byte 数据不足
    std::vector<uint8_t> test_data2 = {
        0x00, 0x00, 0x00, 0x41,  // float_4byte = 8.0 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30  // 只有7字节，需要8字节
    };
    
    ParseResult deserialize_result2 = deserialize_NewMessage_float_6(
        test_data2.data(), test_data2.size(), result, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result2.is_success());
    ASSERT_EQ(deserialize_result2.code, ErrorCode::InsufficientData);

    test_utils::test_pass("newmessage_float_6_insufficient_data");
    return true;
}

/**
 * @brief 测试 NewMessage_float_6 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_float_6_error_handling() {
    test_utils::test_begin("newmessage_float_6_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_float_6_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_float_6(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_float_6(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_float_6_Result original_data;
    original_data.float_4byte = 8.0f;
    original_data.float_8byte = 16.0;
    
    uint8_t small_buffer[12];
    WriteResult small_buffer_result = serialize_NewMessage_float_6(
        original_data,
        small_buffer,
        0,  // 缓冲区大小为0
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_float_6(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t too_small_buffer[10] = {0};  // 需要12字节，但只有10字节
    WriteResult result = serialize_NewMessage_float_6(
        original_data,
        too_small_buffer,
        sizeof(too_small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_float_6_error_handling");
    return true;
}

/**
 * 测试用例：小数和精度测试
 */
bool test_newmessage_float_6_fractional_values() {
    test_utils::test_begin("newmessage_float_6_fractional_values (Little Endian)");
    
    // 准备测试数据：float_4byte = 3.1415927, float_8byte = 0.0
    // float 3.1415927 的小端序表示：0xDB0F4940
    // double 0.0
    std::vector<uint8_t> test_data = {
        0xDB, 0x0F, 0x49, 0x40,  // float_4byte = 3.1415927 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0
    };
    
    NewMessage_float_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_6_serialized_size(result));
    
    // 验证字段值（使用浮点数近似比较）
    ASSERT_FLOAT_EQ(result.float_4byte, 3.1415927f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);  // 不应该解析，应该为0
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 12);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0xDB);
    ASSERT_EQ(buffer[1], 0x0F);
    ASSERT_EQ(buffer[2], 0x49);
    ASSERT_EQ(buffer[3], 0x40);
    
    test_utils::test_pass("newmessage_float_6_fractional_values");
    return true;
}

/**
 * 测试用例：边界值测试
 */
bool test_newmessage_float_6_boundary_values() {
    test_utils::test_begin("newmessage_float_6_boundary_values (Little Endian)");
    
    // 测试 float_4byte = 7.999999 的情况（接近8但不等于8）
    // float 7.999999 的小端序表示：0xFFFFFF40
    std::vector<uint8_t> test_data = {
        0xFF, 0xFF, 0xFF, 0x40,  // float_4byte ≈ 7.999999 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // float_8byte = 0.0 (小端序)
    };
    
    NewMessage_float_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_float_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_FLOAT_EQ(result.float_4byte, 7.999999f);
    ASSERT_DOUBLE_EQ(result.float_8byte, 0.0);  // 不应该解析
    
    test_utils::test_pass("newmessage_float_6_boundary_values");
    return true;
}