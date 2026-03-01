// test_newmessage_signedint_8_codec.cpp
// 小端序下，对有符号整数1、2、4、8字节进行有效条件设置和取值范围测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_signedint_8_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：signedInt_1byte = 2 (应该解析2字节字段) - 在范围内 (小端序)
 */
bool test_newmessage_signedint_8_1byte_equals_2_in_range() {
    test_utils::test_begin("newmessage_signedint_8_1byte_equals_2_in_range (Little Endian)");
    
    // signedInt_1byte范围：[0,50] 和 [60,80]
    // 我们使用2（在第一个范围）
    // signedInt_2byte范围：[10,30] 和 [50,100]（当signedInt_1byte==2时解析）
    // 我们使用20（在第一个范围）
    
    // 小端序：低字节在前 0x02=2, 0x14=20, 0x00高字节
    std::vector<uint8_t> test_data = {
        0x02, 
        0x14, 0x00,
        0x00, 0x00, 0x00, 0x00, // pad for 4-byte field
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 // pad for 8-byte field
    };
    NewMessage_signedInt_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x02);  // 2
    ASSERT_EQ(result.signedInt_2byte, 0x0014);  // 20
    ASSERT_EQ(result.signedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x02);  // signedInt_1byte
    ASSERT_EQ(buffer[1], 0x14);  // signedInt_2byte低字节
    ASSERT_EQ(buffer[2], 0x00);  // signedInt_2byte高字节
    
    test_utils::test_pass("newmessage_signedint_8_1byte_equals_2_in_range");
    return true;
}

/**
 * 测试用例：signedInt_1byte = 4 (应该解析4字节字段) - 在范围内 (小端序)
 */
bool test_newmessage_signedint_8_1byte_equals_4_in_range() {
    test_utils::test_begin("newmessage_signedint_8_1byte_equals_4_in_range (Little Endian)");
    
    // signedInt_1byte范围：[0,50] 和 [60,80]
    // 我们使用4（在第一个范围）
    // signedInt_4byte范围：[100,200] 和 [400,600]（当signedInt_1byte==4时解析）
    // 我们使用150（在第一个范围）
    
    // 150 = 0x00000096，小端序：0x96, 0x00, 0x00, 0x00
    std::vector<uint8_t> test_data = {
        0x04, 
        0x00, 0x00, 
        0x96, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    NewMessage_signedInt_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x04);  // 4
    ASSERT_EQ(result.signedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_4byte, 0x00000096);  // 150
    ASSERT_EQ(result.signedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x04);  // signedInt_1byte
    // signedInt_4byte 在小端序缓冲区中的位置（第3-6字节）
    ASSERT_EQ(buffer[3], 0x96);  // signedInt_4byte 最低字节
    ASSERT_EQ(buffer[4], 0x00);  // signedInt_4byte 次低字节
    ASSERT_EQ(buffer[5], 0x00);  // signedInt_4byte 次高字节
    ASSERT_EQ(buffer[6], 0x00);  // signedInt_4byte 最高字节
    
    test_utils::test_pass("newmessage_signedint_8_1byte_equals_4_in_range");
    return true;
}

/**
 * 测试用例：signedInt_1byte = 8 (应该解析8字节字段) - 在范围内 (小端序)
 */
bool test_newmessage_signedint_8_1byte_equals_8_in_range() {
    test_utils::test_begin("newmessage_signedint_8_1byte_equals_8_in_range (Little Endian)");
    
    // signedInt_1byte范围：[0,50] 和 [60,80]
    // 我们使用8（在第一个范围）
    // signedInt_8byte范围：[100,200] 和 [400,600]（当signedInt_1byte==8时解析）
    // 我们使用150（在第一个范围）
    
    // 150 = 0x0000000000000096，小端序：0x96, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    std::vector<uint8_t> test_data = {
        0x08,           // signedInt_1byte = 8
        0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00,
        0x96, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // signedInt_8byte = 150 (小端序)
    };
    
    NewMessage_signedInt_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x08);  // 8
    ASSERT_EQ(result.signedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_8byte, 0x0000000000000096LL);  // 150
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x08);  // signedInt_1byte
    // signedInt_8byte 在小端序缓冲区中的位置（第7-14字节）
    ASSERT_EQ(buffer[7], 0x96);  // signedInt_8byte 最低字节
    ASSERT_EQ(buffer[8], 0x00);  // signedInt_8byte 次低字节
    ASSERT_EQ(buffer[9], 0x00);  // signedInt_8byte 字节2
    ASSERT_EQ(buffer[10], 0x00); // signedInt_8byte 字节3
    ASSERT_EQ(buffer[11], 0x00); // signedInt_8byte 字节4
    ASSERT_EQ(buffer[12], 0x00); // signedInt_8byte 字节5
    ASSERT_EQ(buffer[13], 0x00); // signedInt_8byte 字节6
    ASSERT_EQ(buffer[14], 0x00); // signedInt_8byte 最高字节
    
    test_utils::test_pass("newmessage_signedint_8_1byte_equals_8_in_range");
    return true;
}

