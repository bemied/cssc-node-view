// test_newmessage_bitfield_4_codec.cpp
// 小端序下，对1字节、2字节的位域进行有效性条件设置测试。对于1字节位域：字段名称为process，0表示start、1表示end；对于2字节位域：字段名称为status，0表示online、1表示offline、2表示exception、3表示unknown。由于位域字段作为有效性条件，会导致生成的代码报错，所以这里采用无符号整数作为有效性条件。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_bitfield_4_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_1byte = 1 (should parse bitfield_1byte)
 */
bool test_newmessage_bitfield_4_1byte_equals_1() {
    test_utils::test_begin("newmessage_bitfield_4_1byte_equals_1 (Little Endian)");
    
    // 准备测试数据：0x01 (unsignedInt_1byte) + 0x01 (bitfield_1byte, process=end)
    std::vector<uint8_t> test_data = {
        0x01,  // unsignedInt_1byte = 1 (小端序，单字节无区别)
        0x01,  // bitfield_1byte: 二进制 00000001, process=1 (end)
        0x00, 0x00  // bitfield_2byte: 不应该解析，保持默认值0
    };
    
    NewMessage_bitfield_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bitfield_4(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bitfield_4_serialized_size(result));  // 1 + 1 = 2 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.bitfield_1byte.process, 1ULL);        // process=1 (end)
    ASSERT_EQ(result.bitfield_1byte.process_meaning, "end");
    ASSERT_EQ(result.bitfield_2byte.status, 0ULL);         // 不应该解析，保持默认值0
    ASSERT_EQ(result.bitfield_2byte.status_meaning, "");   // 不应该解析，保持默认空字符串
    
    // 验证序列化
    uint8_t buffer[4] = {0};  // 总大小：1 + 1 + 2 = 4
    WriteResult serialize_result = serialize_NewMessage_bitfield_4(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 4);
    
    // 验证序列化后的数据（小端序）
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x01);
    
    // bitfield_1byte (1 byte)
    ASSERT_EQ(buffer[1], 0x01);  // process=1 (end)
    
    // bitfield_2byte (2 bytes) - 由于反序列化时未解析，序列化时应为0
    ASSERT_EQ(buffer[2], 0x00);
    ASSERT_EQ(buffer[3], 0x00);
    
    test_utils::test_pass("newmessage_bitfield_4_1byte_equals_1");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 2 (should parse bitfield_2byte)
 */
bool test_newmessage_bitfield_4_1byte_equals_2() {
    test_utils::test_begin("newmessage_bitfield_4_1byte_equals_2 (Little Endian)");
    
    // 准备测试数据：0x02 (unsignedInt_1byte) + 0x02 0x00 (bitfield_2byte, status=exception)
    // 小端序：低字节在前
    std::vector<uint8_t> test_data = {
        0x02,        // unsignedInt_1byte = 2 (小端序)
        0x00,// bitfield_1byte: 不应该解析，保持默认值0
        0x02, 0x00   // bitfield_2byte: 小端序 0x0002，status=2 (exception)
    };
    
    NewMessage_bitfield_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bitfield_4(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bitfield_4_serialized_size(result));  // 1 + 2 = 3 bytes
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x02);
    ASSERT_EQ(result.bitfield_1byte.process, 0ULL);            // 不应该解析，保持默认值0
    ASSERT_EQ(result.bitfield_1byte.process_meaning, "");      // 不应该解析，保持默认空字符串
    ASSERT_EQ(result.bitfield_2byte.status, 2ULL);             // status=2 (exception)
    ASSERT_EQ(result.bitfield_2byte.status_meaning, "exception");
    
    // 验证序列化
    uint8_t buffer[4] = {0};
    WriteResult serialize_result = serialize_NewMessage_bitfield_4(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 4);
    
    // 验证序列化后的数据（小端序）
    // unsignedInt_1byte
    ASSERT_EQ(buffer[0], 0x02);
    
    // bitfield_1byte (1 byte) - 由于反序列化时未解析，序列化时应为0
    ASSERT_EQ(buffer[1], 0x00);
    
    // bitfield_2byte (2 bytes，小端序)
    ASSERT_EQ(buffer[2], 0x02);  // 低字节
    ASSERT_EQ(buffer[3], 0x00);  // 高字节
    
    test_utils::test_pass("newmessage_bitfield_4_1byte_equals_2");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 其他值 (should not parse any bitfield)
 */
