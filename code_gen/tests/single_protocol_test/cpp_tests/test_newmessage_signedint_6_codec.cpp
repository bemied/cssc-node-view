// test_newmessage_signedint_6_codec.cpp
// 小端序下，对有符号整数1、2、4、8字节进行有效条件设置测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_signedint_6_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：signedInt_1byte = 2 (should parse 2-byte field)
 */
bool test_newmessage_signedint_6_1byte_equals_2() {
    test_utils::test_begin("newmessage_signedint_6_1byte_equals_2 (Little Endian)");
    
    // 准备测试数据：0x02 (signedInt_1byte) + 0x3412 (signedInt_2byte, little-endian)
    // signedInt_1byte = 2 表示应该解析 signedInt_2byte
    // 小端序：低位在前，高位在后
    std::vector<uint8_t> test_data = {
        0x02, 
        0x12, 0x34,
        0x00, 0x00, 0x00, 0x00, // pad for 4-byte field
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 // pad for 8-byte field
    };
    
    NewMessage_signedInt_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x02);
    ASSERT_EQ(result.signedInt_2byte, 0x3412);  // 小端序：0x34 0x12 = 0x1234
    ASSERT_EQ(result.signedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x02);  // signedInt_1byte
    // signedInt_2byte 在缓冲区中的位置（第2-3字节），小端序
    ASSERT_EQ(buffer[1], 0x12);  // signedInt_2byte low byte
    ASSERT_EQ(buffer[2], 0x34);  // signedInt_2byte high byte
    
    test_utils::test_pass("newmessage_signedint_6_1byte_equals_2");
    return true;
}

/**
 * 测试用例：signedInt_1byte = 4 (should parse 4-byte field)
 */
bool test_newmessage_signedint_6_1byte_equals_4() {
    test_utils::test_begin("newmessage_signedint_6_1byte_equals_4 (Little Endian)");
    
    // 准备测试数据：0x04 + 0x78563412 (little-endian)
    // signedInt_1byte = 4 表示应该解析 signedInt_4byte
    // 小端序：低位在前，高位在后
    std::vector<uint8_t> test_data = {
        0x04, 
        0x00, 0x00,
        0x78, 0x56, 0x34, 0x12,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 // pad for 8-byte field
    };
    
    NewMessage_signedInt_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x04);
    ASSERT_EQ(result.signedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_4byte, 0x12345678);  // 小端序：0x78 0x56 0x34 0x12 = 0x12345678
    ASSERT_EQ(result.signedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x04);  // signedInt_1byte
    // signedInt_4byte 在缓冲区中的位置（第3-6字节），小端序
    ASSERT_EQ(buffer[3], 0x78);  // signedInt_4byte byte 0 (最低位)
    ASSERT_EQ(buffer[4], 0x56);  // signedInt_4byte byte 1
    ASSERT_EQ(buffer[5], 0x34);  // signedInt_4byte byte 2
    ASSERT_EQ(buffer[6], 0x12);  // signedInt_4byte byte 3 (最高位)
    
    test_utils::test_pass("newmessage_signedint_6_1byte_equals_4");
    return true;
}

/**
 * 测试用例：signedInt_1byte = 8 (should parse 8-byte field)
 */
bool test_newmessage_signedint_6_1byte_equals_8() {
    test_utils::test_begin("newmessage_signedint_6_1byte_equals_8 (Little Endian)");
    
    // 准备测试数据：0x08 + 0xEFCDAB8967452301 (little-endian)
    // signedInt_1byte = 8 表示应该解析 signedInt_8byte
    // 小端序：低位在前，高位在后
    std::vector<uint8_t> test_data = {
        0x08,           // signedInt_1byte
        0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00,
        0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01  // signedInt_8byte (小端序)
    };
    
    NewMessage_signedInt_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x08);
    ASSERT_EQ(result.signedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_8byte, 0x0123456789ABCDEF);  // 小端序：0xEF...0x01 = 0x0123456789ABCDEF
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x08);  // signedInt_1byte
    // signedInt_8byte 在缓冲区中的位置（第7-14字节），小端序
    ASSERT_EQ(buffer[7], 0xEF);  // signedInt_8byte byte 0 (最低位)
    ASSERT_EQ(buffer[8], 0xCD);  // signedInt_8byte byte 1
    ASSERT_EQ(buffer[9], 0xAB);  // signedInt_8byte byte 2
    ASSERT_EQ(buffer[10], 0x89); // signedInt_8byte byte 3
    ASSERT_EQ(buffer[11], 0x67); // signedInt_8byte byte 4
    ASSERT_EQ(buffer[12], 0x45); // signedInt_8byte byte 5
    ASSERT_EQ(buffer[13], 0x23); // signedInt_8byte byte 6
    ASSERT_EQ(buffer[14], 0x01); // signedInt_8byte byte 7 (最高位)
    
    test_utils::test_pass("newmessage_signedint_6_1byte_equals_8");
    return true;
}

/**
 * 测试用例：signedInt_1byte = 1 (should only parse 1-byte field)
 */
bool test_newmessage_signedint_6_1byte_other_value() {
    test_utils::test_begin("newmessage_signedint_6_1byte_other_value (Little Endian)");
    
    // 准备测试数据：只有 signedInt_1byte
    // signedInt_1byte = 1 表示不应该解析任何其他字段
    std::vector<uint8_t> test_data = {0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
    
    NewMessage_signedInt_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x01);
    ASSERT_EQ(result.signedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.signedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x01);  // signedInt_1byte

    test_utils::test_pass("newmessage_signedint_6_1byte_other_value");
    return true;
}

