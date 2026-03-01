// test_newmessage_bcd_6_codec.cpp
// 小端序下，对BCD码1、2、4、8字节进行有效性条件设置测试，这里借用无符号整型作为有效条件进行测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_bcd_6_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_4byte = 1 (should parse 1-byte BCD)
 * 小端序：0x01000000
 */
bool test_newmessage_bcd_6_4byte_equals_1() {
    test_utils::test_begin("newmessage_bcd_6_4byte_equals_1 (Little Endian)");
    
    // 准备测试数据：0x01000000 (unsignedInt_4byte, little-endian) + 0x12 (1 byte BCD, value "12")
    std::vector<uint8_t> test_data = {
        0x01, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 1 (小端序)
        0x12,                     // bcd_1byte = "12"
        0x00, 0x00, //补充 2 字节 bcd_2byte 空数据
        0x00, 0x00, 0x00, 0x00, // 4字节BCD字段空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // 8字节BCD字段空数据
    };
    
    NewMessage_bcd_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bcd_6_serialized_size(result));  // 4 + 1 = 5 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000001);
    ASSERT_EQ(result.bcd_1byte, "12");         // 应该解析
    ASSERT_EQ(result.bcd_2byte, "0000");           // 不应该解析
    ASSERT_EQ(result.bcd_4byte, "00000000");           // 不应该解析
    ASSERT_EQ(result.bcd_8byte, "0000000000000000");           // 不应该解析
    
    // 验证序列化
    uint8_t buffer[19] = {0};  // 总大小：4 + 1 + 2 + 4 + 8 = 19
    WriteResult serialize_result = serialize_NewMessage_bcd_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 19);
    
    // 验证序列化后的数据
    // unsignedInt_4byte (小端序)
    ASSERT_EQ(buffer[0], 0x01);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    // bcd_1byte (1 byte BCD)
    ASSERT_EQ(buffer[4], 0x12);
    
    // 其他BCD字段应该被填充为0
    for (int i = 5; i < 19; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    test_utils::test_pass("newmessage_bcd_6_4byte_equals_1");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 2 (should parse 2-byte BCD)
 * 小端序：0x02000000
 */
bool test_newmessage_bcd_6_4byte_equals_2() {
    test_utils::test_begin("newmessage_bcd_6_4byte_equals_2 (Little Endian)");
    
    // 准备测试数据：0x02000000 + 0x12 0x34 (2 bytes BCD, value "1234")
    std::vector<uint8_t> test_data = {
        0x02, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 2 (小端序)
        0x00,                       //补充 2 字节 bcd_2byte 空数据
        0x12, 0x34,               // bcd_2byte = "1234"
        0x00, 0x00, 0x00, 0x00, // 4字节BCD字段空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // 8字节BCD字段空数据
    };
    
    NewMessage_bcd_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bcd_6_serialized_size(result));  // 4 + 2 = 6 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000002);
    ASSERT_EQ(result.bcd_1byte, "00");           // 不应该解析
    ASSERT_EQ(result.bcd_2byte, "1234");       // 应该解析
    ASSERT_EQ(result.bcd_4byte, "00000000");           // 不应该解析
    ASSERT_EQ(result.bcd_8byte, "0000000000000000");           // 不应该解析
    
    // 验证序列化
    uint8_t buffer[19] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 19);
    
    // 验证序列化后的数据
    // unsignedInt_4byte (小端序)
    ASSERT_EQ(buffer[0], 0x02);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    // bcd_1byte (1 byte, should be 0)
    ASSERT_EQ(buffer[4], 0x00);
    
    // bcd_2byte (2 bytes, starts at offset 5)
    ASSERT_EQ(buffer[5], 0x12);
    ASSERT_EQ(buffer[6], 0x34);
    
    test_utils::test_pass("newmessage_bcd_6_4byte_equals_2");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 4 (should parse 4-byte BCD)
 * 小端序：0x04000000
 */
bool test_newmessage_bcd_6_4byte_equals_4() {
    test_utils::test_begin("newmessage_bcd_6_4byte_equals_4 (Little Endian)");
    
    // 准备测试数据：0x04000000 + 4 bytes BCD
    std::vector<uint8_t> test_data = {
        0x04, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 4 (小端序)
        0x00, //补充 1 字节 bcd_1byte 空数据
        0x00, 0x00, //补充 2 字节 bcd_2byte 空数据
        0x12, 0x34, 0x56, 0x78,   // bcd_4byte = "12345678"
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00  // 8字节BCD字段空数据
    };
    
    NewMessage_bcd_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bcd_6_serialized_size(result));  // 4 + 1 + 2 + 4 = 11 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000004);
    ASSERT_EQ(result.bcd_1byte, "00");              // 不应该解析
    ASSERT_EQ(result.bcd_2byte, "0000");              // 不应该解析
    ASSERT_EQ(result.bcd_4byte, "12345678");      // 应该解析
    ASSERT_EQ(result.bcd_8byte, "0000000000000000");              // 不应该解析
    
    // 验证序列化
    uint8_t buffer[19] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 19);
    
    // 验证序列化后的数据
    // unsignedInt_4byte (小端序)
    ASSERT_EQ(buffer[0], 0x04);
    
    // bcd_4byte starts at offset 4+1+2=7
    ASSERT_EQ(buffer[7], 0x12);
    ASSERT_EQ(buffer[8], 0x34);
    ASSERT_EQ(buffer[9], 0x56);
    ASSERT_EQ(buffer[10], 0x78);
    
    test_utils::test_pass("newmessage_bcd_6_4byte_equals_4");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 8 (should parse 8-byte BCD)
 * 小端序：0x08000000
 */
