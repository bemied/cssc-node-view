// test_newmessage_string_6_codec.cpp
// 小端序下，对定长字符串进行有效性条件设置测试，这里借用无符号整型作为有效条件进行测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_string_6_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_4byte = 4 (should parse UTF8 string)
 */
bool test_newmessage_string_6_4byte_equals_4() {
    test_utils::test_begin("newmessage_string_6_4byte_equals_4 (Little Endian)");
    
    constexpr uint8_t empty_10[10] = {0};  // 10 字节空数组（替代原 10 个 '\0'）
    constexpr uint8_t empty_15[15] = {0};  // 15 字节空数组（替代原 15 个 '\0'）
    constexpr uint8_t empty_20[20] = {0};  // 20 字节空数组（替代原 20 个 '\0'）

    // 准备测试数据：0x04000000 (unsignedInt_4byte, little-endian) + "Hello" (5 bytes UTF8)
    // 注意：在小端序中，整数的最低有效字节在前
    std::vector<uint8_t> test_data = {
        0x04, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 4 (小端序)
        'H', 'e', 'l', 'l', 'o'  // string_fixed_length_UTF8 (5 bytes)
    };
    test_data.insert(test_data.end(), std::begin(empty_10), std::end(empty_10)); // 补充 10 字节 GBK 空数据
    test_data.insert(test_data.end(), std::begin(empty_15), std::end(empty_15)); // 补充 15 字节 ASCLL 空数据
    test_data.insert(test_data.end(), std::begin(empty_20), std::end(empty_20)); // 补充 20 字节 GB2312 空数据    
    
    NewMessage_string_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_6_serialized_size(result));  // 4 + 5 + 10 + 15 + 20 = 54 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000004);  // 注意：内存中是小端，但值是大端表示
    ASSERT_EQ(result.string_fixed_length_UTF8, "Hello");  // 应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "");        // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, "");      // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, "");     // 不应该解析
    
    // 验证序列化（使用小端序）
    uint8_t buffer[54] = {0};  // 总大小：4 + 5 + 10 + 15 + 20 = 54
    WriteResult serialize_result = serialize_NewMessage_string_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 54);
    
    // 验证序列化后的数据
    // 注意：序列化会序列化所有字段，即使某些字段在反序列化时未被解析
    ASSERT_EQ(buffer[0], 0x04);  // unsignedInt_4byte byte 0 (最低有效字节)
    ASSERT_EQ(buffer[1], 0x00);  // unsignedInt_4byte byte 1
    ASSERT_EQ(buffer[2], 0x00);  // unsignedInt_4byte byte 2
    ASSERT_EQ(buffer[3], 0x00);  // unsignedInt_4byte byte 3 (最高有效字节)
    
    // UTF8 字符串 (5 bytes)
    ASSERT_EQ(buffer[4], 'H');
    ASSERT_EQ(buffer[5], 'e');
    ASSERT_EQ(buffer[6], 'l');
    ASSERT_EQ(buffer[7], 'l');
    ASSERT_EQ(buffer[8], 'o');
    
    // 其他字段应该被填充为0
    for (int i = 9; i < 54; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    test_utils::test_pass("newmessage_string_6_4byte_equals_4");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 10 (should parse GBK string)
 */
bool test_newmessage_string_6_4byte_equals_10() {
    test_utils::test_begin("newmessage_string_6_4byte_equals_10 (Little Endian)");
    
    constexpr uint8_t empty_15[15] = {0};  // 15 字节空数组（替代原 15 个 '\0'）
    constexpr uint8_t empty_20[20] = {0};  // 20 字节空数组（替代原 20 个 '\0'）

    // 准备测试数据：0x0000000A + "GBKTest1234" (10 bytes)
    std::vector<uint8_t> test_data = {
        0x0A, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 10 (大端序)
        0x00, 0x00, 0x00, 0x00, 0x00,  // 5 bytes UTF8 空数据
        'G', 'B', 'K', 'T', 'e', 's', 't', '1', '2', '3'  // 只提供10字节中的前10个
    };
    test_data.insert(test_data.end(), std::begin(empty_15), std::end(empty_15)); // 补充 15 字节 ASCLL 空数据
    test_data.insert(test_data.end(), std::begin(empty_20), std::end(empty_20)); // 补充 20 字节 GB2312 空数据
    
    NewMessage_string_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_6_serialized_size(result));  // 4 + 5 + 10 + 15 + 20 = 54 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x0000000A);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");          // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "GBKTest123"); // 应该解析，注意：字符串有10字节，但这里只提供了10个字符中的前10个
    ASSERT_EQ(result.string_fixed_length_ASCLL, "");        // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, "");       // 不应该解析
    
    // 验证序列化（使用小端序）
    uint8_t buffer[54] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 54);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x0A);  // unsignedInt_4byte (小端序)
    
    // GBK 字符串应该在位置 4+5=9 开始（UTF8占5字节）
    ASSERT_EQ(buffer[9], 'G');
    ASSERT_EQ(buffer[10], 'B');
    ASSERT_EQ(buffer[11], 'K');
    ASSERT_EQ(buffer[12], 'T');
    ASSERT_EQ(buffer[13], 'e');
    ASSERT_EQ(buffer[14], 's');
    ASSERT_EQ(buffer[15], 't');
    ASSERT_EQ(buffer[16], '1');
    ASSERT_EQ(buffer[17], '2');
    ASSERT_EQ(buffer[18], '3');
    
    test_utils::test_pass("newmessage_string_6_4byte_equals_10");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 15 (should parse ASCII string)
 */
