// 单元测试：protocol_checksum
// 说明：该文件包含针对 protocol_parser::Checksum_* 类的简单断言式测试。

#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>

#include "../../protocol_parser_framework/protocol_checksum.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 Checksum_Sum 类的功能和边界情况
 * 
 * 该测试函数验证了以下几种情况：
 * - 基本功能测试：验证简单数据的累加和计算是否正确
 * - 初始值设置：测试 set_initial 方法是否能正确影响计算结果
 * - 边界条件测试：包括空数据、单字节极值等情况
 * - 溢出行为测试：验证无符号整型的模 2^32 环绕行为
 */
bool test_Checksum_Sum()
{
    test_utils::test_begin("Checksum_Sum");

    // 基本测试：简单数据校验和
    {
        Checksum_Sum cs;
        // 不设置初始值，默认 0
        const uint8_t data1[] = {1, 2, 3, 4};
        uint32_t r1 = cs.calculate(data1, sizeof(data1));
        ASSERT_EQ(r1, 10);

        // 设置初始值为 5
        cs.set_initial(5);
        uint32_t r2 = cs.calculate(data1, sizeof(data1));
        ASSERT_EQ(r2, 15);
    }

    // 边界测试：空数据（长度为0）应该返回初始值
    {
        Checksum_Sum c_empty;
        // 不设置初始值，默认 0
        uint8_t buf[1] = {0};
        ASSERT_EQ(c_empty.calculate(buf, 0), static_cast<uint32_t>(0));
        // 设置初始值为 7
        c_empty.set_initial(7);
        ASSERT_EQ(c_empty.calculate(buf, 0), static_cast<uint32_t>(7));
    }

    // 边界测试：单字节最小值 (0)
    {
        Checksum_Sum c_min;
        // 不设置初始值，默认 0
        const uint8_t min_data[1] = {0};
        ASSERT_EQ(c_min.calculate(min_data, 1), static_cast<uint32_t>(0));
    }

    // 边界测试：单字节最大值 (255)
    {
        Checksum_Sum c_max;
        // 不设置初始值，默认 0
        const uint8_t max_data[1] = {255};
        ASSERT_EQ(c_max.calculate(max_data, 1), static_cast<uint32_t>(255));
    }

    // 溢出/环绕测试：使用接近 UINT32_MAX 的初始值以验证无符号整型下的模 2^32 环绕行为
    {
        Checksum_Sum c_wrap;
        c_wrap.set_initial(static_cast<uint32_t>(0xFFFFFF00u)); // 4294967040
        const uint8_t wrap_data[] = {255, 1};                   // 加 256 -> 4294967296 -> 0 (wrap)
        uint32_t res = c_wrap.calculate(wrap_data, sizeof(wrap_data));
        ASSERT_EQ(res, static_cast<uint32_t>(0u));
    }

    test_utils::test_pass("Checksum_Sum");
    return true;
}

/**
 * @brief 测试 Checksum_XOR 类的功能和边界情况
 * 
 * 该测试函数验证了以下几种情况：
 * - 基本功能测试：验证异或运算的正确性
 * - 初始值设置：测试 set_initial 方法是否能正确影响计算结果
 * - 边界条件测试：包括空输入、单字节极值等情况
 * - 特殊性质测试：验证异或运算的自反性（相同值异或为0）
 * - 初始值影响测试：验证不同初始值对最终结果的影响
 */
bool test_Checksum_XOR()
{
    test_utils::test_begin("Checksum_XOR");
    // 基本测试：简单数据异或
    {
        Checksum_XOR cx;
        const uint8_t data2[] = {0xFF, 0x0F};
        uint8_t rx1 = cx.calculate(data2, sizeof(data2));
        uint8_t expect1 = static_cast<uint8_t>(0xFF ^ 0x0F);
        ASSERT_EQ(rx1, expect1);

        cx.set_initial(0xAA);
        uint8_t rx2 = cx.calculate(data2, sizeof(data2));
        uint8_t expect2 = static_cast<uint8_t>(0xAA ^ 0xFF ^ 0x0F);
        ASSERT_EQ(rx2, expect2);
    }
    // 边界测试集合
    // 1) 空输入：长度为 0 时应返回初始值（默认初始值为 0）
    {
        Checksum_XOR cx_empty;
        uint8_t buf[1] = {0};
        ASSERT_EQ(cx_empty.calculate(buf, 0), static_cast<uint8_t>(0));
        cx_empty.set_initial(0x5A);
        ASSERT_EQ(cx_empty.calculate(buf, 0), static_cast<uint8_t>(0x5A));
    }

    // 2) 单字节最小值 (0) 与最大值 (255)
    {
        Checksum_XOR cx_min;
        const uint8_t min_b[1] = {0};
        // 初始 0，异或 0 应为 0
        ASSERT_EQ(cx_min.calculate(min_b, 1), static_cast<uint8_t>(0));

        Checksum_XOR cx_max;
        const uint8_t max_b[1] = {255};
        // 初始 0，异或 255 应为 255
        ASSERT_EQ(cx_max.calculate(max_b, 1), static_cast<uint8_t>(255));
    }

    // 3) 重复字节：相同字节异或两次应抵消为初始值
    {
        Checksum_XOR cx_dup;
        const uint8_t dup[2] = {0xAB, 0xAB};
        // 初始 0，0xAB ^ 0xAB == 0
        ASSERT_EQ(cx_dup.calculate(dup, 2), static_cast<uint8_t>(0));
    }

    // 4) 初始值影响：验证不同初始值下的结果一致性
    {
        Checksum_XOR cx_init_a;
        cx_init_a.set_initial(0xFF);
        const uint8_t seq[] = {0x01, 0x02, 0x03};
        uint8_t r_a = cx_init_a.calculate(seq, sizeof(seq));

        Checksum_XOR cx_init_b;
        cx_init_b.set_initial(0x00);
        uint8_t r_b = cx_init_b.calculate(seq, sizeof(seq));
        // r_a should equal r_b ^ 0xFF
        ASSERT_EQ(r_a, static_cast<uint8_t>(r_b ^ 0xFF));
    }
    test_utils::test_pass("Checksum_XOR");
    return true;
}

/**
 * @brief 测试 Checksum_CRC 模板类的内部行为和关键算法步骤
 * 
 * 该测试函数通过本地实现与模板类实现的对比验证以下关键步骤：
 * - reverse_bits_8: 单字节位反转（用于 ref_in）
 * - reverse_bits: 任意宽度的位反转（用于 ref_out）
 * - crc_update: 单字节更新逻辑（针对不同位宽的分支）
 * - calculate: 将上述步骤组合的端到端计算结果
 * 
 * 测试策略：在测试中实现与头文件相同的本地函数，并将它们的输出
 * 与模板类 `Checksum_CRC<T>::calculate` 的结果进行逐项比对，以确保实现一致。
 */
bool test_Checksum_CRC()
{
    test_utils::test_begin("Checksum_CRC");

    // ------------------------------------------------------------------
    // 本地实现：reverse_bits_8_local
    // 说明：按经典步骤进行位反转 —— 先半字节互换（高 4 位 <-> 低 4 位）、
    // 然后按两位分组交换，最后按单个位交换。该序列与 header 中实现逻辑等价。
    // ------------------------------------------------------------------
    auto reverse_bits_8_local = [](uint8_t byte) -> uint8_t
    {
        // 先把高 4 位和低 4 位互换
        byte = static_cast<uint8_t>(((byte & 0xF0) >> 4) | ((byte & 0x0F) << 4));
        // 再按 2 位分组交换
        byte = static_cast<uint8_t>(((byte & 0xCC) >> 2) | ((byte & 0x33) << 2));
        // 最后按相邻位交换完成逐位反转
        byte = static_cast<uint8_t>(((byte & 0xAA) >> 1) | ((byte & 0x55) << 1));
        return byte;
    };

    // ------------------------------------------------------------------
    // 本地实现：reverse_bits_local
    // 说明：对任意整数类型逐位读取最低位并左移拼接，从而实现全宽度的位反转。
    // 这与 header 中的模板函数 reverse_bits<T> 行为等价。
    // ------------------------------------------------------------------
    auto reverse_bits_local = [](auto value)
    {
        using T = decltype(value);
        T result = 0;
        size_t bits = sizeof(T) * 8;
        for (size_t i = 0; i < bits; ++i)
        {
            result <<= 1;
            result |= (value & 1);
            value >>= 1;
        }
        return result;
    };

    // ------------------------------------------------------------------
    // 本地实现：crc_update_local
    // 说明：实现与 header 中 crc_update 完全相同的分支逻辑。
    // 根据类型宽度（8/16/32/其它）选择不同的移位与判断顶位的方法。
    // 注意：对于 16/32 位分支，我们将输入字节左移到对应的高位位置以参与多项式运算，
    // 对于任意宽度的通用实现使用 top_bit 来判断当前最高位是否为 1。
    // ------------------------------------------------------------------
    auto crc_update_local = [&](auto crc, uint8_t byte, auto poly)
    {
        using T = decltype(crc);
        const size_t width = sizeof(T) * 8;

        if (width == 8)
        {
            crc ^= byte;
            for (int i = 0; i < 8; ++i)
            {
                if (crc & 0x80)
                {
                    crc = static_cast<T>((crc << 1) ^ poly);
                }
                else
                {
                    crc = static_cast<T>(crc << 1);
                }
            }
        }
        else if (width == 16)
        {
            crc ^= (static_cast<T>(byte) << 8);
            for (int i = 0; i < 8; ++i)
            {
                if (crc & 0x8000)
                {
                    crc = static_cast<T>((crc << 1) ^ poly);
                }
                else
                {
                    crc = static_cast<T>(crc << 1);
                }
            }
        }
        else if (width == 32)
        {
            crc ^= (static_cast<T>(byte) << 24);
            for (int i = 0; i < 8; ++i)
            {
                if (crc & 0x80000000UL)
                {
                    crc = static_cast<T>((crc << 1) ^ poly);
                }
                else
                {
                    crc = static_cast<T>(crc << 1);
                }
            }
        }
        else
        {
            T top_bit = static_cast<T>(1) << (width - 1);
            crc ^= (static_cast<T>(byte) << (width - 8));
            for (int i = 0; i < 8; ++i)
            {
                if (crc & top_bit)
                {
                    crc = static_cast<T>((crc << 1) ^ poly);
                }
                else
                {
                    crc = static_cast<T>(crc << 1);
                }
            }
        }

        return crc;
    };

    // ------------------------------------------------------------------
    // 测试案例 1：验证 reverse_bits_8 的效果
    // 说明：当设置 ref_in = true 时，calculate 会在将字节添加到 CRC 算法前对字节进行位反转，
    // 我们用 reverse_bits_8_local 得到翻转后的字节，再用 crc_update_local 计算单字节的预期 CRC，
    // 与模板类的 calculate 返回值比较。
    // ------------------------------------------------------------------
    {
        uint8_t poly8 = 0x07; // 常见的 CRC-8 多项式（示例）
        Checksum_CRC<uint8_t> c8(poly8);
        c8.set_init(0x00);
        c8.set_ref_in(true);   // 启用输入位反转
        c8.set_ref_out(false); // 不反转输出
        c8.set_xor_out(static_cast<uint8_t>(0x00));

        uint8_t b = 0x3C; // 待测单字节
        uint8_t class_res = c8.calculate(&b, 1);

        // 先用本地函数反转字节，然后用本地 crc_update 计算单字节的期望值
        uint8_t byte_rev = reverse_bits_8_local(b);
        uint8_t expected = crc_update_local(static_cast<uint8_t>(0x00), byte_rev, poly8);
        ASSERT_EQ(class_res, expected);
    }

    // ------------------------------------------------------------------
    // 测试案例 2：验证 reverse_bits（输出反转）
    // 说明：当设置 ref_out = true 时，calculate 会在所有字节处理完毕后反转整个 CRC 的位顺序，
    // 我们先用本地 crc_update_local 计算中间 CRC（未反转），再对其进行 reverse_bits_local，
    // 最后与模板类的 calculate 结果比较（同时考虑 xor_out）。
    // ------------------------------------------------------------------
    {
        uint16_t poly16 = 0x8005;
        Checksum_CRC<uint16_t> c16(poly16);
        c16.set_init(0x1234);
        c16.set_ref_in(false);
        c16.set_ref_out(true); // 启用输出位反转
        c16.set_xor_out(static_cast<uint16_t>(0x0000));

        const uint8_t bytes[] = {0x01, 0x02};
        uint16_t mid = static_cast<uint16_t>(0x1234);
        // 逐字节用本地更新函数计算中间 CRC（不考虑输出反转）
        for (size_t i = 0; i < sizeof(bytes); ++i)
        {
            mid = crc_update_local(mid, bytes[i], poly16);
        }
        // 反转中间 CRC 的位序并应用 xor_out（此处 xor_out 为 0）
        uint16_t expected = reverse_bits_local(mid) ^ static_cast<uint16_t>(0x0000);
        uint16_t class_res = c16.calculate(bytes, sizeof(bytes));
        ASSERT_EQ(class_res, expected);
    }

    // ------------------------------------------------------------------
    // 测试案例 3：验证 crc_update 在 16 位宽下的逐字节累积行为
    // 说明：选择一组字节序列，用本地 crc_update_local 逐字节计算期望 CRC，然后对比模板类的 calculate
    // （此处 ref_in/ref_out 都为 false，xor_out 为 0，直接检测核心更新逻辑是否一致）。
    // ------------------------------------------------------------------
    {
        uint16_t poly16 = 0x1021; // 示例多项式
        Checksum_CRC<uint16_t> c16(poly16);
        c16.set_init(0x0000);
        c16.set_ref_in(false);
        c16.set_ref_out(false);
        c16.set_xor_out(static_cast<uint16_t>(0x0000));

        const uint8_t seq[] = {0x12, 0x34, 0x56};
        uint16_t expected = static_cast<uint16_t>(0x0000);
        for (size_t i = 0; i < sizeof(seq); ++i)
        {
            expected = crc_update_local(expected, seq[i], poly16);
        }
        uint16_t class_res = c16.calculate(seq, sizeof(seq));
        ASSERT_EQ(class_res, expected);
    }

    // ------------------------------------------------------------------
    // 测试案例 4：端到端（32 位示例）
    // 说明：针对 32 位 CRC，使用与模板类相同的 init/xor_out/ref 配置，
    // 用本地 crc_update_local 计算整个消息的期望值（先累积，再应用 xor_out），
    // 与模板类 calculate 的返回值进行对比。
    // ------------------------------------------------------------------
    {
        uint32_t poly32 = 0x04C11DB7u;
        Checksum_CRC<uint32_t> c32(poly32);
        c32.set_init(0xFFFFFFFFu);
        c32.set_ref_in(false);
        c32.set_ref_out(false);
        c32.set_xor_out(0xFFFFFFFFu);

        const uint8_t msg[] = {0xDE, 0xAD, 0xBE, 0xEF};
        // 使用本地更新函数从 init 开始逐字节计算
        uint32_t exp = static_cast<uint32_t>(0xFFFFFFFFu);
        for (size_t i = 0; i < sizeof(msg); ++i)
        {
            exp = crc_update_local(exp, msg[i], poly32);
        }
        // 最后应用 xor_out
        exp ^= static_cast<uint32_t>(0xFFFFFFFFu);
        uint32_t class_res = c32.calculate(msg, sizeof(msg));
        ASSERT_EQ(class_res, exp);
    }

    test_utils::test_pass("Checksum_CRC");
    return true;
}

