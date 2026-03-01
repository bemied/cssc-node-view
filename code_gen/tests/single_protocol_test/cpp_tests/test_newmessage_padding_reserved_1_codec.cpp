// test_newmessage_padding_reserved_1_codec.cpp
// 大端序下，对填充和保留字字段进行测试，这里借用结构体测试。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include "newmessage_padding_reserved_1_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_padding_reserved_1 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_padding_reserved_1_normal_values()
{
    test_utils::test_begin("newmessage_padding_reserved_1_normal_values (Big Endian)");

    // 1. 准备测试数据 (大端序)
    // 结构体大小计算：
    // padding_1byte + reserved_1byte = 2字节
    // struct_1: unsignedInt_1byte(1) + padding_3byte(3) + signedInt_1byte(1) + reserved_3byte(3) + string_3byte(3) = 11字节
    // 总计: 13字节
    uint8_t test_data[13] = {0};
    
    // 手动构造测试数据（大端序）
    // padding_1byte 和 reserved_1byte 应该为0
    test_data[0] = 0x00;  // padding_1byte
    test_data[1] = 0x00;  // reserved_1byte
    
    // struct_1: unsignedInt_1byte
    test_data[2] = 0x7F;  // unsignedInt_1byte (127)
    
    // padding_3byte (3字节填充)
    test_data[3] = 0x00;
    test_data[4] = 0x00;
    test_data[5] = 0x00;
    
    // signedInt_1byte
    test_data[6] = 0x80;  // signedInt_1byte (-128的补码)
    
    // reserved_3byte (3字节保留)
    test_data[7] = 0x00;
    test_data[8] = 0x00;
    test_data[9] = 0x00;
    
    // string_3byte: "abc"
    test_data[10] = 'a';
    test_data[11] = 'b';
    test_data[12] = 'c';
    
    // 2. 执行反序列化
    NewMessage_padding_reserved_1_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_padding_reserved_1(
        test_data, sizeof(test_data), result, ByteOrder::Big);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证 struct_1 字段的值
    ASSERT_EQ(result.struct_1.unsignedInt_1byte, 0x7F);  // 127
    ASSERT_EQ(result.struct_1.signedInt_1byte, -128);    // -128
    ASSERT_EQ(result.struct_1.string_3byte, "abc");
    
    // 注意：padding_3byte 和 reserved_3byte 在结构体定义中有，但解析时跳过，序列化时填充0
    
    // 4. 执行序列化
    uint8_t output_buffer[13] = {0};
    WriteResult serialize_result = serialize_NewMessage_padding_reserved_1(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_padding_reserved_1_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_padding_reserved_1 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_padding_reserved_1_boundary_values()
{
    test_utils::test_begin("newmessage_padding_reserved_1_boundary_values (Big Endian)");

    // 准备多组测试用例
    struct TestCase {
        const char* name;
        uint8_t padding_1byte;     // 填充字段
        uint8_t reserved_1byte;    // 保留字段
        uint8_t unsignedInt;       // struct_1.unsignedInt_1byte
        int8_t signedInt;          // struct_1.signedInt_1byte
        std::string string_3byte;  // struct_1.string_3byte
    };
    
    TestCase test_cases[] = {
        // 测试1：最小值边界
        {"Min values",
            0x00,                    // padding_1byte
            0x00,                    // reserved_1byte
            0x00,                    // unsignedInt: 0
            static_cast<int8_t>(0x80), // signedInt: -128 (最小值)
            ""},                     // string: 空
            
        // 测试2：最大值边界
        {"Max values",
            0x00,                    // padding_1byte
            0x00,                    // reserved_1byte
            0xFF,                    // unsignedInt: 255
            0x7F,                    // signedInt: 127 (最大值)
            "XYZ"},                  // string: 正好3字符
            
        // 测试3：中间值
        {"Middle values",
            0x00,                    // padding_1byte
            0x00,                    // reserved_1byte
            0x80,                    // unsignedInt: 128
            static_cast<int8_t>(-64), // signedInt: -64
            "123"},                  // string: 数字
            
        // 测试4：字符串边界情况
        {"String boundaries",
            0x00,                    // padding_1byte
            0x00,                    // reserved_1byte
            0xAA,                    // unsignedInt: 170
            0x55,                    // signedInt: 85
            "\x00\x00\x00"},         // string: 全空字符
            
        // 测试5：字符串包含特殊字符
        {"String with special chars",
            0x00,                    // padding_1byte
            0x00,                    // reserved_1byte
            0x11,                    // unsignedInt: 17
            static_cast<int8_t>(-17), // signedInt: -17
            "a\0b"},                 // string: 包含空字符
            
        // 测试6：填充和保留字段非零（但应被忽略）
        {"Non-zero padding/reserved",
            0xFF,                    // padding_1byte（非零，但应被跳过）
            0xFF,                    // reserved_1byte（非零，但应被跳过）
            0x42,                    // unsignedInt: 66
            0x42,                    // signedInt: 66
            "end"},                  // string: end
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据
        uint8_t test_data[13] = {0};
        
        // padding_1byte 和 reserved_1byte
        test_data[0] = tc.padding_1byte;
        test_data[1] = tc.reserved_1byte;
        
        // struct_1: unsignedInt_1byte
        test_data[2] = tc.unsignedInt;
        
        // padding_3byte (3字节填充，应该为0)
        test_data[3] = 0x00;
        test_data[4] = 0x00;
        test_data[5] = 0x00;
        
        // signedInt_1byte
        test_data[6] = static_cast<uint8_t>(tc.signedInt);
        
        // reserved_3byte (3字节保留，应该为0)
        test_data[7] = 0x00;
        test_data[8] = 0x00;
        test_data[9] = 0x00;
        
        // string_3byte (3字节)
        std::string padded_string = tc.string_3byte;
        if (padded_string.length() > 3) {
            padded_string = padded_string.substr(0, 3);
        }
        while (padded_string.length() < 3) {
            padded_string += '\0';
        }
        std::memcpy(&test_data[10], padded_string.data(), 3);
        
        // 2. 反序列化
        NewMessage_padding_reserved_1_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_padding_reserved_1(
            test_data, sizeof(test_data), result, ByteOrder::Big);
        
        // 应该总是成功
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 3. 验证反序列化结果
        // 注意：padding_1byte 和 reserved_1byte 被跳过，结构体中不会有这些值
        // struct_1.unsignedInt_1byte
        ASSERT_EQ(result.struct_1.unsignedInt_1byte, tc.unsignedInt);
        
        // struct_1.signedInt_1byte
        ASSERT_EQ(static_cast<int8_t>(result.struct_1.signedInt_1byte), tc.signedInt);
        
        // 字符串验证（去除空字符填充）
        std::string result_string = result.struct_1.string_3byte;
        while (!result_string.empty() && result_string.back() == '\0') {
            result_string.pop_back();
        }
        std::string expected_string = tc.string_3byte;
        if (expected_string.length() > 3) {
            expected_string = expected_string.substr(0, 3);
        }
        ASSERT_EQ(result_string, expected_string);
        
        // 4. 序列化（只有当反序列化成功时才进行）
        uint8_t output_buffer[13] = {0};
        WriteResult serialize_result = serialize_NewMessage_padding_reserved_1(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
        
        // 5. 验证序列化结果
        // 注意：序列化后，填充和保留字段应该被写为0，无论原始数据是什么
        // 所以我们需要创建预期的序列化数据
        uint8_t expected_output[13] = {0};
        
        // padding_1byte 和 reserved_1byte 应该为0
        expected_output[0] = 0x00;
        expected_output[1] = 0x00;
        
        // struct_1: unsignedInt_1byte
        expected_output[2] = tc.unsignedInt;
        
        // padding_3byte (3字节填充，应该为0)
        expected_output[3] = 0x00;
        expected_output[4] = 0x00;
        expected_output[5] = 0x00;
        
        // signedInt_1byte
        expected_output[6] = static_cast<uint8_t>(tc.signedInt);
        
        // reserved_3byte (3字节保留，应该为0)
        expected_output[7] = 0x00;
        expected_output[8] = 0x00;
        expected_output[9] = 0x00;
        
        // string_3byte
        std::memcpy(&expected_output[10], padded_string.data(), 3);
        
        // 验证序列化后的数据与预期一致
        ASSERT_MEM_EQ(expected_output, output_buffer, sizeof(expected_output));
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_padding_reserved_1_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_padding_reserved_1 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_padding_reserved_1_error_handling()
{
    test_utils::test_begin("newmessage_padding_reserved_1_error_handling (Big Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_padding_reserved_1_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_padding_reserved_1(
            short_buffer,
            0,  // 长度为0
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_padding_reserved_1_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_padding_reserved_1(
            nullptr,
            13,  // 需要13字节
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
    }

    // 3. 测试反序列化时数据不足的情况
    {
        // 只有5字节，不够13字节
        uint8_t insufficientData[5] = {0};
        NewMessage_padding_reserved_1_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_padding_reserved_1(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
    }

    // 4. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_padding_reserved_1_Result original_data;
        // 设置一些数据
        original_data.struct_1.unsignedInt_1byte = 0x7F;
        original_data.struct_1.signedInt_1byte = -128;
        original_data.struct_1.string_3byte = "abc";
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_padding_reserved_1(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Big
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
    }

    // 5. 测试序列化时缓冲区为空的情况
    {
        NewMessage_padding_reserved_1_Result original_data;
        original_data.struct_1.unsignedInt_1byte = 0x7F;
        
        WriteResult null_buffer_result = serialize_NewMessage_padding_reserved_1(
            original_data,
            nullptr,
            20,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
    }

    // 6. 测试序列化时缓冲区不足的情况
    {
        NewMessage_padding_reserved_1_Result original_data;
        original_data.struct_1.unsignedInt_1byte = 0x7F;
        
        // 需要缓冲区大小: 13字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_padding_reserved_1(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
    }

    // 7. 测试默认构造函数
    {
        NewMessage_padding_reserved_1_Result default_data;
        ASSERT_EQ(default_data.struct_1.unsignedInt_1byte, 0);
        ASSERT_EQ(default_data.struct_1.signedInt_1byte, 0);
        ASSERT_EQ(default_data.struct_1.string_3byte, "");
    }

    // 8. 测试Struct_1的默认构造函数
    {
        NewMessage_padding_reserved_1_Struct_1 default_struct;
        ASSERT_EQ(default_struct.unsignedInt_1byte, 0);
        ASSERT_EQ(default_struct.signedInt_1byte, 0);
        ASSERT_EQ(default_struct.string_3byte, "");
    }

    // 9. 测试序列化时字符串超长的情况（应该截断）
    {
        NewMessage_padding_reserved_1_Result original_data;
        original_data.struct_1.unsignedInt_1byte = 0x7F;
        original_data.struct_1.signedInt_1byte = -128;
        // 字符串超过3字节，序列化时应自动截断
        original_data.struct_1.string_3byte = "abcd";  // 4字节
        
        uint8_t buffer[13];
        WriteResult string_result = serialize_NewMessage_padding_reserved_1(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Big
        );
        // 序列化应该成功，字符串会被截断
        ASSERT_TRUE(string_result.is_success());
        // 验证字符串被截断为"abc"
        ASSERT_EQ(buffer[10], 'a');
        ASSERT_EQ(buffer[11], 'b');
        ASSERT_EQ(buffer[12], 'c');
    }

    // 10. 测试填充字段的正确处理
    {
        // 创建包含非零填充字段的数据
        uint8_t test_data[13] = {0};
        
        // 设置非零的填充和保留字段
        test_data[0] = 0xFF;  // padding_1byte
        test_data[1] = 0xFF;  // reserved_1byte
        
        // 正常数据
        test_data[2] = 0x7F;  // unsignedInt_1byte
        
        // 填充字段非零
        test_data[3] = 0x11;
        test_data[4] = 0x22;
        test_data[5] = 0x33;
        
        test_data[6] = 0x80;  // signedInt_1byte
        
        // 保留字段非零
        test_data[7] = 0x44;
        test_data[8] = 0x55;
        test_data[9] = 0x66;
        
        // 字符串
        test_data[10] = 'a';
        test_data[11] = 'b';
        test_data[12] = 'c';
        
        NewMessage_padding_reserved_1_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_padding_reserved_1(
            test_data, sizeof(test_data), result, ByteOrder::Big);
        
        // 应该成功，填充字段被跳过
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证数据正确解析
        ASSERT_EQ(result.struct_1.unsignedInt_1byte, 0x7F);
        ASSERT_EQ(result.struct_1.signedInt_1byte, -128);
        ASSERT_EQ(result.struct_1.string_3byte, "abc");
        
        // 序列化后，填充和保留字段应该为0
        uint8_t output_buffer[13] = {0};
        WriteResult serialize_result = serialize_NewMessage_padding_reserved_1(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Big);
        
        ASSERT_TRUE(serialize_result.is_success());
        
        // 验证填充字段被正确置0
        ASSERT_EQ(output_buffer[0], 0x00);  // padding_1byte
        ASSERT_EQ(output_buffer[1], 0x00);  // reserved_1byte
        ASSERT_EQ(output_buffer[3], 0x00);  // padding_3byte 第一个字节
        ASSERT_EQ(output_buffer[4], 0x00);  // padding_3byte 第二个字节
        ASSERT_EQ(output_buffer[5], 0x00);  // padding_3byte 第三个字节
        ASSERT_EQ(output_buffer[7], 0x00);  // reserved_3byte 第一个字节
        ASSERT_EQ(output_buffer[8], 0x00);  // reserved_3byte 第二个字节
        ASSERT_EQ(output_buffer[9], 0x00);  // reserved_3byte 第三个字节
    }

    test_utils::test_pass("newmessage_padding_reserved_1_error_handling");
    return true;
}

/**
 * @brief 测试 NewMessage_padding_reserved_1 的完整往返测试
 * 
 * 验证序列化后反序列化能还原原始数据
 */
bool test_newmessage_padding_reserved_1_roundtrip()
{
    test_utils::test_begin("newmessage_padding_reserved_1_roundtrip (Big Endian)");

    // 准备原始数据
    NewMessage_padding_reserved_1_Result original_data;
    
    // 设置所有字段的值
    original_data.struct_1.unsignedInt_1byte = 200;
    original_data.struct_1.signedInt_1byte = -100;
    original_data.struct_1.string_3byte = "xyz";  // 刚好3字符
    
    // 1. 序列化
    uint8_t buffer[13] = {0};
    WriteResult serialize_result = serialize_NewMessage_padding_reserved_1(
        original_data,
        buffer,
        sizeof(buffer),
        ByteOrder::Big
    );
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
    
    // 验证序列化后的填充字段为0
    ASSERT_EQ(buffer[0], 0x00);  // padding_1byte
    ASSERT_EQ(buffer[1], 0x00);  // reserved_1byte
    ASSERT_EQ(buffer[3], 0x00);  // padding_3byte 第一个字节
    ASSERT_EQ(buffer[4], 0x00);  // padding_3byte 第二个字节
    ASSERT_EQ(buffer[5], 0x00);  // padding_3byte 第三个字节
    ASSERT_EQ(buffer[7], 0x00);  // reserved_3byte 第一个字节
    ASSERT_EQ(buffer[8], 0x00);  // reserved_3byte 第二个字节
    ASSERT_EQ(buffer[9], 0x00);  // reserved_3byte 第三个字节
    
    // 2. 反序列化
    NewMessage_padding_reserved_1_Result deserialized_data;
    ParseResult deserialize_result = deserialize_NewMessage_padding_reserved_1(
        buffer,
        sizeof(buffer),
        deserialized_data,
        ByteOrder::Big
    );
    
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
    
    // 3. 验证数据一致性
    ASSERT_EQ(original_data.struct_1.unsignedInt_1byte, deserialized_data.struct_1.unsignedInt_1byte);
    ASSERT_EQ(original_data.struct_1.signedInt_1byte, deserialized_data.struct_1.signedInt_1byte);
    ASSERT_EQ(original_data.struct_1.string_3byte, deserialized_data.struct_1.string_3byte);
    
    // 4. 再次序列化验证一致性
    uint8_t buffer2[13] = {0};
    WriteResult serialize_result2 = serialize_NewMessage_padding_reserved_1(
        deserialized_data,
        buffer2,
        sizeof(buffer2),
        ByteOrder::Big
    );
    
    ASSERT_TRUE(serialize_result2.is_success());
    ASSERT_EQ(serialize_result2.bytes_written, sizeof(buffer));
    
    // 验证两次序列化结果相同
    ASSERT_MEM_EQ(buffer, buffer2, sizeof(buffer));
    
    test_utils::test_pass("newmessage_padding_reserved_1_roundtrip");
    return true;
}

/**
 * @brief 测试填充字段的字节序独立性
 * 
 * 验证填充字段不受字节序影响
 */
bool test_newmessage_padding_reserved_1_padding_independence()
{
    test_utils::test_begin("newmessage_padding_reserved_1_padding_independence");

    // 由于所有字段都是单字节，字节序应该不影响结果
    // 但为了完整性，我们可以测试一下不同字节序下的填充字段处理
    
    // 创建测试数据
    NewMessage_padding_reserved_1_Result test_data;
    test_data.struct_1.unsignedInt_1byte = 0xAA;
    test_data.struct_1.signedInt_1byte = 0x55;
    test_data.struct_1.string_3byte = "123";
    
    // 用大端序序列化
    uint8_t big_buffer[13] = {0};
    WriteResult big_serialize = serialize_NewMessage_padding_reserved_1(
        test_data,
        big_buffer,
        sizeof(big_buffer),
        ByteOrder::Big
    );
    
    ASSERT_TRUE(big_serialize.is_success());
    
    // 用小端序序列化
    uint8_t little_buffer[13] = {0};
    WriteResult little_serialize = serialize_NewMessage_padding_reserved_1(
        test_data,
        little_buffer,
        sizeof(little_buffer),
        ByteOrder::Little
    );
    
    ASSERT_TRUE(little_serialize.is_success());
    
    // 对于单字节字段，大小端序应该产生相同的结果
    // 因为单字节不需要字节序转换
    // 填充字段都是0，也应该相同
    ASSERT_MEM_EQ(big_buffer, little_buffer, sizeof(big_buffer));
    
    std::cout << "  [OK] Padding field byte order independence test passed" << std::endl;
    
    test_utils::test_pass("newmessage_padding_reserved_1_padding_independence");
    return true;
}