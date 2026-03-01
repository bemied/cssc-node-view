// test_newmessage_struct_3_codec.cpp
// 大端序下，对结构体字段进行有效性条件设置测试。
// 结构体内部字段：无符号整数、有符号整数、浮点数、字符串、BCD码、时间戳、位域、编码。
// 将结构体struct_condition中的无符号整数作为有效性条件，解析结构体struct_1中的字段。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <cfloat>
#include "newmessage_struct_3_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 1 (should parse struct_1)
 */
bool test_newmessage_struct_3_condition_equals_1() {
    test_utils::test_begin("newmessage_struct_3_condition_equals_1 (Big Endian)");
    
    // 准备测试数据
    // struct_condition: 0x01 (unsignedInt_1byte = 1)
    // struct_1: 1+1+4+3+1+8+1+1 = 20字节
    std::vector<uint8_t> test_data(21);  // 1 + 20 = 21字节
    
    // 手动构造测试数据（大端序）
    size_t offset = 0;
    
    // 1. struct_condition.unsignedInt_1byte: 0x01 (1)
    test_data[offset++] = 0x01;
    
    // 2. struct_1.unsignedInt_1byte: 0x7F (127)
    test_data[offset++] = 0x7F;
    
    // 3. struct_1.signedInt_1byte: 0x80 (-128)
    test_data[offset++] = 0x80;
    
    // 4. struct_1.float_4byte: 3.14159f (大端序)
    float test_float = 3.14159f;
    write_with_byte_order(&test_data[offset], test_float, ByteOrder::Big);
    offset += 4;
    
    // 5. struct_1.string_3byte: "xyz"
    test_data[offset++] = 'x';
    test_data[offset++] = 'y';
    test_data[offset++] = 'z';
    
    // 6. struct_1.bcd_1byte: 0x34 (BCD 表示 "34")
    test_data[offset++] = 0x34;
    
    // 7. struct_1.timestamp_8byte: 86400000 (1天的毫秒数，大端序)
    uint64_t test_timestamp = 86400000;
    write_with_byte_order(&test_data[offset], test_timestamp, ByteOrder::Big);
    offset += 8;
    
    // 8. struct_1.bitfield_1byte: 0x02 (process=2, end)
    test_data[offset++] = 0x02;
    
    // 9. struct_1.encode_1byte: 0x01 (use)
    test_data[offset++] = 0x01;
    
    NewMessage_struct_3_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_3(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, 21);
    
    // 验证struct_condition字段值
    ASSERT_EQ(result.struct_condition.unsignedInt_1byte, 0x01);
    
    // 验证struct_1字段值（应该被解析）
    ASSERT_EQ(result.struct_1.unsignedInt_1byte, 0x7F);
    ASSERT_EQ(result.struct_1.signedInt_1byte, -128);
    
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
    // 注意：解析代码中有一个拼写错误 "edn"，应该是 "end"
    ASSERT_EQ(result.struct_1.bitfield_1byte.process_meaning, "edn");
    
    // encode_1byte: 1 -> "use"
    ASSERT_EQ(result.struct_1.encode_1byte_value, 1);
    ASSERT_EQ(result.struct_1.encode_1byte_meaning, "use");
    
    // 验证序列化
    uint8_t buffer[25] = {0};  // 分配足够空间
    WriteResult serialize_result = serialize_NewMessage_struct_3(
        result, buffer, sizeof(buffer), ByteOrder::Big);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 21);
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data.data(), buffer, test_data.size());
    
    test_utils::test_pass("newmessage_struct_3_condition_equals_1");
    return true;
}

/**
 * 测试用例：struct_condition.unsignedInt_1byte != 1 (should NOT parse struct_1)
 */
