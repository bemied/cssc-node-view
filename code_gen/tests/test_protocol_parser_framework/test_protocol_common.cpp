// 单元测试：protocol_common
// 说明：验证 protocol_common.h 中的字节序、读写、序列化/反序列化工具函数。

#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>

#include "../../protocol_parser_framework/protocol_common.h"
#include "test_framework.h"

using namespace protocol_parser;

// ----- 反序列化结果结构体DeserializeResult 相关函数测试 -----

/**
 * @brief 测试 DeserializeResult 结构体的默认构造函数
 * 
 * 验证 DeserializeResult 结构体在默认构造时的初始化状态:
 * - error_code 初始化为 SUCCESS
 * - error_message 初始化为空字符串
 * - bytes_consumed 初始化为 0
 * - is_success() 方法返回 true
 */
bool test_DeserializeResult()
{
    test_utils::test_begin("DeserializeResult");

    DeserializeResult dr;
    // 默认错误码应为 SUCCESS
    ASSERT_EQ(dr.error_code, SUCCESS);
    // 默认错误消息应为空
    ASSERT_EQ(dr.error_message, std::string(""));
    // 默认已解析的字节数应为 0
    ASSERT_EQ(dr.bytes_consumed, static_cast<size_t>(0));
    // is_success 应为 true
    ASSERT_TRUE(dr.is_success());

    test_utils::test_pass("DeserializeResult");
    return true;
}

/**
 * @brief 测试 DeserializeResult 结构体的带参构造函数
 * 
 * 验证 DeserializeResult 结构体在使用带参构造函数时能否正确初始化各字段:
 * - error_code 能够正确设置为指定错误码
 * - error_message 能够正确设置为指定消息
 * - bytes_consumed 能够正确设置为指定值
 * - is_success() 方法在非 SUCCESS 错误码下返回 false
 */
bool test_DeserializeResult_param()
{
    test_utils::test_begin("DeserializeResult_param");

    DeserializeResult d_err(INSUFFICIENT_DATA, "not enough", 2);
    ASSERT_EQ(d_err.error_code, INSUFFICIENT_DATA);
    ASSERT_EQ(d_err.error_message, std::string("not enough"));
    ASSERT_EQ(d_err.bytes_consumed, static_cast<size_t>(2));
    // 非 SUCCESS 时 is_success 应为 false
    ASSERT_FALSE(d_err.is_success());

    test_utils::test_pass("DeserializeResult_param");
    return true;
}

/**
 * @brief 测试 DeserializeResult 的静态工厂函数 success()
 * 
 * 验证 DeserializeResult::success() 静态工厂方法能够正确创建成功结果:
 * - 创建的结果 error_code 为 SUCCESS
 * - bytes_consumed 能够正确设置为指定值
 * - is_success() 方法返回 true
 */
bool test_DeserializeResult_success_factory()
{
    test_utils::test_begin("DeserializeResult_success_factory");

    DeserializeResult s = DeserializeResult::success(5);
    ASSERT_EQ(s.error_code, SUCCESS);
    ASSERT_EQ(s.bytes_consumed, static_cast<size_t>(5));
    ASSERT_TRUE(s.is_success());

    test_utils::test_pass("DeserializeResult_success_factory");
    return true;
}

// ----- 反序列化上下文结构体DeserializeContext 相关函数测试 -----

/**
 * @brief 测试 DeserializeContext 结构体的构造函数和 remaining_bytes 方法
 * 
 * 验证 DeserializeContext 结构体的初始化和剩余字节计算功能:
 * - 构造函数能够正确初始化所有成员变量
 * - offset 初始化为 0
 * - total_length 被正确设置
 * - byte_order 被正确设置
 * - bit_offset 初始化为 0
 * - remaining_bytes() 方法在初始状态下返回正确的剩余字节数
 */
bool test_DeserializeContext_default_and_remaining()
{
    test_utils::test_begin("DeserializeContext_default_and_remaining");

    uint8_t buf[4] = {0x00, 0x11, 0x22, 0x33};
    DeserializeContext ctx(buf, 4, LITTLE_ENDIAN);

    // 构造后 offset 应为 0，total_length 应被设置，byte_order 保持传入值，bit_offset 为 0
    ASSERT_EQ(ctx.offset, static_cast<size_t>(0));
    ASSERT_EQ(ctx.total_length, static_cast<size_t>(4));
    ASSERT_EQ(ctx.byte_order, LITTLE_ENDIAN);
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(0));

    // remaining_bytes 在未移动时应等于 total_length
    ASSERT_EQ(ctx.remaining_bytes(), static_cast<size_t>(4));

    test_utils::test_pass("DeserializeContext_default_and_remaining");
    return true;
}

/**
 * @brief 测试 DeserializeContext 的 has_bytes 方法在不同位偏移下的行为
 * 
 * 验证 has_bytes 方法在不同 bit_offset 情况下的正确性:
 * - 在字节对齐情况下（bit_offset=0）能够正确判断是否有足够数据
 * - 在非字节对齐情况下（bit_offset>0）能够正确判断是否有足够数据
 * - 考虑到位偏移可能导致需要额外字节的情况
 */
bool test_DeserializeContext_has_bytes_behavior()
{
    test_utils::test_begin("DeserializeContext_has_bytes_behavior");

    uint8_t buf[2] = {0xAA, 0xBB};
    DeserializeContext ctx(buf, 2, BIG_ENDIAN);

    // 对齐时检查：有 2 字节可读
    ASSERT_TRUE(ctx.has_bytes(2));
    ASSERT_TRUE(ctx.has_bytes(1));
    ASSERT_FALSE(ctx.has_bytes(3));

    // 如果存在 bit_offset（非对齐），实现会在判断时多读一个字节
    ctx.offset = 1;     // 指向最后一个字节
    ctx.bit_offset = 1; // 非对齐
    // 请求 1 字节时，实际可能需要访问 offset + 1（越界），因此 has_bytes(1) 应为 false
    ASSERT_FALSE(ctx.has_bytes(1));

    test_utils::test_pass("DeserializeContext_has_bytes_behavior");
    return true;
}

/**
 * @brief 测试 DeserializeContext 的 advance、advance_bits 和 get_total_bytes 方法
 * 
 * 验证 DeserializeContext 的偏移操作功能:
 * - advance 方法能够正确前进指定字节数并重置位偏移
 * - advance_bits 方法能够正确处理位偏移的进位
 * - get_total_bytes 方法能够正确计算总的字节数（包括部分读取的字节）
 */
bool test_DeserializeContext_advance_and_bits()
{
    test_utils::test_begin("DeserializeContext_advance_and_bits");

    uint8_t buf[3] = {0};
    DeserializeContext ctx(buf, 3, BIG_ENDIAN);

    // advance: 前进字节并重置 bit_offset
    ctx.offset = 0;
    ctx.bit_offset = 5;
    ctx.advance(2);
    ASSERT_EQ(ctx.offset, static_cast<size_t>(2));
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(0));

    // advance_bits: 从 bit_offset=3 前进 6 位 -> total_bits = 9 -> offset +=1, bit_offset =1
    ctx.offset = 0;
    ctx.bit_offset = 3;
    ctx.advance_bits(6);
    ASSERT_EQ(ctx.offset, static_cast<size_t>(1));
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(1));

    // get_total_bytes: 当 bit_offset > 0 时应返回 offset + 1
    ASSERT_EQ(ctx.get_total_bytes(), static_cast<size_t>(2));

    test_utils::test_pass("DeserializeContext_advance_and_bits");
    return true;
}

// ----- 序列化结果结构体SerializeResult 相关函数测试 -----

/**
 * @brief 测试 SerializeResult 结构体的默认构造函数
 * 
 * 验证 SerializeResult 结构体在默认构造时的初始化状态:
 * - error_code 初始化为 SUCCESS
 * - error_message 初始化为空字符串
 * - bytes_written 初始化为 0
 * - is_success() 方法返回 true
 */
bool test_SerializeResult()
{
    test_utils::test_begin("SerializeResult");

    SerializeResult sr;
    // 默认错误码应为 SUCCESS
    ASSERT_EQ(sr.error_code, SUCCESS);
    // 默认错误消息应为空
    ASSERT_EQ(sr.error_message, std::string(""));
    // 默认已写入的字节数应为 0
    ASSERT_EQ(sr.bytes_written, static_cast<size_t>(0));
    // is_success 应为 true
    ASSERT_TRUE(sr.is_success());

    test_utils::test_pass("SerializeResult");
    return true;
}

/**
 * @brief 测试 SerializeResult 结构体的带参构造函数
 * 
 * 验证 SerializeResult 结构体在使用带参构造函数时能否正确初始化各字段:
 * - error_code 能够正确设置为指定错误码
 * - error_message 能够正确设置为指定消息
 * - bytes_written 能够正确设置为指定值
 * - is_success() 方法在非 SUCCESS 错误码下返回 false
 */
bool test_SerializeResult_param()
{
    test_utils::test_begin("SerializeResult_param");

    SerializeResult s_err(BUFFER_OVERFLOW, "no space", 3);
    ASSERT_EQ(s_err.error_code, BUFFER_OVERFLOW);
    ASSERT_EQ(s_err.error_message, std::string("no space"));
    ASSERT_EQ(s_err.bytes_written, static_cast<size_t>(3));
    // 非 SUCCESS 时 is_success 应为 false
    ASSERT_FALSE(s_err.is_success());

    test_utils::test_pass("SerializeResult_param");
    return true;
}

/**
 * @brief 测试 SerializeResult 的 is_success 方法
 * 
 * 验证 SerializeResult 的 is_success 方法在 SUCCESS 状态下的行为:
 * - 当 error_code 为 SUCCESS 时返回 true
 * - bytes_written 字段能够正确反映写入的字节数
 */
bool test_SerializeResult_is_success()
{
    test_utils::test_begin("SerializeResult_is_success");

    SerializeResult s_ok(SUCCESS, "", 7);
    ASSERT_TRUE(s_ok.is_success());
    ASSERT_EQ(s_ok.bytes_written, static_cast<size_t>(7));

    test_utils::test_pass("SerializeResult_is_success");
    return true;
}

// ----- 序列化上下文结构体SerializeContext 相关函数测试 -----

/**
 * @brief 测试 SerializeContext 结构体的构造函数和 remaining_space 方法
 * 
 * 验证 SerializeContext 结构体的初始化和剩余空间计算功能:
 * - 构造函数能够正确初始化所有成员变量
 * - offset 初始化为 0
 * - max_length 被正确设置
 * - byte_order 被正确设置
 * - bit_offset 初始化为 0
 * - remaining_space() 方法在初始状态下返回正确的剩余空间
 * - advance 后 remaining_space() 能够正确反映剩余空间
 */
