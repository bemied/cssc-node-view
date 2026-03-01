// direction=send 测试：仅序列化方向（serialize_to / to_raw / serialize_*）
// 协议：大端序，字段包括 UnsignedInt、SignedInt(LSB)、Float、String、Bitfield、Padding
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "testdirectionsendprotocol_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 TestDirectionSendProtocol 正常值序列化
 *
 * 验证：构造业务对象 → 序列化 → 检查输出字节是否符合预期（大端序）
 */
bool test_direction_send_normal_values()
{
    test_utils::test_begin("direction_send_normal_values (Big Endian, serialize only)");

    // 1. 构造业务对象
    TestDirectionSendProtocol_Result result;
    result.message_id = 1;
    result.sequence_number = 0x12345678;
    result.temperature = 25.0;      // LSB=0.1 → raw=250=0x00FA
    result.voltage = 0.0f;
    result.device_name = "DEVICE_01";
    result.status_flags.power_on = 1;
    result.status_flags.error_flag = 0;
    result.status_flags.mode = 3;

    // 2. 获取序列化大小
    size_t expected_size = get_TestDirectionSendProtocol_serialized_size(result);
    // 2+4+2+4+16+1+1 = 30 字节
    ASSERT_EQ(expected_size, static_cast<size_t>(30));

    // 3. 序列化
    std::vector<uint8_t> buffer(expected_size, 0);
    WriteResult write_result = serialize_TestDirectionSendProtocol(
        result, buffer.data(), buffer.size(), ByteOrder::Big);

    ASSERT_TRUE(write_result.is_success());
    ASSERT_EQ(write_result.bytes_written, expected_size);

    // 4. 验证关键字节（大端序）
    // message_id = 1 → 0x00 0x01
    ASSERT_EQ(buffer[0], static_cast<uint8_t>(0x00));
    ASSERT_EQ(buffer[1], static_cast<uint8_t>(0x01));

    // sequence_number = 0x12345678
    ASSERT_EQ(buffer[2], static_cast<uint8_t>(0x12));
    ASSERT_EQ(buffer[3], static_cast<uint8_t>(0x34));
    ASSERT_EQ(buffer[4], static_cast<uint8_t>(0x56));
    ASSERT_EQ(buffer[5], static_cast<uint8_t>(0x78));

    // temperature raw = 250 = 0x00FA（大端）
    ASSERT_EQ(buffer[6], static_cast<uint8_t>(0x00));
    ASSERT_EQ(buffer[7], static_cast<uint8_t>(0xFA));

    // device_name 起始于 offset 12, 前 9 字节 = "DEVICE_01"
    ASSERT_EQ(buffer[12], static_cast<uint8_t>('D'));
    ASSERT_EQ(buffer[13], static_cast<uint8_t>('E'));
    ASSERT_EQ(buffer[21], static_cast<uint8_t>(0x00)); // 第 9 字节后应为 0（填充）

    // padding (最后 1 字节) = 0x00
    ASSERT_EQ(buffer[29], static_cast<uint8_t>(0x00));

    test_utils::test_pass("direction_send_normal_values");
    return true;
}

/**
 * @brief 测试 TestDirectionSendProtocol 序列化错误处理
 *
 * 验证：缓冲区不足、空指针等异常情况下的错误返回
 */
bool test_direction_send_error_handling()
{
    test_utils::test_begin("direction_send_error_handling (Big Endian)");

    TestDirectionSendProtocol_Result result;
    result.message_id = 1;
    result.sequence_number = 100;
    result.temperature = 0.0;
    result.voltage = 0.0f;
    result.device_name = "TEST";
    result.status_flags.power_on = 0;
    result.status_flags.error_flag = 0;
    result.status_flags.mode = 0;

    // 测试1：缓冲区大小为 0
    uint8_t tiny_buffer[1];
    WriteResult zero_size_result = serialize_TestDirectionSendProtocol(
        result, tiny_buffer, 0, ByteOrder::Big);
    ASSERT_FALSE(zero_size_result.is_success());
    ASSERT_EQ(zero_size_result.code, ErrorCode::BufferOverflow);

    // 测试2：缓冲区为空指针
    size_t expected_size = get_TestDirectionSendProtocol_serialized_size(result);
    WriteResult null_buffer_result = serialize_TestDirectionSendProtocol(
        result, nullptr, expected_size, ByteOrder::Big);
    ASSERT_FALSE(null_buffer_result.is_success());
    ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);

    // 测试3：缓冲区不足（少 1 字节）
    std::vector<uint8_t> small_buffer(expected_size - 1, 0);
    WriteResult small_buffer_result = serialize_TestDirectionSendProtocol(
        result, small_buffer.data(), small_buffer.size(), ByteOrder::Big);
    ASSERT_FALSE(small_buffer_result.is_success());
    ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);

    test_utils::test_pass("direction_send_error_handling");
    return true;
}
