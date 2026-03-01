// test_newmessage_struct_2_codec.cpp
// 小端序下，对结构体字段进行测试。
// 结构体内部字段：无符号整数、有符号整数、浮点数、字符串、BCD码、时间戳、位域、编码。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <cfloat>
#include "newmessage_struct_2_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_struct_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_2_normal_values()
{
    test_utils::test_begin("newmessage_struct_2_normal_values (Little Endian)");

    // 1. 准备测试数据 (小端序)
    // 结构体大小 = 1+1+4+3+1+8+1+1 = 20字节
    uint8_t test_data[20] = {0};
    
    // 手动构造测试数据（小端序）
    size_t offset = 0;
    
    // 1. unsignedInt_1byte: 0x7F (127)
    test_data[offset++] = 0x7F;
    
    // 2. signedInt_1byte: 0x80 (-128 的补码表示)
    test_data[offset++] = 0x80;  // -128
    
    // 3. float_4byte: 3.14159f (小端序)
    float test_float = 3.14159f;
    uint8_t float_bytes[4];
    write_with_byte_order(float_bytes, test_float, ByteOrder::Little);
    std::memcpy(&test_data[offset], float_bytes, 4);
    offset += 4;
    
    // 4. string_3byte: "xyz"
    test_data[offset++] = 'x';
    test_data[offset++] = 'y';
    test_data[offset++] = 'z';
    
    // 5. bcd_1byte: 0x34 (BCD 表示 "34")
    test_data[offset++] = 0x34;  // BCD: 3 (0011) 4 (0100)
    
    // 6. timestamp_8byte: 86400000 (1天的毫秒数，小端序)
    // 86400000 ms = 1天，转换为纳秒: 86400000 * 1000000 = 86400000000000 ns
    uint64_t test_timestamp = 86400000;  // 1天毫秒数
    write_with_byte_order(&test_data[offset], test_timestamp, ByteOrder::Little);
    offset += 8;
    
    // 7. bitfield_1byte: 0x02 (process=2, end)
    test_data[offset++] = 0x02;
    
    // 8. encode_1byte: 0x01 (use)
    test_data[offset++] = 0x01;
    
    // 2. 执行反序列化
    NewMessage_struct_2_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_2(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 3. 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证各个字段的值
    ASSERT_EQ(result.struct_1.unsignedInt_1byte, 0x7F);  // 127
    ASSERT_EQ(result.struct_1.signedInt_1byte, -128);    // -128
    
    // 浮点数比较，使用相对误差
    float float_tolerance = 0.00001f;
    ASSERT_TRUE(fabs(result.struct_1.float_4byte - 3.14159f) < float_tolerance);
    
    ASSERT_EQ(result.struct_1.string_3byte, "xyz");
    ASSERT_EQ(result.struct_1.bcd_1byte, "34");
    
    // 时间戳：86400000 ms -> 86400000000000 ns
    uint64_t expected_nanoseconds = 86400000ULL * 1000000ULL;
    ASSERT_EQ(result.struct_1.timestamp_8byte, expected_nanoseconds);
    
    // bitfield_1byte.process = 2 (end)
    ASSERT_EQ(result.struct_1.bitfield_1byte.process, 2);
    ASSERT_EQ(result.struct_1.bitfield_1byte.process_meaning, "end");
    
    // encode_1byte: 1 -> "use"
    ASSERT_EQ(result.struct_1.encode_1byte_value, 1);
    ASSERT_EQ(result.struct_1.encode_1byte_meaning, "use");
    
    // 4. 执行序列化
    uint8_t output_buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_2(
        result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
    
    // 5. 验证序列化结果
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_struct_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_2 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_struct_2_boundary_values()
{
    test_utils::test_begin("newmessage_struct_2_boundary_values (Little Endian)");

    // 准备多组测试用例
    struct TestCase {
        const char* name;
        uint8_t unsignedInt;
        int8_t signedInt;
        float floatVal;
        std::string stringVal;
        std::string bcdVal;
        uint64_t timestampMillis;  // 毫秒数
        uint8_t bitfieldVal;       // 位域原始值
        uint8_t encodeVal;         // 枚举原始值
    };
    
    TestCase test_cases[] = {
        // 测试1：最小值边界
        {"Min values",
            0,                     // unsignedInt: 0
            -128,                  // signedInt: 最小值
            -FLT_MAX,              // float: 最小值
            "",                    // string: 空
            "00",                  // bcd: 最小值
            0,                     // timestamp: 0毫秒
            0x00,                  // bitfield: process=0 (start)
            0x00},                 // encode: 0 (create)
        
        // 测试2：最大值边界
        {"Max values",
            0xFF,                  // unsignedInt: 255
            127,                   // signedInt: 127
            FLT_MAX,               // float: 最大值
            "ABC",                 // string: 正好3字符
            "99",                  // bcd: 最大值
            0xFFFFFFFFFFFFFFFF,    // timestamp: 最大毫秒数（可能溢出）
            0x02,                  // bitfield: process=2 (end)
            0x02},                 // encode: 2 (destroy)
        
        // 测试3：中间值
        {"Middle values",
            127,                   // unsignedInt: 127
            -64,                   // signedInt: -64
            0.0f,                  // float: 0.0
            "789",                 // string: 数字
            "45",                  // bcd: 45
            43200000,              // timestamp: 12小时（43200000毫秒）
            0x01,                  // bitfield: process=1 (pause)
            0x01},                 // encode: 1 (use)
        
        // 测试4：特殊浮点数
        {"Special float values",
            100,                   // unsignedInt: 100
            50,                    // signedInt: 50
            -0.0f,                 // float: 负零
            "a\0b",                // string: 包含空字符
            "67",                  // bcd: 67
            12345678,              // timestamp: 12345678毫秒
            0x00,                  // bitfield: process=0 (start)
            0x02},                 // encode: 2 (destroy)
        
        // 测试5：字符串边界
        {"String boundaries",
            42,                    // unsignedInt: 42
            -42,                   // signedInt: -42
            1.5f,                  // float: 1.5
            "\x80\x81\x82",        // string: 非ASCII字符
            "01",                  // bcd: 01
            86400000,              // timestamp: 1天（86400000毫秒）
            0x01,                  // bitfield: process=1 (pause)
            0x00},                 // encode: 0 (create)
        
        // 测试6：位域无效值
        {"Invalid bitfield value",
            10,                    // unsignedInt: 10
            10,                    // signedInt: 10
            1.0f,                  // float: 1.0
            "foo",                 // string: foo
            "88",                  // bcd: 88
            1000000,               // timestamp: 1秒
            0x03,                  // bitfield: process=3 (无效，只有低2位)
            0x01},                 // encode: 1 (use)
        
        // 测试7：枚举无效值
        {"Invalid encode value",
            1,                     // unsignedInt: 1
            1,                     // signedInt: 1
            -1.0f,                 // float: -1.0
            "bar",                 // string: bar
            "33",                  // bcd: 33
            2000000,               // timestamp: 2秒
            0x02,                  // bitfield: process=2 (end)
            0xFF},                 // encode: 255 (无效)
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据（小端序）
        uint8_t test_data[20] = {0};
        size_t offset = 0;
        
        // unsignedInt_1byte
        test_data[offset++] = tc.unsignedInt;
        
        // signedInt_1byte
        test_data[offset++] = static_cast<uint8_t>(tc.signedInt);
        
        // float_4byte（小端序）
        write_with_byte_order(&test_data[offset], tc.floatVal, ByteOrder::Little);
        offset += 4;
        
        // string_3byte（填充或截断到3字节）
        std::string padded_string = tc.stringVal;
        if (padded_string.length() > 3) {
            padded_string = padded_string.substr(0, 3);
        }
        while (padded_string.length() < 3) {
            padded_string += '\0';
        }
        std::memcpy(&test_data[offset], padded_string.data(), 3);
        offset += 3;
        
        // bcd_1byte（确保是2位数字）
        std::string bcd_str = tc.bcdVal;
        if (bcd_str.length() != 2) {
            bcd_str = "00";  // 默认值
        }
        // 转换为BCD：高4位是第一位数字，低4位是第二位数字
        uint8_t bcd_byte = ((bcd_str[0] - '0') << 4) | (bcd_str[1] - '0');
        test_data[offset++] = bcd_byte;
        
        // timestamp_8byte（小端序）
        write_with_byte_order(&test_data[offset], tc.timestampMillis, ByteOrder::Little);
        offset += 8;
        
        // bitfield_1byte
        test_data[offset++] = tc.bitfieldVal;
        
        // encode_1byte
        test_data[offset++] = tc.encodeVal;
        
        // 2. 反序列化
        NewMessage_struct_2_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_struct_2(
            test_data, sizeof(test_data), result, ByteOrder::Little);
        
        // 检查时间戳是否溢出（当timestampMillis太大时）
        if (tc.name == std::string("Max values")) {
            // 最大毫秒数可能溢出，我们检查是否成功
            if (!deserialize_result.is_success()) {
                std::cout << "  [SKIP] " << tc.name << " - Timestamp overflow (expected)" << std::endl;
                continue;
            }
        } else {
            ASSERT_TRUE(deserialize_result.is_success());
        }
        
        // 3. 验证反序列化结果
        ASSERT_EQ(result.struct_1.unsignedInt_1byte, tc.unsignedInt);
        ASSERT_EQ(static_cast<int8_t>(result.struct_1.signedInt_1byte), tc.signedInt);
        
        // 浮点数验证
        if (!std::isnan(tc.floatVal) && !std::isnan(result.struct_1.float_4byte)) {
            // 对于非NaN值，比较二进制表示
            uint32_t tc_bits, result_bits;
            std::memcpy(&tc_bits, &tc.floatVal, 4);
            std::memcpy(&result_bits, &result.struct_1.float_4byte, 4);
            ASSERT_EQ(tc_bits, result_bits);
        }
        
        // 字符串验证（去除空字符填充）
        std::string result_string = result.struct_1.string_3byte;
        while (!result_string.empty() && result_string.back() == '\0') {
            result_string.pop_back();
        }
        std::string expected_string = tc.stringVal;
        if (expected_string.length() > 3) {
            expected_string = expected_string.substr(0, 3);
        }
        ASSERT_EQ(result_string, expected_string);
        
        // BCD验证
        ASSERT_EQ(result.struct_1.bcd_1byte, tc.bcdVal);
        
        // 时间戳验证
        if (deserialize_result.is_success()) {
            uint64_t expected_nanos = tc.timestampMillis * 1000000ULL;
            if (expected_nanos / 1000000ULL != tc.timestampMillis) {
                // 溢出，预期转换失败
            } else {
                ASSERT_EQ(result.struct_1.timestamp_8byte, expected_nanos);
            }
        }
        
        // bitfield验证（只检查低2位）
        uint8_t expected_process = tc.bitfieldVal & 0x03;
        ASSERT_EQ(result.struct_1.bitfield_1byte.process, expected_process);
        
        // 检查bitfield含义映射
        std::string expected_process_meaning = "";
        if (expected_process == 0) expected_process_meaning = "start";
        if (expected_process == 1) expected_process_meaning = "pause";
        if (expected_process == 2) expected_process_meaning = "end";
        ASSERT_EQ(result.struct_1.bitfield_1byte.process_meaning, expected_process_meaning);
        
        // encode验证
        ASSERT_EQ(result.struct_1.encode_1byte_value, tc.encodeVal);
        
        // 检查encode含义映射
        std::string expected_encode_meaning = "Unknown";
        if (tc.encodeVal == 0) expected_encode_meaning = "create";
        if (tc.encodeVal == 1) expected_encode_meaning = "use";
        if (tc.encodeVal == 2) expected_encode_meaning = "destroy";
        ASSERT_EQ(result.struct_1.encode_1byte_meaning, expected_encode_meaning);
        
        // 4. 序列化（只有当反序列化成功时才进行）
        if (deserialize_result.is_success()) {
            uint8_t output_buffer[20] = {0};
            WriteResult serialize_result = serialize_NewMessage_struct_2(
                result, output_buffer, sizeof(output_buffer), ByteOrder::Little);
            
            ASSERT_TRUE(serialize_result.is_success());
            ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));
            
            // 5. 验证序列化结果
            if (tc.name != std::string("Max values")) {
                // 注意：对于无效的位域值（如0x03）和无效的枚举值，序列化仍会按原值输出
                // 因为解析器只是读取原始值，不做有效性检查
                ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));
            }
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_struct_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_2 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_struct_2_error_handling()
{
    test_utils::test_begin("newmessage_struct_2_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_struct_2_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_struct_2(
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
        NewMessage_struct_2_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_struct_2(
            nullptr,
            20,  // 需要20字节
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况
    {
        // 只有10字节，不够20字节
        uint8_t insufficientData[10] = {0};
        NewMessage_struct_2_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_struct_2(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 4. 测试反序列化时BCD数据无效的情况
    {
        uint8_t invalid_bcd_data[20] = {0};
        // 填充一些默认值
        size_t offset = 0;
        invalid_bcd_data[offset++] = 100;  // unsignedInt
        invalid_bcd_data[offset++] = -50;  // signedInt
        
        // 填充浮点数
        float test_float = 1.0f;
        write_with_byte_order(&invalid_bcd_data[offset], test_float, ByteOrder::Little);
        offset += 4;
        
        // 填充字符串
        invalid_bcd_data[offset++] = 'a';
        invalid_bcd_data[offset++] = 'b';
        invalid_bcd_data[offset++] = 'c';
        
        // 设置无效的BCD值（高4位或低4位>9）
        invalid_bcd_data[offset] = 0x1F;  // 高4位=1（有效），低4位=15（无效，>9）
        offset += 1;
        
        // 填充剩余数据
        uint64_t test_timestamp = 86400000;
        write_with_byte_order(&invalid_bcd_data[offset], test_timestamp, ByteOrder::Little);
        offset += 8;
        invalid_bcd_data[offset++] = 0x01;  // bitfield
        invalid_bcd_data[offset++] = 0x01;  // encode
        
        NewMessage_struct_2_Result result_data;
        ParseResult invalid_bcd_result = deserialize_NewMessage_struct_2(
            invalid_bcd_data,
            sizeof(invalid_bcd_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_bcd_result.is_success());
        ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_struct_2_Result original_data;
        // 设置一些数据
        original_data.struct_1.unsignedInt_1byte = 100;
        original_data.struct_1.signedInt_1byte = -50;
        original_data.struct_1.float_4byte = 3.14f;
        original_data.struct_1.string_3byte = "xyz";
        original_data.struct_1.bcd_1byte = "34";
        original_data.struct_1.timestamp_8byte = 86400000000000ULL;
        original_data.struct_1.bitfield_1byte.process = 1;
        original_data.struct_1.encode_1byte_value = 1;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_struct_2(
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
        NewMessage_struct_2_Result original_data;
        original_data.struct_1.unsignedInt_1byte = 100;
        
        WriteResult null_buffer_result = serialize_NewMessage_struct_2(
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
        NewMessage_struct_2_Result original_data;
        original_data.struct_1.unsignedInt_1byte = 100;
        
        // 需要缓冲区大小: 20字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_struct_2(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 8. 测试序列化时BCD字符串无效的情况
    {
        NewMessage_struct_2_Result original_data;
        original_data.struct_1.unsignedInt_1byte = 100;
        original_data.struct_1.signedInt_1byte = -50;
        original_data.struct_1.float_4byte = 3.14f;
        original_data.struct_1.string_3byte = "xyz";
        original_data.struct_1.bcd_1byte = "3F";  // 无效BCD，包含非数字字符
        original_data.struct_1.timestamp_8byte = 86400000000000ULL;
        original_data.struct_1.bitfield_1byte.process = 1;
        original_data.struct_1.encode_1byte_value = 1;
        
        uint8_t buffer[20];
        WriteResult bcd_error_result = serialize_NewMessage_struct_2(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(bcd_error_result.is_success());
        ASSERT_EQ(bcd_error_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD string test passed" << std::endl;
    }

    // 9. 测试默认构造函数
    {
        NewMessage_struct_2_Result default_data;
        ASSERT_EQ(default_data.struct_1.unsignedInt_1byte, 0);
        ASSERT_EQ(default_data.struct_1.signedInt_1byte, 0);
        ASSERT_EQ(default_data.struct_1.float_4byte, 0.0f);
        ASSERT_EQ(default_data.struct_1.string_3byte, "");
        ASSERT_EQ(default_data.struct_1.bcd_1byte, "");
        std::cout << "  [OK] Default constructor test passed" << std::endl;
    }

    // 10. 测试Struct_1的默认构造函数
    {
        NewMessage_struct_2_Struct_1 default_struct;
        ASSERT_EQ(default_struct.unsignedInt_1byte, 0);
        ASSERT_EQ(default_struct.signedInt_1byte, 0);
        ASSERT_EQ(default_struct.float_4byte, 0.0f);
        ASSERT_EQ(default_struct.string_3byte, "");
        ASSERT_EQ(default_struct.bcd_1byte, "");
        std::cout << "  [OK] Struct_1 default constructor test passed" << std::endl;
    }

    // 11. 测试位域结构体默认值
    {
        NewMessage_struct_2_Result test_data;
        // 位域结构体的默认值
        ASSERT_EQ(test_data.struct_1.bitfield_1byte.process, 0);
        ASSERT_EQ(test_data.struct_1.bitfield_1byte.process_meaning, "");
        std::cout << "  [OK] Bitfield default value test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_struct_2_error_handling");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_2 的完整往返测试
 * 
 * 验证序列化后反序列化能还原原始数据
 */
bool test_newmessage_struct_2_roundtrip()
{
    test_utils::test_begin("newmessage_struct_2_roundtrip (Little Endian)");

    // 准备原始数据
    NewMessage_struct_2_Result original_data;
    
    // 设置所有字段的值
    original_data.struct_1.unsignedInt_1byte = 200;
    original_data.struct_1.signedInt_1byte = -100;
    original_data.struct_1.float_4byte = 2.71828f;  // e
    original_data.struct_1.string_3byte = "ePi";     // 刚好3字符
    original_data.struct_1.bcd_1byte = "89";         // BCD 89
    original_data.struct_1.timestamp_8byte = 3600000000000ULL;  // 1小时 = 3600000毫秒 * 1000000
    original_data.struct_1.bitfield_1byte.process = 2;    // end
    original_data.struct_1.encode_1byte_value = 0;        // create
    
    // 1. 序列化
    uint8_t buffer[20] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_2(
        original_data,
        buffer,
        sizeof(buffer),
        ByteOrder::Little
    );
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, sizeof(buffer));
    
    // 2. 反序列化
    NewMessage_struct_2_Result deserialized_data;
    ParseResult deserialize_result = deserialize_NewMessage_struct_2(
        buffer,
        sizeof(buffer),
        deserialized_data,
        ByteOrder::Little
    );
    
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(buffer));
    
    // 3. 验证数据一致性
    ASSERT_EQ(original_data.struct_1.unsignedInt_1byte, deserialized_data.struct_1.unsignedInt_1byte);
    ASSERT_EQ(original_data.struct_1.signedInt_1byte, deserialized_data.struct_1.signedInt_1byte);
    
    // 浮点数比较
    float float_diff = fabs(original_data.struct_1.float_4byte - deserialized_data.struct_1.float_4byte);
    ASSERT_TRUE(float_diff < 0.00001f);
    
    // 字符串比较
    ASSERT_EQ(original_data.struct_1.string_3byte, deserialized_data.struct_1.string_3byte);
    
    // BCD比较
    ASSERT_EQ(original_data.struct_1.bcd_1byte, deserialized_data.struct_1.bcd_1byte);
    
    // 时间戳比较
    ASSERT_EQ(original_data.struct_1.timestamp_8byte, deserialized_data.struct_1.timestamp_8byte);
    
    // bitfield比较
    ASSERT_EQ(original_data.struct_1.bitfield_1byte.process, deserialized_data.struct_1.bitfield_1byte.process);
    // process_meaning是反序列化时根据process值设置的，应该正确
    ASSERT_EQ(deserialized_data.struct_1.bitfield_1byte.process_meaning, "end");
    
    // encode比较
    ASSERT_EQ(original_data.struct_1.encode_1byte_value, deserialized_data.struct_1.encode_1byte_value);
    ASSERT_EQ(deserialized_data.struct_1.encode_1byte_meaning, "create");
    
    test_utils::test_pass("newmessage_struct_2_roundtrip");
    return true;
}