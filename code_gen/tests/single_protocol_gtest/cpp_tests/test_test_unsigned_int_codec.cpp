// 自动生成的 GoogleTest 单元测试
// 协议: TestUnsignedIntProtocol
// 生成目录: generated/test_unsigned_int/
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include "testunsignedintprotocol_codec.h"
#include "gtest_helpers.h"

using namespace protocol_parser;

/**
 * @brief 序列化 → 反序列化往返测试
 *
 * 使用默认值构造结构体，序列化后再反序列化，验证数据一致性
 */
TEST(TestUnsignedIntCodec, RoundTrip)
{
    // 1. 使用默认值构造结构体
    TestUnsignedIntProtocol_Result input;

    // 2. 获取序列化大小
    size_t expected_size = get_TestUnsignedIntProtocol_serialized_size(input);
    ASSERT_GT(expected_size, static_cast<size_t>(0));

    // 3. 序列化
    std::vector<uint8_t> buffer(expected_size, 0);
    WriteResult wr = serialize_TestUnsignedIntProtocol(
        input, buffer.data(), buffer.size(), ByteOrder::Big);
    ASSERT_TRUE(wr.is_success());
    ASSERT_EQ(wr.bytes_written, expected_size);

    // 4. 反序列化
    TestUnsignedIntProtocol_Result output;
    ParseResult pr = deserialize_TestUnsignedIntProtocol(
        buffer.data(), buffer.size(), output, ByteOrder::Big);
    ASSERT_TRUE(pr.is_success());
    ASSERT_EQ(pr.bytes_consumed, expected_size);

    // 5. 二次序列化并比较二进制一致性
    std::vector<uint8_t> buffer2(expected_size, 0);
    WriteResult wr2 = serialize_TestUnsignedIntProtocol(
        output, buffer2.data(), buffer2.size(), ByteOrder::Big);
    ASSERT_TRUE(wr2.is_success());
    ASSERT_MEM_EQ(buffer.data(), buffer2.data(), expected_size);
}

/**
 * @brief 错误处理测试
 *
 * 验证空指针、零长度缓冲区、缓冲区不足等异常情况
 */
TEST(TestUnsignedIntCodec, ErrorHandling)
{
    TestUnsignedIntProtocol_Result result;

    // 序列化：空指针
    size_t expected_size = get_TestUnsignedIntProtocol_serialized_size(result);
    WriteResult null_wr = serialize_TestUnsignedIntProtocol(
        result, nullptr, expected_size, ByteOrder::Big);
    ASSERT_FALSE(null_wr.is_success());

    // 序列化：缓冲区大小为 0
    uint8_t tiny[1];
    WriteResult zero_wr = serialize_TestUnsignedIntProtocol(
        result, tiny, 0, ByteOrder::Big);
    ASSERT_FALSE(zero_wr.is_success());

    // 序列化：缓冲区不足
    if (expected_size > 1) {
        std::vector<uint8_t> small(expected_size - 1, 0);
        WriteResult small_wr = serialize_TestUnsignedIntProtocol(
            result, small.data(), small.size(), ByteOrder::Big);
        ASSERT_FALSE(small_wr.is_success());
    }

    // 反序列化：空指针
    ParseResult null_pr = deserialize_TestUnsignedIntProtocol(
        nullptr, 10, result, ByteOrder::Big);
    ASSERT_FALSE(null_pr.is_success());

    // 反序列化：长度为 0
    uint8_t dummy_buf[2];
    ParseResult zero_pr = deserialize_TestUnsignedIntProtocol(
        dummy_buf, 0, result, ByteOrder::Big);
    ASSERT_FALSE(zero_pr.is_success());
}