bool test_SerializeContext_default_and_remaining()
{
    test_utils::test_begin("SerializeContext_default_and_remaining");

    uint8_t buf[5] = {0x00, 0x11, 0x22, 0x33, 0x44};
    SerializeContext ctx(buf, 5, LITTLE_ENDIAN);

    // 构造后 offset 应为 0，max_length 应被设置，byte_order 保持传入值，bit_offset 为 0
    ASSERT_EQ(ctx.offset, static_cast<size_t>(0));
    ASSERT_EQ(ctx.max_length, static_cast<size_t>(5));
    ASSERT_EQ(ctx.byte_order, LITTLE_ENDIAN);
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(0));

    // remaining_space 在未写入时应等于 max_length
    ASSERT_EQ(ctx.remaining_space(), static_cast<size_t>(5));

    // 推进偏移后验证剩余空间
    ctx.offset = 2;
    ASSERT_EQ(ctx.remaining_space(), static_cast<size_t>(3));

    test_utils::test_pass("SerializeContext_default_and_remaining");
    return true;
}

/**
 * @brief 测试 SerializeContext 的 has_space 方法在不同位偏移下的行为
 * 
 * 验证 has_space 方法在不同 bit_offset 情况下的正确性:
 * - 在字节对齐情况下（bit_offset=0）能够正确判断是否有足够空间
 * - 在非字节对齐情况下（bit_offset>0）能够正确判断是否有足够空间
 * - 考虑到位偏移可能导致需要额外字节的情况
 */
bool test_SerializeContext_has_space_behavior()
{
    test_utils::test_begin("SerializeContext_has_space_behavior");

    uint8_t buf[3] = {0xAA, 0xBB, 0xCC};
    SerializeContext ctx(buf, 3, BIG_ENDIAN);

    // 对齐时检查：有 3 字节空间
    ASSERT_TRUE(ctx.has_space(3));
    ASSERT_TRUE(ctx.has_space(2));
    ASSERT_FALSE(ctx.has_space(4));

    // 写入 2 字节后，剩余 1 字节
    ctx.advance(2);
    ASSERT_TRUE(ctx.has_space(1));
    ASSERT_FALSE(ctx.has_space(2));

    // 非对齐情况：bit_offset 为 2，需额外预留 1 字节
    ctx.bit_offset = 2;
    // 此时 offset=2，请求 1 字节需检查 offset + 1 + 1 <= max_length（2+1+1=4 > 3）
    ASSERT_FALSE(ctx.has_space(1));
    // 请求 0 字节应允许（特殊场景）
    ASSERT_TRUE(ctx.has_space(0));

    test_utils::test_pass("SerializeContext_has_space_behavior");
    return true;
}

/**
 * @brief 测试 SerializeContext 的 advance、advance_bits 和 get_total_bytes 方法
 * 
 * 验证 SerializeContext 的偏移操作功能:
 * - advance 方法能够正确前进指定字节数并重置位偏移
 * - advance_bits 方法能够正确处理位偏移的进位
 * - get_total_bytes 方法能够正确计算总的字节数（包括部分填充的字节）
 */
bool test_SerializeContext_advance_and_bits()
{
    test_utils::test_begin("SerializeContext_advance_and_bits");

    uint8_t buf[4] = {0};
    SerializeContext ctx(buf, 4, BIG_ENDIAN);

    // advance: 前进字节并重置 bit_offset
    ctx.offset = 1;
    ctx.bit_offset = 6;
    ctx.advance(2);                                     // 推进 2 字节
    ASSERT_EQ(ctx.offset, static_cast<size_t>(3));      // 1+2=3
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(0)); // 重置为 0

    // advance_bits: 从 bit_offset=4 前进 5 位 -> 总位数 9 -> offset+1，bit_offset=1
    ctx.offset = 0;
    ctx.bit_offset = 4;
    ctx.advance_bits(5);
    ASSERT_EQ(ctx.offset, static_cast<size_t>(1));      // 9/8=1
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(1)); // 9%8=1

    // 再前进 7 位 -> 总位数 1+7=8 -> offset+1，bit_offset=0
    ctx.advance_bits(7);
    ASSERT_EQ(ctx.offset, static_cast<size_t>(2));
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(0));

    // get_total_bytes: 当 bit_offset>0 时返回 offset+1，否则返回 offset
    ctx.offset = 2;
    ctx.bit_offset = 3;
    ASSERT_EQ(ctx.get_total_bytes(), static_cast<size_t>(3)); // 2+1=3

    ctx.bit_offset = 0;
    ASSERT_EQ(ctx.get_total_bytes(), static_cast<size_t>(2)); // 无位偏移，直接返回 offset

    test_utils::test_pass("SerializeContext_advance_and_bits");
    return true;
}

// ----- 字节序转换通用工具函数 相关测试 -----

/**
 * @brief 测试 is_system_little_endian 函数
 * 
 * 验证 is_system_little_endian 函数能够正确判断当前系统的字节序:
 * - 通过检查 0x0001 在内存中的存储方式来判断系统字节序
 * - 如果第一个字节是 0x01，则是小端；如果是 0x00，则是大端
 * - 确保函数返回值与实际系统字节序一致
 */
bool test_is_system_little_endian()
{
    test_utils::test_begin("is_system_little_endian");

    // 通过检查 0x0001 的存储方式来判断
    uint16_t test_value = 0x0001;
    uint8_t *byte_ptr = reinterpret_cast<uint8_t *>(&test_value);

    // 如果第一个字节是 0x01，则是小端；如果是 0x00，则是大端
    bool expected_little_endian = (byte_ptr[0] == 0x01);

    // 调用被测函数
    bool actual_result = is_system_little_endian();

    // 验证结果是否一致
    ASSERT_EQ(actual_result, expected_little_endian);

    test_utils::test_pass("is_system_little_endian");
    return true;
}

/**
 * @brief 测试 reverse_bytes 函数对整数类型的处理
 * 
 * 验证 reverse_bytes 函数能够正确地反转各种整数类型的字节顺序:
 * - 8位整数保持不变（因为只有一个字节）
 * - 16位整数高低字节正确交换
 * - 32位整数四个字节正确反转
 * - 64位整数八个字节正确反转
 * - 有符号整数也能正确处理
 */
bool test_reverse_bytes_integer_types()
{
    test_utils::test_begin("reverse_bytes_integer_types");

    // 测试8位整数（应该保持不变）
    uint8_t v8 = 0xAB;
    uint8_t r8 = reverse_bytes<uint8_t>(v8);
    ASSERT_EQ(r8, static_cast<uint8_t>(0xAB));

    // 测试16位整数
    uint16_t v16 = 0xCDAB;
    uint16_t r16 = reverse_bytes<uint16_t>(v16);
    ASSERT_EQ(r16, static_cast<uint16_t>(0xABCD));

    // 测试32位整数
    uint32_t v32 = 0x12345678u;
    uint32_t r32 = reverse_bytes<uint32_t>(v32);
    ASSERT_EQ(r32, static_cast<uint32_t>(0x78563412u));

    // 测试64位整数
    uint64_t v64 = 0x123456789ABCDEF0ULL;
    uint64_t r64 = reverse_bytes<uint64_t>(v64);
    ASSERT_EQ(r64, static_cast<uint64_t>(0xF0DEBC9A78563412ULL));

    // 测试有符号整数
    int16_t vs16 = 0x1234;
    int16_t rs16 = reverse_bytes<int16_t>(vs16);
    ASSERT_EQ(rs16, static_cast<int16_t>(0x3412));

    test_utils::test_pass("reverse_bytes_integer_types");
    return true;
}

/**
 * @brief 测试 reverse_bytes 函数对浮点数类型的处理
 * 
 * 验证 reverse_bytes 函数能够正确地反转各种浮点数类型的字节顺序:
 * - 32位浮点数四个字节正确反转
 * - 64位双精度浮点数八个字节正确反转
 * - 使用联合体确保类型安全的转换
 */
bool test_reverse_bytes_float_types()
{
    test_utils::test_begin("reverse_bytes_float_types");

    // 测试32位浮点数
    union
    {
        uint32_t i;
        float f;
    } float32_in, float32_out, float32_expected;

    float32_in.i = 0x12345678u;
    float32_out.f = reverse_bytes<float>(float32_in.f);
    float32_expected.i = 0x78563412u;
    ASSERT_EQ(float32_out.i, float32_expected.i);

    // 测试64位双精度浮点数
    union
    {
        uint64_t i;
        double d;
    } float64_in, float64_out, float64_expected;

    float64_in.i = 0x0123456789ABCDEFULL;
    float64_out.d = reverse_bytes<double>(float64_in.d);
    float64_expected.i = 0xEFCDAB8967452301ULL;
    ASSERT_EQ(float64_out.i, float64_expected.i);

    test_utils::test_pass("reverse_bytes_float_types");
    return true;
}

/**
 * @brief 测试 read_with_byte_order 函数
 * 
 * 验证 read_with_byte_order 函数能够根据指定字节序正确读取数据:
 * - 在大端模式下能正确读取大端格式的数据
 * - 在小端模式下能正确读取小端格式的数据
 * - 支持多种数据类型（16位、32位、64位整数，有符号整数）
 * - 能够根据系统字节序决定是否需要字节交换
 */
bool test_read_with_byte_order()
{
    test_utils::test_begin("read_with_byte_order");

    uint8_t buf_big_endian[8] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
    uint8_t buf_little_endian[8] = {0xF0, 0xDE, 0xBC, 0x9A, 0x78, 0x56, 0x34, 0x12};

    // 测试16位整数读取
    uint16_t val16_be = read_with_byte_order<uint16_t>(buf_big_endian, BIG_ENDIAN);
    ASSERT_EQ(val16_be, static_cast<uint16_t>(0x1234));

    uint16_t val16_le = read_with_byte_order<uint16_t>(buf_little_endian, LITTLE_ENDIAN);
    ASSERT_EQ(val16_le, static_cast<uint16_t>(0xDEF0));

    // 测试32位整数读取
    uint32_t val32_be = read_with_byte_order<uint32_t>(buf_big_endian, BIG_ENDIAN);
    ASSERT_EQ(val32_be, static_cast<uint32_t>(0x12345678));

    uint32_t val32_le = read_with_byte_order<uint32_t>(buf_little_endian, LITTLE_ENDIAN);
    ASSERT_EQ(val32_le, static_cast<uint32_t>(0x9ABCDEF0));

    // 测试64位整数读取
    uint64_t val64_be = read_with_byte_order<uint64_t>(buf_big_endian, BIG_ENDIAN);
    ASSERT_EQ(val64_be, static_cast<uint64_t>(0x123456789ABCDEF0ULL));

    uint64_t val64_le = read_with_byte_order<uint64_t>(buf_little_endian, LITTLE_ENDIAN);
    ASSERT_EQ(val64_le, static_cast<uint64_t>(0x123456789ABCDEF0ULL));

    // 测试有符号整数
    int16_t sval16_be = read_with_byte_order<int16_t>(buf_big_endian, BIG_ENDIAN);
    ASSERT_EQ(sval16_be, static_cast<int16_t>(0x1234));

    int32_t sval32_be = read_with_byte_order<int32_t>(buf_big_endian, BIG_ENDIAN);
    ASSERT_EQ(sval32_be, static_cast<int32_t>(0x12345678));

    test_utils::test_pass("read_with_byte_order");
    return true;
}

