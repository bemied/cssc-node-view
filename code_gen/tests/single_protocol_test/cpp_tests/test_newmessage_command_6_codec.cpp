// 小端序下，对1字节、2字节命令字字段进行有效性条件设置测试。
// 这里使用非命令字字段（例如：无符号整数）作为有效性条件。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include "newmessage_command_6_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_1byte = 1, command_1byte_command = 1 (should parse unsignedInt_1_2byte)
 */
bool test_newmessage_command_6_case1() {
    test_utils::test_begin("newmessage_command_6_case1 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // unsignedInt_1byte = 0x01 (条件成立，command_1byte有效)
    // command_1byte_command = 0x01 (分支1)
    // unsignedInt_1_2byte = 0x1234（小端序：0x34 0x12）
    // command_2byte_command = 0x0064 (100)（小端序：0x64 0x00）
    // unsignedInt_2_2byte = 0x5678（小端序：0x78 0x56）
    std::vector<uint8_t> test_data = {
        0x01,           // unsignedInt_1byte
        0x01,           // command_1byte_command
        0x34, 0x12,     // unsignedInt_1_2byte (2字节，小端序：0x1234)
        0x64, 0x00,     // command_2byte_command (2字节，小端序，100)
        0x78, 0x56      // unsignedInt_2_2byte (2字节，小端序：0x5678)
    };
    
    NewMessage_command_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_command_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.command_1byte_command, 0x01);
    ASSERT_TRUE(result.command_1byte_valid);  // 条件成立，应为true
    ASSERT_EQ(result.unsignedInt_1_2byte, 0x1234);
    ASSERT_EQ(result.string_1_4byte, "");  // 分支1，字符串应为空
    
    ASSERT_EQ(result.command_2byte_command, 100);
    ASSERT_FALSE(result.command_2byte_valid);  // 条件不成立，应为false
    ASSERT_EQ(result.unsignedInt_2_2byte, 0x5678);
    ASSERT_EQ(result.string_2_4byte, "");  // 分支100，字符串应为空
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_command_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), test_data.size());
    
    test_utils::test_pass("newmessage_command_6_case1");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 1, command_1byte_command = 2 (should parse string_1_4byte)
 */
bool test_newmessage_command_6_case2() {
    test_utils::test_begin("newmessage_command_6_case2 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // unsignedInt_1byte = 0x01 (条件成立，command_1byte有效)
    // command_1byte_command = 0x02 (分支2)
    // string_1_4byte = "ABCD"
    // command_2byte_command = 0x00C8 (200)（小端序：0xC8 0x00）
    // string_2_4byte = "EFGH"
    std::vector<uint8_t> test_data = {
        0x01,                    // unsignedInt_1byte
        0x02,                    // command_1byte_command
        'A', 'B', 'C', 'D',      // string_1_4byte (4字节字符串，无字节序问题)
        0xC8, 0x00,              // command_2byte_command (2字节，小端序，200)
        'E', 'F', 'G', 'H'       // string_2_4byte (4字节字符串，无字节序问题)
    };
    
    NewMessage_command_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_command_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.command_1byte_command, 0x02);
    ASSERT_TRUE(result.command_1byte_valid);  // 条件成立，应为true
    ASSERT_EQ(result.unsignedInt_1_2byte, 0);  // 分支2，整数应为0
    ASSERT_EQ(result.string_1_4byte, "ABCD");
    
    ASSERT_EQ(result.command_2byte_command, 200);
    ASSERT_FALSE(result.command_2byte_valid);  // 条件不成立，应为false
    ASSERT_EQ(result.unsignedInt_2_2byte, 0);  // 分支200，整数应为0
    ASSERT_EQ(result.string_2_4byte, "EFGH");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_command_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), test_data.size());
    
    test_utils::test_pass("newmessage_command_6_case2");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 2, command_2byte_command = 100 (should parse unsignedInt_2_2byte)
 */
