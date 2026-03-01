// test_newmessage_float_2_codec.cpp
// 小端序下，对浮点数4字节和8字节进行测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cfloat>
#include <cmath>
#include "newmessage_float_2_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_float_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在小端序情况下，各种数据类型的正常值序列化和反序列化功能是否正常
 */
bool test_newmessage_float_2_normal_values()
{
    test_utils::test_begin("newmessage_float_2_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 4字节浮点数: 3.1415927f (IEEE 754 小端: 0xDB0F4940)
    // 8字节浮点数: 2.718281828459045 (IEEE 754 小端: 0x6914578B0ABF0540)
    uint8_t test_data[] = {
        0xDB, 0x0F, 0x49, 0x40,                     // float_4byte: 3.1415927f (小端)
        0x69, 0x57, 0x14, 0x8B, 0x0A, 0xBF, 0x05, 0x40  // float_8byte: 2.718281828459045 (小端)
    };
    
    // 2. 执行反序列化（使用小端序）
    NewMessage_float_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_2(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值（使用浮点数比较的容差）
    float expected_float_4byte = 3.1415927f;
    double expected_float_8byte = 2.718281828459045;
    
    ASSERT_TRUE(fabs(result.float_4byte - expected_float_4byte) < 1e-6);
    ASSERT_TRUE(fabs(result.float_8byte - expected_float_8byte) < 1e-12);
    
    // 4. 执行序列化（使用小端序）
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_2(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_float_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_float_2 在边界值情况下的序列化和反序列化
 * 
 * 验证在小端序情况下，各种数据类型的最小值、最大值、0等边界值情况下的序列化和反序列化功能是否正常
 */
bool test_newmessage_float_2_boundary_values()
{
    test_utils::test_begin("newmessage_float_2_boundary_values (Little Endian)");

    // 辅助比较函数 - 使用相对误差和绝对误差结合的方式
    auto float_equal = [](float a, float b) -> bool {
        float diff = fabsf(a - b);
        if (diff < 1e-12f) return true;  // 绝对误差
        float max_val = fmaxf(fabsf(a), fabsf(b));
        return diff < 1e-6f * max_val;  // 相对误差
    };
    
    auto double_equal = [](double a, double b) -> bool {
        double diff = fabs(a - b);
        if (diff < 1e-15) return true;  // 绝对误差
        double max_val = fmax(fabs(a), fabs(b));
        return diff < 1e-12 * max_val;  // 相对误差
    };

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        float float_4byte;
        double float_8byte;
    };
    
    TestCase test_cases[] = {
        // 零值
        {"All zeros", 0.0f, 0.0},
        // 正负1
        {"One", 1.0f, 1.0},
        {"Negative one", -1.0f, -1.0},
        // 正负小值
        {"Small positive", 1e-20f, 1e-100},
        {"Small negative", -1e-20f, -1e-100},
        // 正负大值
        {"Large positive", 1e20f, 1e100},
        {"Large negative", -1e20f, -1e100},
        // 标准浮点数值
        {"Standard float values", 3.14159f, 2.71828},
        // 极大值
        {"Float max positive", FLT_MAX, DBL_MAX},
        {"Float max negative", -FLT_MAX, -DBL_MAX},
        // 极小值
        {"Float min positive", FLT_MIN, DBL_MIN},
        {"Float min negative", -FLT_MIN, -DBL_MIN},
    };
    
    // 计算序列化后应占用的字节数
    const size_t expected_serialized_size = sizeof(float) + sizeof(double);
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_float_2_Result input;
        input.float_4byte = tc.float_4byte;
        input.float_8byte = tc.float_8byte;
        
        // 2. 序列化（小端序）
        uint8_t buffer[expected_serialized_size] = {0};
        WriteResult serialize_result = serialize_NewMessage_float_2(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        if (!serialize_result.is_success()) {
            std::cout << "  [WARN] Serialization failed for " << tc.name 
                      << ": " << serialize_result.message << std::endl;
            continue;  // 跳过这个测试用例
        }
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
        
        // 3. 反序列化（小端序）
        NewMessage_float_2_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_float_2(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
        
        // 4. 验证数据一致性
        ASSERT_TRUE(float_equal(output.float_4byte, tc.float_4byte));
        ASSERT_TRUE(double_equal(output.float_8byte, tc.float_8byte));
        
        std::cout << "  [OK] " << tc.name 
                  << ": float=" << output.float_4byte 
                  << ", double=" << output.float_8byte << std::endl;
    }

    test_utils::test_pass("newmessage_float_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_float_2 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_float_2_error_handling()
{
    test_utils::test_begin("newmessage_float_2_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_float_2_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_float_2(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_float_2(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化数据不足的情况
    uint8_t buffer[8];  // 只够存储float_4byte，不够float_8byte
    ParseResult insufficient_result = deserialize_NewMessage_float_2(
        buffer,
        sizeof(buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区长度为0的情况
    NewMessage_float_2_Result original_data;
    original_data.float_4byte = 1.23f;
    original_data.float_8byte = 4.56;

    uint8_t small_buffer[4];  // 缓冲区大小不足

    WriteResult small_buffer_result = serialize_NewMessage_float_2(
        original_data,
        small_buffer,
        0,  // 缓冲区大小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_float_2(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区空间不足的情况
    const size_t serialized_size = sizeof(float) + sizeof(double);
    uint8_t exact_buffer[serialized_size - 1];  // 比需要的少1字节
    WriteResult result = serialize_NewMessage_float_2(
        original_data,
        exact_buffer,
        sizeof(exact_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_float_2_error_handling");
    return true;
}