// test_newmessage_struct_16_codec.cpp
// 小端序下，对结构体字段进行嵌套条件解析测试。
// 结构体内部字段：多个条件字段、字符串、嵌套结构体。
// 条件解析逻辑：
// 1. 如果unsignedInt_1byte == 1，则解析struct_1
// 2. 在struct_1中，如果unsignedInt_2byte == 2，则解析unsignedInt_1_1byte
// 3. 如果struct_1.unsignedInt_1_1byte == 3，则解析struct_2
// 4. 在struct_2中，如果struct_1.unsignedInt_1_2byte == 4，则解析unsignedInt_2_2byte
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include "newmessage_struct_16_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：所有条件都不满足（unsignedInt_1byte != 1）
 */
bool test_newmessage_struct_16_no_conditions_met() {
    test_utils::test_begin("newmessage_struct_16_no_conditions_met (Little Endian)");
    
    // 准备测试数据：只有两个基本字段，不满足解析struct_1的条件
    std::vector<uint8_t> test_data = {
        0x00,           // unsignedInt_1byte = 0 (不等于1，不解析struct_1)
        0x34, 0x12,      // unsignedInt_2byte = 0x1234 (小端序: 低字节在前)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 补充struct_1
        0x00, 0x00, 0x00, 0x00, 0x00 , 0x00,// 补充struct_2
    };
    
    NewMessage_struct_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_16(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_16_serialized_size(result));  
    
    // 验证基本字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x00);
    ASSERT_EQ(result.unsignedInt_2byte, 0x1234);
    
    // 验证struct_1应为默认值（因为条件不满足，不解析）
    ASSERT_EQ(result.struct_1.unsignedInt_1_1byte, 0);
    ASSERT_EQ(result.struct_1.string_1_4byte, "");
    ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, 0);
    
    // 验证struct_2应为默认值（因为条件不满足，不解析）
    ASSERT_EQ(result.struct_2.unsignedInt_2_2byte, 0);
    ASSERT_EQ(result.struct_2.string_2_4byte, "");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_16(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    // 序列化总是写入所有字段，总长度计算：
    // unsignedInt_1byte(1) + unsignedInt_2byte(2) + 
    // struct_1: unsignedInt_1_1byte(1) + string_1_4byte(4) + unsignedInt_1_2byte(2) = 7
    // struct_2: unsignedInt_2_2byte(2) + string_2_4byte(4) = 6
    // 总计: 1+2+7+6 = 16字节
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x00);  // unsignedInt_1byte
    ASSERT_EQ(buffer[1], 0x34);  // unsignedInt_2byte (小端序低字节)
    ASSERT_EQ(buffer[2], 0x12);  // unsignedInt_2byte (小端序高字节)
    
    // struct_1部分（使用默认值序列化）
    ASSERT_EQ(buffer[3], 0x00);  // unsignedInt_1_1byte
    
    // string_1_4byte (4个0)
    for (int i = 4; i < 8; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    // unsignedInt_1_2byte (0x0000, 小端序)
    ASSERT_EQ(buffer[8], 0x00);  // 低字节
    ASSERT_EQ(buffer[9], 0x00);  // 高字节
    
    // struct_2部分（使用默认值序列化）
    // unsignedInt_2_2byte (0x0000, 小端序)
    ASSERT_EQ(buffer[10], 0x00);  // 低字节
    ASSERT_EQ(buffer[11], 0x00);  // 高字节
    
    // string_2_4byte (4个0)
    for (int i = 12; i < 16; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    test_utils::test_pass("newmessage_struct_16_no_conditions_met");
    return true;
}

/**
 * 测试用例：满足struct_1解析条件，但不满足struct_1内部条件
 */
bool test_newmessage_struct_16_condition_1_met_only() {
    test_utils::test_begin("newmessage_struct_16_condition_1_met_only (Little Endian)");
    
    // 准备测试数据：
    // unsignedInt_1byte = 1 (满足解析struct_1的条件)
    // unsignedInt_2byte != 2 (不满足解析unsignedInt_1_1byte的条件)
    // struct_1: 字符串 + unsignedInt_1_2byte
    std::vector<uint8_t> test_data = {
        0x01,                    // unsignedInt_1byte = 1
        0x01, 0x00,              // unsignedInt_2byte = 0x0001 (不等于2, 小端序)
        // struct_1 (因为unsignedInt_1byte == 1，所以解析)
        // 注意：由于unsignedInt_2byte != 2，所以不解析unsignedInt_1_1byte
        // 但是序列化代码显示总是会解析string_1_4byte和unsignedInt_1_2byte
        0x00,
        'T', 'E', 'S', 'T',      // string_1_4byte = "TEST"
        0x34, 0x12,               // unsignedInt_1_2byte = 0x1234 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_2
    };
    
    NewMessage_struct_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_16(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_16_serialized_size(result));  
    
    // 验证基本字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.unsignedInt_2byte, 0x0001);
    
    // 验证struct_1
    // 注意：根据解析代码逻辑，当unsignedInt_2byte != 2时，unsignedInt_1_1byte不会被解析
    // 但由于默认构造函数已初始化为0，所以应该保持为0
    ASSERT_EQ(result.struct_1.unsignedInt_1_1byte, 0);
    ASSERT_EQ(result.struct_1.string_1_4byte, "TEST");
    ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, 0x1234);
    
    // 验证struct_2应为默认值（因为struct_1.unsignedInt_1_1byte != 3，不解析struct_2）
    ASSERT_EQ(result.struct_2.unsignedInt_2_2byte, 0);
    ASSERT_EQ(result.struct_2.string_2_4byte, "");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_16(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x01);  // unsignedInt_1byte
    ASSERT_EQ(buffer[1], 0x01);  // unsignedInt_2byte (小端序低字节)
    ASSERT_EQ(buffer[2], 0x00);  // unsignedInt_2byte (小端序高字节)
    
    // struct_1部分
    ASSERT_EQ(buffer[3], 0x00);  // unsignedInt_1_1byte (保持为0)
    
    // string_1_4byte
    ASSERT_EQ(buffer[4], 'T');
    ASSERT_EQ(buffer[5], 'E');
    ASSERT_EQ(buffer[6], 'S');
    ASSERT_EQ(buffer[7], 'T');
    
    // unsignedInt_1_2byte (小端序)
    ASSERT_EQ(buffer[8], 0x34);  // 低字节
    ASSERT_EQ(buffer[9], 0x12);  // 高字节
    
    // struct_2部分（使用默认值序列化）
    // unsignedInt_2_2byte (0x0000, 小端序)
    ASSERT_EQ(buffer[10], 0x00);  // 低字节
    ASSERT_EQ(buffer[11], 0x00);  // 高字节
    
    // string_2_4byte (4个0)
    for (int i = 12; i < 16; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    test_utils::test_pass("newmessage_struct_16_condition_1_met_only");
    return true;
}

/**
 * 测试用例：满足struct_1解析条件，且满足struct_1内部条件（unsignedInt_2byte == 2）
 */
bool test_newmessage_struct_16_condition_1_and_2_met() {
    test_utils::test_begin("newmessage_struct_16_condition_1_and_2_met (Little Endian)");
    
    // 准备测试数据：
    // unsignedInt_1byte = 1 (满足解析struct_1的条件)
    // unsignedInt_2byte = 2 (满足解析unsignedInt_1_1byte的条件)
    // struct_1: unsignedInt_1_1byte + 字符串 + unsignedInt_1_2byte
    std::vector<uint8_t> test_data = {
        0x01,                    // unsignedInt_1byte = 1
        0x02, 0x00,              // unsignedInt_2byte = 0x0002 (等于2, 小端序)
        // struct_1 (因为unsignedInt_1byte == 1，所以解析)
        // 由于unsignedInt_2byte == 2，所以解析unsignedInt_1_1byte
        0x04,                    // unsignedInt_1_1byte = 4
        'T', 'E', 'S', 'T',      // string_1_4byte = "TEST"
        0x34, 0x12,               // unsignedInt_1_2byte = 0x1234 (小端序)
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,// 补充struct_2
    };
    
    NewMessage_struct_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_16(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_16_serialized_size(result));  
    
    // 验证基本字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.unsignedInt_2byte, 0x0002);
    
    // 验证struct_1
    ASSERT_EQ(result.struct_1.unsignedInt_1_1byte, 0x04);  // 这次被解析了
    ASSERT_EQ(result.struct_1.string_1_4byte, "TEST");
    ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, 0x1234);
    
    // 验证struct_2应为默认值（struct_1.unsignedInt_1_1byte == 4不满足条件）
    ASSERT_EQ(result.struct_2.unsignedInt_2_2byte, 0);
    ASSERT_EQ(result.struct_2.string_2_4byte, "");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_16(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    test_utils::test_pass("newmessage_struct_16_condition_1_and_2_met");
    return true;
}

/**
 * 测试用例：满足所有条件，包括struct_2解析条件
 */
bool test_newmessage_struct_16_all_conditions_met() {
    test_utils::test_begin("newmessage_struct_16_all_conditions_met (Little Endian)");
    
    // 准备测试数据：
    // 满足所有条件，包括struct_2的解析
    std::vector<uint8_t> test_data = {
        0x01,                    // unsignedInt_1byte = 1
        0x02, 0x00,              // unsignedInt_2byte = 0x0002 (等于2, 小端序)
        // struct_1
        0x03,                    // unsignedInt_1_1byte = 3 (满足解析struct_2的条件)
        'T', 'E', 'S', 'T',      // string_1_4byte = "TEST"
        0x04, 0x00,              // unsignedInt_1_2byte = 0x0004 (等于4, 小端序)
        // struct_2 (因为struct_1.unsignedInt_1_1byte == 3，所以解析)
        // 由于struct_1.unsignedInt_1_2byte == 4，所以解析unsignedInt_2_2byte
        0xCD, 0xAB,              // unsignedInt_2_2byte = 0xABCD (小端序)
        'D', 'A', 'T', 'A'       // string_2_4byte = "DATA"
    };
    
    NewMessage_struct_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_16(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    // 重新计算：1(unsignedInt_1byte) + 2(unsignedInt_2byte) + 
    // 1(unsignedInt_1_1byte) + 4(string_1_4byte) + 2(unsignedInt_1_2byte) + 
    // 2(unsignedInt_2_2byte) + 4(string_2_4byte) = 16字节
    ASSERT_EQ(deserialize_result.bytes_consumed, 16);
    
    // 验证基本字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.unsignedInt_2byte, 0x0002);
    
    // 验证struct_1
    ASSERT_EQ(result.struct_1.unsignedInt_1_1byte, 0x03);
    ASSERT_EQ(result.struct_1.string_1_4byte, "TEST");
    ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, 0x0004);
    
    // 验证struct_2
    ASSERT_EQ(result.struct_2.unsignedInt_2_2byte, 0xABCD);  // 被解析了
    ASSERT_EQ(result.struct_2.string_2_4byte, "DATA");
    
    // 验证序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_16(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据（小端序）
    ASSERT_EQ(buffer[0], 0x01);  // unsignedInt_1byte
    ASSERT_EQ(buffer[1], 0x02);  // unsignedInt_2byte (小端序低字节)
    ASSERT_EQ(buffer[2], 0x00);  // unsignedInt_2byte (小端序高字节)
    
    // struct_1部分
    ASSERT_EQ(buffer[3], 0x03);  // unsignedInt_1_1byte
    ASSERT_EQ(buffer[4], 'T');   // string_1_4byte
    ASSERT_EQ(buffer[5], 'E');
    ASSERT_EQ(buffer[6], 'S');
    ASSERT_EQ(buffer[7], 'T');
    ASSERT_EQ(buffer[8], 0x04);  // unsignedInt_1_2byte (小端序低字节)
    ASSERT_EQ(buffer[9], 0x00);  // unsignedInt_1_2byte (小端序高字节)
    
    // struct_2部分
    ASSERT_EQ(buffer[10], 0xCD);  // unsignedInt_2_2byte (小端序低字节)
    ASSERT_EQ(buffer[11], 0xAB);  // unsignedInt_2_2byte (小端序高字节)
    ASSERT_EQ(buffer[12], 'D');   // string_2_4byte
    ASSERT_EQ(buffer[13], 'A');
    ASSERT_EQ(buffer[14], 'T');
    ASSERT_EQ(buffer[15], 'A');
    
    test_utils::test_pass("newmessage_struct_16_all_conditions_met");
    return true;
}

/**
 * 测试用例：满足struct_2解析条件，但不满足struct_2内部条件
 */
bool test_newmessage_struct_16_struct2_condition_partial() {
    test_utils::test_begin("newmessage_struct_16_struct2_condition_partial (Little Endian)");
    
    // 准备测试数据：
    // 满足struct_2解析条件，但struct_1.unsignedInt_1_2byte != 4，所以不解析unsignedInt_2_2byte
    std::vector<uint8_t> test_data = {
        0x01,                    // unsignedInt_1byte = 1
        0x02, 0x00,              // unsignedInt_2byte = 0x0002 (等于2, 小端序)
        // struct_1
        0x03,                    // unsignedInt_1_1byte = 3 (满足解析struct_2的条件)
        'T', 'E', 'S', 'T',      // string_1_4byte = "TEST"
        0x05, 0x00,              // unsignedInt_1_2byte = 0x0005 (不等于4, 小端序)
        // struct_2 (因为struct_1.unsignedInt_1_1byte == 3，所以解析)
        // 由于struct_1.unsignedInt_1_2byte != 4，所以不解析unsignedInt_2_2byte
        // 直接解析string_2_4byte
        0x00, 0x00,              // unsignedInt_2_2byte (不解析，保持默认值0)
        'D', 'A', 'T', 'A'       // string_2_4byte = "DATA"
    };
    
    NewMessage_struct_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_16(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    // 注意：由于struct_1.unsignedInt_1_2byte != 4，不解析unsignedInt_2_2byte
    // 所以总字节数应该是1+2+1+4+2+4 = 14字节
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_16_serialized_size(result));
    
    // 验证基本字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.unsignedInt_2byte, 0x0002);
    
    // 验证struct_1
    ASSERT_EQ(result.struct_1.unsignedInt_1_1byte, 0x03);
    ASSERT_EQ(result.struct_1.string_1_4byte, "TEST");
    ASSERT_EQ(result.struct_1.unsignedInt_1_2byte, 0x0005);
    
    // 验证struct_2
    // unsignedInt_2_2byte 没有被解析，应该保持默认值0
    ASSERT_EQ(result.struct_2.unsignedInt_2_2byte, 0);
    ASSERT_EQ(result.struct_2.string_2_4byte, "DATA");
    
    test_utils::test_pass("newmessage_struct_16_struct2_condition_partial");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_16 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_struct_16_error_handling()
{
    test_utils::test_begin("newmessage_struct_16_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_struct_16_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_struct_16(
            short_buffer,
            0,  // 长度为0
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_struct_16_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_struct_16(
            nullptr,
            10,  // 需要至少3字节
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（只有1字节，不够解析unsignedInt_2byte）
    {
        uint8_t insufficientData[1] = {0x01};
        NewMessage_struct_16_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_struct_16(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for unsignedInt_2byte test passed" << std::endl;
    }

    // 4. 测试反序列化时数据不足的情况（满足struct_1条件，但缺少struct_1数据）
    {
        // unsignedInt_1byte = 1，需要解析struct_1，但数据不足
        uint8_t insufficientData[3] = {0x01, 0x02, 0x00};  // 只有基本字段
        NewMessage_struct_16_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_struct_16(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for struct_1 test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_struct_16_Result original_data;
        original_data.unsignedInt_1byte = 0x01;
        original_data.unsignedInt_2byte = 0x1234;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_struct_16(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区为空的情况
    {
        NewMessage_struct_16_Result original_data;
        original_data.unsignedInt_1byte = 0x01;
        
        WriteResult null_buffer_result = serialize_NewMessage_struct_16(
            original_data,
            nullptr,
            30,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区不足的情况
    {
        NewMessage_struct_16_Result original_data;
        original_data.unsignedInt_1byte = 0x01;
        original_data.unsignedInt_2byte = 0x1234;
        original_data.struct_1.string_1_4byte = "TEST";
        original_data.struct_1.unsignedInt_1_2byte = 0xABCD;
        original_data.struct_2.string_2_4byte = "DATA";
        original_data.struct_2.unsignedInt_2_2byte = 0x5678;
        
        // 需要缓冲区大小: 16字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_struct_16(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_struct_16_error_handling");
    return true;
}