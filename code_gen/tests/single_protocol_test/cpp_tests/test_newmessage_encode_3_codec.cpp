// test_newmessage_encode_3_codec.cpp
// 大端序下，对1字节、2字节、4字节、8字节的编码字段进行测试，编码属性为有符号整数，取值可以为负数。但生成的代码中每个字段的数据类型还是无符号整型，所以这里还是采用正数测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_encode_3_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_encode_3 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种编码值的正常值情况下，序列化和反序列化功能是否正常（大端序）
 */
bool test_newmessage_encode_3_normal_values()
{
    test_utils::test_begin("newmessage_encode_3_normal_values (Big Endian)");

    // 1. 准备测试数据 (大端序)
    // encode_1byte: 1 (pause) -> 0x01
    // encode_2byte: 2 (exception) -> 0x0002
    // encode_4byte: 3 (allocate) -> 0x00000003
    // encode_8byte: 2 (black) -> 0x0000000000000002
    uint8_t test_data[] = {
        // encode_1byte (1 byte, big endian)
        0x01,
        
        // encode_2byte (2 bytes, big endian)
        0x00, 0x02,
        
        // encode_4byte (4 bytes, big endian)
        0x00, 0x00, 0x00, 0x03,
        
        // encode_8byte (8 bytes, big endian)
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x02
    };
    
    // 验证数组大小: 1 + 2 + 4 + 8 = 15字节
    static_assert(sizeof(test_data) == 15, "Test data should be 15 bytes");
    
    // 2. 执行反序列化
    NewMessage_encode_3_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_encode_3(
        test_data, sizeof(test_data), result, ByteOrder::Big);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.encode_1byte_value, 1ULL);
    ASSERT_EQ(result.encode_1byte_meaning, "pause");  // 0x01 -> pause
    
    ASSERT_EQ(result.encode_2byte_value, 2ULL);
    ASSERT_EQ(result.encode_2byte_meaning, "exception");  // 0x0002 -> exception
    
    ASSERT_EQ(result.encode_4byte_value, 3ULL);
    ASSERT_EQ(result.encode_4byte_meaning, "allocate");  // 0x00000003 -> allocate
    
    ASSERT_EQ(result.encode_8byte_value, 2ULL);
    ASSERT_EQ(result.encode_8byte_meaning, "black");  // 0x0000000000000002 -> black
    
    // 4. 执行序列化
    uint8_t output_buffer[sizeof(test_data)] = {0};
    WriteResult serialize_result = serialize_NewMessage_encode_3(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_encode_3_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_encode_3 在边界值情况下的序列化和反序列化（大端序）
 * 
 * 验证在各种编码值的所有可能取值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_encode_3_boundary_values()
{
    test_utils::test_begin("newmessage_encode_3_boundary_values (Big Endian)");

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        uint8_t test_data[15];  // 直接的大端序字节数组
        uint64_t expected_encode_1byte;     // 预期的encode_1byte值
        std::string expected_encode_1byte_meaning;  // 预期的encode_1byte含义
        uint64_t expected_encode_2byte;     // 预期的encode_2byte值
        std::string expected_encode_2byte_meaning;  // 预期的encode_2byte含义
        uint64_t expected_encode_4byte;     // 预期的encode_4byte值
        std::string expected_encode_4byte_meaning;  // 预期的encode_4byte含义
        uint64_t expected_encode_8byte;     // 预期的encode_8byte值
        std::string expected_encode_8byte_meaning;  // 预期的encode_8byte含义
    };
    
    TestCase test_cases[] = {
        // encode_1byte所有可能值 - 修正：0是start，1是pause，2是end
        {"encode_1byte start (0)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 0ULL, "red"},
         
        {"encode_1byte pause (1)",
         {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         1ULL, "pause", 0ULL, "online", 0ULL, "create", 0ULL, "red"},
         
        {"encode_1byte end (2)",
         {0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         2ULL, "end", 0ULL, "online", 0ULL, "create", 0ULL, "red"},
        
        // encode_2byte所有可能值 - 修正：0是online，1是offline，2是exception，3是unknown
        {"encode_2byte online (0)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 0ULL, "red"},
         
        {"encode_2byte offline (1)",
         {0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 1ULL, "offline", 0ULL, "create", 0ULL, "red"},
         
        {"encode_2byte exception (2)",
         {0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 2ULL, "exception", 0ULL, "create", 0ULL, "red"},
         
        {"encode_2byte unknown (3)",
         {0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 3ULL, "unknown", 0ULL, "create", 0ULL, "red"},
        
        // encode_4byte所有可能值 - 修正：0是create，1是destroy，2是operate，3是allocate
        {"encode_4byte create (0)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 0ULL, "red"},
         
        {"encode_4byte destroy (1)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 1ULL, "destroy", 0ULL, "red"},
         
        {"encode_4byte operate (2)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 2ULL, "operate", 0ULL, "red"},
         
        {"encode_4byte allocate (3)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 3ULL, "allocate", 0ULL, "red"},
        
        // encode_8byte所有可能值 - 修正：0是red，1是blue，2是black，3是white
        {"encode_8byte red (0)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 0ULL, "red"},
         
        {"encode_8byte blue (1)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 1ULL, "blue"},
         
        {"encode_8byte black (2)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 2ULL, "black"},
         
        {"encode_8byte white (3)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 3ULL, "white"},
        
        // 混合值测试 - 修正映射关系
        {"Mixed values - pause, exception, allocate, black",
         {0x01,                           // encode_1byte: pause (1)
          0x00, 0x02,                     // encode_2byte: exception (2)
          0x00, 0x00, 0x00, 0x03,         // encode_4byte: allocate (3)
          0x00, 0x00, 0x00, 0x00,         // encode_8byte: black (2)
          0x00, 0x00, 0x00, 0x02},
         1ULL, "pause", 2ULL, "exception", 3ULL, "allocate", 2ULL, "black"},
         
        {"Mixed values - end, unknown, operate, white",
         {0x02,                           // encode_1byte: end (2)
          0x00, 0x03,                     // encode_2byte: unknown (3)
          0x00, 0x00, 0x00, 0x02,         // encode_4byte: operate (2)
          0x00, 0x00, 0x00, 0x00,         // encode_8byte: white (3)
          0x00, 0x00, 0x00, 0x03},
         2ULL, "end", 3ULL, "unknown", 2ULL, "operate", 3ULL, "white"},
         
        {"Mixed values - start, offline, destroy, blue",
         {0x00,                           // encode_1byte: start (0)
          0x00, 0x01,                     // encode_2byte: offline (1)
          0x00, 0x00, 0x00, 0x01,         // encode_4byte: destroy (1)
          0x00, 0x00, 0x00, 0x00,         // encode_8byte: blue (1)
          0x00, 0x00, 0x00, 0x01},
         0ULL, "start", 1ULL, "offline", 1ULL, "destroy", 1ULL, "blue"},
    };
    
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 反序列化
        NewMessage_encode_3_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_encode_3(
            tc.test_data, sizeof(tc.test_data), result, ByteOrder::Big);
        
        // 添加调试信息
        if (!deserialize_result.is_success()) {
            std::cout << "  Deserialize failed: " << deserialize_result.message 
                      << " (error code: " << deserialize_result.code << ")" << std::endl;
        }
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(tc.test_data));
        
        // 2. 验证反序列化后的值
        ASSERT_EQ(result.encode_1byte_value, tc.expected_encode_1byte);
        ASSERT_EQ(result.encode_1byte_meaning, tc.expected_encode_1byte_meaning);
        ASSERT_EQ(result.encode_2byte_value, tc.expected_encode_2byte);
        ASSERT_EQ(result.encode_2byte_meaning, tc.expected_encode_2byte_meaning);
        ASSERT_EQ(result.encode_4byte_value, tc.expected_encode_4byte);
        ASSERT_EQ(result.encode_4byte_meaning, tc.expected_encode_4byte_meaning);
        ASSERT_EQ(result.encode_8byte_value, tc.expected_encode_8byte);
        ASSERT_EQ(result.encode_8byte_meaning, tc.expected_encode_8byte_meaning);
        
        // 3. 序列化
        uint8_t output_buffer[15] = {0};
        WriteResult serialize_result = serialize_NewMessage_encode_3(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(tc.test_data));
        
        // 4. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(tc.test_data, output_buffer, sizeof(tc.test_data));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_encode_3_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_encode_3 的未知值处理（大端序）
 * 
 * 验证当编码值不在已知映射范围内时，函数能够正确处理并返回"Unknown"
 */
bool test_newmessage_encode_3_unknown_values()
{
    test_utils::test_begin("newmessage_encode_3_unknown_values (Big Endian)");

    // 准备多组测试数据，包含未知值
    struct TestCase {
        const char* name;
        uint8_t test_data[15];  // 直接的大端序字节数组
        int8_t expected_encode_1byte;     // 预期的encode_1byte值
        std::string expected_encode_1byte_meaning;  // 预期的encode_1byte含义
        int16_t expected_encode_2byte;     // 预期的encode_2byte值
        std::string expected_encode_2byte_meaning;  // 预期的encode_2byte含义
        int32_t expected_encode_4byte;     // 预期的encode_4byte值
        std::string expected_encode_4byte_meaning;  // 预期的encode_4byte含义
        int64_t expected_encode_8byte;     // 预期的encode_8byte值
        std::string expected_encode_8byte_meaning;  // 预期的encode_8byte含义
    };
    
    TestCase test_cases[] = {
        // encode_1byte未知值（除了0, 1, 2之外的值）
        {"encode_1byte unknown value (3)",
         {0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         3ULL, "Unknown", 0ULL, "online", 0ULL, "create", 0ULL, "red"},
         
        // encode_2byte未知值（除了0, 1, 2, 3之外的值）
        {"encode_2byte unknown value (4)",
         {0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 4ULL, "Unknown", 0ULL, "create", 0ULL, "red"},
         
        // encode_4byte未知值（除了0, 1, 2, 3之外的值）
        {"encode_4byte unknown value (4)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
         0ULL, "start", 0ULL, "online", 4ULL, "Unknown", 0ULL, "red"},
         
        // encode_8byte未知值（除了0, 1, 2, 3之外的值）
        {"encode_8byte unknown value (4)",
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04},
         0ULL, "start", 0ULL, "online", 0ULL, "create", 4ULL, "Unknown"},
         
        // 所有字段都是未知值
        {"All unknown values",
         {0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04},
         3ULL, "Unknown", 4ULL, "Unknown", 4ULL, "Unknown", 4ULL, "Unknown"},
         
        // 边界最大值测试
        {"Max value for each field",
         {0x7F,                           // encode_1byte: 127 (int8_t max)
          0x7F, 0xFF,                     // encode_2byte: 32767 (int16_t max)
          0x7F, 0xFF, 0xFF, 0xFF,         // encode_4byte: 2147483647 (int32_t max)
          0x7F, 0xFF, 0xFF, 0xFF,         // encode_8byte (first 4 bytes): 0x7FFFFFFFFFFFFFFF (int64_t max)
          0xFF, 0xFF, 0xFF, 0xFF},       // encode_8byte (last 4 bytes)
         127ULL, "Unknown", 32767ULL, "Unknown", 2147483647ULL, "Unknown", 9223372036854775807ULL, "Unknown"
        },
    };
    for (const auto& tc : test_cases) {
        std::cout << "  Testing: " << tc.name << std::endl;
        
        // 1. 反序列化
        NewMessage_encode_3_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_encode_3(
            tc.test_data, sizeof(tc.test_data), result, ByteOrder::Big);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(tc.test_data));
        
        // 2. 验证反序列化后的值
        ASSERT_EQ(result.encode_1byte_value, tc.expected_encode_1byte);
        ASSERT_EQ(result.encode_1byte_meaning, tc.expected_encode_1byte_meaning);
        ASSERT_EQ(result.encode_2byte_value, tc.expected_encode_2byte);
        ASSERT_EQ(result.encode_2byte_meaning, tc.expected_encode_2byte_meaning);
        ASSERT_EQ(result.encode_4byte_value, tc.expected_encode_4byte);
        ASSERT_EQ(result.encode_4byte_meaning, tc.expected_encode_4byte_meaning);
        ASSERT_EQ(result.encode_8byte_value, tc.expected_encode_8byte);
        ASSERT_EQ(result.encode_8byte_meaning, tc.expected_encode_8byte_meaning);
        
        // 3. 序列化
        uint8_t output_buffer[15] = {0};
        WriteResult serialize_result = serialize_NewMessage_encode_3(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(tc.test_data));
        
        // 4. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(tc.test_data, output_buffer, sizeof(tc.test_data));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_encode_3_unknown_values");
    return true;
}

/**
 * @brief 测试 NewMessage_encode_3 的错误处理（大端序）
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_encode_3_error_handling()
{
    test_utils::test_begin("newmessage_encode_3_error_handling (Big Endian)");

    // 测试反序列化时数据长度不足
    {
        uint8_t short_buffer[10] = {0};  // 缓冲区小于协议长度 (15字节)
        NewMessage_encode_3_Result result_data;
        ParseResult short_result = deserialize_NewMessage_encode_3(
            short_buffer,
            sizeof(short_buffer),  // 只有10字节
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(short_result.is_success());
        ASSERT_EQ(short_result.code, ErrorCode::InsufficientData);
    }
    
    // 测试反序列化时数据为空的情况
    {
        NewMessage_encode_3_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_encode_3(
            nullptr,
            15,
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
    }
    
    // 测试反序列化时长度为0的情况
    {
        uint8_t buffer[15] = {0};
        NewMessage_encode_3_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_encode_3(
            buffer,
            0,
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
    }
    
    // 测试序列化时缓冲区不足
    {
        NewMessage_encode_3_Result original_data;
        original_data.encode_1byte_value = 1;
        original_data.encode_1byte_meaning = "pause";
        original_data.encode_2byte_value = 2;
        original_data.encode_2byte_meaning = "exception";
        original_data.encode_4byte_value = 3;
        original_data.encode_4byte_meaning = "allocate";
        original_data.encode_8byte_value = 2;
        original_data.encode_8byte_meaning = "black";

        uint8_t small_buffer[10];  // 缓冲区大小不足

        WriteResult small_buffer_result = serialize_NewMessage_encode_3(
            original_data,
            small_buffer,
            sizeof(small_buffer),  // 只有10字节，小于需要的15字节
            ByteOrder::Big
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
    }
    
    // 测试序列化时缓冲区为空的情况
    {
        NewMessage_encode_3_Result original_data;
        original_data.encode_1byte_value = 1;
        original_data.encode_1byte_meaning = "pause";
        original_data.encode_2byte_value = 2;
        original_data.encode_2byte_meaning = "exception";
        original_data.encode_4byte_value = 3;
        original_data.encode_4byte_meaning = "allocate";
        original_data.encode_8byte_value = 2;
        original_data.encode_8byte_meaning = "black";

        WriteResult null_buffer_result = serialize_NewMessage_encode_3(
            original_data,
            nullptr,
            15,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
    }
    
    // 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_encode_3_Result original_data;
        original_data.encode_1byte_value = 1;
        original_data.encode_1byte_meaning = "pause";
        original_data.encode_2byte_value = 2;
        original_data.encode_2byte_meaning = "exception";
        original_data.encode_4byte_value = 3;
        original_data.encode_4byte_meaning = "allocate";
        original_data.encode_8byte_value = 2;
        original_data.encode_8byte_meaning = "black";

        uint8_t buffer[15];

        WriteResult zero_buffer_result = serialize_NewMessage_encode_3(
            original_data,
            buffer,
            0,
            ByteOrder::Big
        );
        ASSERT_FALSE(zero_buffer_result.is_success());
        ASSERT_EQ(zero_buffer_result.code, ErrorCode::BufferOverflow);
    }
    
    // 测试使用默认字节序（应该是ByteOrder::Big）
    {
        uint8_t test_data[] = {
            0x01,                           // encode_1byte: pause
            0x00, 0x02,                     // encode_2byte: exception
            0x00, 0x00, 0x00, 0x03,         // encode_4byte: allocate
            0x00, 0x00, 0x00, 0x00,         // encode_8byte: black
            0x00, 0x00, 0x00, 0x02
        };
        
        NewMessage_encode_3_Result result;
        // 使用默认字节序（不指定，应该使用ByteOrder::Big）
        ParseResult deserialize_result = deserialize_NewMessage_encode_3(
            test_data, sizeof(test_data), result);
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证反序列化结果
        ASSERT_EQ(result.encode_1byte_value, 1ULL);
        ASSERT_EQ(result.encode_1byte_meaning, "pause");
        ASSERT_EQ(result.encode_2byte_value, 2ULL);
        ASSERT_EQ(result.encode_2byte_meaning, "exception");
        ASSERT_EQ(result.encode_4byte_value, 3ULL);
        ASSERT_EQ(result.encode_4byte_meaning, "allocate");
        ASSERT_EQ(result.encode_8byte_value, 2ULL);
        ASSERT_EQ(result.encode_8byte_meaning, "black");
    }

    test_utils::test_pass("newmessage_encode_3_error_handling");
    return true;
}