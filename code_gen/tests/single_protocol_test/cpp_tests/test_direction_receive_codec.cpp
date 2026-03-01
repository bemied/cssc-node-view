// direction=receive 测试：仅反序列化方向（parse_from / from_raw / deserialize_*）
// 协议：小端序，字段包括 UnsignedInt、Encode、SignedInt、Timestamp、Array<Float>、BCD、Reserved
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "testdirectionreceiveprotocol_codec.h"
#include "protocol_timestamp.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 TestDirectionReceiveProtocol 正常值反序列化
 *
 * 验证：构造已知二进制数据（小端序） → 反序列化 → 检查各字段值
 *
 * 协议布局（27 字节）：
 *   frame_header     : 2 bytes uint16
 *   payload_length   : 2 bytes uint16
 *   device_type      : 1 byte  encode
 *   signal_strength  : 2 bytes int16
 *   receive_time     : 4 bytes timestamp (milliseconds)
 *   sensor_data[3]   : 12 bytes (3 × float)
 *   firmware_version : 2 bytes BCD
 *   reserved_1       : 2 bytes
 */
bool test_direction_receive_normal_values()
{
    test_utils::test_begin("direction_receive_normal_values (Little Endian, deserialize only)");

    // 1. 构造测试数据（小端序）
    uint8_t test_data[] = {
        0xCD, 0xAB,                         // frame_header = 0xABCD
        0x64, 0x00,                         // payload_length = 100
        0x01,                               // device_type = 1 (传感器)
        0xB0, 0xFF,                         // signal_strength = -80 (int16 小端)
        0xE8, 0x03, 0x00, 0x00,             // receive_time = 1000 ms (uint32 小端)
        0x00, 0x00, 0xC0, 0x3F,             // sensor_data[0] = 1.5f (float 小端)
        0x00, 0x00, 0x20, 0x40,             // sensor_data[1] = 2.5f (float 小端)
        0x00, 0x00, 0x60, 0x40,             // sensor_data[2] = 3.5f (float 小端)
        0x12, 0x34,                         // firmware_version BCD → "1234"
        0xFF, 0xFF                          // reserved_1
    };

    // 2. 反序列化
    TestDirectionReceiveProtocol_Result result;
    ParseResult parse_result = deserialize_TestDirectionReceiveProtocol(
        test_data, sizeof(test_data), result, ByteOrder::Little);

    ASSERT_TRUE(parse_result.is_success());
    ASSERT_EQ(parse_result.bytes_consumed, sizeof(test_data));

    // 3. 验证各字段
    // frame_header
    ASSERT_EQ(result.frame_header, static_cast<uint16_t>(0xABCD));

    // payload_length
    ASSERT_EQ(result.payload_length, static_cast<uint16_t>(100));

    // device_type (Encode)
    ASSERT_EQ(result.device_type_value, static_cast<uint8_t>(1));

    // signal_strength
    ASSERT_EQ(result.signal_strength, static_cast<int16_t>(-80));

    // receive_time: 1000ms → domain 统一为纳秒 = 1000 * 1000000 = 1000000000
    ASSERT_EQ(result.receive_time, static_cast<uint64_t>(1000000000ULL));

    // sensor_data (Array of 3 floats)
    ASSERT_EQ(result.sensor_data.size(), static_cast<size_t>(3));
    ASSERT_TRUE(std::abs(result.sensor_data[0] - 1.5f) < 0.001f);
    ASSERT_TRUE(std::abs(result.sensor_data[1] - 2.5f) < 0.001f);
    ASSERT_TRUE(std::abs(result.sensor_data[2] - 3.5f) < 0.001f);

    // firmware_version (BCD)
    ASSERT_TRUE(!result.firmware_version.empty());

    test_utils::test_pass("direction_receive_normal_values");
    return true;
}

/**
 * @brief 测试 TestDirectionReceiveProtocol 反序列化错误处理
 *
 * 验证：数据不足、空指针等异常情况下的错误返回
 */
bool test_direction_receive_error_handling()
{
    test_utils::test_begin("direction_receive_error_handling (Little Endian)");

    TestDirectionReceiveProtocol_Result result;

    // 测试1：长度为 0
    uint8_t dummy[2];
    ParseResult zero_length_result = deserialize_TestDirectionReceiveProtocol(
        dummy, 0, result, ByteOrder::Little);
    ASSERT_FALSE(zero_length_result.is_success());
    ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);

    // 测试2：空指针
    ParseResult null_data_result = deserialize_TestDirectionReceiveProtocol(
        nullptr, 27, result, ByteOrder::Little);
    ASSERT_FALSE(null_data_result.is_success());

    // 测试3：数据不足（只提供 10 字节，协议需要 27 字节）
    uint8_t short_data[10] = {
        0xCD, 0xAB, 0x64, 0x00, 0x01,
        0xB0, 0xFF, 0xE8, 0x03, 0x00
    };
    ParseResult short_result = deserialize_TestDirectionReceiveProtocol(
        short_data, sizeof(short_data), result, ByteOrder::Little);
    ASSERT_FALSE(short_result.is_success());
    ASSERT_EQ(short_result.code, ErrorCode::InsufficientData);

    test_utils::test_pass("direction_receive_error_handling");
    return true;
}
