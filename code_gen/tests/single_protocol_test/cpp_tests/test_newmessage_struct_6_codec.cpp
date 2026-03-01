// test_newmessage_struct_6_codec.cpp
// 小端序下，对结构体字段进行测试。结构体内部字段：数组、结构体、报文标识、填充、保留字。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include "newmessage_struct_6_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_struct_6 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_6_normal_values()
{
    test_utils::test_begin("newmessage_struct_6_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 结构体大小计算：
    // struct_1: 5个uint8_t = 5字节
    // struct_2: 1(uint8_t) + 1(int8_t) + 3(string) = 5字节  
    // struct_3: 1(messageId) + 1(padding) + 1(reserved) = 3字节
    // 总计: 13字节
    uint8_t test_data[13] = {0};
    
    // 手动构造测试数据（小端序）
    // struct_1: array_uint[5]
    test_data[0] = 0x01;  // array_uint[0]
    test_data[1] = 0x02;  // array_uint[1]
    test_data[2] = 0x03;  // array_uint[2]
    test_data[3] = 0x04;  // array_uint[3]
    test_data[4] = 0x05;  // array_uint[4]
    
    // struct_2: struct_2_1
    test_data[5] = 0x7F;  // unsignedInt_1byte (127)
    test_data[6] = 0x80;  // signedInt_1byte (-128的补码)
    
    // string_3byte: "abc"
    test_data[7] = 'a';
    test_data[8] = 'b';
    test_data[9] = 'c';
    
    // struct_3: messageId_1byte
    test_data[10] = 0x04;  // messageId = 4 (验证值)
    
    // padding_1byte 和 reserved_1byte 应该为0
    test_data[11] = 0x00;  // padding
    test_data[12] = 0x00;  // reserved
    
    // 2. 执行反序列化
    NewMessage_struct_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_6(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证 struct_1: array_uint
    ASSERT_EQ(result.struct_1.array_uint.size(), 5);
    ASSERT_EQ(result.struct_1.array_uint[0], 0x01);
    ASSERT_EQ(result.struct_1.array_uint[1], 0x02);
    ASSERT_EQ(result.struct_1.array_uint[2], 0x03);
    ASSERT_EQ(result.struct_1.array_uint[3], 0x04);
    ASSERT_EQ(result.struct_1.array_uint[4], 0x05);
    
    // 验证 struct_2: struct_2_1
    ASSERT_EQ(result.struct_2.struct_2_1.unsignedInt_1byte, 0x7F);  // 127
    ASSERT_EQ(result.struct_2.struct_2_1.signedInt_1byte, -128);    // -128
    ASSERT_EQ(result.struct_2.struct_2_1.string_3byte, "abc");
    
    // 验证 struct_3: messageId_1byte
    ASSERT_EQ(result.struct_3.messageId_1byte, 0x04);
    // 注意：padding_1byte 和 reserved_1byte 在结构体中有定义，但在解析器中只是跳过
    
    // 4. 执行序列化
    uint8_t output_buffer[13] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_6(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_struct_6_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_6 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_6_boundary_values()
{
    test_utils::test_begin("newmessage_struct_6_boundary_values (Little Endian)");

    // 准备多组测试用例
    struct TestCase {
        const char* name;
        std::vector<uint8_t> array_uint;  // 5个元素
        uint8_t unsignedInt;
        int8_t signedInt;
        std::string string_3byte;
        uint8_t messageId;
    };
    
    TestCase test_cases[] = {
        // 测试1：最小值和边界值
        {"Min values",
            {0x00, 0x00, 0x00, 0x00, 0x00},
            0x00,                    // unsignedInt: 0
            static_cast<int8_t>(0x80), // signedInt: -128 (最小值)
            "",                      // string: 空
            0x04},                   // messageId: 4 (必须为4)
        
        // 测试2：最大值和边界值
        {"Max values",
            {0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
            0xFF,                    // unsignedInt: 255
            0x7F,                    // signedInt: 127 (最大值)
            "XYZ",                   // string: 正好3字符
            0x04},                   // messageId: 4 (必须为4)
        
        // 测试3：中间值
        {"Middle values",
            {0x7F, 0x80, 0x3C, 0x64, 0x32},
            0x80,                    // unsignedInt: 128
            static_cast<int8_t>(-64), // signedInt: -64
            "123",                   // string: 数字
            0x04},                   // messageId: 4
            
        // 测试4：字符串边界情况
        {"String boundaries",
            {0x01, 0x02, 0x03, 0x04, 0x05},
            0xAA,                    // unsignedInt: 170
            0x55,                    // signedInt: 85
            "\x00\x00\x00",          // string: 全空字符
            0x04},                   // messageId: 4
            
        // 测试5：字符串包含特殊字符
        {"String with special chars",
            {0x10, 0x20, 0x30, 0x40, 0x50},
            0x11,                    // unsignedInt: 17
            static_cast<int8_t>(-17), // signedInt: -17
            "a\0b",                  // string: 包含空字符
            0x04},                   // messageId: 4
            
        // 测试6：messageId边界值（但必须为4）
        {"MessageId boundary",
            {0x99, 0x88, 0x77, 0x66, 0x55},
            0x42,                    // unsignedInt: 66
            0x42,                    // signedInt: 66
            "end",                   // string: end
            0x04},                   // messageId: 4 (必须为4)
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据
        uint8_t test_data[13] = {0};
        
        // struct_1: array_uint (5字节)
        if (tc.array_uint.size() == 5) {
            for (int i = 0; i < 5; i++) {
                test_data[i] = tc.array_uint[i];
            }
        }
        
        // struct_2: struct_2_1 (5字节)
        test_data[5] = tc.unsignedInt;
        test_data[6] = static_cast<uint8_t>(tc.signedInt);
        
        // string_3byte (3字节)
        std::string padded_string = tc.string_3byte;
        if (padded_string.length() > 3) {
            padded_string = padded_string.substr(0, 3);
        }
        while (padded_string.length() < 3) {
            padded_string += '\0';
        }
        std::memcpy(&test_data[7], padded_string.data(), 3);
        
        // struct_3: messageId_1byte (1字节) + padding (1字节) + reserved (1字节)
        test_data[10] = tc.messageId;  // 必须为4
        test_data[11] = 0x00;  // padding
        test_data[12] = 0x00;  // reserved
        
        // 2. 反序列化
        NewMessage_struct_6_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_struct_6(
            test_data, sizeof(test_data), result, ByteOrder::Little);
        
        // 检查messageId是否正确（必须为4）
        if (tc.messageId != 4) {
            // 如果messageId不为4，应该返回错误
            ASSERT_FALSE(deserialize_result.is_success());
            ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
            std::cout << "  [OK] " << tc.name << " - Invalid messageId (expected)" << std::endl;
            continue;
        }
        
        // messageId为4的情况，应该成功
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 3. 验证反序列化结果
        // 验证 struct_1: array_uint
        ASSERT_EQ(result.struct_1.array_uint.size(), 5);
        for (int i = 0; i < 5; i++) {
            ASSERT_EQ(result.struct_1.array_uint[i], tc.array_uint[i]);
        }
        
        // 验证 struct_2: struct_2_1
        ASSERT_EQ(result.struct_2.struct_2_1.unsignedInt_1byte, tc.unsignedInt);
        ASSERT_EQ(static_cast<int8_t>(result.struct_2.struct_2_1.signedInt_1byte), tc.signedInt);
        
        // 字符串验证（去除空字符填充）
        std::string result_string = result.struct_2.struct_2_1.string_3byte;
        while (!result_string.empty() && result_string.back() == '\0') {
            result_string.pop_back();
        }
        std::string expected_string = tc.string_3byte;
        if (expected_string.length() > 3) {
            expected_string = expected_string.substr(0, 3);
        }
        ASSERT_EQ(result_string, expected_string);
        
        // 验证 struct_3: messageId_1byte
        ASSERT_EQ(result.struct_3.messageId_1byte, tc.messageId);
        
        // 4. 序列化（只有当反序列化成功时才进行）
        uint8_t output_buffer[13] = {0};
        WriteResult serialize_result = serialize_NewMessage_struct_6(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
        
        // 5. 验证序列化结果
        // 注意：对于字符串，序列化会重新填充到3字节，所以需要比较原始测试数据
        // 但原始测试数据中的字符串可能已经填充，所以直接比较应该通过
        ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_struct_6_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_6 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_struct_6_error_handling()
{
    test_utils::test_begin("newmessage_struct_6_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_struct_6_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_struct_6(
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
        NewMessage_struct_6_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_struct_6(
            nullptr,
            13,  // 需要13字节
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况
    {
        // 只有5字节，不够13字节
        uint8_t insufficient_data[5] = {0};
        NewMessage_struct_6_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_struct_6(
            insufficient_data,
            sizeof(insufficient_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 4. 测试反序列化时messageId不匹配的情况
    {
        uint8_t invalid_message_id_data[13] = {0};
        // 填充一些默认值
        for (int i = 0; i < 5; i++) {
            invalid_message_id_data[i] = i + 1;  // array_uint
        }
        invalid_message_id_data[5] = 0x7F;  // unsignedInt
        invalid_message_id_data[6] = 0x80;  // signedInt
        
        // 设置字符串
        invalid_message_id_data[7] = 'a';
        invalid_message_id_data[8] = 'b';
        invalid_message_id_data[9] = 'c';
        
        // 设置错误的messageId（不为4）
        invalid_message_id_data[10] = 0x05;  // 错误，应该为4
        
        NewMessage_struct_6_Result result_data;
        ParseResult invalid_message_id_result = deserialize_NewMessage_struct_6(
            invalid_message_id_data,
            sizeof(invalid_message_id_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_message_id_result.is_success());
        ASSERT_EQ(invalid_message_id_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid messageId test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_struct_6_Result original_data;
        // 设置一些数据
        original_data.struct_1.array_uint = {0x01, 0x02, 0x03, 0x04, 0x05};
        original_data.struct_2.struct_2_1.unsignedInt_1byte = 0x7F;
        original_data.struct_2.struct_2_1.signedInt_1byte = -128;
        original_data.struct_2.struct_2_1.string_3byte = "abc";
        original_data.struct_3.messageId_1byte = 4;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_struct_6(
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
        NewMessage_struct_6_Result original_data;
        original_data.struct_1.array_uint = {0x01, 0x02, 0x03, 0x04, 0x05};
        original_data.struct_3.messageId_1byte = 4;
        
        WriteResult null_buffer_result = serialize_NewMessage_struct_6(
            original_data,
            nullptr,
            20,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区不足的情况
    {
        NewMessage_struct_6_Result original_data;
        original_data.struct_1.array_uint = {0x01, 0x02, 0x03, 0x04, 0x05};
        original_data.struct_3.messageId_1byte = 4;
        
        // 需要缓冲区大小: 13字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_struct_6(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 8. 测试序列化时array_uint数组大小不正确的情况
    {
        NewMessage_struct_6_Result original_data;
        // 设置错误的数组大小（应该为5）
        original_data.struct_1.array_uint = {0x01, 0x02, 0x03, 0x04};  // 只有4个元素
        original_data.struct_3.messageId_1byte = 4;
        
        uint8_t buffer[13];
        WriteResult array_error_result = serialize_NewMessage_struct_6(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(array_error_result.is_success());
        ASSERT_EQ(array_error_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Invalid array size test passed" << std::endl;
    }

    // 9. 测试序列化时字符串超长的情况（应该截断）
    {
        NewMessage_struct_6_Result original_data;
        original_data.struct_1.array_uint = {0x01, 0x02, 0x03, 0x04, 0x05};
        original_data.struct_2.struct_2_1.unsignedInt_1byte = 0x7F;
        original_data.struct_2.struct_2_1.signedInt_1byte = -128;
        // 字符串超过3字节，序列化时应自动截断
        original_data.struct_2.struct_2_1.string_3byte = "abcd";  // 4字节
        original_data.struct_3.messageId_1byte = 4;
        
        uint8_t buffer[13];
        WriteResult string_result = serialize_NewMessage_struct_6(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        // 序列化应该成功，字符串会被截断
        ASSERT_TRUE(string_result.is_success());
        // 验证字符串被截断为"abc"
        ASSERT_EQ(buffer[7], 'a');
        ASSERT_EQ(buffer[8], 'b');
        ASSERT_EQ(buffer[9], 'c');
        std::cout << "  [OK] Long string truncation test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_struct_6_error_handling");
    return true;
}