bool test_newmessage_string_6_4byte_equals_15() {
    test_utils::test_begin("newmessage_string_6_4byte_equals_15 (Little Endian)");

    constexpr uint8_t empty_20[20] = {0};  // 20 字节空数组（替代原 20 个 '\0'）

    // 准备测试数据：0x0000000F + "ASCII_TEST_12345" (15 bytes)
    std::vector<uint8_t> test_data = {
        0x0F, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 15 (大端序)
        0x00, 0x00, 0x00, 0x00, 0x00,  // 5 bytes UTF8 空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // 10 bytes GBK 空数据
        'A', 'S', 'C', 'I', 'I', '_', 'T', 'E', 'S', 'T', '_', '1', '2', '3', '4'
    };
    test_data.insert(test_data.end(), std::begin(empty_20), std::end(empty_20)); // 补充 20 字节 GB2312 空数据
    
    NewMessage_string_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_6_serialized_size(result));  // 4 + 5 + 10 + 15 + 20 = 54 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x0000000F);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");               // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "");               // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, "ASCII_TEST_1234"); // 应该解析，15字节
    ASSERT_EQ(result.string_fixed_length_GB2312, "");            // 不应该解析
    
    // 验证序列化（使用小端序）
    uint8_t buffer[54] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 54);
    
    // 验证序列化后的数据
    // ASCII 字符串应该在位置 4+5+10=19 开始
    ASSERT_EQ(buffer[19], 'A');
    ASSERT_EQ(buffer[20], 'S');
    ASSERT_EQ(buffer[21], 'C');
    ASSERT_EQ(buffer[22], 'I');
    ASSERT_EQ(buffer[23], 'I');
    ASSERT_EQ(buffer[24], '_');
    ASSERT_EQ(buffer[25], 'T');
    ASSERT_EQ(buffer[26], 'E');
    ASSERT_EQ(buffer[27], 'S');
    ASSERT_EQ(buffer[28], 'T');
    ASSERT_EQ(buffer[29], '_');
    ASSERT_EQ(buffer[30], '1');
    ASSERT_EQ(buffer[31], '2');
    ASSERT_EQ(buffer[32], '3');
    ASSERT_EQ(buffer[33], '4');
    
    test_utils::test_pass("newmessage_string_6_4byte_equals_15");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 20 (should parse GB2312 string)
 */
bool test_newmessage_string_6_4byte_equals_20() {
    test_utils::test_begin("newmessage_string_6_4byte_equals_20 (Little Endian)");
    
    // 准备测试数据：0x00000014 + "GB2312_TEST_123456789" (20 bytes)
    std::vector<uint8_t> test_data = {
        0x14, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 20 (大端序)
        0x00, 0x00, 0x00, 0x00, 0x00,  // 5 bytes UTF8 空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // 10 bytes GBK 空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // 15 bytes ASCLL 空数据
        'G', 'B', '2', '3', '1', '2', '_', 'T', 'E', 'S', 'T', '_', '1', '2', '3', '4', '5', '6', '7', '8'
    };
    
    NewMessage_string_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_6_serialized_size(result));  // 4 + 5 + 10 + 15 + 20 = 54 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000014);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");                     // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "");                     // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, "");                   // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, "GB2312_TEST_12345678"); // 应该解析，20字节
    
    // 验证序列化（使用小端序）
    uint8_t buffer[54] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 54);
    
    // 验证序列化后的数据
    // GB2312 字符串应该在位置 4+5+10+15=34 开始
    ASSERT_EQ(buffer[34], 'G');
    ASSERT_EQ(buffer[35], 'B');
    ASSERT_EQ(buffer[36], '2');
    ASSERT_EQ(buffer[37], '3');
    ASSERT_EQ(buffer[38], '1');
    ASSERT_EQ(buffer[39], '2');
    ASSERT_EQ(buffer[40], '_');
    ASSERT_EQ(buffer[41], 'T');
    ASSERT_EQ(buffer[42], 'E');
    ASSERT_EQ(buffer[43], 'S');
    ASSERT_EQ(buffer[44], 'T');
    ASSERT_EQ(buffer[45], '_');
    ASSERT_EQ(buffer[46], '1');
    ASSERT_EQ(buffer[47], '2');
    ASSERT_EQ(buffer[48], '3');
    ASSERT_EQ(buffer[49], '4');
    ASSERT_EQ(buffer[50], '5');
    ASSERT_EQ(buffer[51], '6');
    ASSERT_EQ(buffer[52], '7');
    ASSERT_EQ(buffer[53], '8');
    
    test_utils::test_pass("newmessage_string_6_4byte_equals_20");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 其他值 (should not parse any string)
 */
