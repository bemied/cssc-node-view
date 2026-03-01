// test_newmessage_array_2_codec.cpp
// 小端序下，对数组字段进行测试。此次测试的数据类型：无符号整数、有符号整数、浮点数。数组属性为固定5个元素。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_2_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_array_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_2_normal_values()
{
    test_utils::test_begin("newmessage_array_2_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 数组1: 5个 uint8_t 值
    // 数组2: 5个 int8_t 值
    // 数组3: 5个 float 值 (32位，小端序)
    uint8_t test_data[] = {
        // array_uint: 5个 uint8_t 值
        0x01, 0x02, 0x03, 0x04, 0x05,
        // array_int: 5个 int8_t 值 (注意：有符号数按补码存储)
        0xFE, 0xFF, 0x00, 0x01, 0x7F,  // -2, -1, 0, 1, 127
        // array_float: 5个 float 值 (32位，小端序)
        // 1.0f = 0x3F800000 -> 小端: 0x00 0x00 0x80 0x3F
        0x00, 0x00, 0x80, 0x3F,
        // 2.5f = 0x40200000 -> 小端: 0x00 0x00 0x20 0x40
        0x00, 0x00, 0x20, 0x40,
        // -1.0f = 0xBF800000 -> 小端: 0x00 0x00 0x80 0xBF
        0x00, 0x00, 0x80, 0xBF,
        // 0.0f = 0x00000000 -> 小端: 0x00 0x00 0x00 0x00
        0x00, 0x00, 0x00, 0x00,
        // 3.14159f = 0x40490FDA -> 小端: 0xDA 0x0F 0x49 0x40
        0xDA, 0x0F, 0x49, 0x40
    };
    
    // 2. 执行反序列化
    NewMessage_array_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_2(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个数组的值
    // array_uint (5个 uint8_t)
    ASSERT_EQ(result.array_uint.size(), 5);
    ASSERT_EQ(result.array_uint[0], 0x01);
    ASSERT_EQ(result.array_uint[1], 0x02);
    ASSERT_EQ(result.array_uint[2], 0x03);
    ASSERT_EQ(result.array_uint[3], 0x04);
    ASSERT_EQ(result.array_uint[4], 0x05);
    
    // array_int (5个 int8_t)
    ASSERT_EQ(result.array_int.size(), 5);
    ASSERT_EQ(result.array_int[0], -2);   // 0xFE = -2
    ASSERT_EQ(result.array_int[1], -1);   // 0xFF = -1
    ASSERT_EQ(result.array_int[2], 0);
    ASSERT_EQ(result.array_int[3], 1);
    ASSERT_EQ(result.array_int[4], 127);  // 0x7F = 127
    
    // array_float (5个 float)
    ASSERT_EQ(result.array_float.size(), 5);
    // 使用容差比较浮点数
    ASSERT_TRUE(fabs(result.array_float[0] - 1.0f) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[1] - 2.5f) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[2] - (-1.0f)) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[3] - 0.0f) < 0.0001f);
    ASSERT_TRUE(fabs(result.array_float[4] - 3.14159f) < 0.0001f);
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_2(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    // 6. 测试默认字节序（小端序）
    {
        uint8_t default_buffer[sizeof(test_data)] = {0};
        WriteResult default_result = serialize_NewMessage_array_2(
            result, default_buffer, sizeof(default_buffer)); // 使用默认参数
        ASSERT_TRUE(default_result.is_success());
        
        // 验证默认序列化也是小端序
        ASSERT_MEM_EQ(test_data, default_buffer, sizeof(test_data));
    }
    
    test_utils::test_pass("newmessage_array_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_2 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_2_boundary_values()
{
    test_utils::test_begin("newmessage_array_2_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        std::vector<uint8_t> array_uint;
        std::vector<int8_t> array_int;
        std::vector<float> array_float;
    };
    
    TestCase test_cases[] = {
        // 全零值
        {"All zeros",
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
        
        // 无符号整型最大值
        {"Unsigned max values",
            {0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
            {0, 0, 0, 0, 0},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
        
        // 有符号整型边界值
        {"Signed min/max values",
            {0, 0, 0, 0, 0},
            {-128, -1, 0, 1, 127},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
        
        // 浮点数边界值（小端序）
        {"Float boundary values",
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0},
            {1.0f, -1.0f, 3.4028235e38f, -3.4028235e38f, 1.17549435e-38f}},
        
        // 混合边界值
        {"Mixed boundary values",
            {0xFF, 0x00, 0x7F, 0x80, 0xAA},
            {-128, 0, 127, -64, 64},
            {0.0f, -0.0f, INFINITY, -INFINITY, NAN}},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_array_2_Result input;
        input.array_uint = tc.array_uint;
        input.array_int = tc.array_int;
        input.array_float = tc.array_float;
        
        // 2. 序列化
        // 计算缓冲区大小: 5*uint8 + 5*int8 + 5*float = 5 + 5 + 20 = 30字节
        uint8_t buffer[30] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_2(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
        
        // 3. 反序列化
        NewMessage_array_2_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_array_2(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
        
        // 4. 验证数据一致性
        // 验证 array_uint
        ASSERT_EQ(output.array_uint.size(), 5);
        for (size_t i = 0; i < 5; ++i) {
            ASSERT_EQ(output.array_uint[i], tc.array_uint[i]);
        }
        
        // 验证 array_int
        ASSERT_EQ(output.array_int.size(), 5);
        for (size_t i = 0; i < 5; ++i) {
            ASSERT_EQ(output.array_int[i], tc.array_int[i]);
        }
        
        // 验证 array_float
        ASSERT_EQ(output.array_float.size(), 5);
        for (size_t i = 0; i < 5; ++i) {
            // 特殊处理 NaN 值
            if (std::isnan(tc.array_float[i])) {
                ASSERT_TRUE(std::isnan(output.array_float[i]));
            } else {
                // 使用容差比较浮点数
                ASSERT_TRUE(fabs(output.array_float[i] - tc.array_float[i]) < 0.0001f ||
                           (std::isinf(tc.array_float[i]) && std::isinf(output.array_float[i])));
            }
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_array_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_2 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_2_error_handling()
{
    test_utils::test_begin("newmessage_array_2_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_2_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_2(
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
        NewMessage_array_2_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_2(
            nullptr,
            30,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况
    {
        // 只提供部分数据（不够一个完整的数组）
        uint8_t incomplete_data[10] = {0x01, 0x02, 0x03, 0x04, 0x05, 0xFE, 0xFF, 0x00, 0x01, 0x7F};
        NewMessage_array_2_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_2(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 4. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_2_Result original_data;
        // 使用默认值
        uint8_t small_buffer[30];
        WriteResult small_buffer_result = serialize_NewMessage_array_2(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区为空的情况
    {
        NewMessage_array_2_Result original_data;
        WriteResult null_buffer_result = serialize_NewMessage_array_2(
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
        NewMessage_array_2_Result original_data;
        uint8_t tiny_buffer[20];  // 小于需要的30字节
        WriteResult tiny_buffer_result = serialize_NewMessage_array_2(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 7. 测试数组大小不匹配的情况（序列化时）
    {
        // 创建数组大小不匹配的结构体
        NewMessage_array_2_Result wrong_size_data;
        
        // 测试 array_uint 大小不正确
        wrong_size_data.array_uint = {1, 2, 3, 4};  // 只有4个元素，应该是5个
        wrong_size_data.array_int = {0, 0, 0, 0, 0};
        wrong_size_data.array_float = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
        
        uint8_t buffer[30];
        WriteResult uint_size_result = serialize_NewMessage_array_2(
            wrong_size_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(uint_size_result.is_success());
        ASSERT_EQ(uint_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array uint size mismatch test passed" << std::endl;
        
        // 测试 array_int 大小不正确
        wrong_size_data.array_uint = {0, 0, 0, 0, 0};
        wrong_size_data.array_int = {1, 2, 3};  // 只有3个元素，应该是5个
        WriteResult int_size_result = serialize_NewMessage_array_2(
            wrong_size_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(int_size_result.is_success());
        ASSERT_EQ(int_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array int size mismatch test passed" << std::endl;
        
        // 测试 array_float 大小不正确
        wrong_size_data.array_int = {0, 0, 0, 0, 0};
        wrong_size_data.array_float = {1.0f};  // 只有1个元素，应该是5个
        WriteResult float_size_result = serialize_NewMessage_array_2(
            wrong_size_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(float_size_result.is_success());
        ASSERT_EQ(float_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array float size mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_2_error_handling");
    return true;
}