/**
 * @brief 测试 write_with_byte_order 函数
 * 
 * 验证 write_with_byte_order 函数能够根据指定字节序正确写入数据:
 * - 在大端模式下能正确写入大端格式的数据
 * - 在小端模式下能正确写入小端格式的数据
 * - 支持多种数据类型（16位、32位、64位整数，有符号整数）
 * - 能够根据系统字节序决定是否需要字节交换
 */
bool test_write_with_byte_order()
{
    test_utils::test_begin("write_with_byte_order");

    uint8_t buf[8] = {0};

    // 测试16位整数大端写入
    write_with_byte_order<uint16_t>(buf, static_cast<uint16_t>(0x1234), BIG_ENDIAN);
    ASSERT_EQ(buf[0], static_cast<uint8_t>(0x12));
    ASSERT_EQ(buf[1], static_cast<uint8_t>(0x34));

    // 测试16位整数小端写入
    std::memset(buf, 0, sizeof(buf));
    write_with_byte_order<uint16_t>(buf, static_cast<uint16_t>(0x1234), LITTLE_ENDIAN);
    ASSERT_EQ(buf[0], static_cast<uint8_t>(0x34));
    ASSERT_EQ(buf[1], static_cast<uint8_t>(0x12));

    // 测试32位整数大端写入
    std::memset(buf, 0, sizeof(buf));
    write_with_byte_order<uint32_t>(buf, static_cast<uint32_t>(0x12345678), BIG_ENDIAN);
    ASSERT_EQ(buf[0], static_cast<uint8_t>(0x12));
    ASSERT_EQ(buf[1], static_cast<uint8_t>(0x34));
    ASSERT_EQ(buf[2], static_cast<uint8_t>(0x56));
    ASSERT_EQ(buf[3], static_cast<uint8_t>(0x78));

    // 测试32位整数小端写入
    std::memset(buf, 0, sizeof(buf));
    write_with_byte_order<uint32_t>(buf, static_cast<uint32_t>(0x12345678), LITTLE_ENDIAN);
    ASSERT_EQ(buf[0], static_cast<uint8_t>(0x78));
    ASSERT_EQ(buf[1], static_cast<uint8_t>(0x56));
    ASSERT_EQ(buf[2], static_cast<uint8_t>(0x34));
    ASSERT_EQ(buf[3], static_cast<uint8_t>(0x12));

    // 测试64位整数大端写入
    std::memset(buf, 0, sizeof(buf));
    write_with_byte_order<uint64_t>(buf, static_cast<uint64_t>(0x123456789ABCDEF0), BIG_ENDIAN);
    ASSERT_EQ(buf[0], static_cast<uint8_t>(0x12));
    ASSERT_EQ(buf[1], static_cast<uint8_t>(0x34));
    ASSERT_EQ(buf[2], static_cast<uint8_t>(0x56));
    ASSERT_EQ(buf[3], static_cast<uint8_t>(0x78));
    ASSERT_EQ(buf[4], static_cast<uint8_t>(0x9A));
    ASSERT_EQ(buf[5], static_cast<uint8_t>(0xBC));
    ASSERT_EQ(buf[6], static_cast<uint8_t>(0xDE));
    ASSERT_EQ(buf[7], static_cast<uint8_t>(0xF0));

    // 测试64位整数小端写入
    std::memset(buf, 0, sizeof(buf));
    write_with_byte_order<uint64_t>(buf, static_cast<uint64_t>(0x123456789ABCDEF0), LITTLE_ENDIAN);
    ASSERT_EQ(buf[0], static_cast<uint8_t>(0xF0));
    ASSERT_EQ(buf[1], static_cast<uint8_t>(0xDE));
    ASSERT_EQ(buf[2], static_cast<uint8_t>(0xBC));
    ASSERT_EQ(buf[3], static_cast<uint8_t>(0x9A));
    ASSERT_EQ(buf[4], static_cast<uint8_t>(0x78));
    ASSERT_EQ(buf[5], static_cast<uint8_t>(0x56));
    ASSERT_EQ(buf[6], static_cast<uint8_t>(0x34));
    ASSERT_EQ(buf[7], static_cast<uint8_t>(0x12));

    // 测试有符号整数
    std::memset(buf, 0, sizeof(buf));
    write_with_byte_order<int16_t>(buf, static_cast<int16_t>(0xABCD), BIG_ENDIAN);
    ASSERT_EQ(buf[0], static_cast<uint8_t>(0xAB));
    ASSERT_EQ(buf[1], static_cast<uint8_t>(0xCD));

    test_utils::test_pass("write_with_byte_order");
    return true;
}

/**
 * @brief 测试 read_with_byte_order 和 write_with_byte_order 函数的往返一致性
 * 
 * 验证按指定字节序写入缓冲区后，再按相同字节序读取能还原原值:
 * - 大端模式下写入再读取能够保持值不变
 * - 小端模式下写入再读取能够保持值不变
 * - 32位和64位数据都能正确处理
 * - 确保读写函数的组合使用是正确的
 */
bool test_read_write_with_byte_order()
{
    test_utils::test_begin("read_write_with_byte_order");

    uint8_t buf[4] = {0};

    // 写入/读取（大端）
    write_with_byte_order<uint16_t>(buf, static_cast<uint16_t>(0x1234), BIG_ENDIAN);
    uint16_t a = read_with_byte_order<uint16_t>(buf, BIG_ENDIAN);
    ASSERT_EQ(a, static_cast<uint16_t>(0x1234));

    // 小端 round-trip：确保实现对 LITTLE_ENDIAN 参数也正确
    write_with_byte_order<uint16_t>(buf, static_cast<uint16_t>(0xABCD), LITTLE_ENDIAN);
    uint16_t b = read_with_byte_order<uint16_t>(buf, LITTLE_ENDIAN);
    ASSERT_EQ(b, static_cast<uint16_t>(0xABCD));

    // 32 位示例：检查宽字节写入与读取
    write_with_byte_order<uint32_t>(buf, static_cast<uint32_t>(0xDEADBEEFu), BIG_ENDIAN);
    uint32_t c = read_with_byte_order<uint32_t>(buf, BIG_ENDIAN);
    ASSERT_EQ(c, static_cast<uint32_t>(0xDEADBEEFu));

    test_utils::test_pass("read_write_with_byte_order");
    return true;
}

// ----- 错误消息辅助函数 相关测试 -----

/**
 * @brief 测试 get_error_message 函数
 * 
 * 验证 get_error_message 函数能够正确返回各种错误码对应的错误消息:
 * - 所有预定义的错误码都有对应的错误消息
 * - 未知错误码返回默认的"Unknown error"消息
 * - 错误消息与错误码一一对应且准确
 */
bool test_get_error_message()
{
    test_utils::test_begin("get_error_message");

    // 测试所有预定义的错误码
    ASSERT_EQ(get_error_message(SUCCESS), std::string("Success"));
    ASSERT_EQ(get_error_message(INSUFFICIENT_DATA), std::string("Insufficient data"));
    ASSERT_EQ(get_error_message(INVALID_FORMAT), std::string("Invalid format"));
    ASSERT_EQ(get_error_message(INVALID_VALUE), std::string("Invalid value"));
    ASSERT_EQ(get_error_message(INVALID_CHECKSUM), std::string("Invalid checksum"));
    ASSERT_EQ(get_error_message(BUFFER_OVERFLOW), std::string("Buffer overflow"));
    ASSERT_EQ(get_error_message(DECOMPRESSION_FAILED), std::string("Decompression failed"));
    ASSERT_EQ(get_error_message(COMPRESSION_FAILED), std::string("Compression failed"));
    ASSERT_EQ(get_error_message(UNSUPPORTED_ENCODING), std::string("Unsupported encoding"));
    ASSERT_EQ(get_error_message(UNKNOWN_ERROR), std::string("Unknown error"));

    // 测试未定义的错误码，应该返回默认消息
    ASSERT_EQ(get_error_message(static_cast<ParseError>(999)), std::string("Unknown error"));

    test_utils::test_pass("get_error_message");
    return true;
}

// ----- 通用反序列化函数模板 相关测试 -----

/**
 * @brief 测试 deserialize_unsigned_int_generic 函数模板
 * 
 * 验证通用无符号整数反序列化函数模板能正确读取指定字节序的整数值:
 * - 大端模式下能够正确解析各种无符号整数类型
 * - 小端模式下能够正确解析各种无符号整数类型
 * - 能够正确处理8位、16位、32位无符号整数
 * - 在数据不足时能够正确报告错误
 */
bool test_deserialize_unsigned_int_generic()
{
    test_utils::test_begin("deserialize_unsigned_int_generic");

    // 测试大端模式下读取各种无符号整数类型
    uint8_t big_endian_data[8] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
    DeserializeContext ctx_be(big_endian_data, 8, BIG_ENDIAN);

    // 测试8位无符号整数
    uint8_t u8_val = 0;
    auto res_u8 = deserialize_unsigned_int_generic<uint8_t>(ctx_be, u8_val);
    ASSERT_TRUE(res_u8.is_success());
    // u8_val == 0x12: 从 big_endian_data[0] 读取单个字节 0x12
    ASSERT_EQ(u8_val, static_cast<uint8_t>(0x12));

    // 测试16位无符号整数
    uint16_t u16_val = 0;
    auto res_u16 = deserialize_unsigned_int_generic<uint16_t>(ctx_be, u16_val);
    ASSERT_TRUE(res_u16.is_success());
    // u16_val == 0x3456: 从 big_endian_data[1] 和 big_endian_data[2] 读取两个字节
    // 由于是大端模式，高位字节在前，所以是 0x3456 (0x34 << 8 | 0x56)
    ASSERT_EQ(u16_val, static_cast<uint16_t>(0x3456));

    // 测试32位无符号整数
    uint32_t u32_val = 0;
    auto res_u32 = deserialize_unsigned_int_generic<uint32_t>(ctx_be, u32_val);
    ASSERT_TRUE(res_u32.is_success());
    // u32_val == 0x789ABCDE: 从 big_endian_data[3]-big_endian_data[6] 读取四个字节
    // 大端模式排列: 0x78 << 24 | 0x9A << 16 | 0xBC << 8 | 0xDE
    ASSERT_EQ(u32_val, static_cast<uint32_t>(0x789ABCDE));

    // 重置上下文测试小端模式
    DeserializeContext ctx_le(big_endian_data, 8, LITTLE_ENDIAN);

    // 跳过前面已测试的数据
    ctx_le.advance(1);

    // 测试8位无符号整数（小端）
    uint8_t u8_val_le = 0;
    auto res_u8_le = deserialize_unsigned_int_generic<uint8_t>(ctx_le, u8_val_le);
    ASSERT_TRUE(res_u8_le.is_success());
    // u8_val_le == 0x34: 读取单个字节 big_endian_data[1]
    ASSERT_EQ(u8_val_le, static_cast<uint8_t>(0x34));

    // 测试16位无符号整数（小端）
    uint16_t u16_val_le = 0;
    auto res_u16_le = deserialize_unsigned_int_generic<uint16_t>(ctx_le, u16_val_le);
    ASSERT_TRUE(res_u16_le.is_success());
    // u16_val_le == 0x7856: 从 big_endian_data[2] 和 big_endian_data[3] 读取两个字节
    // 由于是小端模式，低位字节在前，所以是 0x7856 (0x78 << 8 | 0x56)
    ASSERT_EQ(u16_val_le, static_cast<uint16_t>(0x7856));

    // 测试数据不足的情况
    uint8_t short_data[2] = {0x12, 0x34};
    DeserializeContext ctx_short(short_data, 2, BIG_ENDIAN);
    uint32_t u32_val_short = 0;
    auto res_u32_short = deserialize_unsigned_int_generic<uint32_t>(ctx_short, u32_val_short);
    ASSERT_FALSE(res_u32_short.is_success());
    ASSERT_EQ(res_u32_short.error_code, INSUFFICIENT_DATA);

    test_utils::test_pass("deserialize_unsigned_int_generic");
    return true;
}

