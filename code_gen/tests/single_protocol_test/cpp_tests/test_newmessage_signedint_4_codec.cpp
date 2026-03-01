// test_newmessage_signedint_4_codec.cpp
// 小端序下，对有符号整数1、2、4、8字节进行取值范围测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_signedint_4_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_signedInt_4 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常（小端序）
 */
bool test_newmessage_signedint_4_normal_values()
{
    test_utils::test_begin("newmessage_signedint_4_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 根据范围验证规则:
    // signedInt_1byte: [-10,100] 和 [110,120]
    // signedInt_2byte: [-100,200] 和 [300,400]
    // signedInt_4byte: [-200,300] 和 [400,500]
    // signedInt_8byte: [-100,500] 和 [600,800]
    
    // 小端序数据：低位在前，高位在后
    uint8_t test_data[] = {
        0x32,                           // signedInt_1byte (50, in range: [-10, 100])
        0x64, 0x00,                     // signedInt_2byte (100, 小端序: 0x64 0x00)
        0xC8, 0x00, 0x00, 0x00,         // signedInt_4byte (200, 小端序: 0xC8 0x00 0x00 0x00)
        0x90, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // signedInt_8byte (400, 小端序)
    };
    
    // 2. 执行反序列化（小端序）
    NewMessage_signedInt_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_signedInt_4(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.signedInt_1byte, 0x32);      // 50
    ASSERT_EQ(result.signedInt_2byte, 0x0064);    // 100
    ASSERT_EQ(result.signedInt_4byte, 0x000000C8); // 200
    ASSERT_EQ(result.signedInt_8byte, 0x0000000000000190LL); // 400
    
    // 测试第二个范围的值
    uint8_t test_data_range2[] = {
        0x73,                           // signedInt_1byte (115, in second range: [110, 120])
        0x5E, 0x01,                     // signedInt_2byte (350, 小端序: 0x5E 0x01)
        0xC2, 0x01, 0x00, 0x00,         // signedInt_4byte (450, 小端序: 0xC2 0x01 0x00 0x00)
        0x8A, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // signedInt_8byte (650, 小端序)
    };
    
    NewMessage_signedInt_4_Result result_range2;
    ParseResult deserialize_result_range2 = deserialize_NewMessage_signedInt_4(
        test_data_range2, sizeof(test_data_range2), result_range2, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result_range2.is_success());
    ASSERT_EQ(result_range2.signedInt_1byte, 0x73);      // 115
    ASSERT_EQ(result_range2.signedInt_2byte, 0x015E);    // 350
    ASSERT_EQ(result_range2.signedInt_4byte, 0x000001C2); // 450
    ASSERT_EQ(result_range2.signedInt_8byte, 0x000000000000028ALL); // 650
    
    // 测试负数值（小端序）
    uint8_t test_data_negative[] = {
        0xF6,                           // signedInt_1byte (-10, in first range: [-10, 100])
        0x9C, 0xFF,                     // signedInt_2byte (-100, 小端序: 0x9C 0xFF)
        0x38, 0xFF, 0xFF, 0xFF,         // signedInt_4byte (-200, 小端序: 0x38 0xFF 0xFF 0xFF)
        0x9C, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF  // signedInt_8byte (-100, 小端序)
    };
    
    NewMessage_signedInt_4_Result result_negative;
    ParseResult deserialize_result_negative = deserialize_NewMessage_signedInt_4(
        test_data_negative, sizeof(test_data_negative), result_negative, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result_negative.is_success());
    ASSERT_EQ(result_negative.signedInt_1byte, -10);
    ASSERT_EQ(result_negative.signedInt_2byte, -100);
    ASSERT_EQ(result_negative.signedInt_4byte, -200);
    ASSERT_EQ(result_negative.signedInt_8byte, -100);
    
    // 4. 执行序列化 (测试第一个数据)
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_signedInt_4(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    // 测试第二个范围数据的序列化
    uint8_t output_buffer_range2[sizeof(test_data_range2)] = {0};
    WriteResult serialize_result_range2 = serialize_NewMessage_signedInt_4(
        result_range2, output_buffer_range2, sizeof(output_buffer_range2), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result_range2.is_success());
    ASSERT_MEM_EQ(test_data_range2, output_buffer_range2, sizeof(test_data_range2));
    
    // 测试负数数据的序列化
    uint8_t output_buffer_negative[sizeof(test_data_negative)] = {0};
    WriteResult serialize_result_negative = serialize_NewMessage_signedInt_4(
        result_negative, output_buffer_negative, sizeof(output_buffer_negative), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result_negative.is_success());
    ASSERT_MEM_EQ(test_data_negative, output_buffer_negative, sizeof(test_data_negative));
    
    test_utils::test_pass("newmessage_signedint_4_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_signedInt_4 在边界值情况下的序列化和反序列化（小端序）
 * 
 * 验证在各种数据类型的范围边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_signedint_4_boundary_values()
{
    test_utils::test_begin("newmessage_signedint_4_boundary_values (Little Endian)");

    // 准备多组测试数据 - 包含范围边界值
    struct TestCase {
        const char* name;
        int8_t signedInt_1byte;
        int16_t signedInt_2byte;
        int32_t signedInt_4byte;
        int64_t signedInt_8byte;
    };
    
    TestCase test_cases[] = {
        // 第一个范围的最小值
        {"First range min values", -10, -100, -200, -100},
        // 第一个范围的最大值
        {"First range max values", 100, 200, 300, 500},
        // 第二个范围的最小值
        {"Second range min values", 110, 300, 400, 600},
        // 第二个范围的最大值
        {"Second range max values", 120, 400, 500, 800},
        // 零值
        {"Zero values", 0, 0, 0, 0},
        // 接近边界
        {"Near boundary values", -9, -99, -199, -99},
        {"Near boundary values 2", 99, 199, 299, 499},
        {"Near boundary values 3", 111, 301, 401, 601},
        {"Near boundary values 4", 119, 399, 499, 799},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_signedInt_4_Result input;
        input.signedInt_1byte = tc.signedInt_1byte;
        input.signedInt_2byte = tc.signedInt_2byte;
        input.signedInt_4byte = tc.signedInt_4byte;
        input.signedInt_8byte = tc.signedInt_8byte;
        
        // 2. 序列化（小端序）
        uint8_t buffer[15] = {0};  // 1+2+4+8 = 15字节
        WriteResult serialize_result = serialize_NewMessage_signedInt_4(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
        
        // 3. 反序列化（小端序）
        NewMessage_signedInt_4_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_signedInt_4(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
        
        // 4. 验证数据一致性
        ASSERT_EQ(output.signedInt_1byte, tc.signedInt_1byte);
        ASSERT_EQ(output.signedInt_2byte, tc.signedInt_2byte);
        ASSERT_EQ(output.signedInt_4byte, tc.signedInt_4byte);
        ASSERT_EQ(output.signedInt_8byte, tc.signedInt_8byte);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_signedint_4_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_signedInt_4 的超出范围值处理（小端序）
 * 
 * 验证在各种数据类型的超出范围值情况下，反序列化函数能够正确返回错误
 */
bool test_newmessage_signedint_4_out_of_range_values()
{
    test_utils::test_begin("newmessage_signedint_4_out_of_range_values (Little Endian)");

    // 准备超出范围的测试数据
    struct OutOfRangeTestCase {
        const char* name;
        int8_t signedInt_1byte;
        int16_t signedInt_2byte;
        int32_t signedInt_4byte;
        int64_t signedInt_8byte;
        const char* expected_field;  // 期望失败的字段
    };
    
    OutOfRangeTestCase test_cases[] = {
        // 1byte 超出范围（在两个范围之间）
        {"1byte between ranges (101-109)", 105, 100, 200, 400, "signedInt_1byte"},
        // 1byte 超出范围（低于第一个范围）
        {"1byte below first range", -11, 100, 200, 400, "signedInt_1byte"},
        // 1byte 超出范围（高于第二个范围）
        {"1byte above second range", 121, 100, 200, 400, "signedInt_1byte"},
        
        // 2byte 超出范围（在两个范围之间）
        {"2byte between ranges (201-299)", 50, 250, 200, 400, "signedInt_2byte"},
        // 2byte 超出范围（低于第一个范围）
        {"2byte below first range", 50, -101, 200, 400, "signedInt_2byte"},
        // 2byte 超出范围（高于第二个范围）
        {"2byte above second range", 50, 401, 200, 400, "signedInt_2byte"},
        
        // 4byte 超出范围（在两个范围之间）
        {"4byte between ranges (301-399)", 50, 100, 350, 400, "signedInt_4byte"},
        // 4byte 超出范围（低于第一个范围）
        {"4byte below first range", 50, 100, -201, 400, "signedInt_4byte"},
        // 4byte 超出范围（高于第二个范围）
        {"4byte above second range", 50, 100, 501, 400, "signedInt_4byte"},
        
        // 8byte 超出范围（在两个范围之间）
        {"8byte between ranges (501-599)", 50, 100, 200, 550, "signedInt_8byte"},
        // 8byte 超出范围（低于第一个范围）
        {"8byte below first range", 50, 100, 200, -101, "signedInt_8byte"},
        // 8byte 超出范围（高于第二个范围）
        {"8byte above second range", 50, 100, 200, 801, "signedInt_8byte"},
        
        // 多个字段超出范围
        {"Multiple fields out of range", 105, 250, 350, 550, "......"},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建包含超出范围值的数据（小端序）
        uint8_t test_data[15];  // 1+2+4+8 bytes
        
        // 填充小端序数据
        test_data[0] = static_cast<uint8_t>(tc.signedInt_1byte);
        
        // 2字节小端序
        test_data[1] = static_cast<uint16_t>(tc.signedInt_2byte) & 0xFF;
        test_data[2] = (static_cast<uint16_t>(tc.signedInt_2byte) >> 8) & 0xFF;
        
        // 4字节小端序
        test_data[3] = static_cast<uint32_t>(tc.signedInt_4byte) & 0xFF;
        test_data[4] = (static_cast<uint32_t>(tc.signedInt_4byte) >> 8) & 0xFF;
        test_data[5] = (static_cast<uint32_t>(tc.signedInt_4byte) >> 16) & 0xFF;
        test_data[6] = (static_cast<uint32_t>(tc.signedInt_4byte) >> 24) & 0xFF;
        
        // 8字节小端序
        uint64_t uint64_val = static_cast<uint64_t>(tc.signedInt_8byte);
        test_data[7] = uint64_val & 0xFF;
        test_data[8] = (uint64_val >> 8) & 0xFF;
        test_data[9] = (uint64_val >> 16) & 0xFF;
        test_data[10] = (uint64_val >> 24) & 0xFF;
        test_data[11] = (uint64_val >> 32) & 0xFF;
        test_data[12] = (uint64_val >> 40) & 0xFF;
        test_data[13] = (uint64_val >> 48) & 0xFF;
        test_data[14] = (uint64_val >> 56) & 0xFF;
        
        // 2. 执行反序列化（小端序）
        NewMessage_signedInt_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_signedInt_4(
            test_data, sizeof(test_data), result, ByteOrder::Little);
        
        // 3. 验证反序列化失败
        ASSERT_FALSE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.code, ErrorCode::RangeViolation);
        
        std::cout << "  [OK] " << tc.name << " - Failed as expected" << std::endl;
    }

    test_utils::test_pass("newmessage_signedint_4_out_of_range_values");
    return true;
}

/**
 * @brief 测试 NewMessage_signedInt_4 的错误处理（小端序）
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_signedint_4_error_handling()
{
    test_utils::test_begin("newmessage_signedint_4_error_handling (Big Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_signedInt_4_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_signedInt_4(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_signedInt_4(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化时数据不足的情况
    uint8_t buffer[] = {0x32, 0x00};  // 只有2字节，但需要15字节
    ParseResult insufficient_result = deserialize_NewMessage_signedInt_4(
        buffer,
        sizeof(buffer),
        result_data,
        ByteOrder::Big
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);

    // 测试序列化时缓冲区大小为0的情况
    NewMessage_signedInt_4_Result original_data;
    original_data.signedInt_1byte = 50;      // in range
    original_data.signedInt_2byte = 100;     // in range
    original_data.signedInt_4byte = 200;     // in range
    original_data.signedInt_8byte = 400;     // in range
    
    uint8_t small_buffer[15];
    WriteResult small_buffer_result = serialize_NewMessage_signedInt_4(
        original_data,
        small_buffer,
        0,  // 缓冲区大小为0
        ByteOrder::Big
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_signedInt_4(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t too_small_buffer[10] = {0};  // 需要15字节，但只有10字节
    WriteResult result = serialize_NewMessage_signedInt_4(
        original_data,
        too_small_buffer,
        sizeof(too_small_buffer),
        ByteOrder::Big
    );
    ASSERT_FALSE(result.is_success());
    ASSERT_EQ(result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("newmessage_signedint_4_error_handling");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_signedInt_4 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";

//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_signedint_4_normal_values();
//     all_tests_passed &= test_newmessage_signedint_4_boundary_values();
//     all_tests_passed &= test_newmessage_signedint_4_out_of_range_values();
//     all_tests_passed &= test_newmessage_signedint_4_error_handling();

//     std::cout << "=================================================\n";
        
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_signedInt_4 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }