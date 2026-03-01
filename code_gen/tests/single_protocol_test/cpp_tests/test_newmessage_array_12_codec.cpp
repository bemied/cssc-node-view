// test_newmessage_array_12_codec.cpp
// 小端序下，对数组字段进行测试。此次测试的数据类型：字符串、BCD码。数组属性为动态关联长度，这里借用无符号整数字段作为关联长度。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_12_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：unsignedInt_1byte = 0 (两个数组都应该是空的)
 */
bool test_newmessage_array_12_1byte_equals_0() {
    test_utils::test_begin("newmessage_array_12_1byte_equals_0 (Little Endian)");
    
    // 准备测试数据：只有 unsignedInt_1byte = 0
    uint8_t test_data[] = {0x00};  // unsignedInt_1byte = 0
    
    NewMessage_array_12_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_12(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x00);
    
    // 验证两个数组都应该是空的
    ASSERT_EQ(result.array_string.size(), 0);
    ASSERT_EQ(result.array_bcd.size(), 0);
    
    // 验证序列化
    uint8_t buffer[1] = {0};  // 只需要1字节
    WriteResult serialize_result = serialize_NewMessage_array_12(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 1);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x00);
    
    test_utils::test_pass("newmessage_array_12_1byte_equals_0");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 1 (解析1个字符串和1个BCD)
 */
bool test_newmessage_array_12_1byte_equals_1() {
    test_utils::test_begin("newmessage_array_12_1byte_equals_1 (Little Endian)");
    
    // 准备测试数据
    uint8_t test_data[] = {
        0x01,                    // unsignedInt_1byte = 1
        // array_string: 1个4字节字符串 "ABCD"
        'A', 'B', 'C', 'D',
        // array_bcd: 1个BCD "12" = 0x12
        0x12
    };
    
    NewMessage_array_12_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_12(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x01);
    
    // 验证 array_string 数组
    ASSERT_EQ(result.array_string.size(), 1);
    ASSERT_EQ(result.array_string[0], "ABCD");
    
    // 验证 array_bcd 数组
    ASSERT_EQ(result.array_bcd.size(), 1);
    ASSERT_EQ(result.array_bcd[0], "12");
    
    // 计算所需缓冲区大小: 1 + 1*4 + 1*1 = 6字节
    uint8_t buffer[6] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_12(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 6);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x01);  // unsignedInt_1byte
    ASSERT_EQ(buffer[1], 'A');   // array_string[0] 第1个字符
    ASSERT_EQ(buffer[2], 'B');   // array_string[0] 第2个字符
    ASSERT_EQ(buffer[3], 'C');   // array_string[0] 第3个字符
    ASSERT_EQ(buffer[4], 'D');   // array_string[0] 第4个字符
    ASSERT_EQ(buffer[5], 0x12);  // array_bcd[0]
    
    test_utils::test_pass("newmessage_array_12_1byte_equals_1");
    return true;
}

/**
 * 测试用例：unsignedInt_1byte = 3 (解析3个字符串和3个BCD)
 */
