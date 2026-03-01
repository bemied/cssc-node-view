// test_newmessage_array_14_codec.cpp
// 小端序下，对数组字段进行有效性条件设置测试。此次测试的数据类型：字符串、BCD码。数组属性为固定元素个数，这里借用无符号整数字段作为有效性条件。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_14_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_1byte = 1 (应该解析 array_string 数组)
 */
bool test_newmessage_array_14_1byte_equals_1() {
    test_utils::test_begin("newmessage_array_14_1byte_equals_1 (Little Endian)");
    
    // 准备测试数据：0x01 (unsignedInt_1byte) + 5个4字节字符串
    // 注意：字符串本身不受字节序影响，按字节顺序解析
    uint8_t test_data[] = {
        0x01,                    // unsignedInt_1byte = 1
        // array_string: 5个4字节字符串
        'A', 'B', 'C', 'D',      // 第一个字符串 "ABCD"
        'E', 'F', 'G', 'H',      // 第二个字符串 "EFGH"
        'I', 'J', 'K', 'L',      // 第三个字符串 "IJKL"
        'M', 'N', 'O', 'P',      // 第四个字符串 "MNOP"
        'Q', 'R', 'S', 'T',       // 第五个字符串 "QRST"
        0x00, 0x00, 0x00, 0x00, 0x00  // array_bcd: 默认值占位
    };
    
    NewMessage_array_14_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_14(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    
    // 验证 array_string 数组（应该被解析）
    ASSERT_EQ(result.array_string.size(), 5);
    ASSERT_EQ(result.array_string[0], "ABCD");
    ASSERT_EQ(result.array_string[1], "EFGH");
    ASSERT_EQ(result.array_string[2], "IJKL");
    ASSERT_EQ(result.array_string[3], "MNOP");
    ASSERT_EQ(result.array_string[4], "QRST");
    
    // 验证 array_bcd 数组（应该保持默认值）
    ASSERT_EQ(result.array_bcd.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_bcd[i], "00");  // 默认值
    }
    
    // 验证序列化
    uint8_t buffer[1 + 5*4 + 5*1] = {0};  // 1 + 20 + 5 = 26字节
    WriteResult serialize_result = serialize_NewMessage_array_14(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 26);
    
    // 验证序列化后的数据
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x01);
    
    // array_string (20个字节)
    // 第一个字符串 "ABCD"
    ASSERT_EQ(buffer[1], 'A');
    ASSERT_EQ(buffer[2], 'B');
    ASSERT_EQ(buffer[3], 'C');
    ASSERT_EQ(buffer[4], 'D');
    
    // 第二个字符串 "EFGH"
    ASSERT_EQ(buffer[5], 'E');
    ASSERT_EQ(buffer[6], 'F');
    ASSERT_EQ(buffer[7], 'G');
    ASSERT_EQ(buffer[8], 'H');
    
    // array_bcd (5个字节，应该是默认值0，即空字符串编码为全0)
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(buffer[21 + i], 0);
    }
    
    test_utils::test_pass("newmessage_array_14_1byte_equals_1");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 4 (应该解析 array_bcd 数组)
 */