bool test_newmessage_bcd_6_4byte_equals_8() {
    test_utils::test_begin("newmessage_bcd_6_4byte_equals_8 (Little Endian)");
    
    // 准备测试数据：0x08000000 + 8 bytes BCD
    std::vector<uint8_t> test_data = {
        0x08, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 8 (小端序)
        0x00, //补充 1 字节 bcd_1byte 空数据
        0x00, 0x00, //补充 2 字节 bcd_2byte 空数据
        0x00, 0x00, 0x00, 0x00,   //补充 4 字节 bcd_4byte 空数据
        0x12, 0x34, 0x56, 0x78, 0x90, 0x12, 0x34, 0x56  // bcd_8byte = "1234567890123456"
    };
    
    NewMessage_bcd_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bcd_6_serialized_size(result));  // 4 + 1 + 2 + 4 + 8 = 19 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000008);
    ASSERT_EQ(result.bcd_1byte, "00");                          // 不应该解析
    ASSERT_EQ(result.bcd_2byte, "0000");                          // 不应该解析
    ASSERT_EQ(result.bcd_4byte, "00000000");                          // 不应该解析
    ASSERT_EQ(result.bcd_8byte, "1234567890123456");          // 应该解析
    
    // 验证序列化
    uint8_t buffer[19] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 19);
    
    // 验证序列化后的数据
    // unsignedInt_4byte (小端序)
    ASSERT_EQ(buffer[0], 0x08);
    
    // bcd_8byte starts at offset 4+1+2+4=11
    ASSERT_EQ(buffer[11], 0x12);
    ASSERT_EQ(buffer[12], 0x34);
    ASSERT_EQ(buffer[13], 0x56);
    ASSERT_EQ(buffer[14], 0x78);
    ASSERT_EQ(buffer[15], 0x90);
    ASSERT_EQ(buffer[16], 0x12);
    ASSERT_EQ(buffer[17], 0x34);
    ASSERT_EQ(buffer[18], 0x56);
    
    test_utils::test_pass("newmessage_bcd_6_4byte_equals_8");
    return true;
}

/**
 * 测试用例：unsignedInt_4byte = 其他值 (should not parse any BCD)
 * 小端序：0x03000000
 */
bool test_newmessage_bcd_6_4byte_other_value() {
    test_utils::test_begin("newmessage_bcd_6_4byte_other_value (Little Endian)");
    
    // 准备测试数据：只有 unsignedInt_4byte
    std::vector<uint8_t> test_data = {
        0x03, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 3 (小端序)
        0x00, //补充 1 字节 bcd_1byte 空数据
        0x00, 0x00, //补充 2 字节 bcd_2byte 空数据
        0x00, 0x00, 0x00, 0x00,   //补充 4 字节 bcd_4byte 空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 //补充 8 字节 bcd_8byte 空数据
    };
    
    NewMessage_bcd_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bcd_6_serialized_size(result));  // 4 + 1 + 2 + 4 + 8 = 19 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000003);
    ASSERT_EQ(result.bcd_1byte, "00");    // 不应该解析
    ASSERT_EQ(result.bcd_2byte, "0000");    // 不应该解析
    ASSERT_EQ(result.bcd_4byte, "00000000");    // 不应该解析
    ASSERT_EQ(result.bcd_8byte, "0000000000000000");    // 不应该解析
    
    // 验证序列化
    uint8_t buffer[19] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_6(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 19);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x03);  // unsignedInt_4byte (小端序)
    
    // 所有BCD字段应该被填充为0
    for (int i = 4; i < 19; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    test_utils::test_pass("newmessage_bcd_6_4byte_other_value");
    return true;
}

/**
 * 测试用例：测试BCD值的有效性验证（小端序）
 */
