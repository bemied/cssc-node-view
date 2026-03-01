// test_newmessage_string_4_codec.cpp
// 小端序下，对变长字符串进行字符编码测试。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_string_4_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_string_4 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_string_4_normal_values()
{
    test_utils::test_begin("newmessage_string_4_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 变长字符串：以 '\0' 终止
    // 注意：每个字符串后都有 '\0' 终止符
    uint8_t test_data[] = {
        // string_variable_length_UTF8 (变长，以 '\0' 终止)
        'H', 'e', 'l', 'l', 'o', '\0',
        
        // string_variable_length_GBK (变长，以 '\0' 终止)
        'G', 'B', 'K', '_', 'T', 'e', 's', 't', '\0',
        
        // string_variable_length_ASCII (变长，以 '\0' 终止)
        'A', 'S', 'C', 'I', 'I', '_', 'S', 't', 'r', 'i', 'n', 'g', '\0',
        
        // string_variable_length_GB2312 (变长，以 '\0' 终止)
        'G', 'B', '2', '3', '1', '2', '_', 'E', 'x', 'a', 'm', 'p', 'l', 'e', '\0'
    };
    
    size_t total_length = sizeof(test_data);
    
    // 2. 执行反序列化（使用小端序）
    NewMessage_string_4_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_string_4(
        test_data, total_length, result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, total_length);
    
    // 验证各个字段的值
    ASSERT_EQ(result.string_variable_length_UTF8, "Hello");
    ASSERT_EQ(result.string_variable_length_GBK, "GBK_Test");
    ASSERT_EQ(result.string_variable_length_ASCLL, "ASCII_String");
    ASSERT_EQ(result.string_variable_length_GB2312, "GB2312_Example");
    
    // 4. 执行序列化（使用小端序）
    // 计算所需缓冲区大小：所有字符串长度 + 每个字符串的终止符
    size_t required_buffer_size = 
        result.string_variable_length_UTF8.length() + 1 +
        result.string_variable_length_GBK.length() + 1 +
        result.string_variable_length_ASCLL.length() + 1 +
        result.string_variable_length_GB2312.length() + 1;
    
    uint8_t* output_buffer = new uint8_t[required_buffer_size];
    WriteResult serialize_result = serialize_NewMessage_string_4(
        result, output_buffer, required_buffer_size, ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, total_length);
    
    // 验证序列化后的数据与原始数据一致
    // 注意：由于是变长字符串，我们需要比较整个缓冲区
    for (size_t i = 0; i < total_length; i++) {
        if (test_data[i] != output_buffer[i]) {
            std::cerr << "Mismatch at position " << i 
                      << ": expected 0x" << std::hex << (int)test_data[i]
                      << ", got 0x" << (int)output_buffer[i] << std::dec << std::endl;
            delete[] output_buffer;
            return false;
        }
    }
    
    delete[] output_buffer;
    test_utils::test_pass("newmessage_string_4_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_string_4 在边界值情况下的序列化和反序列化
 * 
 * 验证在各种数据类型的边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_string_4_boundary_values()
{
    test_utils::test_begin("newmessage_string_4_boundary_values (Little Endian)");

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
        // 单字符字符串
        {
            "Single character strings",
            "A",                // 1 char
            "B",                // 1 char  
            "C",                // 1 char
            "D"                 // 1 char
        },
        // 包含特殊字符的字符串（但不包含 '\0'，因为那是终止符）
        {
            "Strings with special chars",
            "UTF8\n\t\r",              // UTF8 with control chars
            "GBK_特殊",                 // GBK with Chinese
            "ASCII!@#$%",              // ASCII with symbols
            "GB2312测试数据"             // GB2312 with Chinese
        },
        // 长字符串
        {
            "Long strings",
            "This_is_a_very_long_UTF8_string_for_testing_purposes",
            "This_is_a_very_long_GBK_string_for_testing_purposes",
            "This_is_a_very_long_ASCII_string_for_testing_purposes",
            "This_is_a_very_long_GB2312_string_for_testing_purposes"
        }
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_string_4_Result input;
        input.string_variable_length_UTF8 = tc.utf8_str;
        input.string_variable_length_GBK = tc.gbk_str;
        input.string_variable_length_ASCLL = tc.ascii_str;
        input.string_variable_length_GB2312 = tc.gb2312_str;
        
        // 计算所需缓冲区大小：所有字符串长度 + 每个字符串的终止符
        size_t required_buffer_size = 
            input.string_variable_length_UTF8.length() + 1 +
            input.string_variable_length_GBK.length() + 1 +
            input.string_variable_length_ASCLL.length() + 1 +
            input.string_variable_length_GB2312.length() + 1;
        
        // 2. 序列化（使用小端序）
        uint8_t* buffer = new uint8_t[required_buffer_size];
        WriteResult serialize_result = serialize_NewMessage_string_4(
            input, buffer, required_buffer_size, ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, required_buffer_size);
        
        // 3. 反序列化（使用小端序）
        NewMessage_string_4_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_string_4(
            buffer, required_buffer_size, output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, required_buffer_size);
        
        // 4. 验证数据一致性
        // 对于UTF8字段
        ASSERT_EQ(output.string_variable_length_UTF8, tc.utf8_str);
        
        // 对于GBK字段
        ASSERT_EQ(output.string_variable_length_GBK, tc.gbk_str);
        
        // 对于ASCII字段
        ASSERT_EQ(output.string_variable_length_ASCLL, tc.ascii_str);
        
        // 对于GB2312字段
        ASSERT_EQ(output.string_variable_length_GB2312, tc.gb2312_str);
        
        std::cout << "  [OK] " << tc.name << std::endl;
        
        delete[] buffer;
    }

    test_utils::test_pass("newmessage_string_4_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_string_4 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_string_4_error_handling()
{
    test_utils::test_begin("newmessage_string_4_error_handling (Little Endian)");

    // 1. 测试反序列化时缺少终止符的情况
    // 创建一个没有终止符的数据
    uint8_t no_terminator_data[] = {
        'H', 'e', 'l', 'l', 'o',  // 没有 '\0'
        'G', 'B', 'K', '\0'        // 其他字段有终止符
    };
    
    NewMessage_string_4_Result result_data;
    ParseResult deserialize_result = deserialize_NewMessage_string_4(
        no_terminator_data,
        sizeof(no_terminator_data),
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidFormat);

    // 2. 测试反序列化时数据为空的情况
    ParseResult null_data_result = deserialize_NewMessage_string_4(
        nullptr,
        50,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_data_result.is_success());
    ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);

    // 3. 测试反序列化时长度为0的情况
    uint8_t empty_buffer[1];
    ParseResult zero_length_result = deserialize_NewMessage_string_4(
        empty_buffer,
        0,
        result_data,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InvalidFormat);

    // 4. 测试序列化时缓冲区不足的情况
    NewMessage_string_4_Result original_data;
    original_data.string_variable_length_UTF8 = "Test";
    original_data.string_variable_length_GBK = "GBK_Test";
    original_data.string_variable_length_ASCLL = "ASCII_String";
    original_data.string_variable_length_GB2312 = "GB2312_Example";

    // 计算所需缓冲区大小
    size_t required_size = 
        original_data.string_variable_length_UTF8.length() + 1 +
        original_data.string_variable_length_GBK.length() + 1 +
        original_data.string_variable_length_ASCLL.length() + 1 +
        original_data.string_variable_length_GB2312.length() + 1;
    
    uint8_t small_buffer[10];  // 比需要的总长度小

    WriteResult small_buffer_result = serialize_NewMessage_string_4(
        original_data,
        small_buffer,
        sizeof(small_buffer),  // 10字节，不足
        ByteOrder::Little
    );
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    // 5. 测试序列化时缓冲区为空的情况
    WriteResult null_buffer_result = serialize_NewMessage_string_4(
        original_data,
        nullptr,
        required_size,
        ByteOrder::Little
    );
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 6. 测试序列化时缓冲区大小为0的情况
    uint8_t zero_buffer[1];
    WriteResult zero_buffer_result = serialize_NewMessage_string_4(
        original_data,
        zero_buffer,
        0,
        ByteOrder::Little
    );
    ASSERT_FALSE(zero_buffer_result.is_success());
    ASSERT_EQ(zero_buffer_result.code, ErrorCode::BufferOverflow);

    // 7. 测试使用默认字节序（小端序）
    // 使用默认字节序进行序列化和反序列化
    uint8_t* default_buffer = new uint8_t[required_size];
    
    // 使用默认字节序（小端序）序列化
    WriteResult default_serialize_result = serialize_NewMessage_string_4(
        original_data,
        default_buffer,
        required_size
    );
    ASSERT_TRUE(default_serialize_result.is_success());
    
    NewMessage_string_4_Result default_result;
    // 使用默认字节序（小端序）反序列化
    ParseResult default_deserialize_result = deserialize_NewMessage_string_4(
        default_buffer,
        required_size,
        default_result
    );
    ASSERT_TRUE(default_deserialize_result.is_success());
    
    delete[] default_buffer;

    test_utils::test_pass("newmessage_string_4_error_handling");
    return true;
}

/**
 * @brief 测试 NewMessage_string_4 的混合长度字符串处理
 * 
 * 验证不同长度的字符串组合能够正确序列化和反序列化
 */
bool test_newmessage_string_4_mixed_lengths()
{
    test_utils::test_begin("newmessage_string_4_mixed_lengths (Little Endian)");

    // 准备混合长度测试数据
    struct TestCase {
        const char* name;
        std::string utf8_str;
        std::string gbk_str;
        std::string ascii_str;
        std::string gb2312_str;
    };
    
    TestCase test_cases[] = {
        // 混合长度：短 + 长 + 空 + 中等
        {
            "Mixed lengths (short + long + empty + medium)",
            "Short",                                    // 5 chars
            "Very_Long_GBK_String_For_Testing",        // 31 chars
            "",                                         // 0 chars
            "Medium_GB2312"                             // 13 chars
        },
        // 混合长度：长 + 短 + 中等 + 长
        {
            "Mixed lengths (long + short + medium + long)",
            "This_is_a_very_long_UTF8_string",         // 28 chars
            "Short",                                    // 5 chars
            "Medium_ASCII",                             // 11 chars
            "Another_very_long_GB2312_string_for_test"  // 38 chars
        }
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建结构体
        NewMessage_string_4_Result input;
        input.string_variable_length_UTF8 = tc.utf8_str;
        input.string_variable_length_GBK = tc.gbk_str;
        input.string_variable_length_ASCLL = tc.ascii_str;
        input.string_variable_length_GB2312 = tc.gb2312_str;
        
        // 计算所需缓冲区大小
        size_t required_buffer_size = 
            input.string_variable_length_UTF8.length() + 1 +
            input.string_variable_length_GBK.length() + 1 +
            input.string_variable_length_ASCLL.length() + 1 +
            input.string_variable_length_GB2312.length() + 1;
        
        // 2. 序列化（使用小端序）
        uint8_t* buffer = new uint8_t[required_buffer_size];
        WriteResult serialize_result = serialize_NewMessage_string_4(
            input, buffer, required_buffer_size, ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, required_buffer_size);
        
        // 3. 反序列化（使用小端序）
        NewMessage_string_4_Result output;
        ParseResult deserialize_result = deserialize_NewMessage_string_4(
            buffer, required_buffer_size, output, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, required_buffer_size);
        
        // 4. 验证数据一致性
        ASSERT_EQ(output.string_variable_length_UTF8, tc.utf8_str);
        ASSERT_EQ(output.string_variable_length_GBK, tc.gbk_str);
        ASSERT_EQ(output.string_variable_length_ASCLL, tc.ascii_str);
        ASSERT_EQ(output.string_variable_length_GB2312, tc.gb2312_str);
        
        std::cout << "  [OK] " << tc.name << std::endl;
        
        delete[] buffer;
    }

    test_utils::test_pass("newmessage_string_4_mixed_lengths");
    return true;
}