/**
 * @brief 测试 deserialize_signed_int_generic 函数模板
 * 
 * 验证通用有符号整数反序列化函数模板能正确读取指定字节序的整数值:
 * - 大端模式下能够正确解析各种有符号整数类型
 * - 小端模式下能够正确解析各种有符号整数类型
 * - 能够正确处理负数（补码表示）
 * - 能够正确处理8位、16位、32位有符号整数
 * - 在数据不足时能够正确报告错误
 */
bool test_deserialize_signed_int_generic()
{
    test_utils::test_begin("deserialize_signed_int_generic");

    // 测试大端模式下读取各种有符号整数类型
    uint8_t big_endian_data[8] = {0xFF, 0xFE, 0xFD, 0xFC, 0xFB, 0xFA, 0xF9, 0xF8};
    DeserializeContext ctx_be(big_endian_data, 8, BIG_ENDIAN);

    // 测试8位有符号整数
    int8_t s8_val = 0;
    auto res_s8 = deserialize_signed_int_generic<int8_t>(ctx_be, s8_val);
    ASSERT_TRUE(res_s8.is_success());
    ASSERT_EQ(s8_val, static_cast<int8_t>(-1)); // 0xFF = -1

    // 测试16位有符号整数
    int16_t s16_val = 0;
    auto res_s16 = deserialize_signed_int_generic<int16_t>(ctx_be, s16_val);
    ASSERT_TRUE(res_s16.is_success());
    ASSERT_EQ(s16_val, static_cast<int16_t>(0xFEFD)); // 大端序 0xFEFD = -259

    // 测试32位有符号整数
    int32_t s32_val = 0;
    auto res_s32 = deserialize_signed_int_generic<int32_t>(ctx_be, s32_val);
    ASSERT_TRUE(res_s32.is_success());
    ASSERT_EQ(s32_val, static_cast<int32_t>(0xFCFBFAF9)); // 大端序

    // 重置上下文测试小端模式
    DeserializeContext ctx_le(big_endian_data, 8, LITTLE_ENDIAN);

    // 跳过前面已测试的数据
    ctx_le.advance(1);

    // 测试8位有符号整数（小端）
    int8_t s8_val_le = 0;
    auto res_s8_le = deserialize_signed_int_generic<int8_t>(ctx_le, s8_val_le);
    ASSERT_TRUE(res_s8_le.is_success());
    ASSERT_EQ(s8_val_le, static_cast<int8_t>(0xFE)); // 0xFE = -2

    // 测试16位有符号整数（小端）
    int16_t s16_val_le = 0;
    auto res_s16_le = deserialize_signed_int_generic<int16_t>(ctx_le, s16_val_le);
    ASSERT_TRUE(res_s16_le.is_success());
    ASSERT_EQ(s16_val_le, static_cast<int16_t>(0xFCFD)); // 小端序 0xFDFC = -771

    // 测试正数情况
    uint8_t positive_data[4] = {0x00, 0x01, 0x02, 0x03};
    DeserializeContext ctx_pos(positive_data, 4, BIG_ENDIAN);

    int32_t pos_val = 0;
    auto res_pos = deserialize_signed_int_generic<int32_t>(ctx_pos, pos_val);
    ASSERT_TRUE(res_pos.is_success());
    ASSERT_EQ(pos_val, static_cast<int32_t>(0x00010203));

    // 测试数据不足的情况
    uint8_t short_data[2] = {0x12, 0x34};
    DeserializeContext ctx_short(short_data, 2, BIG_ENDIAN);
    int32_t s32_val_short = 0;
    auto res_s32_short = deserialize_signed_int_generic<int32_t>(ctx_short, s32_val_short);
    ASSERT_FALSE(res_s32_short.is_success());
    ASSERT_EQ(res_s32_short.error_code, INSUFFICIENT_DATA);

    test_utils::test_pass("deserialize_signed_int_generic");
    return true;
}

/**
 * @brief 测试 deserialize_float_generic 函数模板
 * 
 * 验证通用浮点数反序列化函数模板能正确读取指定字节序的浮点数值:
 * - 大端模式下能够正确解析各种浮点数类型
 * - 小端模式下能够正确解析各种浮点数类型
 * - 能够正确处理32位浮点数和64位双精度浮点数
 * - 使用容差比较确保浮点数精度问题不会导致测试失败
 * - 在数据不足时能够正确报告错误
 */
bool test_deserialize_float_generic()
{
    test_utils::test_begin("deserialize_float_generic");

    // 测试大端模式下读取各种浮点数类型
    // 准备32位浮点数测试数据 (IEEE 754格式)
    // 0x40490FDB 是 3.14159 的 IEEE 754 表示
    uint8_t float32_data_be[4] = {0x40, 0x49, 0x0F, 0xDB};
    DeserializeContext ctx_be(float32_data_be, 4, BIG_ENDIAN);
    float f32_val = 0.0f;
    auto res_f32 = deserialize_float_generic<float>(ctx_be, f32_val);
    ASSERT_TRUE(res_f32.is_success());
    // 验证解析出的值约为 3.14159
    // 为什么使用容差比较而不是直接相等？
    // 1. 浮点数精度：即使使用IEEE 754标准，浮点运算也可能产生微小误差
    // 2. 跨平台一致性：不同平台可能在浮点数处理上有细微差别
    // 3. 表示限制：某些十进制小数无法用二进制精确表示
    // 因此使用容差（epsilon）比较是验证浮点数的标准实践
    float expected_pi = 3.14159f;
    ASSERT_TRUE(std::abs(f32_val - expected_pi) < 0.0001f);

    // 准备64位浮点数测试数据
    // 0x400921FB54442D18 是 3.141592653589793 的 IEEE 754 表示
    uint8_t float64_data_be[8] = {0x40, 0x09, 0x21, 0xFB, 0x54, 0x44, 0x2D, 0x18};
    DeserializeContext ctx_be64(float64_data_be, 8, BIG_ENDIAN);
    double f64_val = 0.0;
    auto res_f64 = deserialize_float_generic<double>(ctx_be64, f64_val);
    ASSERT_TRUE(res_f64.is_success());
    // 验证解析出的值约为 3.141592653589793
    // 对于double类型，使用更严格的容差值
    double expected_pi_double = 3.141592653589793;
    ASSERT_TRUE(std::abs(f64_val - expected_pi_double) < 0.000000000001);

    // 测试小端模式下读取各种浮点数类型
    // 准备32位浮点数测试数据
    uint8_t float32_data_le[4] = {0xDB, 0x0F, 0x49, 0x40}; // 3.14159的小端表示
    DeserializeContext ctx_le(float32_data_le, 4, LITTLE_ENDIAN);
    float f32_val_le = 0.0f;
    auto res_f32_le = deserialize_float_generic<float>(ctx_le, f32_val_le);
    ASSERT_TRUE(res_f32_le.is_success());
    // 验证解析出的值约为 3.14159
    ASSERT_TRUE(std::abs(f32_val_le - expected_pi) < 0.0001f);

    // 准备64位浮点数测试数据
    uint8_t float64_data_le[8] = {0x18, 0x2D, 0x44, 0x54, 0xFB, 0x21, 0x09, 0x40}; // 3.141592653589793的小端表示
    DeserializeContext ctx_le64(float64_data_le, 8, LITTLE_ENDIAN);
    double f64_val_le = 0.0;
    auto res_f64_le = deserialize_float_generic<double>(ctx_le64, f64_val_le);
    ASSERT_TRUE(res_f64_le.is_success());
    // 验证解析出的值约为 3.141592653589793
    ASSERT_TRUE(std::abs(f64_val_le - expected_pi_double) < 0.000000000001);

    // 测试数据不足的情况
    uint8_t short_data[2] = {0x40, 0x49};
    DeserializeContext ctx_short(short_data, 2, BIG_ENDIAN);
    float f32_val_short = 0.0f;
    auto res_f32_short = deserialize_float_generic<float>(ctx_short, f32_val_short);
    ASSERT_FALSE(res_f32_short.is_success());
    ASSERT_EQ(res_f32_short.error_code, INSUFFICIENT_DATA);

    test_utils::test_pass("deserialize_float_generic");
    return true;
}

/**
 * @brief 测试 deserialize_bcd_generic 函数
 * 
 * 验证通用BCD反序列化函数模板能正确解析BCD编码的数值字符串:
 * - 能够正确解析正常的BCD数据
 * - 能够正确处理单字节BCD数据
 * - 能够识别并拒绝无效的BCD值（包含大于9的nibble）
 * - 在数据不足时能够正确报告错误
 */
bool test_deserialize_bcd_generic()
{
    test_utils::test_begin("deserialize_bcd_generic");

    // 准备BCD测试数据: 表示十进制数 123456
    // 每个字节包含两位十进制数，高四位是高位，低四位是低位
    uint8_t bcd_data[3] = {0x12, 0x34, 0x56};
    DeserializeContext ctx(bcd_data, 3, BIG_ENDIAN);
    std::string bcd_val;
    auto res_bcd = deserialize_bcd_generic(ctx, bcd_val, 3);
    ASSERT_TRUE(res_bcd.is_success());
    ASSERT_EQ(bcd_val, std::string("123456"));
    ASSERT_EQ(res_bcd.bytes_consumed, static_cast<size_t>(3));

    // 测试单字节BCD数据
    uint8_t bcd_data_single[1] = {0x98};
    DeserializeContext ctx_single(bcd_data_single, 1, BIG_ENDIAN);
    std::string bcd_val_single;
    auto res_bcd_single = deserialize_bcd_generic(ctx_single, bcd_val_single, 1);
    ASSERT_TRUE(res_bcd_single.is_success());
    ASSERT_EQ(bcd_val_single, std::string("98"));

    // 测试包含无效BCD值的情况 (包含大于9的 nibble)
    uint8_t invalid_bcd_data[1] = {0x9A}; // A > 9，无效
    DeserializeContext ctx_invalid(invalid_bcd_data, 1, BIG_ENDIAN);
    std::string bcd_val_invalid;
    auto res_bcd_invalid = deserialize_bcd_generic(ctx_invalid, bcd_val_invalid, 1);
    ASSERT_FALSE(res_bcd_invalid.is_success());
    ASSERT_EQ(res_bcd_invalid.error_code, INVALID_VALUE);

    // 测试数据不足的情况
    uint8_t short_data[1] = {0x12};
    DeserializeContext ctx_short(short_data, 1, BIG_ENDIAN);
    std::string bcd_val_short;
    auto res_bcd_short = deserialize_bcd_generic(ctx_short, bcd_val_short, 2);
    ASSERT_FALSE(res_bcd_short.is_success());
    ASSERT_EQ(res_bcd_short.error_code, INSUFFICIENT_DATA);

    test_utils::test_pass("deserialize_bcd_generic");
    return true;
}

