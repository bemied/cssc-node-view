// 大端序下，对无符号整数1、2、4、8字节进行有效条件设置测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_unsignedint_5_codec.h"
#include "test_framework.h"

using namespace protocol_parser;


/**
 * 测试用例：unsignedInt_1byte = 2 (should parse 2-byte field)
 */
bool test_newmessage_unsignedint_5_1byte_equals_2() {
    test_utils::test_begin("newmessage_unsignedint_5_1byte_equals_2 (Big Endian)");
    
    // 准备测试数据：0x02 (unsignedInt_1byte) + 0x3412 (unsignedInt_2byte, little-endian)
    std::vector<uint8_t> test_data = {0x02, 0x12, 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    
    NewMessage_unsignedInt_5_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_5(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_5_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x02);
    ASSERT_EQ(result.unsignedInt_2byte, 0x1234);  // 大端序：0x12 0x34 = 0x1234
    ASSERT_EQ(result.unsignedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_5(
        result, buffer, sizeof(buffer), ByteOrder::Big);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x02);  // unsignedInt_1byte
    ASSERT_EQ(buffer[1], 0x12);  // unsignedInt_2byte low byte
    ASSERT_EQ(buffer[2], 0x34);  // unsignedInt_2byte high byte
    
    test_utils::test_pass("newmessage_unsignedint_5_1byte_equals_2");
    return true;
}
/**
 * 测试用例：unsignedInt_1byte = 4 (should parse 4-byte field)
 */
bool test_newmessage_unsignedint_5_1byte_equals_4() {
    test_utils::test_begin("newmessage_unsignedint_5_1byte_equals_4 (Big Endian)");
    
    // 准备测试数据：0x04 + 0x78563412 (little-endian)
    std::vector<uint8_t> test_data = {0x04, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    
    NewMessage_unsignedInt_5_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_5(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_5_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x04);
    ASSERT_EQ(result.unsignedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_4byte, 0x12345678);  // 大端序
    ASSERT_EQ(result.unsignedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_5(
        result, buffer, sizeof(buffer), ByteOrder::Big);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x04);  // unsignedInt_1byte
    // 序列化会把所有字节数据写入缓冲区，即使某些字段未被解析，所有从buffer[3]开始的字节应为unsignedInt_4byte的值
    ASSERT_EQ(buffer[3], 0x12);  // unsignedInt_4byte byte 0
    ASSERT_EQ(buffer[4], 0x34);  // unsignedInt_4byte byte 1
    ASSERT_EQ(buffer[5], 0x56);  // unsignedInt_4byte byte 2
    ASSERT_EQ(buffer[6], 0x78);  // unsignedInt_4byte byte 3
    
    test_utils::test_pass("newmessage_unsignedint_5_1byte_equals_4");
    return true;
}
/**
 * 测试用例：unsignedInt_1byte = 8 (should parse 8-byte field)
 */
bool test_newmessage_unsignedint_5_1byte_equals_8() {
    test_utils::test_begin("newmessage_unsignedint_5_1byte_equals_8 (Big Endian)");
    
    // 准备测试数据：0x08 + 0xEFCDAB8967452301 (little-endian)
    std::vector<uint8_t> test_data = {
        0x08,           // unsignedInt_1byte
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // unsignedInt_2byte、unsignedInt_4byte
        0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF  // unsignedInt_8byte
    };
    
    NewMessage_unsignedInt_5_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_5(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_5_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x08);
    ASSERT_EQ(result.unsignedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_8byte, 0x0123456789ABCDEF);  // 大端序
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_5(
        result, buffer, sizeof(buffer), ByteOrder::Big);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x08);  // unsignedInt_1byte
    // 序列化会把所有字节数据写入缓冲区，即使某些字段未被解析，所有从buffer[7]开始的字节应为unsignedInt_8byte的值
    ASSERT_EQ(buffer[7], 0x01);  // unsignedInt_8byte byte 0
    ASSERT_EQ(buffer[8], 0x23);  // unsignedInt_8byte byte 1
    ASSERT_EQ(buffer[9], 0x45);  // unsignedInt_8byte byte 2
    ASSERT_EQ(buffer[10], 0x67);  // unsignedInt_8byte byte 3
    ASSERT_EQ(buffer[11], 0x89);  // unsignedInt_8byte byte 4
    ASSERT_EQ(buffer[12], 0xAB);  // unsignedInt_8byte byte 5
    ASSERT_EQ(buffer[13], 0xCD);  // unsignedInt_8byte byte 6
    ASSERT_EQ(buffer[14], 0xEF);  // unsignedInt_8byte byte 7
    
    test_utils::test_pass("newmessage_unsignedint_5_1byte_equals_8");
    return true;
}
/**
 * 测试用例：unsignedInt_1byte = 1 (should only parse 1-byte field)
 */
bool test_newmessage_unsignedint_5_1byte_other_value() {
    test_utils::test_begin("newmessage_unsignedint_5_1byte_other_value (Big Endian)");
    
    // 准备测试数据：只有 unsignedInt_1byte
    std::vector<uint8_t> test_data = {0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
    
    NewMessage_unsignedInt_5_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_5(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_unsignedInt_5_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.unsignedInt_2byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_4byte, 0);  // 不应该解析
    ASSERT_EQ(result.unsignedInt_8byte, 0);  // 不应该解析
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_5(
        result, buffer, sizeof(buffer), ByteOrder::Big);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 15);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x01);  // unsignedInt_1byte

    test_utils::test_pass("newmessage_unsignedint_5_1byte_other_value");
    return true;
}
/**
 * @brief 测试 NewMessage_unsignedInt_5 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_unsignedint_5_error_handling()
{
    test_utils::test_begin("newmessage_unsignedint_5_error_handling (Big Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_unsignedInt_5_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_unsignedInt_5(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_unsignedInt_5(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时长度为0的情况
    NewMessage_unsignedInt_5_Result original_data;
    original_data.unsignedInt_1byte = 0x08;  // 8, 解析所有字段
    original_data.unsignedInt_2byte = 0x1234;
    original_data.unsignedInt_4byte = 0x56789ABC;
    original_data.unsignedInt_8byte = 0xDEF0123456789ABCULL;
    uint8_t small_buffer[15];
    WriteResult small_buffer_result = serialize_NewMessage_unsignedInt_5(
        original_data,
        small_buffer,
        0,  // 缓冲区太小
        ByteOrder::Big
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_unsignedInt_5(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    test_utils::test_pass("newmessage_unsignedint_5_error_handling");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_unsignedInt_5 parser tests (Big Endian)...\n";
//     std::cout << "=================================================\n";
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_unsignedint_5_1byte_equals_2();
//     all_tests_passed &= test_newmessage_unsignedint_5_1byte_equals_4();
//     all_tests_passed &= test_newmessage_unsignedint_5_1byte_equals_8();
//     all_tests_passed &= test_newmessage_unsignedint_5_1byte_other_value();
//     all_tests_passed &= test_newmessage_unsignedint_5_error_handling();
//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_unsignedInt_5 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }