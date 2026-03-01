// test_newmessage_bcd_4_codec.cpp
// 小端序下，对BCD格式（1、2、4、8字节）进行取值范围测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_bcd_4_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_bcd_4 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_bcd_4_normal_values()
{
    test_utils::test_begin("newmessage_bcd_4_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 根据解析器代码的范围：
    // bcd_1byte: ["00","10"]
    // bcd_2byte: ["0000","0124"]
    // bcd_4byte: ["00000000","00000100"]
    // bcd_8byte: ["0000000000000000","0000000100000000"]
    
    // 测试数据（小端序，但BCD每个字节是独立的，字节序不影响单个字节内的BCD编码）
    uint8_t test_data[] = {
        // bcd_1byte: "05" (在范围["00","10"]内)
        0x05,
        // bcd_2byte: "0100" (在范围["0000","0124"]内) - 小端序：低字节在前
        // "0100"的BCD编码是0x01 0x00，在小端序中按顺序存储
        0x01, 0x00,
        // bcd_4byte: "00000050" (在范围["00000000","00000100"]内)
        // "00000050"的BCD编码是0x00 0x00 0x00 0x50
        0x00, 0x00, 0x00, 0x50,
        // bcd_8byte: "0000000000000050" (在范围内)
        // "0000000000000050"的BCD编码是0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x50
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50
    };
    
    // 2. 执行反序列化（小端序）
    NewMessage_bcd_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_4(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.bcd_1byte, "05");
    ASSERT_EQ(result.bcd_2byte, "0100");
    ASSERT_EQ(result.bcd_4byte, "00000050");
    ASSERT_EQ(result.bcd_8byte, "0000000000000050");
    
    // 4. 执行序列化（小端序）
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_4(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    // 注意：BCD编码与字节序无关，每个字节独立存储BCD码
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_bcd_4_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_bcd_4 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的范围边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_bcd_4_boundary_values()
{
    test_utils::test_begin("newmessage_bcd_4_boundary_values (Little Endian)");

    // 准备多组测试数据 - 包含范围边界值
    // 注意：BCD编码与字节序无关，所以测试数据与bcd_3相同
    struct TestCase {
        const char* name;
        uint8_t test_data[15]; // 1+2+4+8 = 15字节
        size_t data_size;
        const char* expected_bcd1;
        const char* expected_bcd2;
        const char* expected_bcd4;
        const char* expected_bcd8;
    };
    
    TestCase test_cases[] = {
        // 最小边界值
        {"All min values", 
         // bcd_1byte: "00", bcd_2byte: "0000", bcd_4byte: "00000000", bcd_8byte: "0000000000000000"
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         15,
         "00", "0000", "00000000", "0000000000000000"},
        
        // 最大边界值
        {"All max values", 
         // bcd_1byte: "10", bcd_2byte: "0124", bcd_4byte: "00000100", bcd_8byte: "0000000100000000"
         {0x10, 0x01, 0x24, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00},
         15,
         "10", "0124", "00000100", "0000000100000000"},
        
        // bcd_1byte边界，其他中间值
        {"bcd_1byte min, others middle", 
         // bcd_1byte: "00", bcd_2byte: "0050", bcd_4byte: "00000050", bcd_8byte: "0000000000000050"
         {0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "00", "0050", "00000050", "0000000000000050"},
        
        {"bcd_1byte max, others middle", 
         // bcd_1byte: "10", bcd_2byte: "0050", bcd_4byte: "00000050", bcd_8byte: "0000000000000050"
         {0x10, 0x00, 0x50, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "10", "0050", "00000050", "0000000000000050"},
        
        // bcd_2byte边界，其他中间值
        {"bcd_2byte min, others middle", 
         // bcd_1byte: "05", bcd_2byte: "0000", bcd_4byte: "00000050", bcd_8byte: "0000000000000050"
         {0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "05", "0000", "00000050", "0000000000000050"},
        
        {"bcd_2byte max, others middle", 
         // bcd_1byte: "05", bcd_2byte: "0124", bcd_4byte: "00000050", bcd_8byte: "0000000000000050"
         {0x05, 0x01, 0x24, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "05", "0124", "00000050", "0000000000000050"},
        
        // bcd_4byte边界，其他中间值
        {"bcd_4byte min, others middle", 
         // bcd_1byte: "05", bcd_2byte: "0050", bcd_4byte: "00000000", bcd_8byte: "0000000000000050"
         {0x05, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "05", "0050", "00000000", "0000000000000050"},
        
        {"bcd_4byte max, others middle", 
         // bcd_1byte: "05", bcd_2byte: "0050", bcd_4byte: "00000100", bcd_8byte: "0000000000000050"
         {0x05, 0x00, 0x50, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "05", "0050", "00000100", "0000000000000050"},
        
        // bcd_8byte边界，其他中间值
        {"bcd_8byte min, others middle", 
         // bcd_1byte: "05", bcd_2byte: "0050", bcd_4byte: "00000050", bcd_8byte: "0000000000000000"
         {0x05, 0x00, 0x50, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         15,
         "05", "0050", "00000050", "0000000000000000"},
        
        {"bcd_8byte max, others middle", 
         // bcd_1byte: "05", bcd_2byte: "0050", bcd_4byte: "00000050", bcd_8byte: "0000000100000000"
         {0x05, 0x00, 0x50, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00},
         15,
         "05", "0050", "00000050", "0000000100000000"},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 执行反序列化（小端序）
        NewMessage_bcd_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bcd_4(
            tc.test_data, tc.data_size, result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, tc.data_size);
        
        // 2. 验证反序列化结果
        ASSERT_EQ(result.bcd_1byte, tc.expected_bcd1);
        ASSERT_EQ(result.bcd_2byte, tc.expected_bcd2);
        ASSERT_EQ(result.bcd_4byte, tc.expected_bcd4);
        ASSERT_EQ(result.bcd_8byte, tc.expected_bcd8);
        
        // 3. 执行序列化（小端序）
        uint8_t buffer[15] = {0};
        WriteResult serialize_result = serialize_NewMessage_bcd_4(
            result, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, tc.data_size);
        
        // 4. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(tc.test_data, buffer, tc.data_size);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_bcd_4_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_bcd_4 的超出范围值处理
 * 
 * 验证在各种数据类型的超出范围值情况下，反序列化函数能够正确返回错误
 */
bool test_newmessage_bcd_4_out_of_range_values()
{
    test_utils::test_begin("newmessage_bcd_4_out_of_range_values (Little Endian)");

    // 准备超出范围的测试数据
    struct OutOfRangeTestCase {
        const char* name;
        uint8_t test_data[15]; // 1+2+4+8 = 15字节
        size_t data_size;
        const char* expected_field;  // 期望失败的字段
    };
    
    OutOfRangeTestCase test_cases[] = {
        // bcd_1byte超出范围测试
        {"bcd_1byte above range (11)", 
         {0x11, 0x00, 0x50, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "bcd_1byte"},  // 0x11对应"11"，不在["00","10"]范围内
        
        // bcd_2byte超出范围测试
        {"bcd_2byte below range (9999)", 
         {0x05, 0x99, 0x99, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "bcd_2byte"},  // 0x9999对应"9999"，不在["0000","0124"]范围内
        
        {"bcd_2byte above range (0125)", 
         {0x05, 0x01, 0x25, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "bcd_2byte"},  // 0x0125对应"0125"，不在["0000","0124"]范围内
        
        // bcd_4byte超出范围测试
        {"bcd_4byte below range (99999999)", 
         {0x05, 0x00, 0x50, 0x99, 0x99, 0x99, 0x99, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "bcd_4byte"},  // 0x99999999对应"99999999"，不在["00000000","00000100"]范围内
        
        {"bcd_4byte above range (00000101)", 
         {0x05, 0x00, 0x50, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
         15,
         "bcd_4byte"},  // 0x00000101对应"00000101"，不在["00000000","00000100"]范围内
        
        // bcd_8byte超出范围测试
        {"bcd_8byte above range (0000000100000001)", 
         {0x05, 0x00, 0x50, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01},
         15,
         "bcd_8byte"},  // 0x0000000100000001对应"0000000100000001"，不在["0000000000000000","0000000100000000"]范围内
    };
    
    for (const auto& tc : test_cases) {
        // 1. 执行反序列化（小端序）
        NewMessage_bcd_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bcd_4(
            tc.test_data, tc.data_size, result, ByteOrder::Little);
        
        // 2. 验证反序列化失败
        ASSERT_FALSE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.code, ErrorCode::RangeViolation);
        
        std::cout << "  [OK] " << tc.name << " - Failed as expected" << std::endl;
    }

    test_utils::test_pass("newmessage_bcd_4_out_of_range_values");
    return true;
}

/**
 * @brief 测试 NewMessage_bcd_4 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_bcd_4_error_handling()
{
    test_utils::test_begin("newmessage_bcd_4_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];  // 缓冲区大小
    NewMessage_bcd_4_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_bcd_4(
        short_buffer,
        0,  // 长度为0
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_bcd_4(
        nullptr,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试序列化时长度为0的情况
    NewMessage_bcd_4_Result original_data;
    original_data.bcd_1byte = "05";
    original_data.bcd_2byte = "0100";
    original_data.bcd_4byte = "00000050";
    original_data.bcd_8byte = "0000000000000050";
    
    uint8_t small_buffer[15];
    WriteResult small_buffer_result = serialize_NewMessage_bcd_4(
        original_data,
        small_buffer,
        0,  // 缓冲区太小
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_bcd_4(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试无效BCD数据的情况 - 包含非数字字符的字符串
    NewMessage_bcd_4_Result invalid_bcd_data;
    invalid_bcd_data.bcd_1byte = "AB";  // 不是有效的BCD
    invalid_bcd_data.bcd_2byte = "0100";
    invalid_bcd_data.bcd_4byte = "00000050";
    invalid_bcd_data.bcd_8byte = "0000000000000050";
    
    WriteResult invalid_bcd_result = serialize_NewMessage_bcd_4(
        invalid_bcd_data,
        small_buffer,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(invalid_bcd_result.is_success());
    ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);

    test_utils::test_pass("newmessage_bcd_4_error_handling");
    return true;
}

/**
 * @brief 测试 NewMessage_bcd_4 在不同字节序下的行为
 * 
 * 验证BCD编码在不同字节序下的表现（应该相同，因为BCD编码与字节序无关）
 */
bool test_newmessage_bcd_4_byte_order_behavior()
{
    test_utils::test_begin("newmessage_bcd_4_byte_order_behavior");

    // 测试数据（与bcd_3相同）
    uint8_t test_data[] = {
        0x05,                   // bcd_1byte: "05"
        0x01, 0x00,             // bcd_2byte: "0100"
        0x00, 0x00, 0x00, 0x50, // bcd_4byte: "00000050"
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50  // bcd_8byte: "0000000000000050"
    };
    
    // 测试在不同字节序下解析结果是否相同
    ByteOrder byte_orders[] = {ByteOrder::Little, ByteOrder::Big};
    const char* order_names[] = {"Little Endian", "Big Endian"};
    
    std::string prev_bcd1, prev_bcd2, prev_bcd4, prev_bcd8;
    
    for (int i = 0; i < 2; i++) {
        // 执行反序列化
        NewMessage_bcd_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bcd_4(
            test_data, sizeof(test_data), result, byte_orders[i]);
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 如果是第一次，保存结果用于比较
        if (i == 0) {
            prev_bcd1 = result.bcd_1byte;
            prev_bcd2 = result.bcd_2byte;
            prev_bcd4 = result.bcd_4byte;
            prev_bcd8 = result.bcd_8byte;
        } else {
            // 比较两次解析的结果是否相同
            ASSERT_EQ(result.bcd_1byte, prev_bcd1);
            ASSERT_EQ(result.bcd_2byte, prev_bcd2);
            ASSERT_EQ(result.bcd_4byte, prev_bcd4);
            ASSERT_EQ(result.bcd_8byte, prev_bcd8);
        }
        
        std::cout << "  [OK] BCD parsing works correctly in " << order_names[i] << std::endl;
    }
    
    test_utils::test_pass("newmessage_bcd_4_byte_order_behavior");
    return true;
}