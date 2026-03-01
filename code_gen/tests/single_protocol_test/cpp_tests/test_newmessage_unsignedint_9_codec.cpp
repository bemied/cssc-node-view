// test_newmessage_unsignedint_9_codec.cpp
// 小端序下，对无符号整数1、2、4、8字节进行有效条件设置和取值范围测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_unsignedint_9_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_1byte = 2 (应该解析2字节字段) - 在范围内 (小端序)
 */
bool test_newmessage_unsignedint_9_1byte_equals_2_in_range() {
    test_utils::test_begin("newmessage_unsignedint_9_1byte_equals_2_in_range (Little Endian)");
    
    // unsignedInt_1byte范围：[0,50] 和 [100,120]
    // 使用2（在第一个范围）
    // unsignedInt_2byte范围：[50,100] 和 [200,220]（当unsignedInt_1byte==2时解析）
    // 使用60（在第一个范围）
    
    // 小端序：低字节在前
    std::vector<uint8_t> test_data = {0x02, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // 0x02=2, 0x3C=60, 0x00高字节
    
    NewMessage_unsignedInt_9_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_9(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_9_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x02);  // 2
    ASSERT_EQ(result.unsignedInt_2byte, 0x003C);  // 60
    ASSERT_EQ(result.unsignedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_9(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x02);  // unsignedInt_1byte
    ASSERT_EQ(buffer[1], 0x3C);  // unsignedInt_2byte低字节
    ASSERT_EQ(buffer[2], 0x00);  // unsignedInt_2byte高字节
    
    test_utils::test_pass("newmessage_unsignedint_9_1byte_equals_2_in_range");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 4 (应该解析4字节字段) - 在范围内 (小端序)
 */
bool test_newmessage_unsignedint_9_1byte_equals_4_in_range() {
    test_utils::test_begin("newmessage_unsignedint_9_1byte_equals_4_in_range (Little Endian)");
    
    // unsignedInt_1byte范围：[0,50] 和 [100,120]
    // 使用4（在第一个范围）
    // unsignedInt_4byte范围：[300,400] 和 [500,1000]（当unsignedInt_1byte==4时解析）
    // 使用350（在第一个范围）
    
    // 350 = 0x0000015E，小端序：0x5E, 0x01, 0x00, 0x00
    std::vector<uint8_t> test_data = {0x04, 0x00, 0x00, 0x5E, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,0x00, 0x00, 0x00, 0x00};
    
    NewMessage_unsignedInt_9_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_9(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_9_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x04);  // 4
    ASSERT_EQ(result.unsignedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_4byte, 0x0000015E);  // 350
    ASSERT_EQ(result.unsignedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_9(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x04);  // unsignedInt_1byte
    // unsignedInt_4byte 在小端序缓冲区中的位置（第3-6字节）
    ASSERT_EQ(buffer[3], 0x5E);  // unsignedInt_4byte 最低字节
    ASSERT_EQ(buffer[4], 0x01);  // unsignedInt_4byte 次低字节
    ASSERT_EQ(buffer[5], 0x00);  // unsignedInt_4byte 次高字节
    ASSERT_EQ(buffer[6], 0x00);  // unsignedInt_4byte 最高字节
    
    test_utils::test_pass("newmessage_unsignedint_9_1byte_equals_4_in_range");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 8 (应该解析8字节字段) - 在范围内 (小端序)
 */
bool test_newmessage_unsignedint_9_1byte_equals_8_in_range() {
    test_utils::test_begin("newmessage_unsignedint_9_1byte_equals_8_in_range (Little Endian)");
    
    // unsignedInt_1byte范围：[0,50] 和 [100,120]
    // 使用8（在第一个范围）
    // unsignedInt_8byte范围：[200,400] 和 [500,600]（当unsignedInt_1byte==8时解析）
    // 使用300（在第一个范围）
    
    // 300 = 0x000000000000012C，小端序：0x2C, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    std::vector<uint8_t> test_data = {
        0x08,           // unsignedInt_1byte = 8
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x2C, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // unsignedInt_8byte = 300 (小端序)
    };
    
    NewMessage_unsignedInt_9_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_9(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_9_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x08);  // 8
    ASSERT_EQ(result.unsignedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_8byte, 0x000000000000012CULL);  // 300
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_9(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x08);  // unsignedInt_1byte
    // unsignedInt_8byte 在小端序缓冲区中的位置（第7-14字节）
    ASSERT_EQ(buffer[7], 0x2C);  // unsignedInt_8byte 最低字节
    ASSERT_EQ(buffer[8], 0x01);  // unsignedInt_8byte 次低字节
    ASSERT_EQ(buffer[9], 0x00);  // unsignedInt_8byte 字节2
    ASSERT_EQ(buffer[10], 0x00); // unsignedInt_8byte 字节3
    ASSERT_EQ(buffer[11], 0x00); // unsignedInt_8byte 字节4
    ASSERT_EQ(buffer[12], 0x00); // unsignedInt_8byte 字节5
    ASSERT_EQ(buffer[13], 0x00); // unsignedInt_8byte 字节6
    ASSERT_EQ(buffer[14], 0x00); // unsignedInt_8byte 最高字节
    
    test_utils::test_pass("newmessage_unsignedint_9_1byte_equals_8_in_range");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 在范围内但不是2、4、8 (应该只解析1字节字段) (小端序)
 */
bool test_newmessage_unsignedint_9_1byte_in_range_other_value() {
    test_utils::test_begin("newmessage_unsignedint_9_1byte_in_range_other_value (Little Endian)");
    
    // 测试 unsignedInt_1byte = 20 (在第一个范围 [0,50] 内，但不是2、4、8)
    std::vector<uint8_t> test_data = {0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // 15字节数据，其中第1字节是unsignedInt_1byte = 20
    
    NewMessage_unsignedInt_9_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_9(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_9_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x14);  // 20
    ASSERT_EQ(result.unsignedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_9(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x14);  // unsignedInt_1byte

    test_utils::test_pass("newmessage_unsignedint_9_1byte_in_range_other_value");
    return true;
}

/**
 * 测试用例：测试超出范围的值 (小端序)
 */
bool test_newmessage_unsignedint_9_out_of_range_values() {
    test_utils::test_begin("newmessage_unsignedint_9_out_of_range_values (Little Endian)");
    
    // 1. unsignedInt_1byte 超出范围
    // unsignedInt_1byte范围：[0,50] 和 [100,120]
    // 测试 130 (高于第二个范围)
    std::vector<uint8_t> test_data1 = {0x82, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    
    NewMessage_unsignedInt_9_Result result1;
    ParseResult deserialize_result1 = deserialize_NewMessage_unsignedInt_9(
        test_data1.data(), test_data1.size(), result1, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result1.is_success());
    ASSERT_EQ(deserialize_result1.code, ErrorCode::RangeViolation);
    
    // 测试 75 (在两个范围之间)
    std::vector<uint8_t> test_data2 = {0x4B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // 75
    
    NewMessage_unsignedInt_9_Result result2;
    ParseResult deserialize_result2 = deserialize_NewMessage_unsignedInt_9(
        test_data2.data(), test_data2.size(), result2, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result2.is_success());
    ASSERT_EQ(deserialize_result2.code, ErrorCode::RangeViolation);
    
    // 2. unsignedInt_2byte 超出范围 (当unsignedInt_1byte==2时)
    // unsignedInt_2byte范围：[50,100] 和 [200,220]
    // 测试 40 (低于第一个范围) - 小端序
    std::vector<uint8_t> test_data3 = {0x02, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // 0x02=2, 0x28=40, 0x00高字节
    
    NewMessage_unsignedInt_9_Result result3;
    ParseResult deserialize_result3 = deserialize_NewMessage_unsignedInt_9(
        test_data3.data(), test_data3.size(), result3, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result3.is_success());
    ASSERT_EQ(deserialize_result3.code, ErrorCode::RangeViolation);
    
    // 测试 230 (高于第二个范围) - 小端序
    std::vector<uint8_t> test_data4 = {0x02, 0xE6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // 0x02=2, 0xE6=230, 0x00高字节
    
    NewMessage_unsignedInt_9_Result result4;
    ParseResult deserialize_result4 = deserialize_NewMessage_unsignedInt_9(
        test_data4.data(), test_data4.size(), result4, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result4.is_success());
    ASSERT_EQ(deserialize_result4.code, ErrorCode::RangeViolation);
    
    // 3. unsignedInt_4byte 超出范围 (当unsignedInt_1byte==4时)
    // unsignedInt_4byte范围：[300,400] 和 [500,1000]
    // 测试 200 (低于第一个范围) - 小端序
    std::vector<uint8_t> test_data5 = {0x04, 0x00, 0x00, 0xC8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // 0x04=4, 0xC8=200, 其他字节0
    
    NewMessage_unsignedInt_9_Result result5;
    ParseResult deserialize_result5 = deserialize_NewMessage_unsignedInt_9(
        test_data5.data(), test_data5.size(), result5, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result5.is_success());
    ASSERT_EQ(deserialize_result5.code, ErrorCode::RangeViolation);
    
    // 4. unsignedInt_8byte 超出范围 (当unsignedInt_1byte==8时)
    // unsignedInt_8byte范围：[200,400] 和 [500,600]
    // 测试 100 (低于第一个范围) - 小端序
    std::vector<uint8_t> test_data6 = {
        0x08,  // 8
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // 100 (小端序)
    };
    
    NewMessage_unsignedInt_9_Result result6;
    ParseResult deserialize_result6 = deserialize_NewMessage_unsignedInt_9(
        test_data6.data(), test_data6.size(), result6, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result6.is_success());
    ASSERT_EQ(deserialize_result6.code, ErrorCode::RangeViolation);
    
    test_utils::test_pass("newmessage_unsignedint_9_out_of_range_values");
    return true;
}

/**
 * @brief 测试 NewMessage_unsignedInt_9 的错误处理 (小端序)
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_unsignedint_9_error_handling()
{
    test_utils::test_begin("newmessage_unsignedint_9_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_unsignedInt_9_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_unsignedInt_9(
        short_buffer,
        0,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_unsignedInt_9(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试数据不足的情况
    // unsignedInt_1byte = 2，但只有1个后续字节
    std::vector<uint8_t> test_data = {0x02, 0x3C};  // 需要2字节，但只有1字节完整数据
    
    ParseResult insufficient_result = deserialize_NewMessage_unsignedInt_9(
        test_data.data(), test_data.size(), result_data, ByteOrder::Little);
    
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
    
    // unsignedInt_1byte = 4，但只有3个后续字节
    std::vector<uint8_t> test_data2 = {0x04, 0x5E, 0x01, 0x00};  // 需要4字节，但只有3字节
    
    ParseResult insufficient_result2 = deserialize_NewMessage_unsignedInt_9(
        test_data2.data(), test_data2.size(), result_data, ByteOrder::Little);
    
    ASSERT_FALSE(insufficient_result2.is_success());
    ASSERT_EQ(insufficient_result2.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_unsignedInt_9_Result original_data;
    original_data.unsignedInt_1byte = 0x0A;  // 10, 在范围内
    original_data.unsignedInt_2byte = 0x0064;  // 100, 在范围内
    original_data.unsignedInt_4byte = 0x00000190;  // 400, 在范围内
    original_data.unsignedInt_8byte = 0x0000000000000190ULL;  // 400, 在范围内
    
    uint8_t small_buffer[15];
    WriteResult small_buffer_result = serialize_NewMessage_unsignedInt_9(
        original_data,
        small_buffer,
        0,
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_unsignedInt_9(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t too_small_buffer[10] = {0};  // 需要15字节，但只有10字节
    WriteResult result = serialize_NewMessage_unsignedInt_9(
        original_data,
        too_small_buffer,
        sizeof(too_small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_unsignedint_9_error_handling");
    return true;
}