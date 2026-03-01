// test_newmessage_bitfield_2_codec.cpp
// 小端序下，对1字节、2字节的位域进行测试。对于1字节位域：字段名称为process，0表示start、1表示end；对于2字节位域：字段名称为status，0表示online、1表示offline、2表示exception、3表示unknown。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_bitfield_2_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_bitfield_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种位域值的正常值情况下，序列化和反序列化功能是否正常（小端序）
 */
bool test_newmessage_bitfield_2_normal_values()
{
    test_utils::test_begin("newmessage_bitfield_2_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // bitfield_1byte: process=1 (end) -> 二进制: 01 -> 0x01
    // bitfield_2byte: status=2 (exception) -> 二进制: 0010 -> 0x0002 (小端序: 0x02 0x00)
    uint8_t test_data[] = {
        // bitfield_1byte (1 byte, little endian)
        0x01,
        // bitfield_2byte (2 bytes, little endian)
        0x02, 0x00
    };
    
    // 验证数组大小
    static_assert(sizeof(test_data) == 3, "Test data should be 3 bytes");
    
    // 2. 执行反序列化
    NewMessage_bitfield_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_bitfield_2(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.bitfield_1byte.process, 1ULL);
    ASSERT_EQ(result.bitfield_1byte.process_meaning, "end");
    
    ASSERT_EQ(result.bitfield_2byte.status, 2ULL);
    ASSERT_EQ(result.bitfield_2byte.status_meaning, "exception");
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_bitfield_2(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_bitfield_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_bitfield_2 在边界值情况下的序列化和反序列化（小端序）
 * 
 * 验证在各种位域值的所有可能取值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_bitfield_2_boundary_values()
{
    test_utils::test_begin("newmessage_bitfield_2_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        uint8_t test_data[3];  // 直接的小端序字节数组
        uint64_t expected_process;     // 预期的process值
        std::string expected_process_meaning;  // 预期的process含义
        uint64_t expected_status;      // 预期的status值
        std::string expected_status_meaning;   // 预期的status含义
    };
    
    TestCase test_cases[] = {
        // 最小值
        {"All zeros - process start, status online", 
         {0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online"},
        
        // process = 0 (start), status = 1 (offline)
        {"Process start, status offline",
         {0x00, 0x01, 0x00},
         0ULL, "start", 1ULL, "offline"},
        
        // process = 0 (start), status = 2 (exception)
        {"Process start, status exception",
         {0x00, 0x02, 0x00},
         0ULL, "start", 2ULL, "exception"},
        
        // process = 0 (start), status = 3 (unknown)
        {"Process start, status unknown",
         {0x00, 0x03, 0x00},
         0ULL, "start", 3ULL, "unknown"},
        
        // process = 1 (end), status = 0 (online)
        {"Process end, status online",
         {0x01, 0x00, 0x00},
         1ULL, "end", 0ULL, "online"},
        
        // process = 1 (end), status = 1 (offline)
        {"Process end, status offline",
         {0x01, 0x01, 0x00},
         1ULL, "end", 1ULL, "offline"},
        
        // process = 1 (end), status = 2 (exception)
        {"Process end, status exception",
         {0x01, 0x02, 0x00},
         1ULL, "end", 2ULL, "exception"},
        
        // process = 1 (end), status = 3 (unknown)
        {"Process end, status unknown",
         {0x01, 0x03, 0x00},
         1ULL, "end", 3ULL, "unknown"},
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 反序列化
        NewMessage_bitfield_2_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bitfield_2(
            tc.test_data, sizeof(tc.test_data), result, ByteOrder::Little);
        
        // 添加调试信息
        if (!deserialize_result.is_success()) {
            std::cout << "  Deserialize failed: " << deserialize_result.message 
                      << " (error code: " << deserialize_result.code << ")" << std::endl;
        }
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(tc.test_data));
        
        // 2. 验证反序列化后的值
        ASSERT_EQ(result.bitfield_1byte.process, tc.expected_process);
        ASSERT_EQ(result.bitfield_1byte.process_meaning, tc.expected_process_meaning);
        ASSERT_EQ(result.bitfield_2byte.status, tc.expected_status);
        ASSERT_EQ(result.bitfield_2byte.status_meaning, tc.expected_status_meaning);
        
        // 3. 序列化
        uint8_t output_buffer[3] = {0};
        WriteResult serialize_result = serialize_NewMessage_bitfield_2(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(tc.test_data));
        
        // 4. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(tc.test_data, output_buffer, sizeof(tc.test_data));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_bitfield_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_bitfield_2 在保留位有值的情况下的序列化和反序列化（小端序）
 * 
 * 验证当位域中的保留位（未使用的位）有值时，解析器能够正确忽略这些位
 */
bool test_newmessage_bitfield_2_reserved_bits()
{
    test_utils::test_begin("newmessage_bitfield_2_reserved_bits (Little Endian)");

    // 准备多组测试数据，包含保留位设置
    struct TestCase {
        const char* name;
        uint8_t test_data[3];  // 直接的小端序字节数组
        uint64_t expected_process;     // 预期的process值
        std::string expected_process_meaning;  // 预期的process含义
        uint64_t expected_status;      // 预期的status值
        std::string expected_status_meaning;   // 预期的status含义
    };
    
    TestCase test_cases[] = {
        // process位域的高6位有值，但应该被忽略
        {"Process start with reserved bits set in bitfield_1byte",
         {0xFC, 0x00, 0x00},  // 0xFC = 11111100，低2位是00 (start)
         0ULL, "start", 0ULL, "online"},
        
        // process位域的高6位有值，process=end
        {"Process end with reserved bits set in bitfield_1byte",
         {0xFD, 0x00, 0x00},  // 0xFD = 11111101，低2位是01 (end)
         1ULL, "end", 0ULL, "online"},
        
        // status位域的高12位有值，但应该被忽略
        {"Status exception with reserved bits set in bitfield_2byte",
         {0x00, 0xF2, 0xFF},  // 小端序：低字节是0xF2，高字节是0xFF，组合成0xFFF2，低4位是0010 (exception)
         0ULL, "start", 2ULL, "exception"},
        
        // status位域的高12位有值，status=unknown
        {"Status unknown with reserved bits set in bitfield_2byte",
         {0x00, 0xF3, 0xFF},  // 小端序：低字节是0xF3，高字节是0xFF，组合成0xFFF3，低4位是0011 (unknown)
         0ULL, "start", 3ULL, "unknown"},
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 反序列化
        NewMessage_bitfield_2_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_bitfield_2(
            tc.test_data, sizeof(tc.test_data), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(tc.test_data));
        
        // 2. 验证反序列化后的值
        ASSERT_EQ(result.bitfield_1byte.process, tc.expected_process);
        ASSERT_EQ(result.bitfield_1byte.process_meaning, tc.expected_process_meaning);
        ASSERT_EQ(result.bitfield_2byte.status, tc.expected_status);
        ASSERT_EQ(result.bitfield_2byte.status_meaning, tc.expected_status_meaning);
        
        // 3. 序列化
        uint8_t output_buffer[3] = {0};
        WriteResult serialize_result = serialize_NewMessage_bitfield_2(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(tc.test_data));
        
        // 4. 验证序列化后的数据
        // 注意：序列化时只保留了我们关心的位，所以输出可能与原始输入不同
        // 创建期望的输出数据：只保留我们关心的位
        uint8_t expected_output[3] = {0};
        
        // bitfield_1byte: 只保留低2位
        expected_output[0] = tc.test_data[0] & 0x03;
        
        // bitfield_2byte: 只保留低4位
        // 小端序处理：先组合成16位整数，然后取低4位，再写回小端序
        uint16_t status_bits = (static_cast<uint16_t>(tc.test_data[2]) << 8) | tc.test_data[1];
        status_bits = status_bits & 0x000F;
        expected_output[1] = status_bits & 0xFF;  // 低字节
        expected_output[2] = (status_bits >> 8) & 0xFF;  // 高字节
        
        ASSERT_MEM_EQ(expected_output, output_buffer, sizeof(expected_output));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_bitfield_2_reserved_bits");
    return true;
}

/**
 * @brief 测试 NewMessage_bitfield_2 的位域值映射（小端序）
 * 
 * 验证位域值的含义映射是否正确
 */
bool test_newmessage_bitfield_2_value_mapping()
{
    test_utils::test_begin("newmessage_bitfield_2_value_mapping (Little Endian)");

    // 测试多个值映射用例
    struct MappingTestCase {
        const char* name;
        uint64_t process_value;
        std::string expected_process_meaning;
        uint64_t status_value;
        std::string expected_status_meaning;
    };
    
    MappingTestCase mapping_cases[] = {
        {"Process start, status online",
         0ULL, "start", 0ULL, "online"},
        
        {"Process end, status offline",
         1ULL, "end", 1ULL, "offline"},
        
        {"Process start, status exception",
         0ULL, "start", 2ULL, "exception"},
        
        {"Process end, status unknown",
         1ULL, "end", 3ULL, "unknown"},
        
        {"Process undefined value (should be empty)",
         2ULL, "", 4ULL, ""},  // 超出定义范围的值，含义应该为空字符串
        
        {"Process undefined value, status also undefined",
         3ULL, "", 5ULL, ""},  // 超出定义范围的值
    };
    
    for (const auto& tc : mapping_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 创建结构体并设置值
        NewMessage_bitfield_2_Result input;
        input.bitfield_1byte.process = tc.process_value;
        input.bitfield_2byte.status = tc.status_value;
        
        // 2. 序列化
        uint8_t buffer[3] = {0};
        WriteResult serialize_result = serialize_NewMessage_bitfield_2(
            input, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 3);
        
        // 3. 反序列化
        NewMessage_bitfield_2_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_bitfield_2(
            buffer, sizeof(buffer), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, 3);
        
        // 4. 验证数据一致性
        ASSERT_EQ(output.bitfield_1byte.process, input.bitfield_1byte.process);
        ASSERT_EQ(output.bitfield_1byte.process_meaning, tc.expected_process_meaning);
        ASSERT_EQ(output.bitfield_2byte.status, input.bitfield_2byte.status);
        ASSERT_EQ(output.bitfield_2byte.status_meaning, tc.expected_status_meaning);
        
        // 5. 验证序列化后的原始值是否正确（小端序）
        // 检查bitfield_1byte字段
        uint8_t serialized_bitfield_1byte = buffer[0];
        uint8_t expected_bitfield_1byte = static_cast<uint8_t>(tc.process_value & 0x03);
        ASSERT_EQ(serialized_bitfield_1byte, expected_bitfield_1byte);
        
        // 检查bitfield_2byte字段（小端序）
        uint16_t serialized_bitfield_2byte = (static_cast<uint16_t>(buffer[2]) << 8) | buffer[1];
        uint16_t expected_bitfield_2byte = static_cast<uint16_t>(tc.status_value & 0x0F);
        ASSERT_EQ(serialized_bitfield_2byte, expected_bitfield_2byte);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_bitfield_2_value_mapping");
    return true;
}

/**
 * @brief 测试 NewMessage_bitfield_2 的错误处理（小端序）
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_bitfield_2_error_handling()
{
    test_utils::test_begin("newmessage_bitfield_2_error_handling (Little Endian)");

    // 测试反序列化时数据长度不足
    {
        uint8_t short_buffer[2] = {0};  // 缓冲区小于协议长度 (3字节)
        NewMessage_bitfield_2_Result result_data;
        ParseResult short_result = deserialize_NewMessage_bitfield_2(
            short_buffer,
            sizeof(short_buffer),  // 只有2字节
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(short_result.is_success());
        ASSERT_EQ(short_result.code, ErrorCode::InsufficientData);
    }
    
    // 测试反序列化时数据为空的情况
    {
        NewMessage_bitfield_2_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_bitfield_2(
            nullptr,
            3,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
    }
    
    // 测试反序列化时长度为0的情况
    {
        uint8_t buffer[3] = {0};
        NewMessage_bitfield_2_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_bitfield_2(
            buffer,
            0,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
    }
    
    // 测试序列化时缓冲区不足
    {
        NewMessage_bitfield_2_Result original_data;
        original_data.bitfield_1byte.process = 1;
        original_data.bitfield_1byte.process_meaning = "end";
        original_data.bitfield_2byte.status = 2;
        original_data.bitfield_2byte.status_meaning = "exception";

        uint8_t small_buffer[2];  // 缓冲区大小不足

        WriteResult small_buffer_result = serialize_NewMessage_bitfield_2(
            original_data,
            small_buffer,
            sizeof(small_buffer),  // 只有2字节，小于需要的3字节
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
    }
    
    // 测试序列化时缓冲区为空的情况
    {
        NewMessage_bitfield_2_Result original_data;
        original_data.bitfield_1byte.process = 1;
        original_data.bitfield_1byte.process_meaning = "end";
        original_data.bitfield_2byte.status = 2;
        original_data.bitfield_2byte.status_meaning = "exception";

        WriteResult null_buffer_result = serialize_NewMessage_bitfield_2(
            original_data,
            nullptr,
            3,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
    }
    
    // 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_bitfield_2_Result original_data;
        original_data.bitfield_1byte.process = 1;
        original_data.bitfield_1byte.process_meaning = "end";
        original_data.bitfield_2byte.status = 2;
        original_data.bitfield_2byte.status_meaning = "exception";

        uint8_t buffer[3];

        WriteResult zero_buffer_result = serialize_NewMessage_bitfield_2(
            original_data,
            buffer,
            0,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_buffer_result.is_success());
        ASSERT_EQ(zero_buffer_result.code, ErrorCode::BufferOverflow);
    }
    
    // 测试使用默认字节序（应该是ByteOrder::Little）
    {
        uint8_t test_data[] = {0x01, 0x02, 0x00};  // process=end, status=exception (小端序)
        
        NewMessage_bitfield_2_Result result;
        // 使用默认字节序（不指定，应该使用ByteOrder::Little）
        ParseResult deserialize_result = deserialize_NewMessage_bitfield_2(
            test_data, sizeof(test_data), result);
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证反序列化结果
        ASSERT_EQ(result.bitfield_1byte.process, 1ULL);
        ASSERT_EQ(result.bitfield_1byte.process_meaning, "end");
        ASSERT_EQ(result.bitfield_2byte.status, 2ULL);
        ASSERT_EQ(result.bitfield_2byte.status_meaning, "exception");
    }

    test_utils::test_pass("newmessage_bitfield_2_error_handling");
    return true;
}