bool test_newmessage_array_12_1byte_equals_3() {
    test_utils::test_begin("newmessage_array_12_1byte_equals_3 (Little Endian)");
    
    // 准备测试数据
    uint8_t test_data[] = {
        0x03,                    // unsignedInt_1byte = 3
        // array_string: 3个4字节字符串
        'A', 'B', 'C', 'D',     // "ABCD"
        '1', '2', '3', '4',     // "1234"
        'X', 'Y', 'Z', 'W',     // "XYZW"
        // array_bcd: 3个BCD
        0x12, 0x34, 0x56        // "12", "34", "56"
    };
    
    NewMessage_array_12_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_12(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证字段值
    ASSERT_EQ(result.unsignedInt_1byte, 0x03);
    
    // 验证 array_string 数组
    ASSERT_EQ(result.array_string.size(), 3);
    ASSERT_EQ(result.array_string[0], "ABCD");
    ASSERT_EQ(result.array_string[1], "1234");
    ASSERT_EQ(result.array_string[2], "XYZW");
    
    // 验证 array_bcd 数组
    ASSERT_EQ(result.array_bcd.size(), 3);
    ASSERT_EQ(result.array_bcd[0], "12");
    ASSERT_EQ(result.array_bcd[1], "34");
    ASSERT_EQ(result.array_bcd[2], "56");
    
    // 计算所需缓冲区大小: 1 + 3*4 + 3*1 = 16字节
    uint8_t buffer[16] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_12(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 16);
    
    // 验证序列化后的数据
    ASSERT_EQ(buffer[0], 0x03);  // unsignedInt_1byte
    
    // array_string
    ASSERT_EQ(buffer[1], 'A');   // array_string[0] 第1个字符
    ASSERT_EQ(buffer[4], 'D');   // array_string[0] 第4个字符
    ASSERT_EQ(buffer[5], '1');   // array_string[1] 第1个字符
    ASSERT_EQ(buffer[8], '4');   // array_string[1] 第4个字符
    ASSERT_EQ(buffer[9], 'X');   // array_string[2] 第1个字符
    ASSERT_EQ(buffer[12], 'W');  // array_string[2] 第4个字符
    
    // array_bcd
    ASSERT_EQ(buffer[13], 0x12); // array_bcd[0]
    ASSERT_EQ(buffer[14], 0x34); // array_bcd[1]
    ASSERT_EQ(buffer[15], 0x56); // array_bcd[2]
    
    test_utils::test_pass("newmessage_array_12_1byte_equals_3");
    return true;
}

/**
 * @brief 测试 NewMessage_array_12 的边界值情况
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_12_boundary_values()
{
    test_utils::test_begin("newmessage_array_12_boundary_values (Little Endian)");
    
    // 测试不同 unsignedInt_1byte 值的组合
    struct TestCase {
        uint8_t unsignedInt_1byte;
        const char* name;
    };
    
    TestCase test_cases[] = {
        {0, "unsignedInt_1byte = 0 (empty arrays)"},
        {1, "unsignedInt_1byte = 1 (minimum non-empty arrays)"},
        {2, "unsignedInt_1byte = 2"},
        {3, "unsignedInt_1byte = 3"},
        {255, "unsignedInt_1byte = 255 (maximum size)"},
    };
    
    for (const auto& tc : test_cases) {
        // 动态构造测试数据
        std::vector<uint8_t> test_data;
        test_data.push_back(tc.unsignedInt_1byte);
        
        // 添加字符串数组
        for (int i = 0; i < tc.unsignedInt_1byte; ++i) {
            // 每个字符串都是 "TEST"
            test_data.push_back('T');
            test_data.push_back('E');
            test_data.push_back('S');
            test_data.push_back('T');
        }
        
        // 添加BCD数组
        for (int i = 0; i < tc.unsignedInt_1byte; ++i) {
            // 每个BCD都是 "00" 到 "99"
            uint8_t bcd_value = static_cast<uint8_t>((i % 10) << 4) | (i % 10);
            test_data.push_back(bcd_value);
        }
        
        // 反序列化
        NewMessage_array_12_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_12(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(result.unsignedInt_1byte, tc.unsignedInt_1byte);
        
        // 验证数组大小
        ASSERT_EQ(result.array_string.size(), tc.unsignedInt_1byte);
        ASSERT_EQ(result.array_bcd.size(), tc.unsignedInt_1byte);
        
        // 验证字符串内容
        for (int i = 0; i < tc.unsignedInt_1byte; ++i) {
            ASSERT_EQ(result.array_string[i], "TEST");
        }
        
        // 验证BCD内容
        for (int i = 0; i < tc.unsignedInt_1byte; ++i) {
            std::string expected;
            char digit = static_cast<char>('0' + (i % 10));
            expected.push_back(digit);
            expected.push_back(digit);
            ASSERT_EQ(result.array_bcd[i], expected);
        }
        
        // 序列化
        // 计算所需缓冲区大小
        size_t buffer_size = 1 + tc.unsignedInt_1byte * 4 + tc.unsignedInt_1byte * 1;
        std::vector<uint8_t> buffer(buffer_size, 0);
        WriteResult serialize_result = serialize_NewMessage_array_12(
            result, buffer.data(), buffer.size(), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, buffer_size);
        
        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), buffer.data(), test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }
    
    test_utils::test_pass("newmessage_array_12_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_12 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_12_error_handling()
{
    test_utils::test_begin("newmessage_array_12_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_12_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_12(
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
        NewMessage_array_12_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_12(
            nullptr,
            10,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（数组元素不足）
    {
        // unsignedInt_1byte = 2，但只提供1个字符串和1个BCD
        uint8_t incomplete_data[] = {
            0x02,                    // unsignedInt_1byte = 2
            // 只有1个字符串（需要2个）
            'A', 'B', 'C', 'D',
            // 只有1个BCD（需要2个）
            0x12
        };
        NewMessage_array_12_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_12(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for arrays test passed" << std::endl;
    }

    // 4. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_12_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.array_string = {"ABCD"};
        original_data.array_bcd = {"12"};
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_array_12(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区为空的情况
    {
        NewMessage_array_12_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.array_string = {"ABCD"};
        original_data.array_bcd = {"12"};
        
        WriteResult null_buffer_result = serialize_NewMessage_array_12(
            original_data,
            nullptr,
            6,  // 需要6字节
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_12_Result original_data;
        original_data.unsignedInt_1byte = 3;
        original_data.array_string = {"ABCD", "1234", "XYZW"};
        original_data.array_bcd = {"12", "34", "56"};
        
        // 需要16字节，只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_12(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 7. 测试序列化时数组大小与计数字段不匹配的情况
    {
        // array_string 大小不匹配
        {
            NewMessage_array_12_Result original_data;
            original_data.unsignedInt_1byte = 2;
            original_data.array_string = {"ABCD"};  // 只有1个，应该是2个
            original_data.array_bcd = {"12", "34"};
            
            uint8_t buffer[100];  // 足够大
            WriteResult string_size_mismatch = serialize_NewMessage_array_12(
                original_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Little
            );
            ASSERT_FALSE(string_size_mismatch.is_success());
            ASSERT_EQ(string_size_mismatch.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array string size mismatch test passed" << std::endl;
        }
        
        // array_bcd 大小不匹配
        {
            NewMessage_array_12_Result original_data;
            original_data.unsignedInt_1byte = 2;
            original_data.array_string = {"ABCD", "1234"};
            original_data.array_bcd = {"12"};  // 只有1个，应该是2个
            
            uint8_t buffer[100];  // 足够大
            WriteResult bcd_size_mismatch = serialize_NewMessage_array_12(
                original_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Little
            );
            ASSERT_FALSE(bcd_size_mismatch.is_success());
            ASSERT_EQ(bcd_size_mismatch.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array bcd size mismatch test passed" << std::endl;
        }
    }

    // 8. 测试BCD值无效的情况
    {
        NewMessage_array_12_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.array_string = {"ABCD"};
        original_data.array_bcd = {"AB"};  // "AB"不是有效的BCD
        
        uint8_t buffer[100];  // 足够大
        WriteResult bcd_invalid = serialize_NewMessage_array_12(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(bcd_invalid.is_success());
        ASSERT_EQ(bcd_invalid.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD value test passed" << std::endl;
    }

    // 10. 测试字符串处理（包含空字符）
    {
        // 创建包含空字符的字符串
        std::string str_with_null = "A";
        str_with_null.push_back('\0');
        str_with_null.push_back('B');
        str_with_null.push_back('C');  // "A\0BC" (4字节)
        
        NewMessage_array_12_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.array_string = {str_with_null};
        original_data.array_bcd = {"12"};
        
        // 序列化
        uint8_t buffer[6] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_12(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_TRUE(serialize_result.is_success());
        
        // 反序列化
        NewMessage_array_12_Result result_data;
        ParseResult deserialize_result = deserialize_NewMessage_array_12(
            buffer,
            sizeof(buffer),
            result_data,
            ByteOrder::Little
        );
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证：由于字符串以第一个\0结束，所以结果应该是"A"
        ASSERT_EQ(result_data.array_string[0], "A");
        std::cout << "  [OK] String with null character test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_12_error_handling");
    return true;
}