bool test_newmessage_bcd_6_bcd_validation() {
    test_utils::test_begin("newmessage_bcd_6_bcd_validation (Little Endian)");
    
    // 测试无效BCD值（高4位 > 9）
    {
        std::vector<uint8_t> test_data = {
            0x01, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 1 (小端序)
            0xA2                      // 高4位是A(10)，不是有效的BCD
        };
        
        NewMessage_bcd_6_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        ASSERT_FALSE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
    }
    
    // 测试无效BCD值（低4位 > 9）
    {
        std::vector<uint8_t> test_data = {
            0x01, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 1 (小端序)
            0x1A                      // 低4位是A(10)，不是有效的BCD
        };
        
        NewMessage_bcd_6_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        ASSERT_FALSE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
    }
    
    test_utils::test_pass("newmessage_bcd_6_bcd_validation");
    return true;
}

/**
 * @brief 测试 NewMessage_bcd_6 的错误处理（小端序）
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_bcd_6_error_handling() {
    test_utils::test_begin("newmessage_bcd_6_error_handling (Little Endian)");

    // 测试反序列化时长度为0的情况
    uint8_t short_buffer[2];
    NewMessage_bcd_6_Result result_data;
    ParseResult zero_length_result = deserialize_NewMessage_bcd_6(
        short_buffer,
        0,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_bcd_6(
        nullptr,
        10,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 测试反序列化时数据不足的情况 (只有3字节，不够4字节的unsignedInt_4byte)
    uint8_t insufficientData[] = {0x01, 0x00, 0x00};  // 小端序，只有3字节
    ParseResult insufficient_result = deserialize_NewMessage_bcd_6(
        insufficientData,
        sizeof(insufficientData),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(insufficient_result.is_success());
    ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);

    // 测试序列化时长度为0的情况
    NewMessage_bcd_6_Result original_data;
    original_data.unsignedInt_4byte = 0x00000001;
    original_data.bcd_1byte = "12";
    original_data.bcd_2byte = "1234";
    original_data.bcd_4byte = "12345678";
    original_data.bcd_8byte = "1234567890123456";
    
    uint8_t small_buffer[19];
    WriteResult small_buffer_result = serialize_NewMessage_bcd_6(
        original_data,
        small_buffer,
        0,
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_bcd_6(
        original_data,
        nullptr,
        sizeof(small_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试序列化时缓冲区不足的情况
    uint8_t tiny_buffer[10];
    WriteResult tiny_buffer_result = serialize_NewMessage_bcd_6(
        original_data,
        tiny_buffer,
        sizeof(tiny_buffer),
        ByteOrder::Little
    );
    ASSERT_FALSE(tiny_buffer_result.is_success());
    ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);

    // 测试序列化时BCD字符串长度超过限制
    {
        NewMessage_bcd_6_Result bad_data;
        bad_data.unsignedInt_4byte = 0x00000001;
        bad_data.bcd_1byte = "123";  // 1字节BCD只能表示2位数字，这里给了3位
        
        uint8_t buffer[19];
        WriteResult bcd_too_long_result = serialize_NewMessage_bcd_6(
            bad_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(bcd_too_long_result.is_success());
        ASSERT_EQ(bcd_too_long_result.code, ErrorCode::InvalidValue);
    }

    test_utils::test_pass("newmessage_bcd_6_error_handling");
    return true;
}

/**
 * 测试用例：测试默认字节序（ByteOrder::Little）
 */
bool test_newmessage_bcd_6_default_byte_order() {
    test_utils::test_begin("newmessage_bcd_6_default_byte_order");
    
    // 测试默认字节序（ByteOrder::Little）
    // 准备测试数据：0x01000000 (unsignedInt_4byte, 小端序) + 0x12 (1 byte BCD)
    std::vector<uint8_t> test_data = {
        0x01, 0x00, 0x00, 0x00,  // unsignedInt_4byte = 1 (小端序，默认)
        0x12,                     // bcd_1byte = "12"
        0x00, 0x00, //补充 2 字节 bcd_2byte 空数据
        0x00, 0x00, 0x00, 0x00, // 4字节BCD字段空数据
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 //补充 8字节BCD字段空数据
    };
    
    NewMessage_bcd_6_Result result;
    // 不指定字节序，应该使用默认的ByteOrder::Little
    ParseResult deserialize_result = deserialize_NewMessage_bcd_6(
        test_data.data(), test_data.size(), result);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(result.unsignedInt_4byte, 0x00000001);
    ASSERT_EQ(result.bcd_1byte, "12");
    
    // 测试序列化默认字节序
    uint8_t buffer[19] = {0};
    WriteResult serialize_result = serialize_NewMessage_bcd_6(
        result, buffer, sizeof(buffer));
    
    ASSERT_TRUE(serialize_result.is_success());
    // 检查unsignedInt_4byte是否是小端序
    ASSERT_EQ(buffer[0], 0x01);
    ASSERT_EQ(buffer[1], 0x00);
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    test_utils::test_pass("newmessage_bcd_6_default_byte_order");
    return true;
}