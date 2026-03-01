// 小端序下，对无符号整数1、2、4、8字节进行取值范围测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_unsignedint_4_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_unsignedInt_4 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_unsignedint_4_normal_values()
{
    test_utils::test_begin("newmessage_unsignedint_4_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    uint8_t test_data[] = {
        0x64,                           // unsignedInt_1byte (100, in range: [50, 100])
        0xF4, 0x01,                     // unsignedInt_2byte (500, in range: [500, 600]) - 小端序
        0x90, 0x01, 0x00, 0x00,         // unsignedInt_4byte (400, in range: [300, 400]) - 小端序
        0xD0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // unsignedInt_8byte (2000, in range: [2000, 3000]) - 小端序
    };
    
    // 2. 执行反序列化
    NewMessage_unsignedInt_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_4(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.unsignedInt_1byte, 0x64);  // 100
    ASSERT_EQ(result.unsignedInt_2byte, 0x01F4);  // 500
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000190);  // 400
    ASSERT_EQ(result.unsignedInt_8byte, 0x00000000000007D0ULL);  // 2000
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_4(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_unsignedint_4_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_unsignedInt_4 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的范围边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_unsignedint_4_boundary_values()
{
    test_utils::test_begin("newmessage_unsignedint_4_boundary_values (Little Endian)");

     // 准备多组测试数据 - 包含范围边界值
    struct TestCase {
        const char* name;
        uint8_t unsignedInt_1byte;
        uint16_t unsignedInt_2byte;
        uint32_t unsignedInt_4byte;
        uint64_t unsignedInt_8byte;
    };
    
    TestCase test_cases[] = {
        // 各范围的最小值
        {"Range min values", 50, 100, 300, 1000},
        // 各范围的最大值
        {"Range max values", 100, 200, 400, 1200},
        // 第二个范围的最小值
        {"Second range min", 150, 500, 800, 2000},
        // 第二个范围的最大值
        {"Second range max", 200, 600, 1000, 3000},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_unsignedInt_4_Result input;
        input.unsignedInt_1byte = tc.unsignedInt_1byte;
        input.unsignedInt_2byte = tc.unsignedInt_2byte;
        input.unsignedInt_4byte = tc.unsignedInt_4byte;
        input.unsignedInt_8byte = tc.unsignedInt_8byte;
        
        // 2. 序列化
        std::vector<uint8_t> buffer(get_NewMessage_unsignedInt_4_serialized_size(input), 0);
        WriteResult serialize_result = serialize_NewMessage_unsignedInt_4(
            input, buffer.data(), buffer.size(), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, buffer.size());
        
        // 3. 反序列化
        NewMessage_unsignedInt_4_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_4(
            buffer.data(), buffer.size(), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, buffer.size());
        
        // 4. 验证数据一致性
        ASSERT_EQ(output.unsignedInt_1byte, tc.unsignedInt_1byte);
        ASSERT_EQ(output.unsignedInt_2byte, tc.unsignedInt_2byte);
        ASSERT_EQ(output.unsignedInt_4byte, tc.unsignedInt_4byte);
        ASSERT_EQ(output.unsignedInt_8byte, tc.unsignedInt_8byte);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_unsignedint_4_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_unsignedInt_4 的超出范围值处理
 * 
 * 验证在各种数据类型的超出范围值情况下，反序列化函数能够正确返回错误
 */
bool test_newmessage_unsignedint_4_out_of_range_values()
{
    test_utils::test_begin("newmessage_unsignedint_4_out_of_range_values (Little Endian)");

    // 准备超出范围的测试数据
    struct OutOfRangeTestCase {
        const char* name;
        uint8_t unsignedInt_1byte;
        uint16_t unsignedInt_2byte;
        uint32_t unsignedInt_4byte;
        uint64_t unsignedInt_8byte;
        const char* expected_field;  // 期望失败的字段
    };
    
    OutOfRangeTestCase test_cases[] = {
        {"1byte below range", 49, 100, 300, 1000, "unsignedInt_1byte"},
        {"1byte above range", 101, 100, 300, 1000, "unsignedInt_1byte"},  // 101-149 is out of range
        {"2byte below range", 50, 99, 300, 1000, "unsignedInt_2byte"},
        {"2byte above range", 50, 201, 300, 1000, "unsignedInt_2byte"}, // 201-499 is out of range
        {"4byte below range", 50, 100, 299, 1000, "unsignedInt_4byte"},
        {"4byte above range", 50, 100, 401, 1000, "unsignedInt_4byte"},  // 401-799 is out of range
        {"8byte below range", 50, 100, 300, 999, "unsignedInt_8byte"},
        {"8byte above range", 50, 100, 300, 3001, "unsignedInt_8byte"},
        {"All out of range", 49, 99, 299, 999, "......"},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建包含超出范围值的数据 (小端序)
        uint8_t test_data[15];  // 1+2+4+8 bytes
        test_data[0] = tc.unsignedInt_1byte;
        test_data[1] = tc.unsignedInt_2byte & 0xFF;          // 小端序：低字节在前
        test_data[2] = (tc.unsignedInt_2byte >> 8) & 0xFF;   // 小端序：高字节在后
        test_data[3] = tc.unsignedInt_4byte & 0xFF;          // 小端序：最低字节
        test_data[4] = (tc.unsignedInt_4byte >> 8) & 0xFF;
        test_data[5] = (tc.unsignedInt_4byte >> 16) & 0xFF;
        test_data[6] = (tc.unsignedInt_4byte >> 24) & 0xFF;  // 小端序：最高字节
        test_data[7] = tc.unsignedInt_8byte & 0xFF;          // 小端序：最低字节
        test_data[8] = (tc.unsignedInt_8byte >> 8) & 0xFF;
        test_data[9] = (tc.unsignedInt_8byte >> 16) & 0xFF;
        test_data[10] = (tc.unsignedInt_8byte >> 24) & 0xFF;
        test_data[11] = (tc.unsignedInt_8byte >> 32) & 0xFF;
        test_data[12] = (tc.unsignedInt_8byte >> 40) & 0xFF;
        test_data[13] = (tc.unsignedInt_8byte >> 48) & 0xFF;
        test_data[14] = (tc.unsignedInt_8byte >> 56) & 0xFF; // 小端序：最高字节
        
        // 2. 执行反序列化
        NewMessage_unsignedInt_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_4(
            test_data, sizeof(test_data), result, ByteOrder::Little);
        
        // 3. 验证反序列化失败
        ASSERT_FALSE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.code, ErrorCode::RangeViolation);
        
        std::cout << "  [OK] " << tc.name << " - Failed as expected" << std::endl;
    }

    test_utils::test_pass("newmessage_unsignedint_4_out_of_range_values");
    return true;
}

/**
 * @brief 测试 NewMessage_unsignedInt_4 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_unsignedint_4_error_handling()
{
    test_utils::test_begin("newmessage_unsignedint_4_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_unsignedInt_4_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_unsignedInt_4(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_unsignedInt_4(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试序列化时长度为0的情况
    NewMessage_unsignedInt_4_Result original_data;
    original_data.unsignedInt_1byte = 0x64;  // 100, in range
    original_data.unsignedInt_2byte = 0x01F4;  // 500, in range
    original_data.unsignedInt_4byte = 0x00000190;  // 400, in range
    original_data.unsignedInt_8byte = 0x00000000000007D0ULL;  // 2000, in range
    uint8_t small_buffer[15];
    WriteResult small_buffer_result = serialize_NewMessage_unsignedInt_4(
        original_data,
        small_buffer,
        0,  // 缓冲区太小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_unsignedInt_4(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    test_utils::test_pass("newmessage_unsignedint_4_error_handling");
    return true;
}