bool test_newmessage_array_14_1byte_equals_4() {
    test_utils::test_begin("newmessage_array_14_1byte_equals_4 (Little Endian)");
    
    // 准备测试数据：0x04 (unsignedInt_1byte) + 5个1字节BCD码
    // BCD码：0x12 表示 "12"，0x34 表示 "34"，0x56 表示 "56"，0x78 表示 "78"，0x90 表示 "90"
    uint8_t test_data[] = {
        0x04,                    // unsignedInt_1byte = 4
        0x00, 0x00, 0x00, 0x00, // array_string: 默认值占位
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x12, 0x34, 0x56, 0x78, 0x90  // array_bcd: 5个BCD码
    };
    
    NewMessage_array_14_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_14(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x04);
    
    // 验证 array_bcd 数组（应该被解析）
    ASSERT_EQ(result.array_bcd.size(), 5);
    ASSERT_EQ(result.array_bcd[0], "12");
    ASSERT_EQ(result.array_bcd[1], "34");
    ASSERT_EQ(result.array_bcd[2], "56");
    ASSERT_EQ(result.array_bcd[3], "78");
    ASSERT_EQ(result.array_bcd[4], "90");
    
    // 验证 array_string 数组（应该保持默认值）
    ASSERT_EQ(result.array_string.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_string[i], "");  // 默认值
    }
    
    // 验证序列化
    uint8_t buffer[1 + 5*4 + 5*1] = {0};  // 26字节
    WriteResult serialize_result = serialize_NewMessage_array_14(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 26);
    
    // 验证序列化后的数据
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x04);
    
    // array_string (20个字节，应该是默认值0)
    for (int i = 1; i <= 20; ++i) {
        ASSERT_EQ(buffer[i], 0);
    }
    
    // array_bcd (5个字节)
    ASSERT_EQ(buffer[21], 0x12);
    ASSERT_EQ(buffer[22], 0x34);
    ASSERT_EQ(buffer[23], 0x56);
    ASSERT_EQ(buffer[24], 0x78);
    ASSERT_EQ(buffer[25], 0x90);
    
    test_utils::test_pass("newmessage_array_14_1byte_equals_4");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 其他值 (不解析任何数组)
 */
bool test_newmessage_array_14_1byte_other_value() {
    test_utils::test_begin("newmessage_array_14_1byte_other_value (Little Endian)");
    
    // 准备测试数据：只有 unsignedInt_1byte
    uint8_t test_data[] = {
        0x00,// 或者其他不是1、4的值
        0x00, 0x00, 0x00, 0x00, // array_string: 默认值占位
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00  // array_bcd: 默认值占位
    }; 
    
    NewMessage_array_14_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_14(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_array_14_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x00);
    
    // 验证所有数组（应该保持默认值）
    ASSERT_EQ(result.array_string.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_string[i], "");
    }
    
    ASSERT_EQ(result.array_bcd.size(), 5);
    for (int i = 0; i < 5; ++i) {
        ASSERT_EQ(result.array_bcd[i], "00");
    }
    
    // 验证序列化
    uint8_t buffer[26] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_14(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 26);
    
    // 验证序列化后的数据
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x00);
    
    // 所有数组都应该是默认值0
    for (int i = 1; i < 26; ++i) {
        ASSERT_EQ(buffer[i], 0);
    }
    
    test_utils::test_pass("newmessage_array_14_1byte_other_value");
    return true;
}

/**
 * 测试用例：字符串不足4字节的情况（应该用0填充）
 */
bool test_newmessage_array_14_string_padding() {
    test_utils::test_begin("newmessage_array_14_string_padding (Little Endian)");
    
    // 准备测试数据：字符串不足4字节，用0填充
    uint8_t test_data[] = {
        0x01,                    // unsignedInt_1byte = 1
        // array_string: 5个4字节字符串，有些字符串短于4字节
        'A', 'B', 0x00, 0x00,    // "AB\0\0"
        'C', 'D', 'E', 0x00,     // "CDE\0"
        'F', 0x00, 0x00, 0x00,   // "F\0\0\0"
        0x00, 0x00, 0x00, 0x00,  // "\0\0\0\0"
        'X', 'Y', 'Z', 'W',       // "XYZW"
        0x00, 0x00, 0x00, 0x00, 0x00  // array_bcd: 默认值占位
    };
    
    NewMessage_array_14_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_14(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    
    // 验证 array_string 数组
    ASSERT_EQ(result.array_string.size(), 5);
    ASSERT_EQ(result.array_string[0], "AB");      // 到第一个\0终止
    ASSERT_EQ(result.array_string[1], "CDE");     // 到第一个\0终止
    ASSERT_EQ(result.array_string[2], "F");       // 到第一个\0终止
    ASSERT_EQ(result.array_string[3], "");        // 空字符串
    ASSERT_EQ(result.array_string[4], "XYZW");    // 完整字符串
    
    // 验证序列化
    uint8_t buffer[26] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_14(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 26);
    
    // 验证序列化后的数据（应该与原始数据一致）
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x01);
    
    // array_string (20个字节)
    // 注意：序列化会重新填充0
    ASSERT_EQ(buffer[1], 'A');
    ASSERT_EQ(buffer[2], 'B');
    ASSERT_EQ(buffer[3], 0);
    ASSERT_EQ(buffer[4], 0);
    
    ASSERT_EQ(buffer[5], 'C');
    ASSERT_EQ(buffer[6], 'D');
    ASSERT_EQ(buffer[7], 'E');
    ASSERT_EQ(buffer[8], 0);
    
    ASSERT_EQ(buffer[9], 'F');
    ASSERT_EQ(buffer[10], 0);
    ASSERT_EQ(buffer[11], 0);
    ASSERT_EQ(buffer[12], 0);
    
    // 全0
    for (int i = 13; i <= 16; ++i) {
        ASSERT_EQ(buffer[i], 0);
    }
    
    ASSERT_EQ(buffer[17], 'X');
    ASSERT_EQ(buffer[18], 'Y');
    ASSERT_EQ(buffer[19], 'Z');
    ASSERT_EQ(buffer[20], 'W');
    
    test_utils::test_pass("newmessage_array_14_string_padding");
    return true;
}

