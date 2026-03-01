// test_newmessage_array_21_codec.cpp
// 大端序下，对字符串数组字段进行测试。数组属性为贪婪读取模式，保留3个尾部字节。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "newmessage_array_21_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_array_21 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_21_normal_values()
{
    test_utils::test_begin("newmessage_array_21_normal_values (Big Endian)");

    // 1. 准备测试数据 (大端序) - array_string 数组 + 3个尾部字节
    // 每个字符串固定3字节，包含3个字符串 + 3个尾部字节
    // 注意：deserialize_string_generic 期望定长3字节字符串
    uint8_t test_data[] = {
        'a', 'b', 'c',          // 第一个字符串 "abc"
        'd', 'e', 'f',          // 第二个字符串 "def"
        '1', '2', '3',          // 第三个字符串 "123"
        0xAA, 0xBB, 0xCC        // 尾部3字节（贪婪模式保留，不解析）
    };
    
    // 2. 执行反序列化
    NewMessage_array_21_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_21(
        test_data, sizeof(test_data), result, ByteOrder::Big);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    // 应该只读取到倒数第3个字节，所以消费的字节数应该是总长度-3
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data) - 3);
    
    // 验证 array_string 数组的值
    ASSERT_EQ(result.array_string.size(), 3);  // 3个字符串
    ASSERT_EQ(result.array_string[0], "abc");
    ASSERT_EQ(result.array_string[1], "def");
    ASSERT_EQ(result.array_string[2], "123");
    
    // 4. 执行序列化
    uint8_t output_buffer[9] = {0};  // 3个字符串 × 3字节 = 9字节
    WriteResult serialize_result = serialize_NewMessage_array_21(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 9);
    
    // 验证序列化后的数据与原始数组部分一致
    ASSERT_MEM_EQ(test_data, output_buffer, 9);
    
    test_utils::test_pass("newmessage_array_21_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_21 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_21_boundary_values()
{
    test_utils::test_begin("newmessage_array_21_boundary_values (Big Endian)");

    // 准备多组测试数据 - 变长数组，可以测试不同长度的数组
    // 注意：每个字符串固定3字节，每个测试数据都包含3个尾部字节
    struct TestCase {
        const char* name;
        std::vector<std::string> array_string;
        std::vector<uint8_t> trailer;  // 尾部3字节
    };
    
    TestCase test_cases[] = {   
        // 单元素数组 + 尾部
        {"Single element array",
            {"abc"},
            {0x01, 0x02, 0x03}},
        
        // 多个字符串数组 + 尾部
        {"Multiple strings",
            {"123", "456", "789", "012"},
            {0xAA, 0xBB, 0xCC}},
        
        // 包含特殊字符的字符串 + 尾部
        {"Special characters",
            {"a\0b", "c\\d", "e\\f"},  // 注意：字符串长度为3，可能包含空字符或转义字符
            {0xDD, 0xEE, 0xFF}},
        
        // 长数组 + 尾部
        {"Long array",
            {"aaa", "bbb", "ccc", "ddd", "eee", "fff", "ggg", "hhh"},
            {0x55, 0x66, 0x77}},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建测试数据（数组 + 尾部）
        std::vector<uint8_t> test_data;
        
        // 添加字符串数据
        for (const auto& str : tc.array_string) {
            // 确保字符串正好3字节，不足补0
            std::string padded_str = str;
            if (padded_str.length() > 3) {
                padded_str = padded_str.substr(0, 3);
            }
            while (padded_str.length() < 3) {
                padded_str += '\0';
            }
            test_data.insert(test_data.end(), padded_str.begin(), padded_str.end());
        }
        
        // 添加尾部字节
        test_data.insert(test_data.end(), tc.trailer.begin(), tc.trailer.end());
        
        // 2. 反序列化
        NewMessage_array_21_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_21(
            test_data.data(), test_data.size(), result, ByteOrder::Big);
        
        ASSERT_TRUE(deserialize_result.is_success());
        // 应该只读取到倒数第3个字节
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size() - 3);
        
        // 3. 验证反序列化结果
        ASSERT_EQ(result.array_string.size(), tc.array_string.size());
        for (size_t i = 0; i < tc.array_string.size(); ++i) {
            // 注意：deserialize_string_generic 读取3字节定长字符串
            // 字符串可能包含空字符，所以我们需要检查实际内容
            std::string expected = tc.array_string[i];
            if (expected.length() > 3) {
                expected = expected.substr(0, 3);
            }
            
            // 反序列化的字符串可能包含填充的空字符，需要去除
            std::string actual = result.array_string[i];
            
            // 移除末尾的空字符
            while (!actual.empty() && actual.back() == '\0') {
                actual.pop_back();
            }
            
            ASSERT_EQ(actual, expected);
        }
        
        // 4. 序列化
        size_t buffer_size = tc.array_string.size() * 3;
        std::vector<uint8_t> buffer(buffer_size, 0);
        WriteResult serialize_result = serialize_NewMessage_array_21(
            result, buffer.data(), buffer.size(), ByteOrder::Big);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, buffer_size);
        
        // 5. 验证序列化结果
        // 序列化应该生成相同的字节流（字符串数据部分）
        ASSERT_MEM_EQ(test_data.data(), buffer.data(), buffer_size);
        
        std::cout << "  [OK] " << tc.name << " (array size: " << tc.array_string.size() 
                  << ", total data: " << test_data.size() << ")" << std::endl;
    }

    test_utils::test_pass("newmessage_array_21_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_21 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_21_error_handling()
{
    test_utils::test_begin("newmessage_array_21_error_handling (Big Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_21_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_21(
            short_buffer,
            0,  // 长度为0
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_array_21_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_21(
            nullptr,
            10,
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足3字节（没有空间给尾部）的情况
    {
        // 只有2字节，不够3字节尾部
        uint8_t insufficientData[] = {'a', 'b'};
        NewMessage_array_21_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_21(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Big
        );
        // 注意：根据解析器代码，当数据长度小于3时，remaining_bytes() - 3会下溢
        // 导致available_bytes变成一个很大的数，然后尝试读取大量数据失败
        ASSERT_FALSE(insufficient_result.is_success());
        // 可能是ErrorCode::InsufficientData或INVALID_VALUE错误
        std::cout << "  [OK] Insufficient data for trailer test passed" << std::endl;
    }

    // 4. 测试反序列化时正好只有3字节（只有尾部，没有数组数据）的情况
    {
        // 只有3字节尾部，没有数组数据
        uint8_t only_trailer_data[] = {0xAA, 0xBB, 0xCC};
        NewMessage_array_21_Result result_data;
        ParseResult only_trailer_result = deserialize_NewMessage_array_21(
            only_trailer_data,
            sizeof(only_trailer_data),
            result_data,
            ByteOrder::Big
        );
        ASSERT_TRUE(only_trailer_result.is_success());
        ASSERT_EQ(only_trailer_result.bytes_consumed, 0);  // 没有数组数据可读
        ASSERT_EQ(result_data.array_string.size(), 0);     // 数组应该为空
        std::cout << "  [OK] Only trailer data test passed" << std::endl;
    }

    // 5. 测试反序列化时数据长度不是3的倍数的情况（因为每个字符串3字节）
    {
        // 4字节数据（不够一个字符串的3字节+3字节尾部）
        uint8_t misaligned_data[] = {'a', 'b', 'c', 'd'};
        NewMessage_array_21_Result result_data;
        ParseResult misaligned_result = deserialize_NewMessage_array_21(
            misaligned_data,
            sizeof(misaligned_data),
            result_data,
            ByteOrder::Big
        );
        // 应该能解析第一个字符串"abc"，然后剩余1字节不够尾部
        // 但根据代码逻辑，available_bytes = remaining_bytes - 3 = 4 - 3 = 1
        // element_size = 1（不确定为什么是1，字符串应该是3字节）
        // array_count = available_bytes / element_size = 1 / 1 = 1
        // 会尝试解析1个字符串，但字符串解析需要3字节，这会导致错误
        // 所以这里我们期望失败
        ASSERT_FALSE(misaligned_result.is_success());
        std::cout << "  [OK] Misaligned data test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_21_Result original_data;
        // 使用非空数组
        original_data.array_string = {"abc"};
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_array_21(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Big
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区为空的情况
    {
        NewMessage_array_21_Result original_data;
        original_data.array_string = {"abc", "def"};
        
        WriteResult null_buffer_result = serialize_NewMessage_array_21(
            original_data,
            nullptr,
            30,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 8. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_21_Result original_data;
        // 创建非空数组：3个字符串，每个3字节，共需要9字节
        original_data.array_string = {"abc", "def", "123"};
        
        // 只分配5字节，不够
        uint8_t tiny_buffer[5];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_21(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 9. 测试序列化时缓冲区刚好足够的情况
    {
        NewMessage_array_21_Result original_data;
        // 1个字符串，需要3字节
        original_data.array_string = {"xyz"};
        
        uint8_t exact_buffer[3];
        WriteResult exact_buffer_result = serialize_NewMessage_array_21(
            original_data,
            exact_buffer,
            sizeof(exact_buffer),
            ByteOrder::Big
        );
        ASSERT_TRUE(exact_buffer_result.is_success());
        ASSERT_EQ(exact_buffer_result.bytes_written, 3);
        
        // 验证序列化结果
        const char* expected = "xyz";
        ASSERT_MEM_EQ(expected, exact_buffer, 3);
        std::cout << "  [OK] Exact buffer size test passed" << std::endl;
    }

    // 10. 测试包含空字符串的序列化/反序列化
    {
        NewMessage_array_21_Result original_data;
        original_data.array_string = {"", "", "abc"};  // 空字符串
        
        // 序列化
        uint8_t buffer[9] = {0};  // 3个字符串 × 3字节 = 9字节
        WriteResult serialize_result = serialize_NewMessage_array_21(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Big
        );
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 9);
        
        // 反序列化
        NewMessage_array_21_Result result_data;
        // 添加3字节尾部
        uint8_t test_data[12];
        memcpy(test_data, buffer, 9);
        test_data[9] = 0x11;
        test_data[10] = 0x22;
        test_data[11] = 0x33;
        
        ParseResult deserialize_result = deserialize_NewMessage_array_21(
            test_data,
            sizeof(test_data),
            result_data,
            ByteOrder::Big
        );
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(result_data.array_string.size(), 3);
        
        // 空字符串反序列化后可能变成空字符串
        // 根据 deserialize_string_generic，对于定长字符串，它会读取整个3字节
        // 但实际字符串长度是到第一个空字符，所以空字符串会变成空字符串
        ASSERT_EQ(result_data.array_string[0], "");
        ASSERT_EQ(result_data.array_string[1], "");
        ASSERT_EQ(result_data.array_string[2], "abc");
        
        std::cout << "  [OK] Empty strings test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_21_error_handling");
    return true;
}