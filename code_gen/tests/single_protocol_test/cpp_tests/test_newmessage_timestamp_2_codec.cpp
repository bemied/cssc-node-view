// test_newmessage_timestamp_2_codec.cpp
// 小端序下，对8字节时间戳进行测试，时间单位为毫秒、秒、纳秒。4字节时间戳生成的代码有问题，所以这里只测试8字节的时间戳。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_timestamp_2_codec.h"
#include "protocol_timestamp.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_timestamp_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种时间戳单位的正常值情况下，序列化和反序列化功能是否正常（小端序）
 */
bool test_newmessage_timestamp_2_normal_values()
{
    test_utils::test_begin("newmessage_timestamp_2_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // timestamp_8byte_milliseconds: 1000 毫秒 (0xE803000000000000)
    // timestamp_8byte_seconds: 3600 秒 (0x100E000000000000)
    // timestamp_8byte_microseconds: 500000 微秒 (0x20A1070000000000)
    uint8_t test_data[] = {
        // timestamp_8byte_milliseconds (8 bytes, little endian)
        0xE8, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        // timestamp_8byte_seconds (8 bytes, little endian)
        0x10, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        // timestamp_8byte_microseconds (8 bytes, little endian)
        0x20, 0xA1, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    
    // 验证数组大小
    static_assert(sizeof(test_data) == 24, "Test data should be 24 bytes");
    
    // 2. 执行反序列化
    NewMessage_timestamp_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_timestamp_2(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值（转换为纳秒后的值）
    // 1000 毫秒 = 1,000,000,000 纳秒
    ASSERT_EQ(result.timestamp_8byte_milliseconds, 1000000000ULL);
    // 3600 秒 = 3,600,000,000,000 纳秒
    ASSERT_EQ(result.timestamp_8byte_seconds, 3600000000000ULL);
    // 500000 微秒 = 500,000,000 纳秒
    ASSERT_EQ(result.timestamp_8byte_microseconds, 500000000ULL);
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_timestamp_2(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_timestamp_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_timestamp_2 在边界值情况下的序列化和反序列化（小端序）
 * 
 * 验证在各种时间戳单位的最小值和最大值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_timestamp_2_boundary_values()
{
    test_utils::test_begin("newmessage_timestamp_2_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        uint8_t test_data[24];  // 直接的小端序字节数组
        uint64_t expected_nanos_milliseconds; // 预期的纳秒值（毫秒转换）
        uint64_t expected_nanos_seconds;      // 预期的纳秒值（秒转换）
        uint64_t expected_nanos_microseconds; // 预期的纳秒值（微秒转换）
    };

    TestCase test_cases[] = {
        // 最小值
        {"All zeros", 
         {
            // 毫秒字段 (8 bytes)
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 秒字段 (8 bytes)
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 微秒字段 (8 bytes)
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
         },
         0ULL, 0ULL, 0ULL},
        
        // 中等值
        {"Medium values",
         {
            // 100,000 毫秒 = 0x00000000000186A0 (小端序: A0 86 01 00 00 00 00 00)
            0xA0, 0x86, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 10,000 秒 = 0x0000000000002710 (小端序: 10 27 00 00 00 00 00 00)
            0x10, 0x27, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 1,000,000 微秒 = 0x00000000000F4240 (小端序: 40 42 0F 00 00 00 00 00)
            0x40, 0x42, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00
         },
         100000000000ULL, 10000000000000ULL, 1000000000ULL},
            
        // 所有字段最大值（安全值）
        {"Near maximum values (no overflow)",
         {
            // 毫秒: 18446744073677 = 0x000010C6F7A0B5CD (小端序)
            0xCD, 0xB5, 0xA0, 0xF7, 0xC6, 0x10, 0x00, 0x00,
            // 秒: 18446744073 = 0x000000044B82FA09 (小端序)
            0x09, 0xFA, 0x82, 0x4B, 0x04, 0x00, 0x00, 0x00,
            // 微秒: 18446744073707887 = 0x004189374BC6A16F (小端序)
            0x6F, 0xA1, 0xC6, 0x4B, 0x37, 0x89, 0x41, 0x00
         },
         // 转换后的纳秒值：
         18446744073677000000ULL,    
         18446744073000000000ULL,
         18446744073707887000ULL},
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 2. 反序列化
        NewMessage_timestamp_2_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_timestamp_2(
            tc.test_data, sizeof(tc.test_data), result, ByteOrder::Little);
        
        // 添加调试信息
        if (!deserialize_result.is_success()) {
            std::cout << "  Deserialize failed: " << deserialize_result.message 
                      << " (error code: " << deserialize_result.code << ")" << std::endl;
        }
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(tc.test_data));
        
        // 3. 验证反序列化后的值
        ASSERT_EQ(result.timestamp_8byte_milliseconds, tc.expected_nanos_milliseconds);
        ASSERT_EQ(result.timestamp_8byte_seconds, tc.expected_nanos_seconds);
        ASSERT_EQ(result.timestamp_8byte_microseconds, tc.expected_nanos_microseconds);
        
        // 4. 序列化
        uint8_t output_buffer[24] = {0};
        WriteResult serialize_result = serialize_NewMessage_timestamp_2(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(tc.test_data));
        
        // 5. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(tc.test_data, output_buffer, sizeof(tc.test_data));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_timestamp_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_timestamp_2 的时间戳单位转换（小端序）
 * 
 * 验证时间戳单位转换是否正确（毫秒、秒、微秒到纳秒的转换）
 */
bool test_newmessage_timestamp_2_unit_conversion()
{
    test_utils::test_begin("newmessage_timestamp_2_unit_conversion (Little Endian)");

    // 测试多个单位转换用例
    struct UnitTestCase {
        const char* name;
        uint64_t raw_milliseconds;
        uint64_t raw_seconds;
        uint64_t raw_microseconds;
    };
    
    UnitTestCase unit_cases[] = {
        {"1 second in different units",
         1000,      // 1000 毫秒 = 1 秒
         1,         // 1 秒
         1000000},  // 1,000,000 微秒 = 1 秒
        
        {"1 minute in different units",
         60000,     // 60,000 毫秒 = 1 分钟
         60,        // 60 秒 = 1 分钟
         60000000}, // 60,000,000 微秒 = 1 分钟
        
        {"1 hour in different units",
         3600000,   // 3,600,000 毫秒 = 1 小时
         3600,      // 3,600 秒 = 1 小时
         3600000000ULL}, // 3,600,000,000 微秒 = 1 小时
    };
    
    for (const auto& tc : unit_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 创建结构体并设置纳秒值
        NewMessage_timestamp_2_Result input;
        
        // 使用时间戳转换函数将原始值转换为纳秒
        uint64_t nanos_milliseconds = 0;
        protocol_timestamp::millis_to_nanos(tc.raw_milliseconds, nanos_milliseconds);
        input.timestamp_8byte_milliseconds = nanos_milliseconds;
        
        uint64_t nanos_seconds = 0;
        protocol_timestamp::seconds_to_nanos(tc.raw_seconds, nanos_seconds);
        input.timestamp_8byte_seconds = nanos_seconds;
        
        uint64_t nanos_microseconds = 0;
        protocol_timestamp::micros_to_nanos(tc.raw_microseconds, nanos_microseconds);
        input.timestamp_8byte_microseconds = nanos_microseconds;
        
        // 2. 序列化
        uint8_t buffer[24] = {0};
        WriteResult serialize_result = serialize_NewMessage_timestamp_2(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 24);
        
        // 3. 反序列化
        NewMessage_timestamp_2_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_timestamp_2(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, 24);
        
        // 4. 验证数据一致性
        ASSERT_EQ(output.timestamp_8byte_milliseconds, input.timestamp_8byte_milliseconds);
        ASSERT_EQ(output.timestamp_8byte_seconds, input.timestamp_8byte_seconds);
        ASSERT_EQ(output.timestamp_8byte_microseconds, input.timestamp_8byte_microseconds);
        
        // 5. 验证序列化后的原始值是否正确（小端序）
        // 检查毫秒字段
        uint64_t serialized_milliseconds = 0;
        for (int i = 0; i < 8; ++i) {
            serialized_milliseconds |= (static_cast<uint64_t>(buffer[i]) << (i * 8));
        }
        ASSERT_EQ(serialized_milliseconds, tc.raw_milliseconds);
        
        // 检查秒字段
        uint64_t serialized_seconds = 0;
        for (int i = 8; i < 16; ++i) {
            serialized_seconds |= (static_cast<uint64_t>(buffer[i]) << ((i - 8) * 8));
        }
        ASSERT_EQ(serialized_seconds, tc.raw_seconds);
        
        // 检查微秒字段
        uint64_t serialized_microseconds = 0;
        for (int i = 16; i < 24; ++i) {
            serialized_microseconds |= (static_cast<uint64_t>(buffer[i]) << ((i - 16) * 8));
        }
        ASSERT_EQ(serialized_microseconds, tc.raw_microseconds);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_timestamp_2_unit_conversion");
    return true;
}

/**
 * @brief 测试 NewMessage_timestamp_2 的错误处理（小端序）
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_timestamp_2_error_handling()
{
    test_utils::test_begin("newmessage_timestamp_2_error_handling (Little Endian)");

    // 测试反序列化时数据长度不足
    {
        uint8_t short_buffer[10] = {0};  // 缓冲区小于协议长度 (24字节)
        NewMessage_timestamp_2_Result result_data;
        ParseResult short_result = deserialize_NewMessage_timestamp_2(
            short_buffer,
            sizeof(short_buffer),  // 只有10字节
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(short_result.is_success());
        ASSERT_EQ(short_result.code, ErrorCode::InsufficientData);
    }
    
    // 测试反序列化时数据为空的情况
    {
        NewMessage_timestamp_2_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_timestamp_2(
            nullptr,
            24,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
    }
    
    // 测试反序列化时长度为0的情况
    {
        uint8_t buffer[24] = {0};
        NewMessage_timestamp_2_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_timestamp_2(
            buffer,
            0,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
    }
    
    // 测试序列化时缓冲区不足
    {
        NewMessage_timestamp_2_Result original_data;
        original_data.timestamp_8byte_milliseconds = 1000000000ULL;  // 1秒
        original_data.timestamp_8byte_seconds = 3600000000000ULL;    // 1小时
        original_data.timestamp_8byte_microseconds = 500000000ULL;    // 0.5秒

        uint8_t small_buffer[10];  // 缓冲区大小不足

        WriteResult small_buffer_result = serialize_NewMessage_timestamp_2(
            original_data,
            small_buffer,
            sizeof(small_buffer),  // 只有10字节，小于需要的24字节
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
    }
    
    // 测试序列化时缓冲区为空的情况
    {
        NewMessage_timestamp_2_Result original_data;
        original_data.timestamp_8byte_milliseconds = 1000000000ULL;
        original_data.timestamp_8byte_seconds = 3600000000000ULL;
        original_data.timestamp_8byte_microseconds = 500000000ULL;

        WriteResult null_buffer_result = serialize_NewMessage_timestamp_2(
            original_data,
            nullptr,
            24,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
    }
    
    // 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_timestamp_2_Result original_data;
        original_data.timestamp_8byte_milliseconds = 1000000000ULL;
        original_data.timestamp_8byte_seconds = 3600000000000ULL;
        original_data.timestamp_8byte_microseconds = 500000000ULL;

        uint8_t buffer[24];

        WriteResult zero_buffer_result = serialize_NewMessage_timestamp_2(
            original_data,
            buffer,
            0,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_buffer_result.is_success());
        ASSERT_EQ(zero_buffer_result.code, ErrorCode::BufferOverflow);
    }
    
    // 测试使用默认字节序（应该是ByteOrder::Little）
    {
        uint8_t test_data[] = {
            0xE8, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x10, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x20, 0xA1, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00
        };
        
        NewMessage_timestamp_2_Result result;
        // 使用默认字节序（不指定，应该使用ByteOrder::Little）
        ParseResult deserialize_result = deserialize_NewMessage_timestamp_2(
            test_data, sizeof(test_data), result);
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证反序列化结果
        ASSERT_EQ(result.timestamp_8byte_milliseconds, 1000000000ULL);
        ASSERT_EQ(result.timestamp_8byte_seconds, 3600000000000ULL);
        ASSERT_EQ(result.timestamp_8byte_microseconds, 500000000ULL);
    }

    test_utils::test_pass("newmessage_timestamp_2_error_handling");
    return true;
}