/**
 * @brief 测试 NewMessage_array_14 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_14_error_handling()
{
    test_utils::test_begin("newmessage_array_14_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_14_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_14(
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
        NewMessage_array_14_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_14(
            nullptr,
            30,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（对于需要解析数组的情况）
    {
        // unsignedInt_1byte = 1，但只有3个4字节字符串，不够5个
        uint8_t incomplete_data[] = {0x01, 
            'A', 'B', 'C', 'D',
            'E', 'F', 'G', 'H',
            'I', 'J', 'K', 'L'  // 只有3个字符串，缺2个
        };
        NewMessage_array_14_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_14(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for array_string test passed" << std::endl;
    }

    // 4. 测试反序列化时BCD码无效的情况
    {
        // unsignedInt_1byte = 4，但包含无效BCD码（高4位或低4位>9）
        uint8_t invalid_bcd_data[] = {
            0x04,
            0x00, 0x00, 0x00, 0x00, // array_string: 默认值占位
            0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00,
            0x1A, 0x23, 0x45, 0x67, 0x89 // 0x1A中A=10>9
        }; 
        NewMessage_array_14_Result result_data;
        ParseResult invalid_bcd_result = deserialize_NewMessage_array_14(
            invalid_bcd_data,
            sizeof(invalid_bcd_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_bcd_result.is_success());
        ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD data test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_14_Result original_data;
        original_data.unsignedInt_1byte = 1;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_array_14(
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
        NewMessage_array_14_Result original_data;
        original_data.unsignedInt_1byte = 4;
        
        WriteResult null_buffer_result = serialize_NewMessage_array_14(
            original_data,
            nullptr,
            26,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_14_Result original_data;
        original_data.unsignedInt_1byte = 1;
        
        // 需要26字节，只分配20字节
        uint8_t tiny_buffer[20];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_14(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 8. 测试序列化时数组大小不匹配的情况
    {
        NewMessage_array_14_Result original_data;
        original_data.unsignedInt_1byte = 1;
        
        // array_string 大小不是5，应该失败
        original_data.array_string = {"ABC", "DEF", "GHI", "JKL"};  // 只有4个元素
        
        uint8_t buffer[26];
        WriteResult size_mismatch_result = serialize_NewMessage_array_14(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(size_mismatch_result.is_success());
        ASSERT_EQ(size_mismatch_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array_string size mismatch test passed" << std::endl;
    }

    // 9. 测试序列化时BCD字符串格式错误的情况
    {
        NewMessage_array_14_Result original_data;
        original_data.unsignedInt_1byte = 4;
        
        original_data.array_string = {"", "", "", "", ""}; 

        // BCD字符串包含非数字字符
        original_data.array_bcd = {"12", "3A", "45", "67", "89"};  // "3A"中A不是数字
        
        uint8_t buffer[26];
        WriteResult invalid_bcd_str_result = serialize_NewMessage_array_14(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_bcd_str_result.is_success());
        ASSERT_EQ(invalid_bcd_str_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD string test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_14_error_handling");
    return true;
}