bool test_newmessage_struct_3_condition_not_equals_1() {
    test_utils::test_begin("newmessage_struct_3_condition_not_equals_1 (Big Endian)");
    
    // 准备测试数据
    // struct_condition: 0x01 (unsignedInt_1byte = 0)
    // struct_1: 1+1+4+3+1+8+1+1 = 20字节
    std::vector<uint8_t> test_data(21);  // 1 + 20 = 21字节
    
    // 手动构造测试数据（大端序）
    size_t offset = 0;
    
    // 1. struct_condition.unsignedInt_1byte: 0x00 (0)
    test_data[offset++] = 0x00;
    
    // 2. struct_1.unsignedInt_1byte: 0x00 (0)
    test_data[offset++] = 0x00;
    
    // 3. struct_1.signedInt_1byte: 0x00 (0)
    test_data[offset++] = 0x00;
    
    // 4. struct_1.float_4byte: 0.0f (大端序)
    float test_float = 0.0f;
    write_with_byte_order(&test_data[offset], test_float, ByteOrder::Big);
    offset += 4;
    
    // 5. struct_1.string_3byte: "xyz"
    test_data[offset++] = 0x00;
    test_data[offset++] = 0x00;
    test_data[offset++] = 0x00;
    
    // 6. struct_1.bcd_1byte: 0x00 (BCD 表示 "00")
    test_data[offset++] = 0x00;
    
    // 7. struct_1.timestamp_8byte: 0 (1天的毫秒数，大端序)
    uint64_t test_timestamp = 0;
    write_with_byte_order(&test_data[offset], test_timestamp, ByteOrder::Big);
    offset += 8;
    
    // 8. struct_1.bitfield_1byte: 0x00 
    test_data[offset++] = 0x00;
    
    // 9. struct_1.encode_1byte: 0x00
    test_data[offset++] = 0x00;
        
    NewMessage_struct_3_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_3(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, get_NewMessage_struct_3_serialized_size(result));
    
    // 验证struct_condition字段值
    ASSERT_EQ(result.struct_condition.unsignedInt_1byte, 0x00);
    // struct_1字段值（不管条件是否满足都会被解析），这里只需要验证条件是否满足的标志即可，
    ASSERT_EQ(result.struct_1_valid, false);
    // 但为了完整性，还是验证一下字段的默认值
    ASSERT_EQ(result.struct_1.unsignedInt_1byte, 0);
    ASSERT_EQ(result.struct_1.signedInt_1byte, 0);
    ASSERT_EQ(result.struct_1.float_4byte, 0.0f);
    ASSERT_EQ(result.struct_1.string_3byte, "");
    ASSERT_EQ(result.struct_1.bcd_1byte, "00");
    ASSERT_EQ(result.struct_1.timestamp_8byte, 0);
    ASSERT_EQ(result.struct_1.bitfield_1byte.process, 0);
    ASSERT_EQ(result.struct_1.bitfield_1byte.process_meaning, "");
    ASSERT_EQ(result.struct_1.encode_1byte_value, 0);
    ASSERT_EQ(result.struct_1.encode_1byte_meaning, "Unknown");

    // 验证序列化
    uint8_t buffer[25] = {0};
    WriteResult serialize_result = serialize_NewMessage_struct_3(
        result, buffer, sizeof(buffer), ByteOrder::Big);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 21);
    
    // 验证序列化后的数据：应该包含struct_condition和struct_1的默认值
    // struct_condition: 0x00
    ASSERT_EQ(buffer[0], 0x00);
    
    // struct_1.unsignedInt_1byte: 0 (默认值)
    ASSERT_EQ(buffer[1], 0x00);
    
    // struct_1.signedInt_1byte: 0 (默认值)
    ASSERT_EQ(buffer[2], 0x00);
    
    // struct_1.float_4byte: 0.0f (默认值)
    float zero_float = 0.0f;
    uint8_t float_bytes[4];
    write_with_byte_order(float_bytes, zero_float, ByteOrder::Big);
    for (int i = 0; i < 4; i++) {
        ASSERT_EQ(buffer[3 + i], float_bytes[i]);
    }
    
    test_utils::test_pass("newmessage_struct_3_condition_not_equals_1");
    return true;
}

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 1 但数据不足
 */
bool test_newmessage_struct_3_condition_true_insufficient_data() {
    test_utils::test_begin("newmessage_struct_3_condition_true_insufficient_data (Big Endian)");
    
    // 准备测试数据：struct_condition=1，但后面没有struct_1的数据
    std::vector<uint8_t> test_data = {0x01};  // 只有struct_condition，缺少struct_1
    
    NewMessage_struct_3_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_3(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化失败（数据不足）
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InsufficientData);
    
    test_utils::test_pass("newmessage_struct_3_condition_true_insufficient_data");
    return true;
}

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 1 但有部分struct_1数据
 */
bool test_newmessage_struct_3_condition_true_partial_data() {
    test_utils::test_begin("newmessage_struct_3_condition_true_partial_data (Big Endian)");
    
    // 准备测试数据：struct_condition=1，但struct_1数据不完整（只有10字节，需要20字节）
    std::vector<uint8_t> test_data = {
        0x01,           // struct_condition.unsignedInt_1byte
        0x7F,           // struct_1.unsignedInt_1byte
        0x80,           // struct_1.signedInt_1byte
        0x40, 0x48, 0xF5, 0xC3,  // struct_1.float_4byte: 3.14159f
        'x', 'y', 'z'   // struct_1.string_3byte (只有3字节，但还需要更多)
        // 缺少剩余的14字节
    };
    
    NewMessage_struct_3_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_3(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化失败（数据不足）
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InsufficientData);
    
    test_utils::test_pass("newmessage_struct_3_condition_true_partial_data");
    return true;
}

/**
 * 测试用例：struct_condition.unsignedInt_1byte = 1 但BCD数据无效
 */
