// test_newmessage_array_4_codec.cpp
// 小端序下，对数组字段进行测试。此次测试的数据类型：无符号整数、有符号整数、浮点数。数组属性为动态关联长度，这里借用无符号整数字段作为关联长度。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_4_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_array_4 的基本功能测试 - 序列化和反序列化功能
 *
 * 验证在各种数据类型的正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_4_normal_values()
{
    test_utils::test_begin("newmessage_array_4_normal_values (Little Endian)");

    // 测试用例1: 数组长度为5
    {
        // 1. 准备测试数据 (小端序)
        // unsignedInt_1byte = 5 (数组长度)
        // array_uint: 5个 uint8_t 值
        // array_int: 5个 int8_t 值
        // array_float: 5个 float 值 (小端序)
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x05,
            // array_uint: 5个 uint8_t 值
            0x01, 0x02, 0x03, 0x04, 0x05,
            // array_int: 5个 int8_t 值
            0xFE, 0xFF, 0x00, 0x01, 0x7F, // -2, -1, 0, 1, 127
            // array_float: 5个 float 值 (32位，小端序)
            // 1.0f = 0x3F800000 -> 小端: 0x00 0x00 0x80 0x3F
            0x00, 0x00, 0x80, 0x3F,
            // 2.5f = 0x40200000 -> 小端: 0x00 0x00 0x20 0x40
            0x00, 0x00, 0x20, 0x40,
            // -1.0f = 0xBF800000 -> 小端: 0x00 0x00 0x80 0xBF
            0x00, 0x00, 0x80, 0xBF,
            // 0.0f = 0x00000000 -> 小端: 0x00 0x00 0x00 0x00
            0x00, 0x00, 0x00, 0x00,
            // 3.14159f = 0x40490FDA -> 小端: 0xDA 0x0F 0x49 0x40
            0xDA, 0x0F, 0x49, 0x40};

        // 2. 执行反序列化
        NewMessage_array_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_4(
            test_data, sizeof(test_data), result, ByteOrder::Little);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));

        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 5);

        // 验证各个数组的值
        // array_uint (5个 uint8_t)
        ASSERT_EQ(result.array_uint.size(), 5);
        ASSERT_EQ(result.array_uint[0], 0x01);
        ASSERT_EQ(result.array_uint[1], 0x02);
        ASSERT_EQ(result.array_uint[2], 0x03);
        ASSERT_EQ(result.array_uint[3], 0x04);
        ASSERT_EQ(result.array_uint[4], 0x05);

        // array_int (5个 int8_t)
        ASSERT_EQ(result.array_int.size(), 5);
        ASSERT_EQ(result.array_int[0], -2); // 0xFE = -2
        ASSERT_EQ(result.array_int[1], -1); // 0xFF = -1
        ASSERT_EQ(result.array_int[2], 0);
        ASSERT_EQ(result.array_int[3], 1);
        ASSERT_EQ(result.array_int[4], 127); // 0x7F = 127

        // array_float (5个 float)
        ASSERT_EQ(result.array_float.size(), 5);
        // 使用容差比较浮点数
        ASSERT_TRUE(fabs(result.array_float[0] - 1.0f) < 0.0001f);
        ASSERT_TRUE(fabs(result.array_float[1] - 2.5f) < 0.0001f);
        ASSERT_TRUE(fabs(result.array_float[2] - (-1.0f)) < 0.0001f);
        ASSERT_TRUE(fabs(result.array_float[3] - 0.0f) < 0.0001f);
        ASSERT_TRUE(fabs(result.array_float[4] - 3.14159f) < 0.0001f);

        // 4. 执行序列化
        uint8_t output_buffer[sizeof(test_data)] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_4(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));

        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));

        std::cout << "  [OK] Array length 5 test passed" << std::endl;
    }

    // 测试用例2: 数组长度为0
    {
        // 1. 准备测试数据 (小端序)
        // unsignedInt_1byte = 0 (数组长度)
        uint8_t test_data[] = {
            // unsignedInt_1byte
            0x00};

        // 2. 执行反序列化
        NewMessage_array_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_4(
            test_data, sizeof(test_data), result, ByteOrder::Little);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));

        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 0);

        // 验证各个数组为空
        ASSERT_EQ(result.array_uint.size(), 0);
        ASSERT_EQ(result.array_int.size(), 0);
        ASSERT_EQ(result.array_float.size(), 0);

        // 4. 执行序列化
        uint8_t output_buffer[sizeof(test_data)] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_4(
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
            // array_uint: 1个 uint8_t 值
            0xAA,
            // array_int: 1个 int8_t 值
            0x7F, // 127
            // array_float: 1个 float 值 (小端序)
            0x00, 0x00, 0x80, 0x3F // 1.0f
        };

        // 2. 执行反序列化
        NewMessage_array_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_4(
            test_data, sizeof(test_data), result, ByteOrder::Little);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));

        // 验证数组长度字段
        ASSERT_EQ(result.unsignedInt_1byte, 1);

        // 验证各个数组的值
        ASSERT_EQ(result.array_uint.size(), 1);
        ASSERT_EQ(result.array_uint[0], 0xAA);

        ASSERT_EQ(result.array_int.size(), 1);
        ASSERT_EQ(result.array_int[0], 127);

        ASSERT_EQ(result.array_float.size(), 1);
        ASSERT_TRUE(fabs(result.array_float[0] - 1.0f) < 0.0001f);

        // 4. 执行序列化
        uint8_t output_buffer[sizeof(test_data)] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_4(
            result, output_buffer, sizeof(output_buffer), ByteOrder::Little);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, sizeof(test_data));

        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data, output_buffer, sizeof(test_data));

        std::cout << "  [OK] Array length 1 test passed" << std::endl;
    }

    // 测试用例4: 测试默认字节序（小端序）
    {
        NewMessage_array_4_Result data;
        data.unsignedInt_1byte = 2;
        data.array_uint = {0x01, 0x02};
        data.array_int = {0x01, 0x02};
        data.array_float = {1.0f, 2.0f};

        // 使用默认参数（应该是小端序）
        size_t buffer_size = 1 + 2 * (1 + 1 + 4); // 1 + 2*6 = 13字节
        uint8_t buffer[100];
        WriteResult default_result = serialize_NewMessage_array_4(
            data, buffer, sizeof(buffer)); // 使用默认参数
        ASSERT_TRUE(default_result.is_success());

        // 验证反序列化也能成功（使用默认参数）
        NewMessage_array_4_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_4(
            buffer, default_result.bytes_written, result); // 使用默认参数
        ASSERT_TRUE(deserialize_result.is_success());

        // 验证数据一致性
        ASSERT_EQ(result.unsignedInt_1byte, data.unsignedInt_1byte);
        ASSERT_EQ(result.array_uint.size(), 2);
        ASSERT_EQ(result.array_int.size(), 2);
        ASSERT_EQ(result.array_float.size(), 2);

        std::cout << "  [OK] Default byte order test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_4_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_4 在边界值情况下的序列化和反序列化
 *
 * 验证在各种数据类型的边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_4_boundary_values()
{
    test_utils::test_begin("newmessage_array_4_boundary_values (Little Endian)");

    // 准备多组测试数据
    struct TestCase
    {
        const char *name;
        uint8_t unsignedInt_1byte;
        std::vector<uint8_t> array_uint;
        std::vector<int8_t> array_int;
        std::vector<float> array_float;
        bool should_succeed; // 用于标记某些边界情况可能失败（如数组长度不一致）
    };

    TestCase test_cases[] = {
        // 全零值
        {"All zeros",
         0,
         {},
         {},
         {},
         true},

        // 数组长度最大值 (uint8_t 最大值)
        {"Max array length (255)",
         255,
         std::vector<uint8_t>(255, 0xFF),
         std::vector<int8_t>(255, 127),
         std::vector<float>(255, 1.0f),
         true},

        // 数组长度1，边界值
        {"Length 1 with boundary values",
         1,
         {0xFF},
         {-128},
         {3.4028235e38f},
         true},

        // 混合边界值
        {"Mixed boundary values",
         3,
         {0x00, 0x7F, 0xFF},
         {-128, 0, 127},
         {-3.4028235e38f, 0.0f, 3.4028235e38f},
         true},

        // 数组长度不一致的情况（应该失败）
        {"Array size mismatch (should fail)",
         2,
         {0x01, 0x02}, // 2个元素
         {0x01},       // 只有1个元素，应该失败
         {1.0f, 2.0f},
         false},

        // 浮点数特殊值（小端序）
        {"Float special values (little endian)",
         4,
         {0x00, 0x00, 0x00, 0x00},
         {0, 0, 0, 0},
         {INFINITY, -INFINITY, NAN, 0.0f},
         true},

        // 负零测试
        {"Negative zero test",
         2,
         {0x00, 0x00},
         {0, 0},
         {0.0f, -0.0f},
         true},
    };

    for (const auto &tc : test_cases)
    {
        if (tc.should_succeed)
        {
            // 只有所有数组大小都与长度字段一致时才进行完整测试
            if (tc.array_uint.size() == tc.unsignedInt_1byte &&
                tc.array_int.size() == tc.unsignedInt_1byte &&
                tc.array_float.size() == tc.unsignedInt_1byte)
            {

                // 1. 创建结构体
                NewMessage_array_4_Result input;
                input.unsignedInt_1byte = tc.unsignedInt_1byte;
                input.array_uint = tc.array_uint;
                input.array_int = tc.array_int;
                input.array_float = tc.array_float;

                // 2. 计算缓冲区大小
                size_t buffer_size = 1 + tc.unsignedInt_1byte * (1 + 1 + 4); // 长度字段 + n*(uint8 + int8 + float)

                // 分配缓冲区
                uint8_t *buffer = new uint8_t[buffer_size];

                // 3. 序列化
                WriteResult serialize_result = serialize_NewMessage_array_4(
                    input, buffer, buffer_size, ByteOrder::Little);

                ASSERT_TRUE(serialize_result.is_success());
                ASSERT_EQ(serialize_result.bytes_written, buffer_size);

                // 4. 反序列化
                NewMessage_array_4_Result output;
                ParseResult deserialize_result = deserialize_NewMessage_array_4(
                    buffer, buffer_size, output, ByteOrder::Little);

                ASSERT_TRUE(deserialize_result.is_success());
                ASSERT_EQ(deserialize_result.bytes_consumed, buffer_size);

                // 5. 验证数据一致性
                ASSERT_EQ(output.unsignedInt_1byte, tc.unsignedInt_1byte);

                // 验证 array_uint
                ASSERT_EQ(output.array_uint.size(), tc.unsignedInt_1byte);
                for (size_t i = 0; i < tc.unsignedInt_1byte; ++i)
                {
                    ASSERT_EQ(output.array_uint[i], tc.array_uint[i]);
                }

                // 验证 array_int
                ASSERT_EQ(output.array_int.size(), tc.unsignedInt_1byte);
                for (size_t i = 0; i < tc.unsignedInt_1byte; ++i)
                {
                    ASSERT_EQ(output.array_int[i], tc.array_int[i]);
                }

                // 验证 array_float
                ASSERT_EQ(output.array_float.size(), tc.unsignedInt_1byte);
                for (size_t i = 0; i < tc.unsignedInt_1byte; ++i) {
                    // 特殊处理 NaN 值
                    if (std::isnan(tc.array_float[i])) {
                        ASSERT_TRUE(std::isnan(output.array_float[i]));
                    } else {
                        // 使用容差比较浮点数
                        ASSERT_TRUE(fabs(output.array_float[i] - tc.array_float[i]) < 0.0001f ||
                                   (std::isinf(tc.array_float[i]) && std::isinf(output.array_float[i])));
                    }
                }

                delete[] buffer;

                std::cout << "  [OK] " << tc.name << " test passed" << std::endl;
            }
        }
        else
        {
            // 测试应该失败的情况（数组大小不匹配）
            NewMessage_array_4_Result input;
            input.unsignedInt_1byte = tc.unsignedInt_1byte;
            input.array_uint = tc.array_uint;
            input.array_int = tc.array_int;
            input.array_float = tc.array_float;

            // 计算缓冲区大小（基于最大数组大小）
            size_t max_array_size = std::max(
                std::max(tc.array_uint.size(), tc.array_int.size()),
                tc.array_float.size());
            size_t buffer_size = 1 + max_array_size * (1 + 1 + 4);

            if (buffer_size <= 10000)
            {
                uint8_t *buffer = new uint8_t[buffer_size];

                // 序列化应该失败
                WriteResult serialize_result = serialize_NewMessage_array_4(
                    input, buffer, buffer_size, ByteOrder::Little);

                ASSERT_FALSE(serialize_result.is_success());
                ASSERT_EQ(serialize_result.code, ErrorCode::LengthMismatch);

                delete[] buffer;

                std::cout << "  [OK] " << tc.name << " test passed (failed as expected)" << std::endl;
            }
        }
    }

    test_utils::test_pass("newmessage_array_4_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_4 的错误处理
 *
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_4_error_handling()
{
    test_utils::test_begin("newmessage_array_4_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_4_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_4(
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
        NewMessage_array_4_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_4(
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
        // 长度字段为5，但数据只有长度字段
        uint8_t incomplete_data[] = {0x05}; // 只有长度字段，没有数组数据
        NewMessage_array_4_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_4(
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
        // 长度字段为3，但只提供了部分数组数据
        uint8_t partial_data[] = {
            0x03,             // 长度字段
            0x01, 0x02, 0x03, // array_uint (完整)
            0xFE, 0xFF, 0x00, // array_int (完整)
            0x00, 0x00, 0x80  // array_float (不完整，只有3个字节，需要4个字节)
        };
        NewMessage_array_4_Result result_data;
        ParseResult partial_result = deserialize_NewMessage_array_4(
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
        NewMessage_array_4_Result original_data;
        original_data.unsignedInt_1byte = 2;
        original_data.array_uint = {0x01, 0x02};
        original_data.array_int = {0x01, 0x02};
        original_data.array_float = {1.0f, 2.0f};

        uint8_t small_buffer[100];
        WriteResult small_buffer_result = serialize_NewMessage_array_4(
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
        NewMessage_array_4_Result original_data;
        original_data.unsignedInt_1byte = 2;
        original_data.array_uint = {0x01, 0x02};
        original_data.array_int = {0x01, 0x02};
        original_data.array_float = {1.0f, 2.0f};

        WriteResult null_buffer_result = serialize_NewMessage_array_4(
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
        NewMessage_array_4_Result original_data;
        original_data.unsignedInt_1byte = 3;
        original_data.array_uint = {0x01, 0x02, 0x03};
        original_data.array_int = {0x01, 0x02, 0x03};
        original_data.array_float = {1.0f, 2.0f, 3.0f};

        // 计算实际需要的缓冲区大小：1 + 3*(1+1+4) = 1 + 3*6 = 19字节
        // 提供更小的缓冲区
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_4(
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
        // 测试 array_uint 大小不正确
        {
            NewMessage_array_4_Result wrong_size_data;
            wrong_size_data.unsignedInt_1byte = 3;
            wrong_size_data.array_uint = {1, 2}; // 只有2个元素，应该是3个
            wrong_size_data.array_int = {0, 0, 0};
            wrong_size_data.array_float = {0.0f, 0.0f, 0.0f};

            uint8_t buffer[100];
            WriteResult uint_size_result = serialize_NewMessage_array_4(
                wrong_size_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Little);
            ASSERT_FALSE(uint_size_result.is_success());
            ASSERT_EQ(uint_size_result.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array uint size mismatch test passed" << std::endl;
        }

        // 测试 array_int 大小不正确
        {
            NewMessage_array_4_Result wrong_size_data;
            wrong_size_data.unsignedInt_1byte = 3;
            wrong_size_data.array_uint = {0, 0, 0};
            wrong_size_data.array_int = {1, 2}; // 只有2个元素，应该是3个
            wrong_size_data.array_float = {0.0f, 0.0f, 0.0f};

            uint8_t buffer[100];
            WriteResult int_size_result = serialize_NewMessage_array_4(
                wrong_size_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Little);
            ASSERT_FALSE(int_size_result.is_success());
            ASSERT_EQ(int_size_result.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array int size mismatch test passed" << std::endl;
        }

        // 测试 array_float 大小不正确
        {
            NewMessage_array_4_Result wrong_size_data;
            wrong_size_data.unsignedInt_1byte = 3;
            wrong_size_data.array_uint = {0, 0, 0};
            wrong_size_data.array_int = {0, 0, 0};
            wrong_size_data.array_float = {1.0f}; // 只有1个元素，应该是3个

            uint8_t buffer[100];
            WriteResult float_size_result = serialize_NewMessage_array_4(
                wrong_size_data,
                buffer,
                sizeof(buffer),
                ByteOrder::Little);
            ASSERT_FALSE(float_size_result.is_success());
            ASSERT_EQ(float_size_result.code, ErrorCode::LengthMismatch);
            std::cout << "  [OK] Array float size mismatch test passed" << std::endl;
        }
    }

    test_utils::test_pass("newmessage_array_4_error_handling");
    return true;
}