/**
 * 测试用例：signedInt_1byte = 0 (zero value, should only parse 1-byte field)
 */
bool test_newmessage_signedint_6_1byte_zero() {
    test_utils::test_begin("newmessage_signedint_6_1byte_zero (Little Endian)");
    
    // 准备测试数据：只有 signedInt_1byte = 0
    std::vector<uint8_t> test_data = {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
    
    NewMessage_signedInt_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x00);
    ASSERT_EQ(result.signedInt_2byte, 0);
    ASSERT_EQ(result.signedInt_4byte, 0);
    ASSERT_EQ(result.signedInt_8byte, 0);
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x00);  // signedInt_1byte

    test_utils::test_pass("newmessage_signedint_6_1byte_zero");
    return true;
}

/**
 * 测试用例：负数值
 */
bool test_newmessage_signedint_6_negative_values() {
    test_utils::test_begin("newmessage_signedint_6_negative_values (Little Endian)");
    
    // 准备测试数据：signedInt_1byte = 2，然后是一个负的 signedInt_2byte
    // -100 的二进制补码表示（小端序16位）：0x9C 0xFF
    std::vector<uint8_t> test_data = {0x02, 0x9C, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    
    NewMessage_signedInt_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_signedInt_6_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.signedInt_1byte, 0x02);
    ASSERT_EQ(result.signedInt_2byte, -100);  // 0x9C 0xFF = -100 (小端序)
    ASSERT_EQ(result.signedInt_4byte, 0);
    ASSERT_EQ(result.signedInt_8byte, 0);
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x02);  // signedInt_1byte
    ASSERT_EQ(buffer[1], 0x9C);  // signedInt_2byte low byte
    ASSERT_EQ(buffer[2], 0xFF);  // signedInt_2byte high byte

    test_utils::test_pass("newmessage_signedint_6_negative_values");
    return true;
}

/**
 * 测试用例：数据不足的情况
 */
bool test_newmessage_signedint_6_insufficient_data() {
    test_utils::test_begin("newmessage_signedint_6_ErrorCode::InsufficientData (Little Endian)");
    
    // 测试数据不足的情况：signedInt_1byte = 2，但只有1个后续字节
    std::vector<uint8_t> test_data = {0x02, 0x34};  // 需要2字节，但只有1字节
    
    NewMessage_signedInt_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化失败
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InsufficientData);
    
    // 测试 signedInt_1byte = 4 但数据不足
    std::vector<uint8_t> test_data2 = {0x04, 0x78, 0x56, 0x34};  // 需要4字节，但只有3字节
    
    ParseResult deserialize_result2 = deserialize_NewMessage_signedInt_6(
        test_data2.data(), test_data2.size(), result, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result2.is_success());
    ASSERT_EQ(deserialize_result2.code, ErrorCode::InsufficientData);
    
    // 测试 signedInt_1byte = 8 但数据不足
    std::vector<uint8_t> test_data3 = {0x08, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23};  // 需要8字节，但只有7字节
    
    ParseResult deserialize_result3 = deserialize_NewMessage_signedInt_6(
        test_data3.data(), test_data3.size(), result, ByteOrder::Little);
    
    ASSERT_FALSE(deserialize_result3.is_success());
    ASSERT_EQ(deserialize_result3.code, ErrorCode::InsufficientData);

    test_utils::test_pass("newmessage_signedint_6_insufficient_data");
    return true;
}

/**
 * @brief 测试 NewMessage_signedInt_6 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_signedint_6_error_handling()
{
    test_utils::test_begin("newmessage_signedint_6_error_handling (Big Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_signedInt_6_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_signedInt_6(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_signedInt_6(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_signedInt_6_Result original_data;
    original_data.signedInt_1byte = 0x08;  // 8, 表示会解析所有字段
    original_data.signedInt_2byte = 0x1234;
    original_data.signedInt_4byte = 0x56789ABC;
    original_data.signedInt_8byte = 0x0123456789ABCDEF;
    
    uint8_t small_buffer[15];
    WriteResult small_buffer_result = serialize_NewMessage_signedInt_6(
        original_data,
        small_buffer,
        0,  // 缓冲区大小为0
        ByteOrder::Big
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_signedInt_6(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t too_small_buffer[10] = {0};  // 需要15字节，但只有10字节
    WriteResult result = serialize_NewMessage_signedInt_6(
        original_data,
        too_small_buffer,
        sizeof(too_small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_signedint_6_error_handling");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_signedInt_6 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";
    
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_signedint_6_1byte_equals_2();
//     all_tests_passed &= test_newmessage_signedint_6_1byte_equals_4();
//     all_tests_passed &= test_newmessage_signedint_6_1byte_equals_8();
//     all_tests_passed &= test_newmessage_signedint_6_1byte_other_value();
//     all_tests_passed &= test_newmessage_signedint_6_1byte_zero();
//     all_tests_passed &= test_newmessage_signedint_6_negative_values();
//     all_tests_passed &= test_newmessage_signedint_6_insufficient_data();
//     all_tests_passed &= test_newmessage_signedint_6_error_handling();
    
//     std::cout << "=================================================\n";
    
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_signedInt_6 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }