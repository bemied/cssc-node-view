// 大端序下，1字节结构体对齐、对无符号整数1、2、4、8字节进行取值范围测试
// 测试结构体是否按照1字节对齐。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_unsignedint_7_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_unsignedInt_7 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_unsignedint_7_normal_values()
{
    test_utils::test_begin("newmessage_unsignedint_7_normal_values (Big Endian)");

    // 1. 准备测试数据 (大端序)
    uint8_t test_data[] = {
        0xAA,                           // unsignedInt_1byte
        0xBB, 0xCC,                     // unsignedInt_2bytes (大端: 0xBBCC)
        0xDD, 0xEE, 0xFF, 0x11,         // unsignedInt_4bytes (大端: 0xDDEEFF11)
        0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99  // unsignedInt_8bytes (大端)
    };
    
    // 2. 执行反序列化
    NewMessage_unsignedInt_7_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_unsignedInt_7(
        test_data, sizeof(test_data), result, ByteOrder::Big);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.unsignedInt_1byte, 0xAA);
    ASSERT_EQ(result.unsignedInt_2byte, 0xBBCC);
    ASSERT_EQ(result.unsignedInt_4byte, 0xDDEEFF11);
    ASSERT_EQ(result.unsignedInt_8byte, 0x2233445566778899ULL);
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_unsignedInt_7(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));

    test_utils::test_pass("newmessage_unsignedint_7_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_unsignedInt_7 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_unsignedint_7_error_handling()
{
    test_utils::test_begin("newmessage_unsignedint_7_error_handling (Big Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_unsignedInt_7_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_unsignedInt_7(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_unsignedInt_7(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试序列化时长度为0的情况
    NewMessage_unsignedInt_7_Result original_data;
    original_data.unsignedInt_1byte = 0x01;
    original_data.unsignedInt_2byte = 0x0203;
    original_data.unsignedInt_4byte = 0x04050607;
    original_data.unsignedInt_8byte = 0x08090A0B0C0D0E0F;

    uint8_t small_buffer[15];

    WriteResult small_buffer_result = serialize_NewMessage_unsignedInt_7(
        original_data,
        small_buffer,
        0,  // 缓冲区大小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_unsignedInt_7(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    test_utils::test_pass("newmessage_unsignedint_7_error_handling");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_unsignedInt_7 parser tests (Big Endian)...\n";
//     std::cout << "=================================================\n";
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_unsignedint_7_normal_values();
//     all_tests_passed &= test_newmessage_unsignedint_7_error_handling();
//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_unsignedInt_7 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }