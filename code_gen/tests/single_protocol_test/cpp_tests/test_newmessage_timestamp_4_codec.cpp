// test_newmessage_timestamp_4_codec.cpp
// 小端序下，对8字节时间戳进行测试，时间单位为当天毫秒、微秒、0.1毫秒。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_timestamp_4_codec.h"
#include "protocol_timestamp.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_timestamp_4 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种时间戳单位的正常值情况下，序列化和反序列化功能是否正常（小端序）
 */
bool test_newmessage_timestamp_4_normal_values()
{
    test_utils::test_begin("newmessage_timestamp_4_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // timestamp_8byte_day_milliseconds: 10000 毫秒 (0x0000000000002710) -> 小端序: 0x10 0x27 0x00 0x00 0x00 0x00 0x00 0x00
    // timestamp_8byte_nanoseconds: 500000000 纳秒 (0x000000001DCD6500) -> 小端序: 0x00 0x65 0xCD 0x1D 0x00 0x00 0x00 0x00
    // timestamp_8byte_0_1milliseconds: 100000 0.1毫秒 = 10000 毫秒 (0x00000000000186A0) -> 小端序: 0xA0 0x86 0x01 0x00 0x00 0x00 0x00 0x00
    uint8_t test_data[] = {
        // timestamp_8byte_day_milliseconds (8 bytes, little endian)
        0x10, 0x27, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        // timestamp_8byte_nanoseconds (8 bytes, little endian)
        0x00, 0x65, 0xCD, 0x1D, 0x00, 0x00, 0x00, 0x00,
        // timestamp_8byte_0_1milliseconds (8 bytes, little endian)
        0xA0, 0x86, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    
    // 验证数组大小
    static_assert(sizeof(test_data) == 24, "Test data should be 24 bytes");
    
    // 2. 执行反序列化
    NewMessage_timestamp_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_timestamp_4(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值（转换为纳秒后的值）
    // 10000 毫秒 = 10,000,000,000 纳秒
    ASSERT_EQ(result.timestamp_8byte_day_milliseconds, 10000000000ULL);
    // 500000000 纳秒 = 500,000,000 纳秒（直接转换）
    ASSERT_EQ(result.timestamp_8byte_nanoseconds, 500000000ULL);
    // 100000 0.1毫秒 = 10,000,000,000 纳秒
    ASSERT_EQ(result.timestamp_8byte_0_1milliseconds, 10000000000ULL);
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_timestamp_4(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_timestamp_4_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_timestamp_4 在边界值情况下的序列化和反序列化（小端序）
 * 
 * 验证在各种时间戳单位的最小值和最大值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_timestamp_4_boundary_values()
{
    test_utils::test_begin("newmessage_timestamp_4_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        uint8_t test_data[24];  // 直接的小端序字节数组
        uint64_t expected_nanos_day_milliseconds; // 预期的纳秒值（天毫秒转换）
        uint64_t expected_nanos_nanoseconds;      // 预期的纳秒值（纳秒直接转换）
        uint64_t expected_nanos_0_1milliseconds;  // 预期的纳秒值（0.1毫秒转换）
    };
    
    TestCase test_cases[] = {
        // 最小值
        {"All zeros", 
         {
            // timestamp_8byte_day_milliseconds (8 bytes, little endian)
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // timestamp_8byte_nanoseconds (8 bytes, little endian)
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // timestamp_8byte_0_1milliseconds (8 bytes, little endian)
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
         },
         0ULL, 0ULL, 0ULL},
        
        // 中等值
        {"Medium values",
         {
            // 1800000 毫秒 = 30分钟 (0x00000000001B7740) -> 小端序: 0x40 0x77 0x1B 0x00 0x00 0x00 0x00 0x00
            0x40, 0x77, 0x1B, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 1800000000000 纳秒 = 30分钟 (0x000001A3185C5000) -> 小端序: 0x00 0x50 0x5C 0x18 0xA3 0x01 0x00 0x00
            0x00, 0x50, 0x5C, 0x18, 0xA3, 0x01, 0x00, 0x00,
            // 18000000 0.1毫秒 = 30分钟 (0x000000000112A880) -> 小端序: 0x80 0xA8 0x12 0x01 0x00 0x00 0x00 0x00
            0x80, 0xA8, 0x12, 0x01, 0x00, 0x00, 0x00, 0x00
         },
         1800000000000ULL,    // 30分钟 = 1,800,000,000,000 纳秒
         1800000000000ULL,    // 30分钟 = 1,800,000,000,000 纳秒
         1800000000000ULL},   // 30分钟 = 1,800,000,000,000 纳秒

                  // 最大值测试：一天的完整时间
        {"Maximum values (full day)",
         {
            // 86400000 毫秒 = 一天的总毫秒数 (0x0000000005265BFF) 实际上是0x0000000005265C00-1
            // 注意：一天最大毫秒数是86400000-1=86399999，但这里我们使用86400000作为最大值测试
            // 实际值：86400000 = 0x0000000005265C00 小端序：0x00 0x5C 0x26 0x05 0x00 0x00 0x00 0x00
            0x00, 0x5C, 0x26, 0x05, 0x00, 0x00, 0x00, 0x00,
            // 86400000000000 纳秒 = 一天的总纳秒数 (0x00004E94914F0000) 小端序：0x00, 0x4F, 0x91, 0x94, 0x4E, 0x00, 0x00, 0x00
            0x00, 0x00, 0x4F, 0x91, 0x94, 0x4E, 0x00, 0x00,
            // 864000000 0.1毫秒 = 一天的总0.1毫秒数 (0x00000000338E63FF) 实际上是0x00000000338E6400-1
            // 实际值：864000000 = 0x00000000337F9800 小端序：0x00, 0x98, 0x7F, 0x33, 0x00, 0x00, 0x00, 0x00
            0x00, 0x98, 0x7F, 0x33, 0x00, 0x00, 0x00, 0x00
         },
         86400000000000ULL,    // 一天 = 86,400,000,000,000 纳秒
         86400000000000ULL,    // 一天 = 86,400,000,000,000 纳秒
         86400000000000ULL},   // 一天 = 86,400,000,000,000 纳秒
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 反序列化
        NewMessage_timestamp_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_timestamp_4(
            tc.test_data, sizeof(tc.test_data), result, ByteOrder::Little);
        
        // 添加调试信息
        if (!deserialize_result.is_success()) {
            std::cout << "  Deserialize failed: " << deserialize_result.message 
                      << " (error code: " << deserialize_result.code << ")" << std::endl;
        }
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(tc.test_data));
        
        // 2. 验证反序列化后的值
        ASSERT_EQ(result.timestamp_8byte_day_milliseconds, tc.expected_nanos_day_milliseconds);
        ASSERT_EQ(result.timestamp_8byte_nanoseconds, tc.expected_nanos_nanoseconds);
        ASSERT_EQ(result.timestamp_8byte_0_1milliseconds, tc.expected_nanos_0_1milliseconds);
        
        // 3. 序列化
        uint8_t output_buffer[24] = {0};
        WriteResult serialize_result = serialize_NewMessage_timestamp_4(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(tc.test_data));
        
        // 4. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(tc.test_data, output_buffer, sizeof(tc.test_data));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_timestamp_4_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_timestamp_4 的时间戳单位转换（小端序）
 * 
 * 验证时间戳单位转换是否正确（天毫秒、纳秒、天0.1毫秒到纳秒的转换）
 */
bool test_newmessage_timestamp_4_unit_conversion()
{
    test_utils::test_begin("newmessage_timestamp_4_unit_conversion (Little Endian)");

    // 测试多个单位转换用例
    struct UnitTestCase {
        const char* name;
        uint64_t raw_day_milliseconds;  // 天毫秒（0-86399999）
        uint64_t raw_nanoseconds;       // 纳秒
        uint64_t raw_0_1milliseconds;   // 0.1毫秒（0-863999999）
    };
    
    UnitTestCase unit_cases[] = {
        {"1 hour in different units",
         3600000,      // 3,600,000 毫秒 = 1小时
         3600000000000ULL, // 3,600,000,000,000 纳秒 = 1小时
         36000000},    // 36,000,000 0.1毫秒 = 1小时
        
        {"6 hours in different units",
         21600000,     // 21,600,000 毫秒 = 6小时
         21600000000000ULL, // 21,600,000,000,000 纳秒 = 6小时
         216000000},   // 216,000,000 0.1毫秒 = 6小时
        
        {"12 hours in different units",
         43200000,     // 43,200,000 毫秒 = 12小时
         43200000000000ULL, // 43,200,000,000,000 纳秒 = 12小时
         432000000},   // 432,000,000 0.1毫秒 = 12小时
    };
    
    for (const auto& tc : unit_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 创建结构体并设置纳秒值
        NewMessage_timestamp_4_Result input;
        
        // 使用时间戳转换函数将原始值转换为纳秒
        uint64_t nanos_day_milliseconds = 0;
        protocol_timestamp::day_millis_to_nanos(tc.raw_day_milliseconds, nanos_day_milliseconds);
        input.timestamp_8byte_day_milliseconds = nanos_day_milliseconds;
        
        // 纳秒直接赋值
        input.timestamp_8byte_nanoseconds = tc.raw_nanoseconds;
        
        uint64_t nanos_0_1milliseconds = 0;
        protocol_timestamp::day_0_1_millis_to_nanos(tc.raw_0_1milliseconds, nanos_0_1milliseconds);
        input.timestamp_8byte_0_1milliseconds = nanos_0_1milliseconds;
        
        // 2. 序列化
        uint8_t buffer[24] = {0};
        WriteResult serialize_result = serialize_NewMessage_timestamp_4(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 24);
        
        // 3. 反序列化
        NewMessage_timestamp_4_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_timestamp_4(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, 24);
        
        // 4. 验证数据一致性
        ASSERT_EQ(output.timestamp_8byte_day_milliseconds, input.timestamp_8byte_day_milliseconds);
        ASSERT_EQ(output.timestamp_8byte_nanoseconds, input.timestamp_8byte_nanoseconds);
        ASSERT_EQ(output.timestamp_8byte_0_1milliseconds, input.timestamp_8byte_0_1milliseconds);
        
        // 5. 验证序列化后的原始值是否正确（小端序）
        // 检查天毫秒字段
        uint64_t serialized_day_milliseconds = 0;
        for (int i = 7; i >= 0; --i) {
            serialized_day_milliseconds = (serialized_day_milliseconds << 8) | buffer[i];
        }
        ASSERT_EQ(serialized_day_milliseconds, tc.raw_day_milliseconds);
        
        // 检查纳秒字段
        uint64_t serialized_nanoseconds = 0;
        for (int i = 15; i >= 8; --i) {
            serialized_nanoseconds = (serialized_nanoseconds << 8) | buffer[i];
        }
        ASSERT_EQ(serialized_nanoseconds, tc.raw_nanoseconds);
        
        // 检查0.1毫秒字段
        uint64_t serialized_0_1milliseconds = 0;
        for (int i = 23; i >= 16; --i) {
            serialized_0_1milliseconds = (serialized_0_1milliseconds << 8) | buffer[i];
        }
        ASSERT_EQ(serialized_0_1milliseconds, tc.raw_0_1milliseconds);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_timestamp_4_unit_conversion");
    return true;
}

/**
 * @brief 测试 NewMessage_timestamp_4 的错误处理（小端序）
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_timestamp_4_error_handling()
{
    test_utils::test_begin("newmessage_timestamp_4_error_handling (Little Endian)");

    // 测试反序列化时数据长度不足
    {
        uint8_t short_buffer[10] = {0};  // 缓冲区小于协议长度 (24字节)
        NewMessage_timestamp_4_Result result_data;
        ParseResult short_result = deserialize_NewMessage_timestamp_4(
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
        NewMessage_timestamp_4_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_timestamp_4(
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
        NewMessage_timestamp_4_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_timestamp_4(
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
        NewMessage_timestamp_4_Result original_data;
        original_data.timestamp_8byte_day_milliseconds = 43200000000000ULL;  // 12小时
        original_data.timestamp_8byte_nanoseconds = 1000000000ULL;           // 1秒
        original_data.timestamp_8byte_0_1milliseconds = 21600000000000ULL;   // 6小时

        uint8_t small_buffer[10];  // 缓冲区大小不足

        WriteResult small_buffer_result = serialize_NewMessage_timestamp_4(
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
        NewMessage_timestamp_4_Result original_data;
        original_data.timestamp_8byte_day_milliseconds = 43200000000000ULL;
        original_data.timestamp_8byte_nanoseconds = 1000000000ULL;
        original_data.timestamp_8byte_0_1milliseconds = 21600000000000ULL;

        WriteResult null_buffer_result = serialize_NewMessage_timestamp_4(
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
        NewMessage_timestamp_4_Result original_data;
        original_data.timestamp_8byte_day_milliseconds = 43200000000000ULL;
        original_data.timestamp_8byte_nanoseconds = 1000000000ULL;
        original_data.timestamp_8byte_0_1milliseconds = 21600000000000ULL;

        uint8_t buffer[24];

        WriteResult zero_buffer_result = serialize_NewMessage_timestamp_4(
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
            // timestamp_8byte_day_milliseconds (8 bytes, little endian)
            0x10, 0x27, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // timestamp_8byte_nanoseconds (8 bytes, little endian)
            0x00, 0x65, 0xCD, 0x1D, 0x00, 0x00, 0x00, 0x00,
            // timestamp_8byte_0_1milliseconds (8 bytes, little endian)
            0xA0, 0x86, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00
        };
        
        NewMessage_timestamp_4_Result result;
        // 使用默认字节序（不指定，应该使用ByteOrder::Little）
        ParseResult deserialize_result = deserialize_NewMessage_timestamp_4(
            test_data, sizeof(test_data), result);
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证反序列化结果
        ASSERT_EQ(result.timestamp_8byte_day_milliseconds, 10000000000ULL);
        ASSERT_EQ(result.timestamp_8byte_nanoseconds, 500000000ULL);
        ASSERT_EQ(result.timestamp_8byte_0_1milliseconds, 10000000000ULL);
    }

    test_utils::test_pass("newmessage_timestamp_4_error_handling");
    return true;
}