bool test_newmessage_bitfield_4_1byte_other_value() {
    test_utils::test_begin("newmessage_bitfield_4_1byte_other_value (Little Endian)");
    
    // 准备测试数据：只有 unsignedInt_1byte
    std::vector<uint8_t> test_data = {
        0x03,  // unsignedInt_1byte = 3
        0x00,  // bitfield_1byte: 不应该解析，保持默认值0
        0x00, 0x00  // bitfield_2byte: 不应该解析，保持默认值0
    };
    
    NewMessage_bitfield_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bitfield_4(
        test_data.data(), test_data.size(), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bitfield_4_serialized_size(result));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x03);
    ASSERT_EQ(result.bitfield_1byte.process, 0ULL);        // 不应该解析，保持默认值0
    ASSERT_EQ(result.bitfield_1byte.process_meaning, "");  // 不应该解析，保持默认空字符串
    ASSERT_EQ(result.bitfield_2byte.status, 0ULL);         // 不应该解析，保持默认值0
    ASSERT_EQ(result.bitfield_2byte.status_meaning, "");   // 不应该解析，保持默认空字符串
    
    // 验证序列化
    uint8_t buffer[4] = {0};
    WriteResult serialize_result = serialize_NewMessage_bitfield_4(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 4);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x03);  // unsignedInt_1byte
    
    // 所有位域字段应该被填充为0
    for (int i = 1; i < 4; i++) {
        ASSERT_EQ(buffer[i], 0x00);
    }
    
    test_utils::test_pass("newmessage_bitfield_4_1byte_other_value");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 1，测试bitfield_1byte的各种取值
 */