bool test_newmessage_command_6_case3() {
    test_utils::test_begin("newmessage_command_6_case3 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // unsignedInt_1byte = 0x02 (条件成立，command_2byte有效)
    // command_1byte_command = 0x01
    // unsignedInt_1_2byte = 0x1234（小端序：0x34 0x12）
    // command_2byte_command = 0x0064 (100)（小端序：0x64 0x00）
    // unsignedInt_2_2byte = 0x5678（小端序：0x78 0x56）
    std::vector<uint8_t> test_data = {
        0x02,           // unsignedInt_1byte
        0x01,           // command_1byte_command
        0x34, 0x12,     // unsignedInt_1_2byte (2字节，小端序：0x1234)
        0x64, 0x00,     // command_2byte_command (2字节，小端序，100)
        0x78, 0x56      // unsignedInt_2_2byte (2字节，小端序：0x5678)
    };
    
    NewMessage_command_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_command_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x02);
    ASSERT_EQ(result.command_1byte_command, 0x01);
    ASSERT_FALSE(result.command_1byte_valid);  // 条件不成立，应为false
    ASSERT_EQ(result.unsignedInt_1_2byte, 0x1234);
    ASSERT_EQ(result.string_1_4byte, "");  // 分支1，字符串应为空
    
    ASSERT_EQ(result.command_2byte_command, 100);
    ASSERT_TRUE(result.command_2byte_valid);  // 条件成立，应为true
    ASSERT_EQ(result.unsignedInt_2_2byte, 0x5678);
    ASSERT_EQ(result.string_2_4byte, "");  // 分支100，字符串应为空
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_command_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), test_data.size());
    
    test_utils::test_pass("newmessage_command_6_case3");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 2, command_2byte_command = 200 (should parse string_2_4byte)
 */
bool test_newmessage_command_6_case4() {
    test_utils::test_begin("newmessage_command_6_case4 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // unsignedInt_1byte = 0x02 (条件成立，command_2byte有效)
    // command_1byte_command = 0x02
    // string_1_4byte = "ABCD"
    // command_2byte_command = 0x00C8 (200)（小端序：0xC8 0x00）
    // string_2_4byte = "EFGH"
    std::vector<uint8_t> test_data = {
        0x02,                    // unsignedInt_1byte
        0x02,                    // command_1byte_command
        'A', 'B', 'C', 'D',      // string_1_4byte (4字节字符串)
        0xC8, 0x00,              // command_2byte_command (2字节，小端序，200)
        'E', 'F', 'G', 'H'       // string_2_4byte (4字节字符串)
    };
    
    NewMessage_command_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_command_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x02);
    ASSERT_EQ(result.command_1byte_command, 0x02);
    ASSERT_FALSE(result.command_1byte_valid);  // 条件不成立，应为false
    ASSERT_EQ(result.unsignedInt_1_2byte, 0);  // 分支2，整数应为0
    ASSERT_EQ(result.string_1_4byte, "ABCD");
    
    ASSERT_EQ(result.command_2byte_command, 200);
    ASSERT_TRUE(result.command_2byte_valid);  // 条件成立，应为true
    ASSERT_EQ(result.unsignedInt_2_2byte, 0);  // 分支200，整数应为0
    ASSERT_EQ(result.string_2_4byte, "EFGH");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_command_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), test_data.size());
    
    test_utils::test_pass("newmessage_command_6_case4");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 0 (条件不成立，两个命令字段都无效)
 */
bool test_newmessage_command_6_case5() {
    test_utils::test_begin("newmessage_command_6_case5 (Little Endian)");
    
    // 准备测试数据（小端序）：
    // unsignedInt_1byte = 0x00 (条件不成立)
    // command_1byte_command = 0x01
    // unsignedInt_1_2byte = 0x1234（小端序：0x34 0x12）
    // command_2byte_command = 0x0064 (100)（小端序：0x64 0x00）
    // unsignedInt_2_2byte = 0x5678（小端序：0x78 0x56）
    std::vector<uint8_t> test_data = {
        0x00,           // unsignedInt_1byte
        0x01,           // command_1byte_command
        0x34, 0x12,     // unsignedInt_1_2byte (2字节，小端序：0x1234)
        0x64, 0x00,     // command_2byte_command (2字节，小端序，100)
        0x78, 0x56      // unsignedInt_2_2byte (2字节，小端序：0x5678)
    };
    
    NewMessage_command_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_command_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x00);
    ASSERT_EQ(result.command_1byte_command, 0x01);
    ASSERT_FALSE(result.command_1byte_valid);  // 条件不成立，应为false
    ASSERT_EQ(result.unsignedInt_1_2byte, 0x1234);
    ASSERT_EQ(result.string_1_4byte, "");  // 分支1，字符串应为空
    
    ASSERT_EQ(result.command_2byte_command, 100);
    ASSERT_FALSE(result.command_2byte_valid);  // 条件不成立，应为false
    ASSERT_EQ(result.unsignedInt_2_2byte, 0x5678);
    ASSERT_EQ(result.string_2_4byte, "");  // 分支100，字符串应为空
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_command_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(buffer, test_data.data(), test_data.size());
    
    test_utils::test_pass("newmessage_command_6_case5");
    return true;
}