/**
 * 测试用例：signedInt_1byte = 在范围内但不是2、4、8 (应该只解析1字节字段) (小端序)
 */
bool test_newmessage_signedint_8_1byte_in_range_other_value() {
    test_utils::test_begin("newmessage_signedint_8_1byte_in_range_other_value (Little Endian)");
    
    // 测试 signedInt_1byte = 20 (在第一个范围 [0,50] 内，但不是2、4、8)
    std::vector<uint8_t> test_data = {
        0x14,  // 0x14 = 20
        0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };
    
    NewMessage_signedInt_8_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_8(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_8_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x14);  // 20
    ASSERT_EQ(result.signedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_8(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x14);  // signedInt_1byte

    test_utils::test_pass("newmessage_signedint_8_1byte_in_range_other_value");
    return true;
}

/**
 * 测试用例：测试超出范围的值 (小端序)
 */
bool test_newmessage_signedint_8_out_of_range_values() {
    test_utils::test_begin("newmessage_signedint_8_out_of_range_values (Little Endian)");
    
    // 1. signedInt_1byte 超出范围
    // signedInt_1byte范围：[0,50] 和 [60,80]
    // 测试 55 (在两个范围之间)
    std::vector<uint8_t> test_data1 = {
        0x37,  // 0x37 = 55
        0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };
    
    NewMessage_signedInt_8_Result result1;
    ParseResult deserialize_result1 = deserialize_NewMessage_signedInt_8(
        test_data1.data(), test_data1.size(), result1, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result1.is_success());
    ASSERT_EQ(deserialize_result1.code, ErrorCode::RangeViolation);
    
    // 测试 90 (高于第二个范围)
    std::vector<uint8_t> test_data2 = {
        0x5A,  // 0x5A = 90
        0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };
    
    NewMessage_signedInt_8_Result result2;
    ParseResult deserialize_result2 = deserialize_NewMessage_signedInt_8(
        test_data2.data(), test_data2.size(), result2, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result2.is_success());
    ASSERT_EQ(deserialize_result2.code, ErrorCode::RangeViolation);
    
    // 测试 -1 (低于第一个范围，有符号负数)
    // 注意：int8_t 的 -1 表示为 0xFF
    std::vector<uint8_t> test_data3 = {
        0xFF,  // 0xFF = -1
        0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };
    
    NewMessage_signedInt_8_Result result3;
    ParseResult deserialize_result3 = deserialize_NewMessage_signedInt_8(
        test_data3.data(), test_data3.size(), result3, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result3.is_success());
    ASSERT_EQ(deserialize_result3.code, ErrorCode::RangeViolation);
    
    // 2. signedInt_2byte 超出范围 (当signedInt_1byte==2时)
    // signedInt_2byte范围：[10,30] 和 [50,100]
    // 测试 5 (低于第一个范围) - 小端序
    std::vector<uint8_t> test_data4 = {
        0x02,  // 0x02=2
        0x05, 0x00,
        0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };
    NewMessage_signedInt_8_Result result4;
    ParseResult deserialize_result4 = deserialize_NewMessage_signedInt_8(
        test_data4.data(), test_data4.size(), result4, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result4.is_success());
    ASSERT_EQ(deserialize_result4.code, ErrorCode::RangeViolation);
    
    // 测试 40 (在两个范围之间) - 小端序
    std::vector<uint8_t> test_data5 = {
        0x02,  // 0x02=2, 0x0028=40
        0x28, 0x00,
        0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };
    NewMessage_signedInt_8_Result result5;
    ParseResult deserialize_result5 = deserialize_NewMessage_signedInt_8(
        test_data5.data(), test_data5.size(), result5, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result5.is_success());
    ASSERT_EQ(deserialize_result5.code, ErrorCode::RangeViolation);
    
    // 测试 110 (高于第二个范围) - 小端序
    std::vector<uint8_t> test_data6 = {
        0x02,  // 0x02=2, 0x006E=110
        0x6E, 0x00,
        0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };
    NewMessage_signedInt_8_Result result6;
    ParseResult deserialize_result6 = deserialize_NewMessage_signedInt_8(
        test_data6.data(), test_data6.size(), result6, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result6.is_success());
    ASSERT_EQ(deserialize_result6.code, ErrorCode::RangeViolation);
    
    // 3. signedInt_4byte 超出范围 (当signedInt_1byte==4时)
    // signedInt_4byte范围：[100,200] 和 [400,600]
    // 测试 50 (低于第一个范围) - 小端序
    std::vector<uint8_t> test_data7 = {
        0x04,  // 0x04=4, 0x00000032=50
        0x00, 0x00,
        0x32, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };    
    NewMessage_signedInt_8_Result result7;
    ParseResult deserialize_result7 = deserialize_NewMessage_signedInt_8(
        test_data7.data(), test_data7.size(), result7, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result7.is_success());
    ASSERT_EQ(deserialize_result7.code, ErrorCode::RangeViolation);
    
    // 测试 300 (在两个范围之间) - 小端序
    std::vector<uint8_t> test_data8 = {
        0x04,  // 0x04=4, 0x0000012C=300
        0x00, 0x00,
        0x2C, 0x01, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 
    };    
    NewMessage_signedInt_8_Result result8;
    ParseResult deserialize_result8 = deserialize_NewMessage_signedInt_8(
        test_data8.data(), test_data8.size(), result8, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result8.is_success());
    ASSERT_EQ(deserialize_result8.code, ErrorCode::RangeViolation);
    
    // 4. signedInt_8byte 超出范围 (当signedInt_1byte==8时)
    // signedInt_8byte范围：[100,200] 和 [400,600]
    // 测试 50 (低于第一个范围) - 小端序
    std::vector<uint8_t> test_data9 = {
        0x08,  // 8
        0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // 50 (小端序)
    };
    
    NewMessage_signedInt_8_Result result9;
    ParseResult deserialize_result9 = deserialize_NewMessage_signedInt_8(
        test_data9.data(), test_data9.size(), result9, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result9.is_success());
    ASSERT_EQ(deserialize_result9.code, ErrorCode::RangeViolation);
    
    // 测试 300 (在两个范围之间) - 小端序
    std::vector<uint8_t> test_data10 = {
        0x08,  // 8
        0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x2C, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // 300 (小端序)
    };
    
    NewMessage_signedInt_8_Result result10;
    ParseResult deserialize_result10 = deserialize_NewMessage_signedInt_8(
        test_data10.data(), test_data10.size(), result10, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result10.is_success());
    ASSERT_EQ(deserialize_result10.code, ErrorCode::RangeViolation);
    
    test_utils::test_pass("newmessage_signedint_8_out_of_range_values");
    return true;
}

/**
 * @brief 测试 NewMessage_signedInt_8 的错误处理 (小端序)
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_signedint_8_error_handling()
{
    test_utils::test_begin("newmessage_signedint_8_error_handling (Big Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_signedInt_8_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_signedInt_8(
        short_buffer,
        0,
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_signedInt_8(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试数据不足的情况
    // signedInt_1byte = 2，但只有1个后续字节
    std::vector<uint8_t> test_data = {0x02, 0x00};  // 需要2字节，但只有1字节
    
    ParseResult insufficient_result = deserialize_NewMessage_signedInt_8(
        test_data.data(), test_data.size(), result_data, ByteOrder::Big);
    
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
    
    // signedInt_1byte = 4，但只有3个后续字节
    std::vector<uint8_t> test_data2 = {0x04, 0x00, 0x00, 0x00};  // 需要4字节，但只有3字节
    
    ParseResult insufficient_result2 = deserialize_NewMessage_signedInt_8(
        test_data2.data(), test_data2.size(), result_data, ByteOrder::Big);
    
    ASSERT_FALSE(insufficient_result2.is_success());
    ASSERT_EQ(insufficient_result2.code, ErrorCode::InsufficientData);
    
    // signedInt_1byte = 8，但只有7个后续字节
    std::vector<uint8_t> test_data3 = {
        0x08,           // 8
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // 需要8字节，但只有7字节
    };
    
    ParseResult insufficient_result3 = deserialize_NewMessage_signedInt_8(
        test_data3.data(), test_data3.size(), result_data, ByteOrder::Big);
    
    ASSERT_FALSE(insufficient_result3.is_success());
    ASSERT_EQ(insufficient_result3.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_signedInt_8_Result original_data;
    original_data.signedInt_1byte = 0x0A;  // 10, 在范围内
    original_data.signedInt_2byte = 0x0064;  // 100, 在范围内
    original_data.signedInt_4byte = 0x00000190;  // 400, 在范围内
    original_data.signedInt_8byte = 0x0000000000000190LL;  // 400, 在范围内
    
    uint8_t small_buffer[15];
    WriteResult small_buffer_result = serialize_NewMessage_signedInt_8(
        original_data,
        small_buffer,
        0,
        ByteOrder::Big
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_signedInt_8(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t too_small_buffer[10] = {0};  // 需要15字节，但只有10字节
    WriteResult result = serialize_NewMessage_signedInt_8(
        original_data,
        too_small_buffer,
        sizeof(too_small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_signedint_8_error_handling");
    return true;
}