/**
 * @brief 测试 CRC16-Modbus 标准实现的正确性
 * 
 * 该测试函数验证 Checksum_CRC16_Modbus 类是否符合 Modbus 协议标准：
 * - 使用标准测试向量 "123456789"
 * - 验证计算结果是否等于标准参考值 0x4B37
 * - 通过通用 CRC 模板类进行交叉验证
 */
bool test_Checksum_CRC16_Modbus()
{
    test_utils::test_begin("Checksum_CRC16_Modbus");

    // 测试向量："123456789"（9 字节）
    const char *msg = "123456789"; // 9 字节测试向量
    const uint8_t *bytes = reinterpret_cast<const uint8_t *>(msg);
    size_t len = 9;

    // 使用预定义的 Modbus CRC 类（内部已设置好 Modbus 参数）计算
    Checksum_CRC16_Modbus modbus;
    uint16_t crc_modbus = modbus.calculate(bytes, len);

    // 断言：应与标准参考值匹配
    ASSERT_EQ(crc_modbus, static_cast<uint16_t>(0x4B37));

    // 使用通用模板Checksum_CRC按相同参数进行交叉验证：明确传入多项式并设置相同的 init/xor/ref
    Checksum_CRC<uint16_t> gen(0x8005);
    gen.set_init(0xFFFF);
    gen.set_xor_out(0x0000);
    gen.set_ref_in(true);
    gen.set_ref_out(true);

    // 计算并对比结果
    uint16_t crc_gen = gen.calculate(bytes, len);
    ASSERT_EQ(crc_gen, crc_modbus);

    // 标记测试通过
    test_utils::test_pass("Checksum_CRC16_Modbus");
    return true;
}