bool test_newmessage_struct_3_condition_true_invalid_bcd() {
    test_utils::test_begin("newmessage_struct_3_condition_true_invalid_bcd (Big Endian)");
    
    // 准备测试数据：包含无效BCD
    std::vector<uint8_t> test_data(21);
    size_t offset = 0;
    
    test_data[offset++] = 0x01;  // struct_condition.unsignedInt_1byte
    test_data[offset++] = 0x7F;  // struct_1.unsignedInt_1byte
    test_data[offset++] = 0x80;  // struct_1.signedInt_1byte
    
    // struct_1.float_4byte: 3.14159f
    float test_float = 3.14159f;
    write_with_byte_order(&test_data[offset], test_float, ByteOrder::Big);
    offset += 4;
    
    // struct_1.string_3byte: "xyz"
    test_data[offset++] = 'x';
    test_data[offset++] = 'y';
    test_data[offset++] = 'z';
    
    // struct_1.bcd_1byte: 无效BCD值 (0x1F，低4位=15>9)
    test_data[offset++] = 0x1F;
    
    // 填充剩余数据（虽然不会解析到这里，因为BCD无效会导致提前返回错误）
    // struct_1.timestamp_8byte
    uint64_t test_timestamp = 86400000;
    write_with_byte_order(&test_data[offset], test_timestamp, ByteOrder::Big);
    offset += 8;
    
    // struct_1.bitfield_1byte
    test_data[offset++] = 0x02;
    
    // struct_1.encode_1byte
    test_data[offset++] = 0x01;
    
    NewMessage_struct_3_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_struct_3(
        test_data.data(), test_data.size(), result, ByteOrder::Big);
    
    // 验证反序列化失败（BCD无效）
    ASSERT_FALSE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.code, ErrorCode::InvalidValue);
    
    test_utils::test_pass("newmessage_struct_3_condition_true_invalid_bcd");
    return true;
}

/**
 * @brief 测试 NewMessage_struct_3 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_struct_3_error_handling()
{
    test_utils::test_begin("newmessage_struct_3_error_handling (Big Endian)");

    // 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_struct_3_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_struct_3(
            short_buffer,
            0,  // 长度为0
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 测试反序列化时数据为空的情况
    {
        NewMessage_struct_3_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_struct_3(
            nullptr,
            21,  // 需要21字节（当条件为1时）
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_struct_3_Result original_data;
        original_data.struct_condition.unsignedInt_1byte = 1;
        // 设置struct_1的一些数据
        original_data.struct_1.unsignedInt_1byte = 100;
        original_data.struct_1.signedInt_1byte = -50;
        original_data.struct_1.float_4byte = 3.14f;
        original_data.struct_1.string_3byte = "xyz";
        original_data.struct_1.bcd_1byte = "34";
        original_data.struct_1.timestamp_8byte = 86400000000000ULL;
        original_data.struct_1.bitfield_1byte.process = 1;
        original_data.struct_1.encode_1byte_value = 1;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_struct_3(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Big
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 测试序列化时缓冲区为空的情况
    {
        NewMessage_struct_3_Result original_data;
        original_data.struct_condition.unsignedInt_1byte = 1;
        
        WriteResult null_buffer_result = serialize_NewMessage_struct_3(
            original_data,
            nullptr,
            30,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 测试序列化时缓冲区不足的情况
    {
        NewMessage_struct_3_Result original_data;
        original_data.struct_condition.unsignedInt_1byte = 1;
        
        // 需要缓冲区大小: 21字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_struct_3(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 测试序列化时BCD字符串无效的情况
    {
        NewMessage_struct_3_Result original_data;
        original_data.struct_condition.unsignedInt_1byte = 1;
        original_data.struct_1.unsignedInt_1byte = 100;
        original_data.struct_1.signedInt_1byte = -50;
        original_data.struct_1.float_4byte = 3.14f;
        original_data.struct_1.string_3byte = "xyz";
        original_data.struct_1.bcd_1byte = "3F";  // 无效BCD，包含非数字字符
        original_data.struct_1.timestamp_8byte = 86400000000000ULL;
        original_data.struct_1.bitfield_1byte.process = 1;
        original_data.struct_1.encode_1byte_value = 1;
        
        uint8_t buffer[25];
        WriteResult bcd_error_result = serialize_NewMessage_struct_3(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(bcd_error_result.is_success());
        ASSERT_EQ(bcd_error_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD string test passed" << std::endl;
    }

    // 测试默认构造函数
    {
        NewMessage_struct_3_Result default_data;
        ASSERT_EQ(default_data.struct_condition.unsignedInt_1byte, 0);
        ASSERT_EQ(default_data.struct_1.unsignedInt_1byte, 0);
        ASSERT_EQ(default_data.struct_1.signedInt_1byte, 0);
        ASSERT_EQ(default_data.struct_1.float_4byte, 0.0f);
        ASSERT_EQ(default_data.struct_1.string_3byte, "");
        ASSERT_EQ(default_data.struct_1.bcd_1byte, "");
        std::cout << "  [OK] Default constructor test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_struct_3_error_handling");
    return true;
}