bool test_newmessage_string_6_4byte_other_value() {
    test_utils::test_begin("newmessage_string_6_4byte_other_value (Little Endian)");
    
    constexpr uint8_t empty_10[10] = {0};  // 10 字节空数组（替代原 10 个 '\0'）
    constexpr uint8_t empty_15[15] = {0};  // 15 字节空数组（替代原 15 个 '\0'）
    constexpr uint8_t empty_20[20] = {0};  // 20 字节空数组（替代原 20 个 '\0'）

    // 准备测试数据：只有 unsignedInt_4byte
    std::vector<uint8_t> test_data = {
        0x01, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 1
        0x00, 0x00, 0x00, 0x00, 0x00,  // 5 bytes UTF8 空数据
    };
    
    test_data.insert(test_data.end(), empty_10, empty_10 + 10); // 补充 10 字节 GBK 空数据
    test_data.insert(test_data.end(), empty_15, empty_15 + 15); // 补充 15 字节 ASCLL 空数据
    test_data.insert(test_data.end(), empty_20, empty_20 + 20); // 补充 20 字节 GB2312 空数据
    
    NewMessage_string_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_string_6_serialized_size(result));  // 4 + 5 + 10 + 15 + 20 = 54 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000001);
    ASSERT_EQ(result.string_fixed_length_UTF8, "");   // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GBK, "");    // 不应该解析
    ASSERT_EQ(result.string_fixed_length_ASCLL, "");  // 不应该解析
    ASSERT_EQ(result.string_fixed_length_GB2312, ""); // 不应该解析
    
    // 验证序列化（使用小端序）
    uint8_t buffer[54] = {0};
    WriteResult serialize_result = serialize_NewMessage_string_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 54);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x01);  // unsignedInt_4byte (小端序)
    
    test_utils::test_pass("newmessage_string_6_4byte_other_value");
    return true;
}

/**
 * @brief 测试 NewMessage_string_6 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_string_6_error_handling() {
    test_utils::test_begin("newmessage_string_6_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_string_6_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_string_6(
        short_buffer,
        0,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_string_6(
        nullptr,
        10,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化时数据不足的情况 (只有3字节，不够4字节的unsignedInt_4byte)
    uint8_t insufficient_data[] = {0x00, 0x00, 0x00};
    ParseResult insufficient_result = deserialize_NewMessage_string_6(
        insufficient_data,
        sizeof(insufficient_data),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);

    // 测试序列化时长度为0的情况
    NewMessage_string_6_Result original_data;
    original_data.unsignedInt_4byte = 0x00000004;
    original_data.string_fixed_length_UTF8 = "Test";
    original_data.string_fixed_length_GBK = "GBKTest";
    original_data.string_fixed_length_ASCLL = "ASCII_Test";
    original_data.string_fixed_length_GB2312 = "GB2312_Test";
    
    uint8_t small_buffer[54];
    WriteResult small_buffer_result = serialize_NewMessage_string_6(
        original_data,
        small_buffer,
        0,
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_string_6(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t tiny_buffer[10];
    WriteResult tiny_buffer_result = serialize_NewMessage_string_6(
        original_data,
        tiny_buffer,
        sizeof(tiny_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(tiny_buffer_result.is_success());
    ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试使用默认字节序（小端序）
    // 计算所需缓冲区大小
    size_t required_size = 4 + 5 + 10 + 15 + 20;
    uint8_t* default_buffer = new uint8_t[required_size];
    
    // 使用默认字节序（小端序）序列化
    WriteResult default_serialize_result = serialize_NewMessage_string_6(
        original_data,
        default_buffer,
        required_size
    );
    ASSERT_TRUE(default_serialize_result.is_success());
    
    NewMessage_string_6_Result default_result;
    // 使用默认字节序（小端序）反序列化
    ParseResult default_deserialize_result = deserialize_NewMessage_string_6(
        default_buffer,
        required_size,
        default_result
    );
    ASSERT_TRUE(default_deserialize_result.is_success());
    
    delete[] default_buffer;

    test_utils::test_pass("newmessage_string_6_error_handling");
    return true;
}