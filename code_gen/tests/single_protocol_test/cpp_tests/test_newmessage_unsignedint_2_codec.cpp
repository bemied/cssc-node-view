// 小端序下，对无符号整数1、2、4、8字节进行测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_unsignedint_2_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_unsignedInt_2 的基本功能测试 - 小端序下的反序列化和序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_unsignedint_2_normal_values()
{
    test_utils::test_begin("newmessage_unsignedint_2_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    uint8_t test_data[] = {
        0xAA,                           // unsignedInt_1byte
        0xCC, 0xBB,                     // unsignedInt_2bytes (小端: 0xBBCC -> 0xCCBB)
        0x11, 0xFF, 0xEE, 0xDD,         // unsignedInt_4bytes (小端: 0xDDEEFF11 -> 0x11EEDDFF)
        0x99, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22  // unsignedInt_8bytes (小端)
    };
    
    // 2. 执行反序列化
    NewMessage_unsignedInt_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_2(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值 (注意小端序的字节顺序)
    ASSERT_EQ(result.unsignedInt_1byte, 0xAA);
    ASSERT_EQ(result.unsignedInt_2bytes, 0xBBCC);
    ASSERT_EQ(result.unsignedInt_4bytes, 0xDDEEFF11);
    ASSERT_EQ(result.unsignedInt_8bytes, 0x2233445566778899ULL);
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_2(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_unsignedint_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_unsignedInt_2 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的最小值和最大值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_unsignedint_2_boundary_values()
{
    test_utils::test_begin("newmessage_unsignedint_2_boundary_values (Little Endian)");

     // 准备多组测试数据
    struct TestCase {
        const char* name;
        uint8_t unsignedInt_1byte;
        uint16_t unsignedInt_2bytes;
        uint32_t unsignedInt_4bytes;
        uint64_t unsignedInt_8bytes;
    };
    
    TestCase test_cases[] = {
        // 最小值
        {"All zeros", 0x00, 0x0000, 0x00000000, 0x0000000000000000ULL},
        // 最大值
        {"All max values", 0xFF, 0xFFFF, 0xFFFFFFFF, 0xFFFFFFFFFFFFFFFFULL},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_unsignedInt_2_Result input;
        input.unsignedInt_1byte = tc.unsignedInt_1byte;
        input.unsignedInt_2bytes = tc.unsignedInt_2bytes;
        input.unsignedInt_4bytes = tc.unsignedInt_4bytes;
        input.unsignedInt_8bytes = tc.unsignedInt_8bytes;
        
        // 2. 序列化
        std::vector<uint8_t> buffer(get_NewMessage_unsignedInt_2_serialized_size(input), 0);
        WriteResult serialize_result = serialize_NewMessage_unsignedInt_2(
            input, buffer.data(), buffer.size(), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, buffer.size());
        
        // 3. 反序列化
        NewMessage_unsignedInt_2_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_2(
            buffer.data(), buffer.size(), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, buffer.size());
        
        // 4. 验证数据一致性
        ASSERT_EQ(output.unsignedInt_1byte, tc.unsignedInt_1byte);
        ASSERT_EQ(output.unsignedInt_2bytes, tc.unsignedInt_2bytes);
        ASSERT_EQ(output.unsignedInt_4bytes, tc.unsignedInt_4bytes);
        ASSERT_EQ(output.unsignedInt_8bytes, tc.unsignedInt_8bytes);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_unsignedint_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_unsignedInt_2 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_unsignedint_2_error_handling()
{
    test_utils::test_begin("newmessage_unsignedint_2_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_unsignedInt_2_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_unsignedInt_2(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_unsignedInt_2(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试序列化时长度为0的情况
    NewMessage_unsignedInt_2_Result original_data;
    original_data.unsignedInt_1byte = 0x01;
    original_data.unsignedInt_2bytes = 0x0203;
    original_data.unsignedInt_4bytes = 0x04050607;
    original_data.unsignedInt_8bytes = 0x08090A0B0C0D0E0F;

    uint8_t small_buffer[15];

    WriteResult small_buffer_result = serialize_NewMessage_unsignedInt_2(
        original_data,
        small_buffer,
        0,  // 缓冲区大小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_unsignedInt_2(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    test_utils::test_pass("newmessage_unsignedint_2_error_handling");
    return true;
}