/**
 * 测试用例：无效命令字处理
 */
bool test_newmessage_command_6_case6() {
    test_utils::test_begin("newmessage_command_6_case6 - Invalid command (Little Endian)");
    
    // 准备测试数据：包含无效的命令字
    // unsignedInt_1byte = 0x01
    // command_1byte_command = 0x03 (无效命令)
    std::vector<uint8_t> test_data = {
        0x01,           // unsignedInt_1byte
        0x03,           // command_1byte_command (无效命令)
        0x34, 0x12,     // 即使命令无效，数据仍然存在（小端序）
        0x64, 0x00,     // command_2byte_command（小端序，100）
        0x78, 0x56      // unsignedInt_2_2byte（小端序，0x5678）
    };
    
    NewMessage_command_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_command_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果应为错误
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
    
    test_utils::test_pass("newmessage_command_6_case6");
    return true;
}

/**
 * 测试错误处理：缓冲区不足、空指针等
 */
bool test_newmessage_command_6_error_handling() {
    test_utils::test_begin("newmessage_command_6_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_command_6_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_command_6(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_command_6(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时长度为0的情况
    NewMessage_command_6_Result original_data;
    original_data.unsignedInt_1byte = 0x01;
    original_data.command_1byte_command = 0x01;
    original_data.unsignedInt_1_2byte = 0x1234;
    original_data.command_2byte_command = 100;
    original_data.unsignedInt_2_2byte = 0x5678;
    
    uint8_t small_buffer[20];
    WriteResult small_buffer_result = serialize_NewMessage_command_6(
        original_data,
        small_buffer,
        0,  // 缓冲区太小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_command_6(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    test_utils::test_pass("newmessage_command_6_error_handling");
    return true;
}

/**
 * 测试序列化大小计算
 */
bool test_newmessage_command_6_size_calculation() {
    test_utils::test_begin("newmessage_command_6_size_calculation");

    // 测试用例1：command_1byte_command = 1, command_2byte_command = 100
    {
        NewMessage_command_6_Result result;
        result.unsignedInt_1byte = 0x01;
        result.command_1byte_command = 0x01;
        result.unsignedInt_1_2byte = 0x1234;
        result.command_2byte_command = 100;
        result.unsignedInt_2_2byte = 0x5678;
        
        size_t expected_size = 1 + 1 + 2 + 2 + 2; // 1+1+2+2+2 = 8字节
        size_t actual_size = get_NewMessage_command_6_serialized_size(result);
        ASSERT_EQ(actual_size, expected_size);
    }

    // 测试用例2：command_1byte_command = 2, command_2byte_command = 200
    {
        NewMessage_command_6_Result result;
        result.unsignedInt_1byte = 0x02;
        result.command_1byte_command = 0x02;
        result.string_1_4byte = "ABCD";
        result.command_2byte_command = 200;
        result.string_2_4byte = "EFGH";
        
        size_t expected_size = 1 + 1 + 4 + 2 + 4; // 1+1+4+2+4 = 12字节
        size_t actual_size = get_NewMessage_command_6_serialized_size(result);
        ASSERT_EQ(actual_size, expected_size);
    }

    test_utils::test_pass("newmessage_command_6_size_calculation");
    return true;
}

// int main() {
//     std::cout << "Running NewMessage_command_6 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";
    
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_command_6_case1();
//     all_tests_passed &= test_newmessage_command_6_case2();
//     all_tests_passed &= test_newmessage_command_6_case3();
//     all_tests_passed &= test_newmessage_command_6_case4();
//     all_tests_passed &= test_newmessage_command_6_case5();
//     all_tests_passed &= test_newmessage_command_6_case6();
//     all_tests_passed &= test_newmessage_command_6_error_handling();
//     all_tests_passed &= test_newmessage_command_6_size_calculation();
    
//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_command_6 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }