// test_newmessage_array_10_codec.cpp
// 小端序下，对数组字段进行测试。此次测试的数据类型：字符串、BCD码。数组属性为固定元素个数。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_10_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_array_10 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_10_normal_values()
{
    test_utils::test_begin("newmessage_array_10_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 数组1: 3个定长字符串，每个4字节
    // 数组2: 5个BCD码，每个1字节
    uint8_t test_data[] = {
        // array_string: 3个定长字符串，每个4字节
        // "ABCD"
        'A', 'B', 'C', 'D',
        // "1234"
        '1', '2', '3', '4',
        // "xyzw"
        'x', 'y', 'z', 'w',
        
        // array_bcd: 5个BCD码，每个1字节
        // "12" = 0x12
        0x12,
        // "34" = 0x34
        0x34,
        // "56" = 0x56
        0x56,
        // "78" = 0x78
        0x78,
        // "90" = 0x90
        0x90
    };
    
    // 2. 执行反序列化
    NewMessage_array_10_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_10(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个数组的值
    // array_string (3个字符串)
    ASSERT_EQ(result.array_string.size(), 3);
    ASSERT_EQ(result.array_string[0], "ABCD");
    ASSERT_EQ(result.array_string[1], "1234");
    ASSERT_EQ(result.array_string[2], "xyzw");
    
    // array_bcd (5个BCD字符串)
    ASSERT_EQ(result.array_bcd.size(), 5);
    ASSERT_EQ(result.array_bcd[0], "12");
    ASSERT_EQ(result.array_bcd[1], "34");
    ASSERT_EQ(result.array_bcd[2], "56");
    ASSERT_EQ(result.array_bcd[3], "78");
    ASSERT_EQ(result.array_bcd[4], "90");
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_10(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_array_10_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_10 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_10_boundary_values()
{
    test_utils::test_begin("newmessage_array_10_boundary_values (Little Endian)");

    // 直接使用原始字节数据进行测试
    struct TestCase {
        const char* name;
        uint8_t test_data[17];  // 总共17字节
    };
    
    TestCase test_cases[] = {
        // 全空值
        {"All empty values",
            {
                // array_string: 3个4字节空字符串
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                // array_bcd: 5个空BCD
                0x00, 0x00, 0x00, 0x00, 0x00
            }},
        
        // 字符串边界值
        {"String boundary values",
            {
                // array_string: "A\0\0\0", "\0\0\0\0", "1234"
                'A', 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                '1', '2', '3', '4',
                // array_bcd: 5个空BCD
                0x00, 0x00, 0x00, 0x00, 0x00
            }},
        
        // BCD边界值
        {"BCD boundary values",
            {
                // array_string: 空字符串
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                // array_bcd: "00", "99", "01", "98", "09"
                0x00, 0x99, 0x01, 0x98, 0x09
            }},
        
        // 混合边界值
        {"Mixed boundary values",
            {
                // array_string: 空字符串, "ABCD", "1234"
                0x00, 0x00, 0x00, 0x00,
                'A', 'B', 'C', 'D',
                '1', '2', '3', '4',
                // array_bcd: "99", "00", "01", "98", "09"
                0x99, 0x00, 0x01, 0x98, 0x09
            }},
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 反序列化
        NewMessage_array_10_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_array_10(
            tc.test_data, sizeof(tc.test_data), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(tc.test_data));
        
        // 2. 序列化
        uint8_t buffer[17] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_10(
            output, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
        
        // 3. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(tc.test_data, buffer, sizeof(buffer));
        
        std::cout << "    [OK] " << tc.name << " passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_10_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_10 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_10_error_handling()
{
    test_utils::test_begin("newmessage_array_10_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_10_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_10(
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
        NewMessage_array_10_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_10(
            nullptr,
            17,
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
        uint8_t incomplete_data[10] = {
            'A', 'B', 'C', 'D', '1', '2', '3', '4', 'x', 'y'
        };
        NewMessage_array_10_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_10(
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
        NewMessage_array_10_Result original_data;
        // 使用默认值
        uint8_t small_buffer[17];
        WriteResult small_buffer_result = serialize_NewMessage_array_10(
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
        NewMessage_array_10_Result original_data;
        WriteResult null_buffer_result = serialize_NewMessage_array_10(
            original_data,
            nullptr,
            17,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_10_Result original_data;
        uint8_t tiny_buffer[10];  // 小于需要的17字节
        WriteResult tiny_buffer_result = serialize_NewMessage_array_10(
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
        NewMessage_array_10_Result wrong_size_data;
        
        // 测试 array_string 大小不正确
        wrong_size_data.array_string = {"A", "B", "C", "D"};  // 有4个元素，应该是3个
        wrong_size_data.array_bcd = {"00", "00", "00", "00", "00"};
        
        uint8_t buffer[17];
        WriteResult string_size_result = serialize_NewMessage_array_10(
            wrong_size_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(string_size_result.is_success());
        ASSERT_EQ(string_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array string size mismatch test passed" << std::endl;
        
        // 测试 array_bcd 大小不正确
        wrong_size_data.array_string = {"ABCD", "1234", "xyzw"};
        wrong_size_data.array_bcd = {"00", "00", "00"};  // 只有3个元素，应该是5个
        WriteResult bcd_size_result = serialize_NewMessage_array_10(
            wrong_size_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(bcd_size_result.is_success());
        ASSERT_EQ(bcd_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array bcd size mismatch test passed" << std::endl;
    }

    // 8. 测试BCD值无效的情况
    {
        NewMessage_array_10_Result invalid_bcd_data;
        invalid_bcd_data.array_string = {"ABCD", "1234", "xyzw"};
        invalid_bcd_data.array_bcd = {"AB", "12", "34", "56", "78"};  // "AB"不是有效的BCD
        
        uint8_t buffer[17];
        WriteResult bcd_invalid_result = serialize_NewMessage_array_10(
            invalid_bcd_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(bcd_invalid_result.is_success());
        ASSERT_EQ(bcd_invalid_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD value test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_10_error_handling");
    return true;
}