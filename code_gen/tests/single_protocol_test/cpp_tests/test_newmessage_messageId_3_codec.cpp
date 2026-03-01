// test_newmessage_messageid_3_codec.cpp
// 小端序下，对2字节的报文标识进行测试，数据类型无符号整数。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_messageid_3_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_messageId_3 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_messageId_3_normal_values()
{
    test_utils::test_begin("newmessage_messageId_3_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 根据协议要求：messageId_1byte=3, unsignedInt_2byte=0x1234
    uint8_t test_data[] = {
        0x03, 0x00,                     // messageId_1byte (3) 小端: 0x0003
        0x34, 0x12                      // unsignedInt_2byte (0x1234) 小端: 0x1234
    };
    
    // 2. 执行反序列化
    NewMessage_messageId_3_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_messageId_3(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.messageId_1byte, 0x0003);  // messageId固定值
    ASSERT_EQ(result.unsignedInt_2byte, 0x1234);
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_messageId_3(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_messageId_3_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_messageId_3 的错误情况 - 字段值不匹配
 * 
 * 验证在字段值不符合协议要求时，函数能够正确返回错误
 */
bool test_newmessage_messageId_3_field_mismatch()
{
    test_utils::test_begin("newmessage_messageId_3_field_mismatch (Little Endian)");

    // 测试 messageId_1byte 不匹配（不是3）
    {
        // 准备错误数据：messageId_1byte字段为2（应该是3）
        uint8_t test_data[] = {
            0x02, 0x00,                     // messageId_1byte 错误值
            0x34, 0x12                      // unsignedInt_2byte (0x1234)
        };
        
        NewMessage_messageId_3_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_messageId_3(
            test_data, sizeof(test_data), result, ByteOrder::Little);
        
        ASSERT_FALSE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
        ASSERT_TRUE(deserialize_result.message != nullptr && 
                   std::string(deserialize_result.message).find("messageId") != std::string::npos);
        std::cout << "  [OK] messageId_1byte mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_messageId_3_field_mismatch");
    return true;
}

/**
 * @brief 测试 NewMessage_messageId_3 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_messageId_3_boundary_values()
{
    test_utils::test_begin("newmessage_messageId_3_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        uint16_t messageId_1byte;
        uint16_t unsignedInt_2byte;
        bool should_succeed;
    };
    
    TestCase test_cases[] = {
        // 正确值
        {"Correct values", 0x0003, 0x1234, true},
        
        // messageId_1byte边界值
        {"messageId min", 0x0000, 0x1234, false},
        {"messageId max", 0xFFFF, 0x1234, false},
        {"messageId correct", 0x0003, 0x1234, true},
        {"messageId wrong", 0x0004, 0x1234, false},
        
        // unsignedInt_2byte边界值
        {"unsignedInt min", 0x0003, 0x0000, true},
        {"unsignedInt max", 0x0003, 0xFFFF, true},
        
        // 特殊值
        {"messageId special 1", 0x0002, 0x1234, false},
        {"messageId special 2", 0x0001, 0x1234, false},
        {"unsignedInt special 1", 0x0003, 0x0001, true},
        {"unsignedInt special 2", 0x0003, 0xFFFE, true},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据
        uint8_t buffer[4];
        
        // 填充buffer（小端序）
        // messageId_1byte
        buffer[0] = tc.messageId_1byte & 0xFF;
        buffer[1] = (tc.messageId_1byte >> 8) & 0xFF;
        
        // unsignedInt_2byte
        buffer[2] = tc.unsignedInt_2byte & 0xFF;
        buffer[3] = (tc.unsignedInt_2byte >> 8) & 0xFF;
        
        // 2. 反序列化
        NewMessage_messageId_3_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_messageId_3(
            buffer, sizeof(buffer), result, ByteOrder::Little);
        
        if (tc.should_succeed) {
            ASSERT_TRUE(deserialize_result.is_success());
            ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
            
            // 验证字段值
            ASSERT_EQ(result.messageId_1byte, tc.messageId_1byte);
            ASSERT_EQ(result.unsignedInt_2byte, tc.unsignedInt_2byte);
        } else {
            ASSERT_FALSE(deserialize_result.is_success());
            ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_messageId_3_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_messageId_3 的序列化功能
 * 
 * 验证序列化功能是否正确生成符合协议要求的数据
 */
bool test_newmessage_messageId_3_serialization()
{
    test_utils::test_begin("newmessage_messageId_3_serialization (Little Endian)");

    // 1. 使用默认构造函数创建结构体
    // 注意：构造函数已经初始化为固定值：messageId_1byte=3
    NewMessage_messageId_3_Result input;
    
    // 2. 验证默认值
    ASSERT_EQ(input.messageId_1byte, 3);
    ASSERT_EQ(input.unsignedInt_2byte, 0);  // 默认值为0
    
    // 修改unsignedInt_2byte为测试值
    input.unsignedInt_2byte = 0xABCD;
    
    // 3. 序列化
    uint8_t buffer[4] = {0};
    WriteResult serialize_result = serialize_NewMessage_messageId_3(
        input, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
    
    // 4. 验证序列化后的数据（小端序）
    // messageId_1byte字段（小端序）
    ASSERT_EQ(buffer[0], 0x03);  // 低位
    ASSERT_EQ(buffer[1], 0x00);  // 高位
    
    // unsignedInt_2byte字段（小端序）
    ASSERT_EQ(buffer[2], 0xCD);  // 低位
    ASSERT_EQ(buffer[3], 0xAB);  // 高位
    
    // 5. 反序列化验证
    NewMessage_messageId_3_Result output;
    ParseResult deserialize_result = deserialize_NewMessage_messageId_3(
        buffer, sizeof(buffer), output, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
    
    // 6. 验证数据一致性
    ASSERT_EQ(output.messageId_1byte, input.messageId_1byte);
    ASSERT_EQ(output.unsignedInt_2byte, input.unsignedInt_2byte);
    
    // 7. 验证获取序列化大小的函数
    size_t calculated_size = get_NewMessage_messageId_3_serialized_size(input);
    ASSERT_EQ(calculated_size, sizeof(buffer));
    
    test_utils::test_pass("newmessage_messageId_3_serialization");
    return true;
}

/**
 * @brief 测试 NewMessage_messageId_3 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_messageId_3_error_handling()
{
    test_utils::test_begin("newmessage_messageId_3_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[1] = {0};  // 缓冲区大小
    NewMessage_messageId_3_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_messageId_3(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_messageId_3(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化时数据不足的情况
    uint8_t incomplete_data[2] = {0x03, 0x00};  // 只有messageId，缺少unsignedInt
    ParseResult insufficient_result = deserialize_NewMessage_messageId_3(
        incomplete_data,
        sizeof(incomplete_data),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_messageId_3_Result original_data;
    original_data.messageId_1byte = 0x0003;  // 固定值
    original_data.unsignedInt_2byte = 0x1234;
    
    uint8_t small_buffer[4];
    WriteResult small_buffer_result = serialize_NewMessage_messageId_3(
        original_data,
        small_buffer,
        0,  // 缓冲区太小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_messageId_3(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t tiny_buffer[2];  // 小于需要的4字节
    WriteResult tiny_buffer_result = serialize_NewMessage_messageId_3(
        original_data,
        tiny_buffer,
        sizeof(tiny_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(tiny_buffer_result.is_success());
    ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试无效messageId的序列化
    NewMessage_messageId_3_Result invalid_data;
    invalid_data.messageId_1byte = 0x0002;  // 不是3，应该失败
    invalid_data.unsignedInt_2byte = 0x1234;
    
    WriteResult invalid_serialize_result = serialize_NewMessage_messageId_3(
        invalid_data,
        small_buffer,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(invalid_serialize_result.is_success());
    ASSERT_EQ(invalid_serialize_result.code, ErrorCode::InvalidValue);

    test_utils::test_pass("newmessage_messageId_3_error_handling");
    return true;
}