/**
 * @brief 测试 deserialize_string_generic 函数在小端模式下的行为
 * 
 * 验证 deserialize_string_generic 函数在小端模式下能够正确解析字符串:
 * - 能够正确解析定长字符串
 * - 能够正确解析变长字符串（以'\0'结尾）
 * - 能够正确处理缺少终止符的情况
 * - 能够正确计算消耗的字节数
 */
bool test_deserialize_string_generic_little_endian()
{
    test_utils::test_begin("deserialize_string_generic_little_endian");

    // 测试定长字符串在小端模式下的解析
    const char *test_str = "Hello";
    uint8_t buf_fixed[10] = {0};
    std::memcpy(buf_fixed, test_str, 5);
    // 填充剩余部分为0
    for (int i = 5; i < 10; i++)
    {
        buf_fixed[i] = 0;
    }

    DeserializeContext dctx_fixed(buf_fixed, 10, LITTLE_ENDIAN);
    std::string out_fixed;
    auto res_fixed = deserialize_string_generic(dctx_fixed, out_fixed, 10, "");
    ASSERT_TRUE(res_fixed.is_success());
    ASSERT_EQ(out_fixed, std::string("Hello"));
    ASSERT_EQ(res_fixed.bytes_consumed, static_cast<size_t>(10));

    // 测试定长字符串在小端模式下缺少终止符的情况
    uint8_t buf_no_term[5] = {'H', 'e', 'l', 'l', 'o'}; // 没有终止符
    DeserializeContext dctx_no_term(buf_no_term, 5, LITTLE_ENDIAN);
    std::string out_no_term;
    auto res_no_term = deserialize_string_generic(dctx_no_term, out_no_term, 0, "");
    ASSERT_FALSE(res_no_term.is_success());
    ASSERT_EQ(res_no_term.error_code, INVALID_FORMAT);

    // 测试变长字符串在小端模式下的解析
    const char *var_str = "World";
    uint8_t buf_var[10] = {0};
    std::memcpy(buf_var, var_str, 6); // 包括终止符
    DeserializeContext dctx_var(buf_var, 10, LITTLE_ENDIAN);
    std::string out_var;
    auto res_var = deserialize_string_generic(dctx_var, out_var, 0, "");
    ASSERT_TRUE(res_var.is_success());
    ASSERT_EQ(out_var, std::string("World"));
    ASSERT_EQ(res_var.bytes_consumed, static_cast<size_t>(6));

     // 测试定长字符串数据不足的情况
    uint8_t short_buf[3] = {'H', 'i', '\0'};
    DeserializeContext dctx_short(short_buf, 3, LITTLE_ENDIAN);
    std::string out_short;
    auto res_short = deserialize_string_generic(dctx_short, out_short, 5, ""); // 请求5字节，但只有3字节数据
    ASSERT_FALSE(res_short.is_success());
    ASSERT_EQ(res_short.error_code, INSUFFICIENT_DATA);

    test_utils::test_pass("deserialize_string_generic_little_endian");
    return true;
}

/**
 * @brief 测试 deserialize_string_generic 函数在大端模式下的行为
 * 
 * 验证 deserialize_string_generic 函数在大端模式下能够正确解析字符串:
 * - 能够正确解析定长字符串
 * - 能够正确解析变长字符串（以'\0'结尾）
 * - 能够正确处理缺少终止符的情况
 * - 能够正确计算消耗的字节数
 */
bool test_deserialize_string_generic_big_endian()
{
    test_utils::test_begin("deserialize_string_generic_big_endian");

    // 测试定长字符串在大端模式下的解析
    const char *test_str = "Hello";
    uint8_t buf_fixed[10] = {0};
    std::memcpy(buf_fixed, test_str, 5);
    // 填充剩余部分为0
    for (int i = 5; i < 10; i++)
    {
        buf_fixed[i] = 0;
    }
    DeserializeContext dctx_fixed(buf_fixed, 10, BIG_ENDIAN);
    std::string out_fixed;
    auto res_fixed = deserialize_string_generic(dctx_fixed, out_fixed, 10, "");
    ASSERT_TRUE(res_fixed.is_success());
    ASSERT_EQ(out_fixed, std::string("Hello"));
    ASSERT_EQ(res_fixed.bytes_consumed, static_cast<size_t>(10));

    // 测试定长字符串在大端模式下缺少终止符的情况
    uint8_t buf_no_term[5] = {'H', 'e', 'l', 'l', 'o'}; // 没有终止符
    DeserializeContext dctx_no_term(buf_no_term, 5, BIG_ENDIAN);
    std::string out_no_term;
    auto res_no_term = deserialize_string_generic(dctx_no_term, out_no_term, 0, "");
    ASSERT_FALSE(res_no_term.is_success());
    ASSERT_EQ(res_no_term.error_code, INVALID_FORMAT);

    // 测试变长字符串在大端模式下的解析
    const char *var_str = "World";
    uint8_t buf_var[10] = {0};
    std::memcpy(buf_var, var_str, 6); // 包括终止符
    DeserializeContext dctx_var(buf_var, 10, BIG_ENDIAN);
    std::string out_var;
    auto res_var = deserialize_string_generic(dctx_var, out_var, 0, "");
    ASSERT_TRUE(res_var.is_success());
    ASSERT_EQ(out_var, std::string("World"));
    ASSERT_EQ(res_var.bytes_consumed, static_cast<size_t>(6));

     // 测试定长字符串数据不足的情况
    uint8_t short_buf[3] = {'H', 'i', '\0'};
    DeserializeContext dctx_short(short_buf, 3, BIG_ENDIAN);
    std::string out_short;
    auto res_short = deserialize_string_generic(dctx_short, out_short, 5, ""); // 请求5字节，但只有3字节数据
    ASSERT_FALSE(res_short.is_success());
    ASSERT_EQ(res_short.error_code, INSUFFICIENT_DATA);

    test_utils::test_pass("deserialize_string_generic_big_endian");
    return true;
}

/**
 * @brief 测试 skip_padding_generic 函数
 * 
 * 验证 skip_padding_generic 函数能正确跳过指定字节数的填充:
 * - 能够正确跳过指定数量的字节
 * - 能够正确更新上下文的偏移量
 * - 在数据不足时能够正确报告错误
 * - 能够正确返回消耗的字节数
 */
bool test_skip_padding_generic()
{
    test_utils::test_begin("skip_padding_generic");

    // 准备测试数据
    uint8_t test_data[10] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A};
    DeserializeContext ctx(test_data, 10, BIG_ENDIAN);
    
    // 初始偏移量为0
    ASSERT_EQ(ctx.offset, static_cast<size_t>(0));
    
    // 跳过3字节填充
    auto res = skip_padding_generic(ctx, 3);
    ASSERT_TRUE(res.is_success());
    ASSERT_EQ(res.bytes_consumed, static_cast<size_t>(3));
    ASSERT_EQ(ctx.offset, static_cast<size_t>(3));
    
    // 再跳过2字节填充
    res = skip_padding_generic(ctx, 2);
    ASSERT_TRUE(res.is_success());
    ASSERT_EQ(res.bytes_consumed, static_cast<size_t>(2));
    ASSERT_EQ(ctx.offset, static_cast<size_t>(5));
    
    // 测试数据不足的情况
    DeserializeContext ctx_short(test_data, 5, BIG_ENDIAN);
    ctx_short.offset = 4; // 只剩1字节可用
    res = skip_padding_generic(ctx_short, 3); // 尝试跳过3字节
    ASSERT_FALSE(res.is_success());
    ASSERT_EQ(res.error_code, INSUFFICIENT_DATA);
    
    test_utils::test_pass("skip_padding_generic");
    return true;
}

/**
 * @brief 测试 skip_bits_generic 函数
 * 
 * 验证 skip_bits_generic 函数能正确跳过指定比特数的填充:
 * - 能够正确跳过指定数量的位
 * - 能够正确处理位偏移的进位（跨字节边界）
 * - 在数据不足时能够正确报告错误
 * - 能够正确更新上下文的位偏移和字节偏移
 */
bool test_skip_bits_generic()
{
    test_utils::test_begin("skip_bits_generic");

    // 准备测试数据
    uint8_t test_data[4] = {0x00, 0x00, 0x00, 0x00};
    DeserializeContext ctx(test_data, 4, BIG_ENDIAN);
    
    // 初始状态
    ASSERT_EQ(ctx.offset, static_cast<size_t>(0));
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(0));
    
    // 跳过3位
    auto res = skip_bits_generic(ctx, 3);
    ASSERT_TRUE(res.is_success());
    ASSERT_EQ(ctx.offset, static_cast<size_t>(0));
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(3));
    
    // 再跳过7位（总共10位，即1字节+2位）
    res = skip_bits_generic(ctx, 7);
    ASSERT_TRUE(res.is_success());
    ASSERT_EQ(ctx.offset, static_cast<size_t>(1));
    ASSERT_EQ(ctx.bit_offset, static_cast<uint8_t>(2));
    
    // 测试数据不足的情况（剩余不足16位）
    DeserializeContext ctx_short(test_data, 2, BIG_ENDIAN);
    ctx_short.offset = 1;
    ctx_short.bit_offset = 5; // 剩余只有(2-1)*8 - 5 = 3位
    res = skip_bits_generic(ctx_short, 5); // 尝试跳过5位
    ASSERT_FALSE(res.is_success());
    ASSERT_EQ(res.error_code, INSUFFICIENT_DATA);
    
    test_utils::test_pass("skip_bits_generic");
    return true;
}

/**
 * @brief 测试 validate_range_single 函数
 * 
 * 验证 validate_range_single 函数能正确验证值是否在单个范围内:
 * - 能够正确识别值在范围内的状况
 * - 能够正确识别值等于边界值的状况
 * - 能够正确识别值在范围外的状况
 * - 支持有符号整数和浮点数的范围验证
 */
