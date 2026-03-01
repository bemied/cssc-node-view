// 单元测试：protocol_timestamp
// 说明：验证 protocol_timestamp.h 中的时间戳单位转换函数库。

#include <iostream>
#include <vector>
#include <cstdint>
#include <limits>
#include <cassert>

#include "../../protocol_parser_framework/protocol_timestamp.h"
#include "test_framework.h"

using namespace protocol_timestamp;

// ----- 从协议单位到纳秒解析函数 相关测试 -----

/**
 * @brief 测试 seconds_to_nanos 函数
 * 
 * 验证 seconds_to_nanos 函数能够正确将秒数转换为纳秒数:
 * - 正常情况：1秒 = 1,000,000,000纳秒
 * - 正常情况：5秒 = 5,000,000,000纳秒
 * - 边界情况：0秒 = 0纳秒
 * - 溢出情况：超大秒数值会导致溢出，函数应返回false
 * - 最大安全值：UINT64_MAX / 1000000000ULL 应能正确转换
 */
bool test_seconds_to_nanos()
{
    test_utils::test_begin("seconds_to_nanos");

    uint64_t nanos = 0;
    
    // 测试正常情况：1秒 = 1,000,000,000纳秒
    bool result = seconds_to_nanos(1, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1000000000ULL));
    
    // 测试正常情况：5秒 = 5,000,000,000纳秒
    result = seconds_to_nanos(5, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(5000000000ULL));
    
    // 测试边界情况：0秒 = 0纳秒
    result = seconds_to_nanos(0, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL));

    // 测试溢出情况：一个会导致溢出的大值
    // UINT64_MAX / 1000000000ULL + 1 应该导致溢出
    uint64_t large_seconds = (std::numeric_limits<uint64_t>::max() / 1000000000ULL) + 1;
    result = seconds_to_nanos(large_seconds, nanos);
    ASSERT_FALSE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL)); // 溢出时应返回0

    // 测试最大安全值：UINT64_MAX / 1000000000ULL
    uint64_t max_safe_seconds = std::numeric_limits<uint64_t>::max() / 1000000000ULL;
    result = seconds_to_nanos(max_safe_seconds, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, max_safe_seconds * 1000000000ULL);

    test_utils::test_pass("seconds_to_nanos");
    return true;
}

/**
 * @brief 测试 millis_to_nanos 函数
 * 
 * 验证 millis_to_nanos 函数能够正确将毫秒数转换为纳秒数:
 * - 正常情况：1毫秒 = 1,000,000纳秒
 * - 正常情况：5毫秒 = 5,000,000纳秒
 * - 边界情况：0毫秒 = 0纳秒
 * - 溢出情况：超大毫秒数值会导致溢出，函数应返回false
 * - 最大安全值：UINT64_MAX / 1000000ULL 应能正确转换
 */
bool test_millis_to_nanos()
{
    test_utils::test_begin("millis_to_nanos");

    uint64_t nanos = 0;
    
    // 测试正常情况：1毫秒 = 1,000,000纳秒
    bool result = millis_to_nanos(1, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1000000ULL));
    
    // 测试正常情况：5毫秒 = 5,000,000纳秒
    result = millis_to_nanos(5, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(5000000ULL));
    
    // 测试边界情况：0毫秒 = 0纳秒
    result = millis_to_nanos(0, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL));

    // 测试溢出情况：一个会导致溢出的大值
    // UINT64_MAX / 1000000ULL + 1 应该导致溢出
    uint64_t large_millis = (std::numeric_limits<uint64_t>::max() / 1000000ULL) + 1;
    result = millis_to_nanos(large_millis, nanos);
    ASSERT_FALSE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL)); // 溢出时应返回0

    // 测试最大安全值：UINT64_MAX / 1000000ULL
    uint64_t max_safe_millis = std::numeric_limits<uint64_t>::max() / 1000000ULL;
    result = millis_to_nanos(max_safe_millis, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, max_safe_millis * 1000000ULL);

    test_utils::test_pass("millis_to_nanos");
    return true;
}

/**
 * @brief 测试 micros_to_nanos 函数
 * 
 * 验证 micros_to_nanos 函数能够正确将微秒数转换为纳秒数:
 * - 正常情况：1微秒 = 1,000纳秒
 * - 正常情况：5微秒 = 5,000纳秒
 * - 边界情况：0微秒 = 0纳秒
 * - 溢出情况：超大微秒数值会导致溢出，函数应返回false
 * - 最大安全值：UINT64_MAX / 1000ULL 应能正确转换
 */
bool test_micros_to_nanos()
{
    test_utils::test_begin("micros_to_nanos");

    uint64_t nanos = 0;
    
    // 测试正常情况：1微秒 = 1,000纳秒
    bool result = micros_to_nanos(1, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1000ULL));
    
    // 测试正常情况：5微秒 = 5,000纳秒
    result = micros_to_nanos(5, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(5000ULL));
    
    // 测试边界情况：0微秒 = 0纳秒
    result = micros_to_nanos(0, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL));

    // 测试溢出情况：一个会导致溢出的大值
    // UINT64_MAX / 1000ULL + 1 应该导致溢出
    uint64_t large_micros = (std::numeric_limits<uint64_t>::max() / 1000ULL) + 1;
    result = micros_to_nanos(large_micros, nanos);
    ASSERT_FALSE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL)); // 溢出时应返回0

    // 测试最大安全值：UINT64_MAX / 1000ULL
    uint64_t max_safe_micros = std::numeric_limits<uint64_t>::max() / 1000ULL;
    result = micros_to_nanos(max_safe_micros, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, max_safe_micros * 1000ULL);

    test_utils::test_pass("micros_to_nanos");
    return true;
}

/**
 * @brief 测试 nanos_to_nanos 解析函数
 * 
 * 验证 nanos_to_nanos 解析函数能够正确处理纳秒数:
 * - 正常情况：1纳秒 = 1纳秒
 * - 正常情况：1,000,000纳秒 = 1,000,000纳秒
 * - 边界情况：0纳秒 = 0纳秒
 * - 最大值情况：UINT64_MAX 应能正确处理
 */
bool test_nanos_to_nanos_parse()
{
    test_utils::test_begin("nanos_to_nanos_parse");

    uint64_t nanos = 0;
    
    // 测试正常情况：1纳秒 = 1纳秒
    bool result = nanos_to_nanos(1, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1ULL));
    
    // 测试正常情况：1,000,000纳秒 = 1,000,000纳秒
    result = nanos_to_nanos(1000000, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1000000ULL));
    
    // 测试边界情况：0纳秒 = 0纳秒
    result = nanos_to_nanos(0, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL));

    // 测试最大值情况
    uint64_t max_nanos = std::numeric_limits<uint64_t>::max();
    result = nanos_to_nanos(max_nanos, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, max_nanos);

    test_utils::test_pass("nanos_to_nanos_parse");
    return true;
}

/**
 * @brief 测试 nanos_to_nanos 序列化函数
 * 
 * 验证 nanos_to_nanos 序列化函数能够正确处理纳秒数:
 * - 正常情况：1纳秒 = 1纳秒
 * - 正常情况：1,000,000纳秒 = 1,000,000纳秒
 * - 边界情况：0纳秒 = 0纳秒
 * - 最大值情况：UINT64_MAX 应能正确处理
 */
bool test_nanos_to_nanos_serialize()
{
    test_utils::test_begin("nanos_to_nanos_serialize");
    
    // 测试正常情况：1纳秒 = 1纳秒
    uint64_t result = nanos_to_nanos(1);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试正常情况：1,000,000纳秒 = 1,000,000纳秒
    result = nanos_to_nanos(1000000);
    ASSERT_EQ(result, static_cast<uint64_t>(1000000ULL));
    
    // 测试边界情况：0纳秒 = 0纳秒
    result = nanos_to_nanos(0);
    ASSERT_EQ(result, static_cast<uint64_t>(0ULL));

    // 测试最大值情况
    uint64_t max_nanos = std::numeric_limits<uint64_t>::max();
    result = nanos_to_nanos(max_nanos);
    ASSERT_EQ(result, max_nanos);

    test_utils::test_pass("nanos_to_nanos_serialize");
    return true;
}

/**
 * @brief 测试 day_millis_to_nanos 函数
 * 
 * 验证 day_millis_to_nanos 函数能够正确将一天内的毫秒数转换为纳秒数:
 * - 正常情况：1毫秒 = 1,000,000纳秒
 * - 正常情况：1000毫秒 = 1,000,000,000纳秒
 * - 边界情况：0毫秒 = 0纳秒
 * - 一天内最大毫秒数：86399999毫秒 = 86399999000000纳秒
 */
bool test_day_millis_to_nanos()
{
    test_utils::test_begin("day_millis_to_nanos");

    uint64_t nanos = 0;
    
    // 测试正常情况：1毫秒 = 1,000,000纳秒
    bool result = day_millis_to_nanos(1, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1000000ULL));
    
    // 测试正常情况：1000毫秒 = 1,000,000,000纳秒
    result = day_millis_to_nanos(1000, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1000000000ULL));
    
    // 测试边界情况：0毫秒 = 0纳秒
    result = day_millis_to_nanos(0, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL));

    // 测试一天最大毫秒数：86399999毫秒 = 86399999000000纳秒
    result = day_millis_to_nanos(86399999, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(86399999000000ULL));

    test_utils::test_pass("day_millis_to_nanos");
    return true;
}

/**
 * @brief 测试 day_0_1_millis_to_nanos 函数
 * 
 * 验证 day_0_1_millis_to_nanos 函数能够正确将一天内的0.1毫秒数转换为纳秒数:
 * - 正常情况：1个0.1毫秒 = 100,000纳秒
 * - 正常情况：10个0.1毫秒 = 1,000,000纳秒
 * - 边界情况：0个0.1毫秒 = 0纳秒
 * - 较大值：864000000个0.1毫秒（相当于一天）= 86400000000000纳秒
 */
bool test_day_0_1_millis_to_nanos()
{
    test_utils::test_begin("day_0_1_millis_to_nanos");

    uint64_t nanos = 0;
    
    // 测试正常情况：1个0.1毫秒 = 100,000纳秒
    bool result = day_0_1_millis_to_nanos(1, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(100000ULL));
    
    // 测试正常情况：10个0.1毫秒 = 1,000,000纳秒
    result = day_0_1_millis_to_nanos(10, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(1000000ULL));
    
    // 测试边界情况：0个0.1毫秒 = 0纳秒
    result = day_0_1_millis_to_nanos(0, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(0ULL));

    // 测试较大值：864000000个0.1毫秒（相当于一天）= 86400000000000纳秒
    result = day_0_1_millis_to_nanos(864000000, nanos);
    ASSERT_TRUE(result);
    ASSERT_EQ(nanos, static_cast<uint64_t>(86400000000000ULL));

    test_utils::test_pass("day_0_1_millis_to_nanos");
    return true;
}

// ----- 从纳秒到协议单位序列化函数 相关测试 -----

/**
 * @brief 测试 nanos_to_seconds 函数
 * 
 * 验证 nanos_to_seconds 函数能够正确将纳秒数转换为秒数:
 * - 正常情况：1,000,000,000纳秒 = 1秒
 * - 正常情况：5,000,000,000纳秒 = 5秒
 * - 边界情况：0纳秒 = 0秒
 * - 截断情况：1,500,000,000纳秒 = 1秒（小数部分被截断）
 * - 最大值情况：UINT64_MAX 纳秒转换为秒
 */
bool test_nanos_to_seconds()
{
    test_utils::test_begin("nanos_to_seconds");

    // 测试正常情况：1,000,000,000纳秒 = 1秒
    uint64_t result = nanos_to_seconds(1000000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试正常情况：5,000,000,000纳秒 = 5秒
    result = nanos_to_seconds(5000000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(5ULL));
    
    // 测试边界情况：0纳秒 = 0秒
    result = nanos_to_seconds(0ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(0ULL));
    
    // 测试截断情况：1,500,000,000纳秒 = 1秒（小数部分被截断）
    result = nanos_to_seconds(1500000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试大值情况：最大纳秒值转换
    uint64_t max_nanos = std::numeric_limits<uint64_t>::max();
    result = nanos_to_seconds(max_nanos);
    ASSERT_EQ(result, max_nanos / 1000000000ULL);

    test_utils::test_pass("nanos_to_seconds");
    return true;
}

/**
 * @brief 测试 nanos_to_millis 函数
 * 
 * 验证 nanos_to_millis 函数能够正确将纳秒数转换为毫秒数:
 * - 正常情况：1,000,000纳秒 = 1毫秒
 * - 正常情况：5,000,000纳秒 = 5毫秒
 * - 边界情况：0纳秒 = 0毫秒
 * - 截断情况：1,500,000纳秒 = 1毫秒（小数部分被截断）
 * - 最大值情况：UINT64_MAX 纳秒转换为毫秒
 */
bool test_nanos_to_millis()
{
    test_utils::test_begin("nanos_to_millis");

    // 测试正常情况：1,000,000纳秒 = 1毫秒
    uint64_t result = nanos_to_millis(1000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试正常情况：5,000,000纳秒 = 5毫秒
    result = nanos_to_millis(5000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(5ULL));
    
    // 测试边界情况：0纳秒 = 0毫秒
    result = nanos_to_millis(0ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(0ULL));
    
    // 测试截断情况：1,500,000纳秒 = 1毫秒（小数部分被截断）
    result = nanos_to_millis(1500000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试大值情况：最大纳秒值转换
    uint64_t max_nanos = std::numeric_limits<uint64_t>::max();
    result = nanos_to_millis(max_nanos);
    ASSERT_EQ(result, max_nanos / 1000000ULL);

    test_utils::test_pass("nanos_to_millis");
    return true;
}

/**
 * @brief 测试 nanos_to_micros 函数
 * 
 * 验证 nanos_to_micros 函数能够正确将纳秒数转换为微秒数:
 * - 正常情况：1,000纳秒 = 1微秒
 * - 正常情况：5,000纳秒 = 5微秒
 * - 边界情况：0纳秒 = 0微秒
 * - 截断情况：1,500纳秒 = 1微秒（小数部分被截断）
 * - 最大值情况：UINT64_MAX 纳秒转换为微秒
 */
bool test_nanos_to_micros()
{
    test_utils::test_begin("nanos_to_micros");

    // 测试正常情况：1,000纳秒 = 1微秒
    uint64_t result = nanos_to_micros(1000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试正常情况：5,000纳秒 = 5微秒
    result = nanos_to_micros(5000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(5ULL));
    
    // 测试边界情况：0纳秒 = 0微秒
    result = nanos_to_micros(0ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(0ULL));
    
    // 测试截断情况：1,500纳秒 = 1微秒（小数部分被截断）
    result = nanos_to_micros(1500ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试大值情况：最大纳秒值转换
    uint64_t max_nanos = std::numeric_limits<uint64_t>::max();
    result = nanos_to_micros(max_nanos);
    ASSERT_EQ(result, max_nanos / 1000ULL);

    test_utils::test_pass("nanos_to_micros");
    return true;
}

/**
 * @brief 测试 nanos_to_day_millis 函数
 * 
 * 验证 nanos_to_day_millis 函数能够正确将纳秒数转换为一天内的毫秒数:
 * - 正常情况：1,000,000纳秒 = 1毫秒
 * - 正常情况：1,000,000,000纳秒 = 1000毫秒
 * - 边界情况：0纳秒 = 0毫秒
 * - 截断情况：1,500,000纳秒 = 1毫秒（小数部分被截断）
 * - 一天内最大毫秒数转换：86399999000000纳秒 = 86399999毫秒
 */
bool test_nanos_to_day_millis()
{
    test_utils::test_begin("nanos_to_day_millis");

    // 测试正常情况：1,000,000纳秒 = 1毫秒
    uint64_t result = nanos_to_day_millis(1000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试正常情况：1,000,000,000纳秒 = 1000毫秒
    result = nanos_to_day_millis(1000000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1000ULL));
    
    // 测试边界情况：0纳秒 = 0毫秒
    result = nanos_to_day_millis(0ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(0ULL));
    
    // 测试截断情况：1,500,000纳秒 = 1毫秒（小数部分被截断）
    result = nanos_to_day_millis(1500000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试一天最大纳秒数转换：86399999000000纳秒 = 86399999毫秒
    result = nanos_to_day_millis(86399999000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(86399999ULL));

    test_utils::test_pass("nanos_to_day_millis");
    return true;
}

/**
 * @brief 测试 nanos_to_day_0_1_millis 函数
 * 
 * 验证 nanos_to_day_0_1_millis 函数能够正确将纳秒数转换为一天内的0.1毫秒数:
 * - 正常情况：100,000纳秒 = 1个0.1毫秒
 * - 正常情况：1,000,000纳秒 = 10个0.1毫秒
 * - 边界情况：0纳秒 = 0个0.1毫秒
 * - 截断情况：150,000纳秒 = 1个0.1毫秒（小数部分被截断）
 * - 大值情况：86400000000000纳秒 = 864000000个0.1毫秒
 */
bool test_nanos_to_day_0_1_millis()
{
    test_utils::test_begin("nanos_to_day_0_1_millis");

    // 测试正常情况：100,000纳秒 = 1个0.1毫秒
    uint64_t result = nanos_to_day_0_1_millis(100000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试正常情况：1,000,000纳秒 = 10个0.1毫秒
    result = nanos_to_day_0_1_millis(1000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(10ULL));
    
    // 测试边界情况：0纳秒 = 0个0.1毫秒
    result = nanos_to_day_0_1_millis(0ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(0ULL));
    
    // 测试截断情况：150,000纳秒 = 1个0.1毫秒（小数部分被截断）
    result = nanos_to_day_0_1_millis(150000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(1ULL));
    
    // 测试大值情况：86400000000000纳秒 = 864000000个0.1毫秒
    result = nanos_to_day_0_1_millis(86400000000000ULL);
    ASSERT_EQ(result, static_cast<uint64_t>(864000000ULL));

    test_utils::test_pass("nanos_to_day_0_1_millis");
    return true;
}
