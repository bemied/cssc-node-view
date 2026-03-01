// test_newmessage_array_18_codec.cpp
// 小端序下，对数组字段进行测试。此次测试的数据类型：时间戳、结构体、位域、编码。
// 数组属性为动态关联长度，这里借用unsignedInt_1byte字段作为关联长度。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_18_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_array_18 的基本功能测试 - 序列化和反序列化功能
 *
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_18_normal_values()
{
    test_utils::test_begin("newmessage_array_18_normal_values (Little Endian)");

    // 测试用例1: 数组长度为3
    {
        // 1. 准备测试数据 (小端序)
        // unsignedInt_1byte = 3 (数组长度)
        // array_timestamp: 3个 uint64_t 时间戳值（单位：day-milliseconds）
        // array_struct: 3个 NewMessage_array_18_Struct_1 结构体
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x03,

            // array_timestamp: 3个 uint64_t 值（小端序）
            // 86400000 = 一天毫秒数（24 * 60 * 60 * 1000）
            // 0x005C260500000000 = 86400000 (小端序)
            0x00, 0x5C, 0x26, 0x05, 0x00, 0x00, 0x00, 0x00, // 86400000 -> 86400000000000 纳秒

            // 172800000 = 两天毫秒数
            // 0x00B84C0A00000000 = 172800000 (小端序)
            0x00, 0xB8, 0x4C, 0x0A, 0x00, 0x00, 0x00, 0x00, // 172800000 -> 172800000000000 纳秒

            // 43200000 = 半天毫秒数
            // 0x002E930200000000 = 43200000 (小端序)
            0x00, 0x2E, 0x93, 0x02, 0x00, 0x00, 0x00, 0x00, // 43200000 -> 43200000000000 纳秒

            // array_struct: 3个结构体（小端序下，单字节字段顺序不变）
            // 结构体1: {unsignedInt_1byte=0x01, bitfield1.process=0, encode1_value=0}
            0x01, // unsignedInt_1byte
            0x00, // bitfield1 (process=0, bits 0-1)
            0x00, // encode1 (value=0)

            // 结构体2: {unsignedInt_1byte=0x02, bitfield1.process=1, encode1_value=1}
            0x02, // unsignedInt_1byte
            0x01, // bitfield1 (process=1, bits 0-1)
            0x01, // encode1 (value=1)

            // 结构体3: {unsignedInt_1byte=0x03, bitfield1.process=2, encode1_value=2}
            0x03, // unsignedInt_1byte
            0x02, // bitfield1 (process=2, bits 0-1)
            0x02  // encode1 (value=2)
        };

        // 2. 执行反序列化
        NewMessage_array_18_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_18(
            test_data, sizeof(test_data), result, ByteOrder::Little);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));

        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 3);

        // 验证时间戳数组的值（转换到纳秒）
        ASSERT_EQ(result.array_timestamp.size(), 3);
        // 86400000 毫秒 -> 86400000000000 纳秒
        ASSERT_EQ(result.array_timestamp[0], 86400000000000ULL);
        // 172800000 毫秒 -> 172800000000000 纳秒
        ASSERT_EQ(result.array_timestamp[1], 172800000000000ULL);
        // 43200000 毫秒 -> 43200000000000 纳秒
        ASSERT_EQ(result.array_timestamp[2], 43200000000000ULL);

        // 验证结构体数组
        ASSERT_EQ(result.array_struct.size(), 3);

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

        // 4. 执行序列化
        uint8_t output_buffer[sizeof(test_data)] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_18(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));

        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));

        std::cout << "  [OK] Array length 3 test passed" << std::endl;
    }

    // 测试用例2: 数组长度为0
    {
        // 1. 准备测试数据 (小端序)
        // unsignedInt_1byte = 0 (数组长度)
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x00};

        // 2. 执行反序列化
        NewMessage_array_18_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_18(
            test_data, sizeof(test_data), result, ByteOrder::Little);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));

        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 0);

        // 验证各个数组为空
        ASSERT_EQ(result.array_timestamp.size(), 0);
        ASSERT_EQ(result.array_struct.size(), 0);

        // 4. 执行序列化
        uint8_t output_buffer[sizeof(test_data)] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_18(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));

        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));

        std::cout << "  [OK] Array length 0 test passed" << std::endl;
    }

    // 测试用例3: 数组长度为1
    {
        // 1. 准备测试数据 (小端序)
        // unsignedInt_1byte = 1 (数组长度)
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x01,

            // array_timestamp: 1个 uint64_t 值
            // 0x0000000000000000 = 0 (小端序)
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 0 -> 0 纳秒

            // array_struct: 1个结构体
            // 结构体: {unsignedInt_1byte=0xFF, bitfield1.process=2, encode1_value=2}
            0xFF, // unsignedInt_1byte
            0x02, // bitfield1 (process=2, bits 0-1)
            0x02  // encode1 (value=2)
        };

        // 2. 执行反序列化
        NewMessage_array_18_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_18(
            test_data, sizeof(test_data), result, ByteOrder::Little);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));

        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 1);

        // 验证时间戳数组
        ASSERT_EQ(result.array_timestamp.size(), 1);
        ASSERT_EQ(result.array_timestamp[0], 0); // 0 毫秒 -> 0 纳秒

        // 验证结构体数组
        ASSERT_EQ(result.array_struct.size(), 1);
        ASSERT_EQ(result.array_struct[0].unsignedInt_1byte, 0xFF);
        ASSERT_EQ(result.array_struct[0].bitfield1.process, 2);
        ASSERT_EQ(result.array_struct[0].bitfield1.process_meaning, "end");
        ASSERT_EQ(result.array_struct[0].encode1_value, 2);
        ASSERT_EQ(result.array_struct[0].encode1_meaning, "use");

        // 4. 执行序列化
        uint8_t output_buffer[sizeof(test_data)] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_18(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));

        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));

        std::cout << "  [OK] Array length 1 test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_18_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_18 在边界值情况下的序列化和反序列化
 *
 * 验证在各种数据类型的边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_18_boundary_values()
{
    test_utils::test_begin("newmessage_array_18_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase
    {
        const char *name;
        uint8_t unsignedInt_1byte;
        std::vector<uint64_t> array_timestamp; // 纳秒单位
        std::vector<NewMessage_array_18_Struct_1> array_struct;
        bool should_succeed;
    };

    // 边界值测试用例
    TestCase test_cases[] = {
        // 全零值
        {"All zeros",
         0,
         {},
         {},
         true},

        // 数组长度最大值 (uint8_t 最大值)
        {"Max array length (255)",
         255,
         std::vector<uint64_t>(255, 0),
         std::vector<NewMessage_array_18_Struct_1>(255, NewMessage_array_18_Struct_1()),
         true},

        // 数组长度不一致的情况（应该失败）
        {"Array size mismatch (timestamp too short)",
         2,
         {0}, // 只有1个时间戳
         {NewMessage_array_18_Struct_1(), NewMessage_array_18_Struct_1()},
         false},

        {"Array size mismatch (struct too short)",
         2,
         {0, 0},
         {NewMessage_array_18_Struct_1()}, // 只有1个结构体
         false},
    };

    // 初始化结构体
    for (auto &tc : test_cases)
    {
        for (auto &s : tc.array_struct)
        {
            // 设置位段含义
            if (s.bitfield1.process == 0)
                s.bitfield1.process_meaning = "start";
            else if (s.bitfield1.process == 1)
                s.bitfield1.process_meaning = "pause";
            else if (s.bitfield1.process == 2)
                s.bitfield1.process_meaning = "end";

            // 设置枚举含义
            if (s.encode1_value == 0)
                s.encode1_meaning = "create";
            else if (s.encode1_value == 1)
                s.encode1_meaning = "destroy";
            else if (s.encode1_value == 2)
                s.encode1_meaning = "use";
        }
    }

    for (const auto &tc : test_cases)
    {
        if (tc.should_succeed)
        {
            // 只有所有数组大小都与长度字段一致时才进行完整测试
            if (tc.array_timestamp.size() == tc.unsignedInt_1byte &&
                tc.array_struct.size() == tc.unsignedInt_1byte)
            {

                // 1. 创建结构体
                NewMessage_array_18_Result input;
                input.unsignedInt_1byte = tc.unsignedInt_1byte;
                input.array_timestamp = tc.array_timestamp;
                input.array_struct = tc.array_struct;

                // 2. 计算缓冲区大小
                // 长度字段(1) + 时间戳数组(n*8) + 结构体数组(n*(1+1+1))
                size_t buffer_size = 1 + tc.unsignedInt_1byte * (8 + 3);
                
                // 创建缓冲区
                uint8_t *buffer = new uint8_t[buffer_size];

                // 3. 序列化
                WriteResult serialize_result = serialize_NewMessage_array_18(
                    input, buffer, buffer_size, ByteOrder::Little);

                ASSERT_TRUE(serialize_result.is_success());
                ASSERT_EQ(serialize_result.bytes_written, buffer_size);

                // 4. 反序列化
                NewMessage_array_18_Result output;
                ParseResult deserialize_result = deserialize_NewMessage_array_18(
                    buffer, buffer_size, output, ByteOrder::Little);

                ASSERT_TRUE(deserialize_result.is_success());
                ASSERT_EQ(deserialize_result.bytes_consumed, buffer_size);

                // 5. 验证数据一致性
                ASSERT_EQ(output.unsignedInt_1byte, tc.unsignedInt_1byte);

                // 验证时间戳数组
                ASSERT_EQ(output.array_timestamp.size(), tc.unsignedInt_1byte);
                for (size_t i = 0; i < tc.unsignedInt_1byte; ++i)
                {
                    // 注意：时间戳在序列化/反序列化过程中会进行单位转换
                    // 由于精度损失（毫秒->纳秒->毫秒），我们允许一定误差
                    uint64_t expected_nanos = tc.array_timestamp[i];
                    uint64_t actual_nanos = output.array_timestamp[i];
                    // 转换回毫秒比较（允许1毫秒误差）
                    uint64_t expected_millis = expected_nanos / 1000000ULL;
                    uint64_t actual_millis = actual_nanos / 1000000ULL;
                    ASSERT_TRUE(expected_millis == actual_millis ||
                                (expected_millis + 1 == actual_millis) ||
                                (expected_millis == actual_millis + 1));
                }

                // 验证结构体数组
                ASSERT_EQ(output.array_struct.size(), tc.unsignedInt_1byte);
                for (size_t i = 0; i < tc.unsignedInt_1byte; ++i)
                {
                    ASSERT_EQ(output.array_struct[i].unsignedInt_1byte,
                              tc.array_struct[i].unsignedInt_1byte);
                    ASSERT_EQ(output.array_struct[i].bitfield1.process,
                              tc.array_struct[i].bitfield1.process);
                    ASSERT_EQ(output.array_struct[i].encode1_value,
                              tc.array_struct[i].encode1_value);
                }

                delete[] buffer;

                std::cout << "  [OK] " << tc.name << " test passed" << std::endl;
            }
        }
        else
        {
            // 测试应该失败的情况（数组大小不匹配）
            NewMessage_array_18_Result input;
            input.unsignedInt_1byte = tc.unsignedInt_1byte;
            input.array_timestamp = tc.array_timestamp;
            input.array_struct = tc.array_struct;

            // 计算缓冲区大小（基于最大数组大小）
            size_t max_array_size = std::max(tc.array_timestamp.size(), tc.array_struct.size());
            size_t buffer_size = 1 + max_array_size * (8 + 3);

            if (buffer_size <= 10000)
            {
                uint8_t *buffer = new uint8_t[buffer_size];

                // 序列化应该失败
                WriteResult serialize_result = serialize_NewMessage_array_18(
                    input, buffer, buffer_size, ByteOrder::Little);

                ASSERT_FALSE(serialize_result.is_success());
                ASSERT_EQ(serialize_result.code, ErrorCode::LengthMismatch);

                delete[] buffer;

                std::cout << "  [OK] " << tc.name << " test passed (failed as expected)" << std::endl;
            }
        }
    }

    test_utils::test_pass("newmessage_array_18_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_18 的错误处理
 *
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_18_error_handling()
{
    test_utils::test_begin("newmessage_array_18_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_18_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_18(
            short_buffer,
            0, // 长度为0
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_array_18_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_18(
            nullptr,
            10,
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（长度字段有效，但数据不够）
    {
        // 长度字段为2，但数据只有长度字段
        uint8_t incomplete_data[] = {0x02}; // 只有长度字段，没有数组数据
        NewMessage_array_18_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_18(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 4. 测试反序列化时数据部分不足的情况
    {
        // 长度字段为2，但只提供了部分数组数据
        uint8_t partial_data[] = {
            0x02, // 长度字段

            // array_timestamp: 只有1个完整的时间戳和1个不完整的时间戳
            // 第一个时间戳（完整）
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 第二个时间戳（不完整，只有7个字节）
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
        NewMessage_array_18_Result result_data;
        ParseResult partial_result = deserialize_NewMessage_array_18(
            partial_data,
            sizeof(partial_data),
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(partial_result.is_success());
        ASSERT_EQ(partial_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Partial data test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_18_Result original_data;
        original_data.unsignedInt_1byte = 2;
        original_data.array_timestamp = {0, 0};
        original_data.array_struct = {NewMessage_array_18_Struct_1(), NewMessage_array_18_Struct_1()};

        uint8_t small_buffer[100];
        WriteResult small_buffer_result = serialize_NewMessage_array_18(
            original_data,
            small_buffer,
            0, // 缓冲区大小为0
            ByteOrder::Little);
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区为空的情况
    {
        NewMessage_array_18_Result original_data;
        original_data.unsignedInt_1byte = 2;
        original_data.array_timestamp = {0, 0};
        original_data.array_struct = {NewMessage_array_18_Struct_1(), NewMessage_array_18_Struct_1()};

        WriteResult null_buffer_result = serialize_NewMessage_array_18(
            original_data,
            nullptr,
            100,
            ByteOrder::Little);
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_18_Result original_data;
        original_data.unsignedInt_1byte = 3;
        original_data.array_timestamp = {0, 0, 0};
        original_data.array_struct = std::vector<NewMessage_array_18_Struct_1>(3);

        // 计算实际需要的缓冲区大小：1 + 3*(8+3) = 1 + 33 = 34字节
        // 提供更小的缓冲区
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_18(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little);
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 8. 测试数组大小不匹配的情况（序列化时）
    {
        // 测试 array_timestamp 大小不正确
        {
            NewMessage_array_18_Result wrong_size_data;
            wrong_size_data.unsignedInt_1byte = 3;
            wrong_size_data.array_timestamp = {0, 0}; // 只有2个元素，应该是3个
            wrong_size_data.array_struct = std::vector<NewMessage_array_18_Struct_1>(3);

            uint8_t buffer[100];
            WriteResult timestamp_size_result = serialize_NewMessage_array_18(
                wrong_size_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Little);
            ASSERT_FALSE(timestamp_size_result.is_success());
            ASSERT_EQ(timestamp_size_result.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array timestamp size mismatch test passed" << std::endl;
        }

        // 测试 array_struct 大小不正确
        {
            NewMessage_array_18_Result wrong_size_data;
            wrong_size_data.unsignedInt_1byte = 3;
            wrong_size_data.array_timestamp = {0, 0, 0};
            wrong_size_data.array_struct = std::vector<NewMessage_array_18_Struct_1>(2); // 只有2个元素，应该是3个

            uint8_t buffer[100];
            WriteResult struct_size_result = serialize_NewMessage_array_18(
                wrong_size_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Little);
            ASSERT_FALSE(struct_size_result.is_success());
            ASSERT_EQ(struct_size_result.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array struct size mismatch test passed" << std::endl;
        }
    }

    test_utils::test_pass("newmessage_array_18_error_handling");
    return true;
}