bool test_validate_range_single()
{
    test_utils::test_begin("validate_range_single");

    // 测试整数范围验证 - 值在范围内
    bool result = validate_range_single<int>(5, 1, 10);
    ASSERT_TRUE(result);
    
    // 测试整数范围验证 - 值等于最小值
    result = validate_range_single<int>(1, 1, 10);
    ASSERT_TRUE(result);
    
    // 测试整数范围验证 - 值等于最大值
    result = validate_range_single<int>(10, 1, 10);
    ASSERT_TRUE(result);
    
    // 测试整数范围验证 - 值小于最小值
    result = validate_range_single<int>(0, 1, 10);
    ASSERT_FALSE(result);
    
    // 测试整数范围验证 - 值大于最大值
    result = validate_range_single<int>(11, 1, 10);
    ASSERT_FALSE(result);
    
    // 测试浮点数范围验证
    result = validate_range_single<double>(3.14, 3.0, 4.0);
    ASSERT_TRUE(result);
    
    result = validate_range_single<double>(2.9, 3.0, 4.0);
    ASSERT_FALSE(result);
    
    test_utils::test_pass("validate_range_single");
    return true;
}

/**
 * @brief 测试 validate_multi_range 函数
 * 
 * 验证 validate_multi_range 函数能正确验证值是否在多个范围内:
 * - 能够正确识别值在任一范围内的状况
 * - 能够正确识别值等于边界值的状况
 * - 能够正确识别值在所有范围外的状况
 * - 能够正确处理空范围集合
 */
bool test_validate_multi_range()
{
    test_utils::test_begin("validate_multi_range");

    // 准备测试范围: [1,5] 和 [10,15]
    std::vector<std::pair<int, int>> ranges = {{1, 5}, {10, 15}};
    
    // 测试值在第一个范围内
    bool result = validate_multi_range<int>(3, ranges);
    ASSERT_TRUE(result);
    
    // 测试值在第二个范围内
    result = validate_multi_range<int>(12, ranges);
    ASSERT_TRUE(result);
    
    // 测试值等于第一个范围的最大值
    result = validate_multi_range<int>(5, ranges);
    ASSERT_TRUE(result);
    
    // 测试值等于第二个范围的最小值
    result = validate_multi_range<int>(10, ranges);
    ASSERT_TRUE(result);
    
    // 测试值小于所有范围
    result = validate_multi_range<int>(0, ranges);
    ASSERT_FALSE(result);
    
    // 测试值在两个范围之间
    result = validate_multi_range<int>(7, ranges);
    ASSERT_FALSE(result);
    
    // 测试值大于所有范围
    result = validate_multi_range<int>(20, ranges);
    ASSERT_FALSE(result);
    
    // 测试空范围情况
    std::vector<std::pair<int, int>> empty_ranges = {};
    result = validate_multi_range<int>(5, empty_ranges);
    ASSERT_FALSE(result);
    
    test_utils::test_pass("validate_multi_range");
    return true;
}

// ----- 通用序列化函数模板 相关测试 -----

/**
 * @brief 测试 serialize_unsigned_int_generic 函数模板
 * 
 * 验证通用无符号整数序列化函数模板能正确写入指定字节序的整数值:
 * - 大端模式下能够正确写入各种无符号整数类型
 * - 小端模式下能够正确写入各种无符号整数类型
 * - 能够正确处理8位、16位、32位、64位无符号整数
 * - 在缓冲区空间不足时能够正确报告错误
 * - 能够正确返回写入的字节数
 */
bool test_serialize_unsigned_int_generic()
{
    test_utils::test_begin("serialize_unsigned_int_generic");

    // 测试大端模式下写入各种无符号整数类型
    uint8_t big_endian_buf[16] = {0};
    SerializeContext ctx_be(big_endian_buf, 16, BIG_ENDIAN);

    // 测试8位无符号整数
    auto res_u8 = serialize_unsigned_int_generic<uint8_t>(ctx_be, static_cast<uint8_t>(0x12));
    ASSERT_TRUE(res_u8.is_success());
    ASSERT_EQ(res_u8.bytes_written, static_cast<size_t>(1));
    ASSERT_EQ(big_endian_buf[0], static_cast<uint8_t>(0x12));

    // 测试16位无符号整数
    auto res_u16 = serialize_unsigned_int_generic<uint16_t>(ctx_be, static_cast<uint16_t>(0x3456));
    ASSERT_TRUE(res_u16.is_success());
    ASSERT_EQ(res_u16.bytes_written, static_cast<size_t>(2));
    ASSERT_EQ(big_endian_buf[1], static_cast<uint8_t>(0x34));
    ASSERT_EQ(big_endian_buf[2], static_cast<uint8_t>(0x56));

    // 测试32位无符号整数
    auto res_u32 = serialize_unsigned_int_generic<uint32_t>(ctx_be, static_cast<uint32_t>(0x789ABCDE));
    ASSERT_TRUE(res_u32.is_success());
    ASSERT_EQ(res_u32.bytes_written, static_cast<size_t>(4));
    ASSERT_EQ(big_endian_buf[3], static_cast<uint8_t>(0x78));
    ASSERT_EQ(big_endian_buf[4], static_cast<uint8_t>(0x9A));
    ASSERT_EQ(big_endian_buf[5], static_cast<uint8_t>(0xBC));
    ASSERT_EQ(big_endian_buf[6], static_cast<uint8_t>(0xDE));

    // 测试64位无符号整数
    auto res_u64 = serialize_unsigned_int_generic<uint64_t>(ctx_be, static_cast<uint64_t>(0x123456789ABCDEF0ULL));
    ASSERT_TRUE(res_u64.is_success());
    ASSERT_EQ(res_u64.bytes_written, static_cast<size_t>(8));
    ASSERT_EQ(big_endian_buf[7], static_cast<uint8_t>(0x12));
    ASSERT_EQ(big_endian_buf[8], static_cast<uint8_t>(0x34));
    ASSERT_EQ(big_endian_buf[9], static_cast<uint8_t>(0x56));
    ASSERT_EQ(big_endian_buf[10], static_cast<uint8_t>(0x78));
    ASSERT_EQ(big_endian_buf[11], static_cast<uint8_t>(0x9A));
    ASSERT_EQ(big_endian_buf[12], static_cast<uint8_t>(0xBC));
    ASSERT_EQ(big_endian_buf[13], static_cast<uint8_t>(0xDE));
    ASSERT_EQ(big_endian_buf[14], static_cast<uint8_t>(0xF0));

    // 重置缓冲区测试小端模式
    std::memset(big_endian_buf, 0, sizeof(big_endian_buf));
    SerializeContext ctx_le(big_endian_buf, 16, LITTLE_ENDIAN);

    // 测试8位无符号整数（小端）
    auto res_u8_le = serialize_unsigned_int_generic<uint8_t>(ctx_le, static_cast<uint8_t>(0x12));
    ASSERT_TRUE(res_u8_le.is_success());
    ASSERT_EQ(res_u8_le.bytes_written, static_cast<size_t>(1));
    ASSERT_EQ(big_endian_buf[0], static_cast<uint8_t>(0x12));

    // 测试16位无符号整数（小端）
    auto res_u16_le = serialize_unsigned_int_generic<uint16_t>(ctx_le, static_cast<uint16_t>(0x3456));
    ASSERT_TRUE(res_u16_le.is_success());
    ASSERT_EQ(res_u16_le.bytes_written, static_cast<size_t>(2));
    ASSERT_EQ(big_endian_buf[1], static_cast<uint8_t>(0x56)); // 小端序，低位在前
    ASSERT_EQ(big_endian_buf[2], static_cast<uint8_t>(0x34)); // 小端序，高位在后

    // 测试32位无符号整数（小端）
    auto res_u32_le = serialize_unsigned_int_generic<uint32_t>(ctx_le, static_cast<uint32_t>(0x789ABCDE));
    ASSERT_TRUE(res_u32_le.is_success());
    ASSERT_EQ(res_u32_le.bytes_written, static_cast<size_t>(4));
    ASSERT_EQ(big_endian_buf[3], static_cast<uint8_t>(0xDE));
    ASSERT_EQ(big_endian_buf[4], static_cast<uint8_t>(0xBC));
    ASSERT_EQ(big_endian_buf[5], static_cast<uint8_t>(0x9A));
    ASSERT_EQ(big_endian_buf[6], static_cast<uint8_t>(0x78));

    // 测试64位无符号整数（小端）
    auto res_u64_le = serialize_unsigned_int_generic<uint64_t>(ctx_le, static_cast<uint64_t>(0x123456789ABCDEF0ULL));
    ASSERT_TRUE(res_u64_le.is_success());
    ASSERT_EQ(res_u64_le.bytes_written, static_cast<size_t>(8));
    ASSERT_EQ(big_endian_buf[7], static_cast<uint8_t>(0xF0)); // 小端序，低位在前
    ASSERT_EQ(big_endian_buf[8], static_cast<uint8_t>(0xDE));
    ASSERT_EQ(big_endian_buf[9], static_cast<uint8_t>(0xBC));
    ASSERT_EQ(big_endian_buf[10], static_cast<uint8_t>(0x9A));
    ASSERT_EQ(big_endian_buf[11], static_cast<uint8_t>(0x78));
    ASSERT_EQ(big_endian_buf[12], static_cast<uint8_t>(0x56));
    ASSERT_EQ(big_endian_buf[13], static_cast<uint8_t>(0x34));
    ASSERT_EQ(big_endian_buf[14], static_cast<uint8_t>(0x12)); // 小端序，高位在后

    // 测试缓冲区空间不足的情况
    uint8_t small_buf[2] = {0};
    SerializeContext ctx_small(small_buf, 2, BIG_ENDIAN);
    auto res_u32_small = serialize_unsigned_int_generic<uint32_t>(ctx_small, static_cast<uint32_t>(0x12345678));
    ASSERT_FALSE(res_u32_small.is_success());
    ASSERT_EQ(res_u32_small.error_code, BUFFER_OVERFLOW);

    test_utils::test_pass("serialize_unsigned_int_generic");
    return true;
}

/**
 * @brief 测试 serialize_signed_int_generic 函数模板
 * 
 * 验证通用有符号整数序列化函数模板能正确写入指定字节序的整数值:
 * - 大端模式下能够正确写入各种有符号整数类型
 * - 小端模式下能够正确写入各种有符号整数类型
 * - 能够正确处理负数（补码表示）
 * - 能够正确处理8位、16位、32位有符号整数
 * - 在缓冲区空间不足时能够正确报告错误
 * - 能够正确返回写入的字节数
 */
bool test_serialize_signed_int_generic()
{
    test_utils::test_begin("serialize_signed_int_generic");

    // 测试大端模式下写入各种有符号整数类型
    uint8_t big_endian_buf[8] = {0};
    SerializeContext ctx_be(big_endian_buf, 8, BIG_ENDIAN);

    // 测试8位有符号整数
    auto res_s8 = serialize_signed_int_generic<int8_t>(ctx_be, static_cast<int8_t>(-1));
    ASSERT_TRUE(res_s8.is_success());
    ASSERT_EQ(res_s8.bytes_written, static_cast<size_t>(1));
    ASSERT_EQ(big_endian_buf[0], static_cast<uint8_t>(0xFF)); // -1 的补码表示

    // 测试16位有符号整数
    auto res_s16 = serialize_signed_int_generic<int16_t>(ctx_be, static_cast<int16_t>(-259));
    ASSERT_TRUE(res_s16.is_success());
    ASSERT_EQ(res_s16.bytes_written, static_cast<size_t>(2));
    ASSERT_EQ(big_endian_buf[1], static_cast<uint8_t>(0xFE)); // -259 的高位字节
    ASSERT_EQ(big_endian_buf[2], static_cast<uint8_t>(0xFD)); // -259 的低位字节

    // 测试32位有符号整数
    auto res_s32 = serialize_signed_int_generic<int32_t>(ctx_be, static_cast<int32_t>(0xFCFBFAF9));
    ASSERT_TRUE(res_s32.is_success());
    ASSERT_EQ(res_s32.bytes_written, static_cast<size_t>(4));
    ASSERT_EQ(big_endian_buf[3], static_cast<uint8_t>(0xFC));
    ASSERT_EQ(big_endian_buf[4], static_cast<uint8_t>(0xFB));
    ASSERT_EQ(big_endian_buf[5], static_cast<uint8_t>(0xFA));
    ASSERT_EQ(big_endian_buf[6], static_cast<uint8_t>(0xF9));

    // 重置缓冲区测试小端模式
    std::memset(big_endian_buf, 0, sizeof(big_endian_buf));
    SerializeContext ctx_le(big_endian_buf, 8, LITTLE_ENDIAN);

    // 测试8位有符号整数（小端）
    auto res_s8_le = serialize_signed_int_generic<int8_t>(ctx_le, static_cast<int8_t>(-2));
    ASSERT_TRUE(res_s8_le.is_success());
    ASSERT_EQ(res_s8_le.bytes_written, static_cast<size_t>(1));
    ASSERT_EQ(big_endian_buf[0], static_cast<uint8_t>(0xFE)); // -2 的补码表示

    // 测试16位有符号整数（小端）
    auto res_s16_le = serialize_signed_int_generic<int16_t>(ctx_le, static_cast<int16_t>(-771));
    ASSERT_TRUE(res_s16_le.is_success());
    ASSERT_EQ(res_s16_le.bytes_written, static_cast<size_t>(2));
    ASSERT_EQ(big_endian_buf[1], static_cast<uint8_t>(0xFD)); // 小端序，低位在前
    ASSERT_EQ(big_endian_buf[2], static_cast<uint8_t>(0xFC)); // 小端序，高位在后

    // 测试正数情况
    std::memset(big_endian_buf, 0, sizeof(big_endian_buf));
    SerializeContext ctx_pos(big_endian_buf, 8, BIG_ENDIAN);
    auto res_pos = serialize_signed_int_generic<int32_t>(ctx_pos, static_cast<int32_t>(0x00010203));
    ASSERT_TRUE(res_pos.is_success());
    ASSERT_EQ(res_pos.bytes_written, static_cast<size_t>(4));
    ASSERT_EQ(big_endian_buf[0], static_cast<uint8_t>(0x00));
    ASSERT_EQ(big_endian_buf[1], static_cast<uint8_t>(0x01));
    ASSERT_EQ(big_endian_buf[2], static_cast<uint8_t>(0x02));
    ASSERT_EQ(big_endian_buf[3], static_cast<uint8_t>(0x03));

    // 测试缓冲区空间不足的情况
    uint8_t small_buf[2] = {0};
    SerializeContext ctx_small(small_buf, 2, BIG_ENDIAN);
    auto res_s32_small = serialize_signed_int_generic<int32_t>(ctx_small, static_cast<int32_t>(0x12345678));
    ASSERT_FALSE(res_s32_small.is_success());
    ASSERT_EQ(res_s32_small.error_code, BUFFER_OVERFLOW);

    test_utils::test_pass("serialize_signed_int_generic");
    return true;
}

/**
 * @brief 测试 serialize_float_generic 函数模板
 * 
 * 验证通用浮点数序列化函数模板能正确写入指定字节序的浮点数:
 * - 大端模式下能够正确写入各种浮点数类型
 * - 小端模式下能够正确写入各种浮点数类型
 * - 能够正确处理32位和64位浮点数
 * - 在缓冲区空间不足时能够正确报告错误
 * - 能够正确返回写入的字节数
 */
bool test_serialize_float_generic()
{
    test_utils::test_begin("serialize_float_generic");

    // 测试大端模式下写入各种浮点数类型
    uint8_t big_endian_buf[8] = {0};
    SerializeContext ctx_be(big_endian_buf, 8, BIG_ENDIAN);

    // 测试32位浮点数
    float pi = 3.14159f;
    auto res_f32 = serialize_float_generic<float>(ctx_be, pi);
    ASSERT_TRUE(res_f32.is_success());
    ASSERT_EQ(res_f32.bytes_written, static_cast<size_t>(4));

    // 通过反序列化验证整体值，而不是直接比较字节
    {
        DeserializeContext dctx(big_endian_buf, 4, BIG_ENDIAN);
        float deserialized_pi;
        auto deser_res = deserialize_float_generic<float>(dctx, deserialized_pi);
        ASSERT_TRUE(deser_res.is_success());
        // 使用适当的容差比较浮点数
        ASSERT_TRUE(std::abs(deserialized_pi - pi) < 1e-5f);
    }

    // 测试64位双精度浮点数
    std::memset(big_endian_buf, 0, sizeof(big_endian_buf));
    ctx_be.offset = 0; // 重置偏移量
    double pi_double = 3.141592653589793;
    auto res_f64 = serialize_float_generic<double>(ctx_be, pi_double);
    ASSERT_TRUE(res_f64.is_success());
    ASSERT_EQ(res_f64.bytes_written, static_cast<size_t>(8));
    
    // 通过反序列化验证双精度值
    {
        DeserializeContext dctx(big_endian_buf, 8, BIG_ENDIAN);
        double deserialized_pi_double;
        auto deser_res = deserialize_float_generic<double>(dctx, deserialized_pi_double);
        ASSERT_TRUE(deser_res.is_success());
        // 使用适当的容差比较双精度浮点数
        ASSERT_TRUE(std::abs(deserialized_pi_double - pi_double) < 1e-12);
    }

    // 重置缓冲区测试小端模式
    std::memset(big_endian_buf, 0, sizeof(big_endian_buf));
    SerializeContext ctx_le(big_endian_buf, 8, LITTLE_ENDIAN);

    // 测试32位浮点数（小端）
    auto res_f32_le = serialize_float_generic<float>(ctx_le, pi);
    ASSERT_TRUE(res_f32_le.is_success());
    ASSERT_EQ(res_f32_le.bytes_written, static_cast<size_t>(4));
    
    // 通过反序列化验证小端序写入的值
    {
        DeserializeContext dctx(big_endian_buf, 4, LITTLE_ENDIAN);
        float deserialized_pi;
        auto deser_res = deserialize_float_generic<float>(dctx, deserialized_pi);
        ASSERT_TRUE(deser_res.is_success());
        ASSERT_TRUE(std::abs(deserialized_pi - pi) < 1e-5f);
    }

    // 测试64位双精度浮点数（小端）
    std::memset(big_endian_buf, 0, sizeof(big_endian_buf));
    ctx_le.offset = 0; // 重置偏移量
    auto res_f64_le = serialize_float_generic<double>(ctx_le, pi_double);
    ASSERT_TRUE(res_f64_le.is_success());
    ASSERT_EQ(res_f64_le.bytes_written, static_cast<size_t>(8));
    
    // 通过反序列化验证小端序写入的双精度值
    {
        DeserializeContext dctx(big_endian_buf, 8, LITTLE_ENDIAN);
        double deserialized_pi_double;
        auto deser_res = deserialize_float_generic<double>(dctx, deserialized_pi_double);
        ASSERT_TRUE(deser_res.is_success());
        ASSERT_TRUE(std::abs(deserialized_pi_double - pi_double) < 1e-12);
    }

    // 测试缓冲区空间不足的情况
    uint8_t small_buf[3] = {0};
    SerializeContext ctx_small(small_buf, 3, BIG_ENDIAN);
    auto res_f32_small = serialize_float_generic<float>(ctx_small, pi);
    ASSERT_FALSE(res_f32_small.is_success());
    ASSERT_EQ(res_f32_small.error_code, BUFFER_OVERFLOW);

    test_utils::test_pass("serialize_float_generic");
    return true;
}

/**
 * @brief 测试 serialize_bcd_generic 函数模板
 * 
 * 验证通用BCD编码序列化函数模板能正确写入指定字节序的BCD编码:
 * - 大端模式下能够正确写入指定长度的BCD编码
 * - 小端模式下能够正确写入指定长度的BCD编码
 * - 在缓冲区空间不足时能够正确报告错误
 * - 能够正确返回写入的字节数
 */
bool test_serialize_bcd_generic()
{
    test_utils::test_begin("serialize_bcd_generic");

    // 测试正常BCD编码
    uint8_t bcd_buf[4] = {0};
    SerializeContext ctx(bcd_buf, 4, BIG_ENDIAN);
    std::string bcd_str = "123456";
    auto res_bcd = serialize_bcd_generic(ctx, bcd_str, 3);
    ASSERT_TRUE(res_bcd.is_success());
    ASSERT_EQ(res_bcd.bytes_written, static_cast<size_t>(3));
    ASSERT_EQ(bcd_buf[0], static_cast<uint8_t>(0x12));
    ASSERT_EQ(bcd_buf[1], static_cast<uint8_t>(0x34));
    ASSERT_EQ(bcd_buf[2], static_cast<uint8_t>(0x56));

    // 测试较短的字符串（需要前导零填充）
    std::memset(bcd_buf, 0, sizeof(bcd_buf));
    ctx.offset = 0; // 重置偏移量
    std::string short_bcd_str = "789";
    auto res_short_bcd = serialize_bcd_generic(ctx, short_bcd_str, 3);
    ASSERT_TRUE(res_short_bcd.is_success());
    ASSERT_EQ(res_short_bcd.bytes_written, static_cast<size_t>(3));
    ASSERT_EQ(bcd_buf[0], static_cast<uint8_t>(0x00)); // 前导零填充后应该是0x00
    ASSERT_EQ(bcd_buf[1], static_cast<uint8_t>(0x07)); // 和0x07
    ASSERT_EQ(bcd_buf[2], static_cast<uint8_t>(0x89)); // 最后一字节为0x00

    // 测试包含无效字符的情况
    ctx.offset = 0; // 重置偏移量
    std::string invalid_bcd_str = "12A4"; // 包含字母A
    auto res_invalid_bcd = serialize_bcd_generic(ctx, invalid_bcd_str, 2);
    ASSERT_FALSE(res_invalid_bcd.is_success());
    ASSERT_EQ(res_invalid_bcd.error_code, INVALID_VALUE);

    // 测试字符串太长的情况
    std::string long_bcd_str = "123456789012345"; // 超过3字节能表示的6位数
    auto res_long_bcd = serialize_bcd_generic(ctx, long_bcd_str, 3);
    ASSERT_FALSE(res_long_bcd.is_success());
    ASSERT_EQ(res_long_bcd.error_code, INVALID_VALUE);

    // 测试缓冲区空间不足的情况
    uint8_t small_buf[1] = {0};
    SerializeContext ctx_small(small_buf, 1, BIG_ENDIAN);
    auto res_bcd_small = serialize_bcd_generic(ctx_small, std::string("12"), 2);
    ASSERT_FALSE(res_bcd_small.is_success());
    ASSERT_EQ(res_bcd_small.error_code, BUFFER_OVERFLOW);

    test_utils::test_pass("serialize_bcd_generic");
    return true;
}

/**
 * @brief 测试 serialize_string_generic 函数模板
 * 
 * 验证通用字符串序列化函数模板能正确写入指定字节序的字符串:
 * - 大端模式下能够正确写入指定长度的字符串
 * - 小端模式下能够正确写入指定长度的字符串
 * - 在缓冲区空间不足时能够正确报告错误
 * - 能够正确返回写入的字节数
 */
bool test_serialize_string_generic()
{
    test_utils::test_begin("serialize_string_generic");

    // 测试变长字符串序列化
    uint8_t buf_var[10] = {0};
    SerializeContext ctx_var(buf_var, 10, BIG_ENDIAN);
    std::string var_str = "Hello";
    auto res_var = serialize_string_generic(ctx_var, var_str, 0, "");
    ASSERT_TRUE(res_var.is_success());
    ASSERT_EQ(res_var.bytes_written, static_cast<size_t>(6)); // 5个字符 + 终止符'\0'
    ASSERT_EQ(buf_var[0], static_cast<uint8_t>('H'));
    ASSERT_EQ(buf_var[1], static_cast<uint8_t>('e'));
    ASSERT_EQ(buf_var[2], static_cast<uint8_t>('l'));
    ASSERT_EQ(buf_var[3], static_cast<uint8_t>('l'));
    ASSERT_EQ(buf_var[4], static_cast<uint8_t>('o'));
    ASSERT_EQ(buf_var[5], static_cast<uint8_t>(0));

    // 测试定长字符串序列化（内容较短，需要填充）
    uint8_t buf_fixed[10] = {0};
    SerializeContext ctx_fixed(buf_fixed, 10, BIG_ENDIAN);
    std::string fixed_str = "Hi";
    auto res_fixed = serialize_string_generic(ctx_fixed, fixed_str, 5, "");
    ASSERT_TRUE(res_fixed.is_success());
    ASSERT_EQ(res_fixed.bytes_written, static_cast<size_t>(5));
    ASSERT_EQ(buf_fixed[0], static_cast<uint8_t>('H'));
    ASSERT_EQ(buf_fixed[1], static_cast<uint8_t>('i'));
    ASSERT_EQ(buf_fixed[2], static_cast<uint8_t>(0)); // 填充
    ASSERT_EQ(buf_fixed[3], static_cast<uint8_t>(0)); // 填充
    ASSERT_EQ(buf_fixed[4], static_cast<uint8_t>(0)); // 填充

    // 测试定长字符串序列化（内容较长，需要截断）
    uint8_t buf_trunc[5] = {0};
    SerializeContext ctx_trunc(buf_trunc, 5, BIG_ENDIAN);
    std::string trunc_str = "TooLongString";
    auto res_trunc = serialize_string_generic(ctx_trunc, trunc_str, 5, "");
    ASSERT_TRUE(res_trunc.is_success());
    ASSERT_EQ(res_trunc.bytes_written, static_cast<size_t>(5));
    ASSERT_EQ(buf_trunc[0], static_cast<uint8_t>('T'));
    ASSERT_EQ(buf_trunc[1], static_cast<uint8_t>('o'));
    ASSERT_EQ(buf_trunc[2], static_cast<uint8_t>('o'));
    ASSERT_EQ(buf_trunc[3], static_cast<uint8_t>('L'));
    ASSERT_EQ(buf_trunc[4], static_cast<uint8_t>('o')); // 截断，没有终止符

    // 测试缓冲区空间不足的情况（变长字符串）
    uint8_t buf_small_var[3] = {0};
    SerializeContext ctx_small_var(buf_small_var, 3, BIG_ENDIAN);
    std::string small_var_str = "Test";
    auto res_small_var = serialize_string_generic(ctx_small_var, small_var_str, 0, "");
    ASSERT_FALSE(res_small_var.is_success());
    ASSERT_EQ(res_small_var.error_code, BUFFER_OVERFLOW);

    // 测试缓冲区空间不足的情况（定长字符串）
    uint8_t buf_small_fixed[3] = {0};
    SerializeContext ctx_small_fixed(buf_small_fixed, 3, BIG_ENDIAN);
    std::string small_fixed_str = "Test";
    auto res_small_fixed = serialize_string_generic(ctx_small_fixed, small_fixed_str, 5, "");
    ASSERT_FALSE(res_small_fixed.is_success());
    ASSERT_EQ(res_small_fixed.error_code, BUFFER_OVERFLOW);

    test_utils::test_pass("serialize_string_generic");
    return true;
}

/**
 * @brief 测试 write_padding_generic 函数模板
 * 
 * 验证通用填充序列化函数模板能正确写入指定字节数的填充值:
 * - 能够正确写入默认填充值0x00
 * - 能够正确写入自定义填充值
 * - 在缓冲区空间不足时能够正确报告错误
 * - 能够正确返回写入的字节数
 */
bool test_write_padding_generic()
{
    test_utils::test_begin("write_padding_generic");

    // 测试正常填充（默认填充值0x00）
    uint8_t buf_pad[10] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    SerializeContext ctx_pad(buf_pad, 10, BIG_ENDIAN);
    auto res_pad = write_padding_generic(ctx_pad, 5);
    ASSERT_TRUE(res_pad.is_success());
    ASSERT_EQ(res_pad.bytes_written, static_cast<size_t>(5));
    ASSERT_EQ(buf_pad[0], static_cast<uint8_t>(0x00)); // 填充
    ASSERT_EQ(buf_pad[1], static_cast<uint8_t>(0x00)); // 填充
    ASSERT_EQ(buf_pad[2], static_cast<uint8_t>(0x00)); // 填充
    ASSERT_EQ(buf_pad[3], static_cast<uint8_t>(0x00)); // 填充
    ASSERT_EQ(buf_pad[4], static_cast<uint8_t>(0x00)); // 填充
    ASSERT_EQ(buf_pad[5], static_cast<uint8_t>(0xFF)); // 未修改

    // 测试自定义填充值
    uint8_t buf_custom[5] = {0};
    SerializeContext ctx_custom(buf_custom, 5, BIG_ENDIAN);
    auto res_custom = write_padding_generic(ctx_custom, 3, 0xAA);
    ASSERT_TRUE(res_custom.is_success());
    ASSERT_EQ(res_custom.bytes_written, static_cast<size_t>(3));
    ASSERT_EQ(buf_custom[0], static_cast<uint8_t>(0xAA)); // 填充
    ASSERT_EQ(buf_custom[1], static_cast<uint8_t>(0xAA)); // 填充
    ASSERT_EQ(buf_custom[2], static_cast<uint8_t>(0xAA)); // 填充
    ASSERT_EQ(buf_custom[3], static_cast<uint8_t>(0x00)); // 未修改

    // 测试缓冲区空间不足的情况
    uint8_t buf_small[3] = {0xFF, 0xFF, 0xFF};
    SerializeContext ctx_small(buf_small, 3, BIG_ENDIAN);
    ctx_small.offset = 2; // 只剩下1字节空间
    auto res_small = write_padding_generic(ctx_small, 3); // 尝试写入3字节
    ASSERT_FALSE(res_small.is_success());
    ASSERT_EQ(res_small.error_code, BUFFER_OVERFLOW);

    test_utils::test_pass("write_padding_generic");
    return true;
}

/**
 * @brief 测试 write_padding_bits_generic 函数模板
 * 
 * 验证通用位填充序列化函数模板能正确写入指定位数的填充值:
 * - 能够正确写入默认填充值0
 * - 能够正确写入自定义填充值
 * - 在缓冲区空间不足时能够正确报告错误
 * - 能够正确返回写入的位数
 */
bool test_write_padding_bits_generic()
{
    test_utils::test_begin("write_padding_bits_generic");

    // 测试正常位填充（默认填充值0）
    uint8_t buf_bits[2] = {0xFF, 0xFF};
    SerializeContext ctx_bits(buf_bits, 2, BIG_ENDIAN);
    ctx_bits.bit_offset = 3; // 从第3位开始
    auto res_bits = write_padding_bits_generic(ctx_bits, 5, 0); // 填充5个0
    ASSERT_TRUE(res_bits.is_success());
    // 原始: 11111111 11111111
    // 从第3位开始填充5个0: 11100000 11111111
    // 实际: 11100000 11111111
    ASSERT_EQ(buf_bits[0], static_cast<uint8_t>(0xE0)); // 11100000
    ASSERT_EQ(buf_bits[1], static_cast<uint8_t>(0xFF)); // 11111111

    // 测试填充1
    uint8_t buf_ones[2] = {0x00, 0x00};
    SerializeContext ctx_ones(buf_ones, 2, BIG_ENDIAN);
    ctx_ones.bit_offset = 1; // 从第1位开始
    auto res_ones = write_padding_bits_generic(ctx_ones, 4, 1); // 填充4个1
    ASSERT_TRUE(res_ones.is_success());
    // 原始: 00000000 00000000
    // 从第1位开始填充4个1: 01111000 000000000
    // 实际: 01111000 00000000
    ASSERT_EQ(buf_ones[0], static_cast<uint8_t>(0x78)); // 01111000

    // 测试跨字节边界填充
    uint8_t buf_cross[3] = {0x00, 0x00, 0x00};
    SerializeContext ctx_cross(buf_cross, 3, BIG_ENDIAN);
    ctx_cross.bit_offset = 6; // 从第6位开始（最后一个字节的倒数第二位）
    auto res_cross = write_padding_bits_generic(ctx_cross, 4, 1); // 填充4个1
    ASSERT_TRUE(res_cross.is_success());
    // 原始: 00000000 00000000 00000000
    // 从第6位开始填充4个1: 00000011 11000000 00000000
    // 实际: 00000011 11000000 00000000
    ASSERT_EQ(buf_cross[0], static_cast<uint8_t>(0x03)); // 00000011
    ASSERT_EQ(buf_cross[1], static_cast<uint8_t>(0xC0)); // 11000000

    // 测试缓冲区空间不足的情况
    uint8_t buf_small[2] = {0};
    SerializeContext ctx_small(buf_small, 2, BIG_ENDIAN);
    ctx_small.offset = 1;
    ctx_small.bit_offset = 5; // 只剩下(2-1)*8 - 5 = 3位空间
    auto res_small = write_padding_bits_generic(ctx_small, 5, 0); // 尝试填充5位
    ASSERT_FALSE(res_small.is_success());
    ASSERT_EQ(res_small.error_code, BUFFER_OVERFLOW);

    test_utils::test_pass("write_padding_bits_generic");
    return true;
}