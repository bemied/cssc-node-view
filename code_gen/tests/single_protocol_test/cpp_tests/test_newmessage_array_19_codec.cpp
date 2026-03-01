// test_newmessage_array_19_codec.cpp
// 大端序下，对数组字段进行有效性条件设置测试。
// 此次测试的数据类型：时间戳、结构体、位域、编码。数组属性为动态关联长度。
// 结构体中包含无符号整数、位域、编码字段。这里借用无符号整数作为有效性条件。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_19_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_array_19 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_19_normal_values()
{
    test_utils::test_begin("newmessage_array_19_normal_values (Big Endian)");

    // 测试用例1: unsignedInt_1byte = 1，包含array_timestamp数组（3个元素）
    {
        // 1. 准备测试数据 (大端序)
        // unsignedInt_1byte = 1 (表示包含array_timestamp数组)
        // array_timestamp: 3个 uint64_t 时间戳值（单位：day-milliseconds）
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x01,
            
            // array_timestamp: 3个 uint64_t 值（大端序）
            // 86400000 = 一天毫秒数
            // 0x0000000005265C00 = 86400000
            0x00, 0x00, 0x00, 0x00, 0x05, 0x26, 0x5C, 0x00,  // 86400000 -> 86400000000000 纳秒
            // 172800000 = 两天毫秒数
            // 0x000000000A4CB800 = 172800000
            0x00, 0x00, 0x00, 0x00, 0x0A, 0x4C, 0xB8, 0x00,  // 172800000 -> 172800000000000 纳秒
            // 43200000 = 半天毫秒数
            // 0x0000000002932E00 = 43200000
            0x00, 0x00, 0x00, 0x00, 0x02, 0x93, 0x2E, 0x00,   // 43200000 -> 43200000000000 纳秒
            
            0x00, 0x00, 0x00,//补充结构体数组的默认值
            0x00, 0x00, 0x00,
            0x00, 0x00, 0x00,
            0x00, 0x00, 0x00,
            0x00, 0x00, 0x00
        };
        
        // 2. 执行反序列化
        NewMessage_array_19_Result result;
        
        ParseResult deserialize_result = deserialize_NewMessage_array_19(
            test_data, sizeof(test_data), result, ByteOrder::Big);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
        
        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 1);
        
        // 验证时间戳数组的值（转换到纳秒）
        // 注意：数组大小在构造函数中初始化为3
        ASSERT_EQ(result.array_timestamp.size(), 3);
        // 86400000 毫秒 -> 86400000000000 纳秒
        ASSERT_EQ(result.array_timestamp[0], 86400000000000ULL);
        // 172800000 毫秒 -> 172800000000000 纳秒
        ASSERT_EQ(result.array_timestamp[1], 172800000000000ULL);
        // 43200000 毫秒 -> 43200000000000 纳秒
        ASSERT_EQ(result.array_timestamp[2], 43200000000000ULL);
        
        // 验证结构体数组 - 由于unsignedInt_1byte != 4，应该保持默认值
        // 注意：数组大小在构造函数中初始化为5
        ASSERT_EQ(result.array_struct.size(), 5);
        // 验证所有结构体元素都是默认值
        for (const auto& s : result.array_struct) {
            ASSERT_EQ(s.unsignedInt_1byte, 0);
            ASSERT_EQ(s.bitfield1.process, 0);
            ASSERT_EQ(s.encode1_value, 0);
        }
        
        // 4. 执行序列化
        // 计算缓冲区大小：1 + 3*8 + 5*3 = 1 + 24 + 15 = 40字节
        size_t buffer_size = 1 + 3 * 8 + 5 * 3;
        uint8_t* output_buffer = new uint8_t[buffer_size];
        WriteResult serialize_result = serialize_NewMessage_array_19(
            result, output_buffer, buffer_size, ByteOrder::Big);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, buffer_size);
        
        // 验证序列化后的数据
        // 检查unsignedInt_1byte字段
        ASSERT_EQ(output_buffer[0], 0x01);
        // 检查时间戳部分是否正确
        // 第一个时间戳: 86400000 = 0x5265C00
        ASSERT_EQ(output_buffer[1], 0x00);
        ASSERT_EQ(output_buffer[2], 0x00);
        ASSERT_EQ(output_buffer[3], 0x00);
        ASSERT_EQ(output_buffer[4], 0x00);
        ASSERT_EQ(output_buffer[5], 0x05);
        ASSERT_EQ(output_buffer[6], 0x26);
        ASSERT_EQ(output_buffer[7], 0x5C);
        ASSERT_EQ(output_buffer[8], 0x00);
        
        // 检查结构体部分是否都是0（默认值）
        for (size_t i = 25; i < buffer_size; i++) {
            ASSERT_EQ(output_buffer[i], 0x00);
        }
        
        delete[] output_buffer;
        
        std::cout << "  [OK] unsignedInt_1byte = 1 test passed" << std::endl;
    }

    // 测试用例2: unsignedInt_1byte = 4，包含array_struct数组（5个元素）
    {
        // 1. 准备测试数据 (大端序)
        // unsignedInt_1byte = 4 (表示包含array_struct数组)
        // array_struct: 5个结构体
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x04,
            
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // 补充array_timestamp的默认值
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,

            // array_struct: 5个结构体
            // 结构体1: {unsignedInt_1byte=0x01, bitfield1.process=0, encode1_value=0}
            0x01,  // unsignedInt_1byte
            0x00,  // bitfield1 (process=0, bits 0-1)
            0x00,  // encode1 (value=0)
            
            // 结构体2: {unsignedInt_1byte=0x02, bitfield1.process=1, encode1_value=1}
            0x02,  // unsignedInt_1byte
            0x01,  // bitfield1 (process=1, bits 0-1)
            0x01,  // encode1 (value=1)
            
            // 结构体3: {unsignedInt_1byte=0x03, bitfield1.process=2, encode1_value=2}
            0x03,  // unsignedInt_1byte
            0x02,  // bitfield1 (process=2, bits 0-1)
            0x02,  // encode1 (value=2)
            
            // 结构体4: {unsignedInt_1byte=0x04, bitfield1.process=0, encode1_value=0}
            0x04,  // unsignedInt_1byte
            0x00,  // bitfield1 (process=0, bits 0-1)
            0x00,  // encode1 (value=0)
            
            // 结构体5: {unsignedInt_1byte=0x05, bitfield1.process=1, encode1_value=1}
            0x05,  // unsignedInt_1byte
            0x01,  // bitfield1 (process=1, bits 0-1)
            0x01   // encode1 (value=1)
        };
        
        // 2. 执行反序列化
        NewMessage_array_19_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_19(
            test_data, sizeof(test_data), result, ByteOrder::Big);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
        
        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 4);
        
        // 验证时间戳数组 - 由于unsignedInt_1byte != 1，应该保持默认值
        // 注意：数组大小在构造函数中初始化为3
        ASSERT_EQ(result.array_timestamp.size(), 3);
        for (const auto& ts : result.array_timestamp) {
            ASSERT_EQ(ts, 0);
        }
        
        // 验证结构体数组
        // 注意：数组大小在构造函数中初始化为5
        ASSERT_EQ(result.array_struct.size(), 5);
        
        // 结构体1
        ASSERT_EQ(result.array_struct[0].unsignedInt_1byte, 0x01);
        ASSERT_EQ(result.array_struct[0].bitfield1.process, 0);
        ASSERT_EQ(result.array_struct[0].bitfield1.process_meaning, "start");
        ASSERT_EQ(result.array_struct[0].encode1_value, 0);
        ASSERT_EQ(result.array_struct[0].encode1_meaning, "create");
        
        // 结构体2
        ASSERT_EQ(result.array_struct[1].unsignedInt_1byte, 0x02);
        ASSERT_EQ(result.array_struct[1].bitfield1.process, 1);
        ASSERT_EQ(result.array_struct[1].bitfield1.process_meaning, "pause");
        ASSERT_EQ(result.array_struct[1].encode1_value, 1);
        ASSERT_EQ(result.array_struct[1].encode1_meaning, "destroy");
        
        // 结构体3
        ASSERT_EQ(result.array_struct[2].unsignedInt_1byte, 0x03);
        ASSERT_EQ(result.array_struct[2].bitfield1.process, 2);
        ASSERT_EQ(result.array_struct[2].bitfield1.process_meaning, "end");
        ASSERT_EQ(result.array_struct[2].encode1_value, 2);
        ASSERT_EQ(result.array_struct[2].encode1_meaning, "use");
        
        // 结构体4
        ASSERT_EQ(result.array_struct[3].unsignedInt_1byte, 0x04);
        ASSERT_EQ(result.array_struct[3].bitfield1.process, 0);
        ASSERT_EQ(result.array_struct[3].bitfield1.process_meaning, "start");
        ASSERT_EQ(result.array_struct[3].encode1_value, 0);
        ASSERT_EQ(result.array_struct[3].encode1_meaning, "create");
        
        // 结构体5
        ASSERT_EQ(result.array_struct[4].unsignedInt_1byte, 0x05);
        ASSERT_EQ(result.array_struct[4].bitfield1.process, 1);
        ASSERT_EQ(result.array_struct[4].bitfield1.process_meaning, "pause");
        ASSERT_EQ(result.array_struct[4].encode1_value, 1);
        ASSERT_EQ(result.array_struct[4].encode1_meaning, "destroy");
        
        // 4. 执行序列化
        // 计算缓冲区大小：1 + 3*8 + 5*3 = 1 + 24 + 15 = 40字节
        size_t buffer_size = 1 + 3 * 8 + 5 * 3;
        uint8_t* output_buffer = new uint8_t[buffer_size];
        WriteResult serialize_result = serialize_NewMessage_array_19(
            result, output_buffer, buffer_size, ByteOrder::Big);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, buffer_size);
        
        // 验证序列化后的数据
        // 检查unsignedInt_1byte字段
        ASSERT_EQ(output_buffer[0], 0x04);
        // 检查时间戳部分是否都是0（默认值）
        for (size_t i = 1; i < 25; i++) {
            ASSERT_EQ(output_buffer[i], 0x00);
        }
        // 检查结构体部分是否正确
        // 结构体1
        ASSERT_EQ(output_buffer[25], 0x01);
        ASSERT_EQ(output_buffer[26], 0x00);
        ASSERT_EQ(output_buffer[27], 0x00);
        
        delete[] output_buffer;
        
        std::cout << "  [OK] unsignedInt_1byte = 4 test passed" << std::endl;
    }

    // 测试用例3: unsignedInt_1byte = 0，两个数组都不包含
    {
        // 1. 准备测试数据 (大端序)
        // unsignedInt_1byte = 0 (表示两个数组都不包含)
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x00,

            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // 补充array_timestamp的默认值
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,

            0x00, 0x00, 0x00,//补充结构体数组的默认值
            0x00, 0x00, 0x00,
            0x00, 0x00, 0x00,
            0x00, 0x00, 0x00,
            0x00, 0x00, 0x00
        };
        
        // 2. 执行反序列化
        NewMessage_array_19_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_19(
            test_data, sizeof(test_data), result, ByteOrder::Big);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
        
        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 0);
        
        // 验证两个数组都保持默认值
        // 注意：数组大小在构造函数中已经初始化为3和5
        ASSERT_EQ(result.array_timestamp.size(), 3);
        for (const auto& ts : result.array_timestamp) {
            ASSERT_EQ(ts, 0);
        }
        
        ASSERT_EQ(result.array_struct.size(), 5);
        for (const auto& s : result.array_struct) {
            ASSERT_EQ(s.unsignedInt_1byte, 0);
            ASSERT_EQ(s.bitfield1.process, 0);
            ASSERT_EQ(s.encode1_value, 0);
        }
        
        // 4. 执行序列化
        // 计算缓冲区大小：1 + 3*8 + 5*3 = 1 + 24 + 15 = 40字节
        size_t buffer_size = 1 + 3 * 8 + 5 * 3;
        uint8_t* output_buffer = new uint8_t[buffer_size];
        WriteResult serialize_result = serialize_NewMessage_array_19(
            result, output_buffer, buffer_size, ByteOrder::Big);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, buffer_size);
        
        // 验证序列化后的数据是否都是0
        for (size_t i = 0; i < buffer_size; i++) {
            ASSERT_EQ(output_buffer[i], 0x00);
        }
        
        delete[] output_buffer;
        
        std::cout << "  [OK] unsignedInt_1byte = 0 test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_19_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_19 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_19_error_handling()
{
    test_utils::test_begin("newmessage_array_19_error_handling (Big Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_19_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_19(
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
        NewMessage_array_19_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_19(
            nullptr,
            10,
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（unsignedInt_1byte=1，但时间戳数据不够）
    {
        // unsignedInt_1byte=1，表示需要3个时间戳，但只提供部分
        uint8_t incomplete_data[] = {
            0x01,  // unsignedInt_1byte=1
            // 只有1个完整的时间戳
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 第二个时间戳不完整
            0x00, 0x00, 0x00, 0x00, 0x00
        };
        NewMessage_array_19_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_19(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient timestamp data test passed" << std::endl;
    }

    // 4. 测试反序列化时数据不足的情况（unsignedInt_1byte=4，但结构体数据不够）
    {
        // unsignedInt_1byte=4，表示需要5个结构体，但只提供部分
        uint8_t incomplete_data[] = {
            0x04,  // unsignedInt_1byte=4
            // 只有2个完整的结构体
            0x01, 0x00, 0x00,
            0x02, 0x01, 0x01,
            // 第三个结构体不完整
            0x03, 0x02
        };
        NewMessage_array_19_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_19(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient struct data test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_19_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.array_timestamp = std::vector<uint64_t>(3, 0);
        original_data.array_struct = std::vector<NewMessage_array_19_Struct_1>(5);
        
        uint8_t small_buffer[100];
        WriteResult small_buffer_result = serialize_NewMessage_array_19(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Big
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区为空的情况
    {
        NewMessage_array_19_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.array_timestamp = std::vector<uint64_t>(3, 0);
        original_data.array_struct = std::vector<NewMessage_array_19_Struct_1>(5);
        
        WriteResult null_buffer_result = serialize_NewMessage_array_19(
            original_data,
            nullptr,
            100,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_19_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.array_timestamp = std::vector<uint64_t>(3, 0);
        original_data.array_struct = std::vector<NewMessage_array_19_Struct_1>(5);
        
        // 计算实际需要的缓冲区大小：1 + 3*8 + 5*3 = 40字节
        // 提供更小的缓冲区
        uint8_t tiny_buffer[20];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_19(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 8. 测试数组大小不匹配的情况（序列化时）
    {
        // 测试 array_timestamp 大小不正确
        {
            NewMessage_array_19_Result wrong_size_data;
            wrong_size_data.unsignedInt_1byte = 1;
            wrong_size_data.array_timestamp = {0, 0};  // 只有2个元素，应该是3个
            wrong_size_data.array_struct = std::vector<NewMessage_array_19_Struct_1>(5);
            
            uint8_t buffer[100];
            WriteResult timestamp_size_result = serialize_NewMessage_array_19(
                wrong_size_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Big
            );
            ASSERT_FALSE(timestamp_size_result.is_success());
            ASSERT_EQ(timestamp_size_result.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array timestamp size mismatch test passed" << std::endl;
        }
        
        // 测试 array_struct 大小不正确
        {
            NewMessage_array_19_Result wrong_size_data;
            wrong_size_data.unsignedInt_1byte = 4;
            wrong_size_data.array_timestamp = std::vector<uint64_t>(3, 0);
            wrong_size_data.array_struct = std::vector<NewMessage_array_19_Struct_1>(3);  // 只有3个元素，应该是5个
            
            uint8_t buffer[100];
            WriteResult struct_size_result = serialize_NewMessage_array_19(
                wrong_size_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Big
            );
            ASSERT_FALSE(struct_size_result.is_success());
            ASSERT_EQ(struct_size_result.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array struct size mismatch test passed" << std::endl;
        }
    }

    test_utils::test_pass("newmessage_array_19_error_handling");
    return true;
}