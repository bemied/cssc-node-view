// test_newmessage_array_6_codec.cpp
// 小端序下，对数组字段进行测试。此次测试的数据类型：无符号整数。
// 数组属性为贪婪读取模式，这里设置为3（保留3个尾部字节）。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_6_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_array_6 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_6_normal_values()
{
    test_utils::test_begin("newmessage_array_6_normal_values (Little Endian)");

    // 1. 准备测试数据 - array_uint 数组 + 3个尾部字节
    // 包含5个 uint8_t 值 + 3个尾部字节
    uint8_t test_data[] = {
        0x01, 0x02, 0x03, 0x04, 0x05,  // 数组元素
        0xAA, 0xBB, 0xCC               // 尾部3字节（贪婪模式保留，不解析）
    };
    
    // 2. 执行反序列化
    NewMessage_array_6_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_6(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    // 应该只读取到倒数第3个字节，所以消费的字节数应该是总长度-3
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data) - 3);
    
    // 验证 array_uint 数组的值（应该只包含前5个字节，不包括尾部3字节）
    ASSERT_EQ(result.array_uint.size(), 5);
    ASSERT_EQ(result.array_uint[0], 0x01);
    ASSERT_EQ(result.array_uint[1], 0x02);
    ASSERT_EQ(result.array_uint[2], 0x03);
    ASSERT_EQ(result.array_uint[3], 0x04);
    ASSERT_EQ(result.array_uint[4], 0x05);
    
    // 4. 执行序列化
    uint8_t output_buffer[5] = {0};  // 序列化只输出数组部分，不包含尾部
    WriteResult serialize_result = serialize_NewMessage_array_6(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 5);
    
    // 验证序列化后的数据与原始数组部分一致
    ASSERT_MEM_EQ(test_data, output_buffer, 5);
    
    test_utils::test_pass("newmessage_array_6_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_6 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_6_boundary_values()
{
    test_utils::test_begin("newmessage_array_6_boundary_values (Little Endian)");

    // 准备多组测试数据 - 变长数组，可以测试不同长度的数组
    // 注意：每个测试数据都包含3个尾部字节
    struct TestCase {
        const char* name;
        std::vector<uint8_t> array_uint;
        std::vector<uint8_t> trailer;  // 尾部3字节
    };
    
    TestCase test_cases[] = {   
        // 单元素数组 + 尾部
        {"Single element array",
            {0xFF},
            {0x01, 0x02, 0x03}},
        
        // 全零值数组 + 尾部
        {"All zeros",
            {0, 0, 0},
            {0x11, 0x22, 0x33}},
        
        // 无符号整型最大值数组 + 尾部
        {"Max values",
            {0xFF, 0xFE, 0xFD, 0xFC},
            {0xAA, 0xBB, 0xCC}},
        
        // 长数组 + 尾部
        {"Long array",
            {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15},
            {0xDD, 0xEE, 0xFF}},
        
        // 随机值数组 + 尾部
        {"Random values",
            {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0},
            {0x55, 0x66, 0x77}},
        
        // 特殊模式
        {"Pattern: 0xAA, 0x55",
            {0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55},
            {0x11, 0x22, 0x33}},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 创建测试数据（数组 + 尾部）
        std::vector<uint8_t> test_data = tc.array_uint;
        test_data.insert(test_data.end(), tc.trailer.begin(), tc.trailer.end());
        
        // 2. 反序列化
        NewMessage_array_6_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_6(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        // 应该只读取到倒数第3个字节
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size() - 3);
        
        // 3. 验证反序列化结果
        ASSERT_EQ(result.array_uint.size(), tc.array_uint.size());
        for (size_t i = 0; i < tc.array_uint.size(); ++i) {
            ASSERT_EQ(result.array_uint[i], tc.array_uint[i]);
        }
        
        // 4. 序列化
        // 计算缓冲区大小: uint8数组长度
        size_t buffer_size = tc.array_uint.size();
        if (buffer_size == 0) {
            buffer_size = 1;  // 即使数组为空，序列化也需要至少1字节的缓冲区
        }
        
        std::vector<uint8_t> buffer(buffer_size, 0);
        WriteResult serialize_result = serialize_NewMessage_array_6(
            result, buffer.data(), buffer.size(), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, tc.array_uint.size());
        
        // 5. 验证序列化结果
        if (tc.array_uint.size() > 0) {
            ASSERT_MEM_EQ(tc.array_uint.data(), buffer.data(), tc.array_uint.size());
        }
        
        std::cout << "  [OK] " << tc.name << " (array size: " << tc.array_uint.size() 
                  << ", total data: " << test_data.size() << ")" << std::endl;
    }

    test_utils::test_pass("newmessage_array_6_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_6 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_6_error_handling()
{
    test_utils::test_begin("newmessage_array_6_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_6_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_6(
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
        NewMessage_array_6_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_6(
            nullptr,
            10,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足3字节（没有空间给尾部）的情况
    {
        // 只有2字节，不够3字节尾部
        uint8_t insufficientData[] = {0x01, 0x02};
        NewMessage_array_6_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_6(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        // 根据解析器代码，当数据长度小于3时，remaining_bytes() - 3会下溢
        // 导致available_bytes变成一个很大的数，然后尝试读取大量数据失败
        // 具体错误类型取决于后续处理，但肯定是错误
        std::cout << "  [OK] Insufficient data for trailer test passed" << std::endl;
    }

    // 4. 测试反序列化时正好只有3字节（只有尾部，没有数组数据）的情况
    {
        // 只有3字节尾部，没有数组数据
        uint8_t only_trailer_data[] = {0xAA, 0xBB, 0xCC};
        NewMessage_array_6_Result result_data;
        ParseResult only_trailer_result = deserialize_NewMessage_array_6(
            only_trailer_data,
            sizeof(only_trailer_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_TRUE(only_trailer_result.is_success());
        ASSERT_EQ(only_trailer_result.bytes_consumed, 0);  // 没有数组数据可读
        ASSERT_EQ(result_data.array_uint.size(), 0);       // 数组应该为空
        std::cout << "  [OK] Only trailer data test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_6_Result original_data;
        // 使用非空数组
        original_data.array_uint = {1, 2, 3};
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_array_6(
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
        NewMessage_array_6_Result original_data;
        original_data.array_uint = {1, 2, 3};
        
        WriteResult null_buffer_result = serialize_NewMessage_array_6(
            original_data,
            nullptr,
            30,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_6_Result original_data;
        // 创建非空数组
        original_data.array_uint = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        
        // 需要缓冲区大小: 10字节
        // 只分配5字节
        uint8_t tiny_buffer[5];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_6(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_6_error_handling");
    return true;
}