bool test_newmessage_bitfield_4_bitfield_1byte_variations() {
    test_utils::test_begin("newmessage_bitfield_4_bitfield_1byte_variations (Little Endian)");
    
    struct TestCase {
        const char* name;
        uint8_t unsignedInt_1byte;
        uint8_t bitfield_1byte_raw;
        uint64_t expected_process;
        std::string expected_process_meaning;
        uint8_t bitfield_2byte_high;
        uint8_t bitfield_2byte_low;
    };
    
    TestCase test_cases[] = {
        {"Process start", 0x01, 0x00, 0ULL, "start", 0x00, 0x00},
        {"Process end", 0x01, 0x01, 1ULL, "end", 0x00, 0x00},
        {"Process undefined (value 2)", 0x01, 0x02, 2ULL, "", 0x00, 0x00},  // 超出定义范围的值，含义为空
        {"Process undefined (value 3)", 0x01, 0x03, 3ULL, "", 0x00, 0x00},
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 准备测试数据
        std::vector<uint8_t> test_data = {
            tc.unsignedInt_1byte,
            tc.bitfield_1byte_raw,
            tc.bitfield_2byte_high, 
            tc.bitfield_2byte_low
        };
        
        NewMessage_bitfield_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bitfield_4(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bitfield_4_serialized_size(result));
        
        // 验证字段值
        ASSERT_EQ(result.unsignedInt_1byte, tc.unsignedInt_1byte);
        ASSERT_EQ(result.bitfield_1byte.process, tc.expected_process);
        ASSERT_EQ(result.bitfield_1byte.process_meaning, tc.expected_process_meaning);
        
        // 验证序列化
        uint8_t buffer[4] = {0};
        WriteResult serialize_result = serialize_NewMessage_bitfield_4(
            result, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 4);
        
        // 验证序列化后的数据
        ASSERT_EQ(buffer[0], tc.unsignedInt_1byte);
        // 只保留低2位（process位段）
        ASSERT_EQ(buffer[1], tc.bitfield_1byte_raw & 0x03);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_bitfield_4_bitfield_1byte_variations");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 2，测试bitfield_2byte的各种取值（小端序）
 */
bool test_newmessage_bitfield_4_bitfield_2byte_variations() {
    test_utils::test_begin("newmessage_bitfield_4_bitfield_2byte_variations (Little Endian)");
    
    struct TestCase {
        const char* name;
        uint8_t unsignedInt_1byte;
        uint8_t bitfield_2byte_raw;
        uint8_t bitfield_2byte_low;   // 小端序：低字节在前
        uint8_t bitfield_2byte_high;  // 小端序：高字节在后
        uint64_t expected_status;
        std::string expected_status_meaning;
    };
    
    TestCase test_cases[] = {
        {"Status online", 0x02, 0x00, 0x00, 0x00, 0ULL, "online"},
        {"Status offline", 0x02, 0x00, 0x01, 0x00, 1ULL, "offline"},
        {"Status exception", 0x02, 0x00, 0x02, 0x00, 2ULL, "exception"},
        {"Status unknown", 0x02, 0x00, 0x03, 0x00, 3ULL, "unknown"},
        {"Status undefined (value 4)", 0x02, 0x00, 0x04, 0x00, 4ULL, ""},  // 超出定义范围的值，含义为空
        {"Status with reserved bits (low byte)", 0x02, 0x00, 0xF3, 0x00, 3ULL, "unknown"},  // 低字节高4位有值
        {"Status with reserved bits (high byte)", 0x02, 0x00, 0x03, 0xFF, 3ULL, "unknown"},  // 高字节有值
        {"Status with all reserved bits", 0x02, 0x00, 0xF3, 0xFF, 3ULL, "unknown"},  // 高低字节都有保留位
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 准备测试数据（小端序）
        std::vector<uint8_t> test_data = {
            tc.unsignedInt_1byte,
            tc.bitfield_2byte_raw,
            tc.bitfield_2byte_low,   // 低字节在前
            tc.bitfield_2byte_high   // 高字节在后
        };
        
        NewMessage_bitfield_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bitfield_4(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_bitfield_4_serialized_size(result));
        
        // 验证字段值
        ASSERT_EQ(result.unsignedInt_1byte, tc.unsignedInt_1byte);
        ASSERT_EQ(result.bitfield_2byte.status, tc.expected_status);
        ASSERT_EQ(result.bitfield_2byte.status_meaning, tc.expected_status_meaning);
        
        // 验证序列化
        uint8_t buffer[4] = {0};
        WriteResult serialize_result = serialize_NewMessage_bitfield_4(
            result, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 4);
        
        // 验证序列化后的数据（小端序）
        ASSERT_EQ(buffer[0], tc.unsignedInt_1byte);
        // bitfield_2byte: 只保留低4位（status位段）
        // 组合成16位整数（小端序：buffer[2]是低字节，buffer[3]是高字节）
        uint16_t original_value = (static_cast<uint16_t>(tc.bitfield_2byte_high) << 8) | tc.bitfield_2byte_low;
        uint16_t expected_value = original_value & 0x000F;
        ASSERT_EQ(buffer[2], expected_value & 0xFF);         // 低字节
        ASSERT_EQ(buffer[3], (expected_value >> 8) & 0xFF);  // 高字节
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_bitfield_4_bitfield_2byte_variations");
    return true;
}

/**
 * @brief 测试 NewMessage_bitfield_4 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_bitfield_4_error_handling() {
    test_utils::test_begin("newmessage_bitfield_4_error_handling (Little Endian)");

    // 测试反序列化时数据为空的情况
    {
        NewMessage_bitfield_4_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_bitfield_4(
            nullptr,
            4,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
    }

    // 测试反序列化时长度为0的情况
    {
        uint8_t buffer[4];
        NewMessage_bitfield_4_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_bitfield_4(
            buffer,
            0,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
    }

    // 测试反序列化时数据不足的情况 (只有0字节，不够1字节的unsignedInt_1byte)
    {
        uint8_t insufficientData[] = {};
        NewMessage_bitfield_4_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_bitfield_4(
            insufficientData,
            0,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
    }

    // 测试反序列化时数据不足的情况 (unsignedInt_1byte=1，但没有bitfield_1byte)
    {
        uint8_t test_data[] = {0x01};  // 只有unsignedInt_1byte，没有bitfield_1byte
        NewMessage_bitfield_4_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_bitfield_4(
            test_data,
            sizeof(test_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
    }

    // 测试反序列化时数据不足的情况 (unsignedInt_1byte=2，但bitfield_2byte不完整)
    {
        uint8_t test_data[] = {0x02, 0x02};  // 只有unsignedInt_1byte和bitfield_2byte的低字节
        NewMessage_bitfield_4_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_bitfield_4(
            test_data,
            sizeof(test_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
    }

    // 测试序列化时缓冲区为空的情况
    {
        NewMessage_bitfield_4_Result original_data;
        original_data.unsignedInt_1byte = 0x01;
        original_data.bitfield_1byte.process = 1;
        original_data.bitfield_1byte.process_meaning = "end";
        
        WriteResult null_buffer_result = serialize_NewMessage_bitfield_4(
            original_data,
            nullptr,
            4,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
    }

    // 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_bitfield_4_Result original_data;
        original_data.unsignedInt_1byte = 0x01;
        original_data.bitfield_1byte.process = 1;
        original_data.bitfield_1byte.process_meaning = "end";
        
        uint8_t buffer[4];
        WriteResult zero_buffer_result = serialize_NewMessage_bitfield_4(
            original_data,
            buffer,
            0,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_buffer_result.is_success());
        ASSERT_EQ(zero_buffer_result.code, ErrorCode::BufferOverflow);
    }

    // 测试序列化时缓冲区不足的情况
    {
        NewMessage_bitfield_4_Result original_data;
        original_data.unsignedInt_1byte = 0x01;
        original_data.bitfield_1byte.process = 1;
        original_data.bitfield_1byte.process_meaning = "end";
        
        uint8_t small_buffer[3];  // 需要4字节，只有3字节
        WriteResult small_buffer_result = serialize_NewMessage_bitfield_4(
            original_data,
            small_buffer,
            sizeof(small_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
    }

    test_utils::test_pass("newmessage_bitfield_4_error_handling");
    return true;
}