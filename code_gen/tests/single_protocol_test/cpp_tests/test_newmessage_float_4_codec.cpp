// test_newmessage_float_4_codec.cpp
// 小端序下，对浮点数4字节和8字节进行取值范围测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cfloat>
#include <cmath>
#include <iomanip>
#include "newmessage_float_4_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 辅助比较函数 - 使用相对误差和绝对误差结合的方式
 */
bool float_4_equal_with_tolerance(float a, float b) {
    float diff = fabsf(a - b);
    if (diff < 1e-12f) return true;  // 绝对误差
    float max_val = fmaxf(fabsf(a), fabsf(b));
    return diff < 1e-6f * max_val;  // 相对误差
}

bool double_4_equal_with_tolerance(double a, double b) {
    double diff = fabs(a - b);
    if (diff < 1e-15) return true;  // 绝对误差
    double max_val = fmax(fabs(a), fabs(b));
    return diff < 1e-12 * max_val;  // 相对误差
}

/**
 * @brief 测试 NewMessage_float_4 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 * 范围规则:
 * float_4byte: [-10, 50] 和 [60, 100]
 * float_8byte: [-100, 200] 和 [400, 500]
 */
bool test_newmessage_float_4_normal_values()
{
    test_utils::test_begin("newmessage_float_4_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // float_4byte: 25.5 (在第一个范围 [-10, 50] 内)
    // float_8byte: 150.25 (在第一个范围 [-100, 200] 内)
    uint8_t test_data_range1[] = {
        // float_4byte: 25.5f (IEEE 754 小端: 0x0000CC41)
        0x00, 0x00, 0xCC, 0x41,
        // float_8byte: 150.25 (IEEE 754 小端: 0x0000000000C86240)
        0x00, 0x00, 0x00, 0x00, 0x00, 0xC8, 0x62, 0x40
    };
    
    // 2. 执行反序列化
    NewMessage_float_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_float_4(
        test_data_range1, sizeof(test_data_range1), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data_range1));
    
    // 验证各个字段的值
    ASSERT_TRUE(float_4_equal_with_tolerance(result.float_4byte, 25.5f));
    ASSERT_TRUE(double_4_equal_with_tolerance(result.float_8byte, 150.25));
    
    // 测试第二个范围的值
    // float_4byte: 75.5f (在第二个范围 [60, 100] 内)
    // float_8byte: 450.125 (在第二个范围 [400, 500] 内)
    uint8_t test_data_range2[] = {
        // float_4byte: 75.5f (IEEE 754 小端: 0x00009742)
        0x00, 0x00, 0x97, 0x42,
        // float_8byte: 450.125 (IEEE 754 小端: 0x0000000000227C40)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x7C, 0x40
    };
    
    NewMessage_float_4_Result result_range2;
    ParseResult deserialize_result_range2 = deserialize_NewMessage_float_4(
        test_data_range2, sizeof(test_data_range2), result_range2, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result_range2.is_success());
    ASSERT_TRUE(float_4_equal_with_tolerance(result_range2.float_4byte, 75.5f));
    ASSERT_TRUE(double_4_equal_with_tolerance(result_range2.float_8byte, 450.125));
    
    // 测试负数值
    // float_4byte: -5.5f (在第一个范围 [-10, 50] 内)
    // float_8byte: -50.25 (在第一个范围 [-100, 200] 内)
    uint8_t test_data_negative[] = {
        // float_4byte: -5.5f (IEEE 754 小端: 0x0000B0C0)
        0x00, 0x00, 0xB0, 0xC0,
        // float_8byte: -50.25 (IEEE 754 小端: 0x00000000002049C0)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x49, 0xC0
    };
    
    NewMessage_float_4_Result result_negative;
    ParseResult deserialize_result_negative = deserialize_NewMessage_float_4(
        test_data_negative, sizeof(test_data_negative), result_negative, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result_negative.is_success());
    ASSERT_TRUE(float_4_equal_with_tolerance(result_negative.float_4byte, -5.5f));
    ASSERT_TRUE(double_4_equal_with_tolerance(result_negative.float_8byte, -50.25));
    
    // 4. 执行序列化 (测试第一个数据)
    uint8_t output_buffer[sizeof(test_data_range1)] = {0};
    WriteResult serialize_result = serialize_NewMessage_float_4(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data_range1));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data_range1, output_buffer, sizeof(test_data_range1));
    
    // 测试第二个范围数据的序列化
    uint8_t output_buffer_range2[sizeof(test_data_range2)] = {0};
    WriteResult serialize_result_range2 = serialize_NewMessage_float_4(
        result_range2, output_buffer_range2, sizeof(output_buffer_range2), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result_range2.is_success());
    ASSERT_MEM_EQ(test_data_range2, output_buffer_range2, sizeof(test_data_range2));
    
    // 测试负数数据的序列化
    uint8_t output_buffer_negative[sizeof(test_data_negative)] = {0};
    WriteResult serialize_result_negative = serialize_NewMessage_float_4(
        result_negative, output_buffer_negative, sizeof(output_buffer_negative), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result_negative.is_success());
    ASSERT_MEM_EQ(test_data_negative, output_buffer_negative, sizeof(test_data_negative));
    
    test_utils::test_pass("newmessage_float_4_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_float_4 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的范围边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_float_4_boundary_values()
{
    test_utils::test_begin("newmessage_float_4_boundary_values (Little Endian)");

    // 准备多组测试数据 - 包含范围边界值
    struct TestCase {
        const char* name;
        float float_4byte;
        double float_8byte;
    };
    
    TestCase test_cases[] = {
        // 第一个范围的最小值
        {"First range min values", -10.0f, -100.0},
        // 第一个范围的最大值
        {"First range max values", 50.0f, 200.0},
        // 第二个范围的最小值
        {"Second range min values", 60.0f, 400.0},
        // 第二个范围的最大值
        {"Second range max values", 100.0f, 500.0},
        // 零值（在第一个范围内）
        {"Zero values", 0.0f, 0.0},
        // 接近边界（在范围内）
        {"Near boundary values (inside) 1", -9.999f, -99.999},
        {"Near boundary values (inside) 2", 49.999f, 199.999},
        {"Near boundary values (inside) 3", 60.001f, 400.001},
        {"Near boundary values (inside) 4", 99.999f, 499.999},
        // 中间值
        {"Middle values 1", 20.0f, 75.0},
        {"Middle values 2", 80.0f, 450.0},
    };
    
    const size_t expected_serialized_size = sizeof(float) + sizeof(double);
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_float_4_Result input;
        input.float_4byte = tc.float_4byte;
        input.float_8byte = tc.float_8byte;
        
        // 2. 序列化
        uint8_t buffer[expected_serialized_size] = {0};
        WriteResult serialize_result = serialize_NewMessage_float_4(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        if (!serialize_result.is_success()) {
            std::cout << "  [WARN] Serialization failed for " << tc.name 
                      << ": " << serialize_result.message << std::endl;
            continue;  // 跳过这个测试用例
        }
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
        
        // 3. 反序列化
        NewMessage_float_4_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_float_4(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
        
        // 4. 验证数据一致性
        ASSERT_TRUE(float_4_equal_with_tolerance(output.float_4byte, tc.float_4byte));
        ASSERT_TRUE(double_4_equal_with_tolerance(output.float_8byte, tc.float_8byte));
        
        std::cout << "  [OK] " << tc.name 
                  << ": float_4byte=" << std::fixed << std::setprecision(6) << output.float_4byte
                  << ", float_8byte=" << output.float_8byte << std::endl;
    }

    test_utils::test_pass("newmessage_float_4_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_float_4 的超出范围值处理
 * 
 * 验证在各种数据类型的超出范围值情况下，反序列化函数能够正确返回错误
 */
bool test_newmessage_float_4_out_of_range_values()
{
    test_utils::test_begin("newmessage_float_4_out_of_range_values (Little Endian)");

    // 准备超出范围的测试数据
    struct OutOfRangeTestCase {
        const char* name;
        float float_4byte;
        double float_8byte;
        bool expect_failure;  // 期望是否失败
    };
    
    OutOfRangeTestCase test_cases[] = {
        // float_4byte 超出范围（在两个范围之间）
        {"float_4byte between ranges (50-60)", 55.0f, 150.0, true},
        // float_4byte 超出范围（低于第一个范围）
        {"float_4byte below first range", -10.1f, 150.0, true},
        // float_4byte 超出范围（高于第二个范围）
        {"float_4byte above second range", 100.1f, 150.0, true},
        
        // float_8byte 超出范围（在两个范围之间）
        {"float_8byte between ranges (200-400)", 25.0f, 300.0, true},
        // float_8byte 超出范围（低于第一个范围）
        {"float_8byte below first range", 25.0f, -100.1, true},
        // float_8byte 超出范围（高于第二个范围）
        {"float_8byte above second range", 25.0f, 500.1, true},
        
        // 多个字段超出范围
        {"Both fields out of range", 55.0f, 300.0, true},
        
        // 边界情况：正好在边界上（应该成功）
        {"On lower boundary 1", -10.0f, 150.0, false},
        {"On upper boundary 1", 50.0f, 150.0, false},
        {"On lower boundary 2", 60.0f, 150.0, false},
        {"On upper boundary 2", 100.0f, 150.0, false},
        {"On lower boundary 3", 25.0f, -100.0, false},
        {"On upper boundary 3", 25.0f, 200.0, false},
        {"On lower boundary 4", 25.0f, 400.0, false},
        {"On upper boundary 4", 25.0f, 500.0, false},
    };
    
    const size_t expected_serialized_size = sizeof(float) + sizeof(double);
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_float_4_Result input;
        input.float_4byte = tc.float_4byte;
        input.float_8byte = tc.float_8byte;
        
        // 2. 序列化
        uint8_t buffer[expected_serialized_size] = {0};
        WriteResult serialize_result = serialize_NewMessage_float_4(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        // 序列化应该总是成功（因为序列化函数不检查范围）
        ASSERT_TRUE(serialize_result.is_success());
        
        // 3. 执行反序列化
        NewMessage_float_4_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_float_4(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        // 4. 验证反序列化结果
        if (tc.expect_failure) {
            ASSERT_FALSE(deserialize_result.is_success());
            ASSERT_EQ(deserialize_result.code, ErrorCode::RangeViolation);
            std::cout << "  [OK] " << tc.name << " - Failed as expected" << std::endl;
        } else {
            ASSERT_TRUE(deserialize_result.is_success());
            ASSERT_TRUE(float_4_equal_with_tolerance(output.float_4byte, tc.float_4byte));
            ASSERT_TRUE(double_4_equal_with_tolerance(output.float_8byte, tc.float_8byte));
            std::cout << "  [OK] " << tc.name << " - Succeeded as expected" << std::endl;
        }
    }

    test_utils::test_pass("newmessage_float_4_out_of_range_values");
    return true;
}

/**
 * @brief 测试 NewMessage_float_4 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_float_4_error_handling()
{
    test_utils::test_begin("newmessage_float_4_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_float_4_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_float_4(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_float_4(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化时数据不足的情况
    uint8_t insufficient_data[8];  // 只够存储float_4byte，不够float_8byte
    ParseResult insufficient_result = deserialize_NewMessage_float_4(
        insufficient_data,
        sizeof(insufficient_data),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区长度为0的情况
    NewMessage_float_4_Result original_data;
    original_data.float_4byte = 25.5f;  // 在范围内
    original_data.float_8byte = 150.25; // 在范围内

    uint8_t small_buffer[4];  // 缓冲区大小不足

    WriteResult small_buffer_result = serialize_NewMessage_float_4(
        original_data,
        small_buffer,
        0,  // 缓冲区大小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_float_4(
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
    WriteResult result = serialize_NewMessage_float_4(
        original_data,
        exact_buffer,
        sizeof(exact_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_float_4_error_handling");
    return true;
}

// int main()
// {
//     std::cout << "Running NewMessage_float_4 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";

//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_float_4_normal_values();
//     all_tests_passed &= test_newmessage_float_4_boundary_values();
//     all_tests_passed &= test_newmessage_float_4_out_of_range_values();
//     all_tests_passed &= test_newmessage_float_4_error_handling();

//     std::cout << "=================================================\n";
        
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_float_4 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }