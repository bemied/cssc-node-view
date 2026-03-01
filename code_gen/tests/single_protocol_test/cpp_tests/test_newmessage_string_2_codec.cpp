// test_newmessage_string_2_codec.cpp
// 小端序下，对定长字符串进行字符编码测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include "newmessage_string_2_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_string_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_string_2_normal_values()
{
    test_utils::test_begin("newmessage_string_2_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序，但字符串是按字节顺序存储，没有字节序影响)
    // 定长字符串：UTF8(5字节)、GBK(10字节)、ASCII(15字节)、GB2312(20字节)
    uint8_t test_data[] = {
        // string_fixed_length_UTF8 (5 bytes)
        'H', 'e', 'l', 'l', 'o',
        
        // string_fixed_length_GBK (10 bytes)
        'G', 'B', 'K', '_', 'T', 'e', 's', 't', 0x00, 0x00,
        
        // string_fixed_length_ASCII (15 bytes)
        'A', 'S', 'C', 'I', 'I', '_', 'S', 't', 'r', 'i', 'n', 'g', '_', 'T', 'T',
        
        // string_fixed_length_GB2312 (20 bytes)
        'G', 'B', '2', '3', '1', '2', '_', 'E', 'x', 'a', 'm', 'p', 'l', 'e', 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };
    
    size_t total_length = sizeof(test_data);
    
    // 2. 执行反序列化（使用小端序）
    NewMessage_string_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_2(
        test_data, total_length, result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, total_length);
    
    // 验证各个字段的值
    ASSERT_EQ(result.string_fixed_length_UTF8, "Hello");
    ASSERT_EQ(result.string_fixed_length_GBK, "GBK_Test");
    ASSERT_EQ(result.string_fixed_length_ASCLL, "ASCII_String_TT");
    ASSERT_EQ(result.string_fixed_length_GB2312, "GB2312_Example");
    
    // 4. 执行序列化（使用小端序）
    std::vector<uint8_t> output_buffer(total_length, 0);
    WriteResult serialize_result = serialize_NewMessage_string_2(
        result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, total_length);
    
    // 验证序列化后的数据与原始数据一致
    // 注意：由于字符串可能被填充0，我们需要比较整个缓冲区
    for (size_t i = 0; i < total_length; i++) {
        if (test_data[i] != output_buffer[i]) {
            std::cerr << "Mismatch at position " << i 
                      << ": expected 0x" << std::hex << (int)test_data[i]
                      << ", got 0x" << (int)output_buffer[i] << std::dec << std::endl;
            return false;
        }
    }
    
    test_utils::test_pass("newmessage_string_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_string_2 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_string_2_boundary_values()
{
    test_utils::test_begin("newmessage_string_2_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase {
        const char* name;
        const char* utf8_str;
        const char* gbk_str;
        const char* ascii_str;
        const char* gb2312_str;
    };
    
    TestCase test_cases[] = {
        // 空字符串
        {
            "All empty strings", 
            "", "", "", ""
        },
        // 最大长度字符串（刚好填满）
        {
            "Maximum length strings",
            "12345",                // 5 chars
            "1234567890",           // 10 chars  
            "123456789012345",      // 15 chars
            "12345678901234567890"  // 20 chars
        },
        // 包含特殊字符的字符串
        {
            "Strings with special chars",
            "A\0B\0C",              // UTF8 with nulls
            "GBK\0Test",            // GBK with null
            "ASCII\n\t\r",          // ASCII with control chars
            "GB2312\0中文"           // GB2312 with null and Chinese (假设编码正确)
        },
        // 单字符重复填充
        {
            "Single character padding",
            "A",                    // 1 char
            "B",                    // 1 char
            "C",                    // 1 char  
            "D"                     // 1 char
        }
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_string_2_Result input;
        input.string_fixed_length_UTF8 = tc.utf8_str;
        input.string_fixed_length_GBK = tc.gbk_str;
        input.string_fixed_length_ASCLL = tc.ascii_str;
        input.string_fixed_length_GB2312 = tc.gb2312_str;
        
        // 计算总长度
        size_t total_length = 5 + 10 + 15 + 20; // 各字段的固定长度
        
        // 2. 序列化
        std::vector<uint8_t> buffer(total_length, 0);
        WriteResult serialize_result = serialize_NewMessage_string_2(
            input, buffer.data(), buffer.size(), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, total_length);
        
        // 3. 反序列化
        NewMessage_string_2_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_string_2(
            buffer.data(), buffer.size(), output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, total_length);
        
        // 4. 验证数据一致性
        // 对于UTF8字段：需要验证实际内容，忽略填充的0
        size_t expected_utf8_len = std::min(input.string_fixed_length_UTF8.length(), (size_t)5);
        std::string expected_utf8 = input.string_fixed_length_UTF8.substr(0, expected_utf8_len);
        ASSERT_EQ(output.string_fixed_length_UTF8, expected_utf8);
        
        // 对于GBK字段
        size_t expected_gbk_len = std::min(input.string_fixed_length_GBK.length(), (size_t)10);
        std::string expected_gbk = input.string_fixed_length_GBK.substr(0, expected_gbk_len);
        ASSERT_EQ(output.string_fixed_length_GBK, expected_gbk);
        
        // 对于ASCII字段
        size_t expected_ascii_len = std::min(input.string_fixed_length_ASCLL.length(), (size_t)15);
        std::string expected_ascii = input.string_fixed_length_ASCLL.substr(0, expected_ascii_len);
        ASSERT_EQ(output.string_fixed_length_ASCLL, expected_ascii);
        
        // 对于GB2312字段
        size_t expected_gb2312_len = std::min(input.string_fixed_length_GB2312.length(), (size_t)20);
        std::string expected_gb2312 = input.string_fixed_length_GB2312.substr(0, expected_gb2312_len);
        ASSERT_EQ(output.string_fixed_length_GB2312, expected_gb2312);
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_string_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_string_2 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_string_2_error_handling()
{
    test_utils::test_begin("newmessage_string_2_error_handling (Little Endian)");

    // 1. 测试反序列化时数据不足的情况
    uint8_t short_buffer[10];  // 比需要的总长度(5+10+15+20=50)少
    NewMessage_string_2_Result result_data;
    ParseResult deserialize_result = deserialize_NewMessage_string_2(
        short_buffer,
        sizeof(short_buffer),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InsufficientData);

    // 2. 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_string_2(
        nullptr,
        50,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 3. 测试反序列化时长度为0的情况
    ParseResult zero_length_result = deserialize_NewMessage_string_2(
        short_buffer,
        0,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 4. 测试序列化时缓冲区不足的情况
    NewMessage_string_2_Result original_data;
    original_data.string_fixed_length_UTF8 = "Test";
    original_data.string_fixed_length_GBK = "GBK_Test";
    original_data.string_fixed_length_ASCLL = "ASCII_String";
    original_data.string_fixed_length_GB2312 = "GB2312_Example";

    uint8_t small_buffer[30];  // 比需要的总长度(50)小

    WriteResult small_buffer_result = serialize_NewMessage_string_2(
        original_data,
        small_buffer,
        sizeof(small_buffer),  // 30字节，不足
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 5. 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_string_2(
        original_data,
        nullptr,
        50,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 6. 测试序列化时缓冲区大小为0的情况
    uint8_t zero_buffer[1];
    WriteResult zero_buffer_result = serialize_NewMessage_string_2(
        original_data,
        zero_buffer,
        0,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_buffer_result.is_success());
    ASSERT_EQ(zero_buffer_result.code, ErrorCode::BufferOverflow);

    // 7. 测试使用默认字节序（小端序）
    // 计算总长度
    size_t total_length = 5 + 10 + 15 + 20;
    std::vector<uint8_t> buffer(total_length, 0);
    
    // 使用默认字节序（小端序）
    WriteResult default_serialize_result = serialize_NewMessage_string_2(
        original_data,
        buffer.data(),
        buffer.size()
    );
    ASSERT_TRUE(default_serialize_result.is_success());
    
    NewMessage_string_2_Result default_result;
    ParseResult default_deserialize_result = deserialize_NewMessage_string_2(
        buffer.data(),
        buffer.size(),
        default_result
    );
    ASSERT_TRUE(default_deserialize_result.is_success());

    test_utils::test_pass("newmessage_string_2_error_handling");
    return true;
}

/**
 * @brief 测试 NewMessage_string_2 的字符串截断功能
 * 
 * 验证当字符串长度超过固定长度时，会被正确截断
 */
bool test_newmessage_string_2_truncation()
{
    test_utils::test_begin("newmessage_string_2_truncation (Little Endian)");

    // 准备测试数据：字符串长度超过固定长度
    NewMessage_string_2_Result input;
    input.string_fixed_length_UTF8 = "UTF8_String_Too_Long";      // 19 chars > 5
    input.string_fixed_length_GBK = "GBK_String_Very_Long_Test";  // 25 chars > 10
    input.string_fixed_length_ASCLL = "ASCII_String_That_Is_Very_Long";  // 30 chars > 15
    input.string_fixed_length_GB2312 = "GB2312_String_Exceeds_Twenty_Characters";  // 40 chars > 20

    // 计算总长度
    size_t total_length = 5 + 10 + 15 + 20;
    
    // 1. 序列化
    std::vector<uint8_t> buffer(total_length, 0);
    WriteResult serialize_result = serialize_NewMessage_string_2(
        input, buffer.data(), buffer.size(), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, total_length);
    
    // 2. 反序列化
    NewMessage_string_2_Result output;
    ParseResult deserialize_result = deserialize_NewMessage_string_2(
        buffer.data(), buffer.size(), output, ByteOrder::Little);
    
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, total_length);
    
    // 3. 验证截断效果
    // UTF8字段应该只保留前5个字符
    ASSERT_EQ(output.string_fixed_length_UTF8, "UTF8_");
    
    // GBK字段应该只保留前10个字符
    ASSERT_EQ(output.string_fixed_length_GBK, "GBK_String");
    
    // ASCII字段应该只保留前15个字符
    ASSERT_EQ(output.string_fixed_length_ASCLL, "ASCII_String_Th");
    
    // GB2312字段应该只保留前20个字符
    ASSERT_EQ(output.string_fixed_length_GB2312, "GB2312_String_Exceed");

    test_utils::test_pass("newmessage_string_2_truncation");
    return true;
}