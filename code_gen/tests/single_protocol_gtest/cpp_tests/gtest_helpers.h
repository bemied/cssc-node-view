/**
 * gtest_helpers.h
 *
 * GoogleTest 桥接头文件
 * - 提供从自定义测试框架到 GoogleTest 的兼容宏和工具函数
 * - 所有 GTest 测试文件 include 本文件即可
 *
 * 替代原有 test_framework.h
 */

#ifndef GTEST_HELPERS_H
#define GTEST_HELPERS_H

#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <string>
#include "protocol_types.h"

// 允许 GTest 正确打印 ErrorCode 枚举值
inline std::ostream& operator<<(std::ostream& os, protocol_parser::ErrorCode e) {
    os << static_cast<int>(e);
    return os;
}

// 内存比较断言宏（兼容原有 ASSERT_MEM_EQ 用法）
#define ASSERT_MEM_EQ(a, b, size) ASSERT_EQ(memcmp(a, b, size), 0)

// 调试辅助：打印二进制数据（十六进制格式）
namespace test_utils {

inline void print_hex(const uint8_t* data, size_t len, const std::string& prefix = "") {
    if (!prefix.empty()) {
        std::cout << prefix;
    }
    std::cout << std::hex << std::setfill('0');
    for (size_t i = 0; i < len; ++i) {
        std::cout << std::setw(2) << static_cast<unsigned>(data[i]) << ' ';
        if ((i + 1) % 16 == 0) {
            std::cout << '\n';
            if (!prefix.empty() && i + 1 < len) {
                std::cout << prefix;
            }
        }
    }
    std::cout << std::dec << std::endl;
}

} // namespace test_utils

#endif // GTEST_HELPERS_H
