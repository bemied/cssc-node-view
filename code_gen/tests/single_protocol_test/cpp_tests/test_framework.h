#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <iostream>
#include <iomanip>
#include <cstring>
#include <sstream>
#include <type_traits>
#include <cstdint>
#include <string>
#include <ostream>

// 替换前向声明，直接包含真实定义以避免基类型不匹配
#include "protocol_types.h"

//便于 test_utils 中的 ostringstream 能正确处理 ErrorCode 类型（补充函数）
inline std::ostream& operator<<(std::ostream& os, protocol_parser::ErrorCode e) {
    os << static_cast<int>(e);
    return os;
}

// 简单的测试断言宏 - 零依赖
#define ASSERT_EQ(a, b) do { \
    auto _a_val = (a); \
    auto _b_val = (b); \
    if (!((_a_val) == (_b_val))) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                  << " - Expected " << test_utils::val_to_str(_a_val) \
                  << " != " << test_utils::val_to_str(_b_val) << std::endl; \
        return false; \
    } \
} while(0)

#define ASSERT_NE(a, b) do { \
    auto _a_val = (a); \
    auto _b_val = (b); \
    if ((_a_val) == (_b_val)) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                  << " - Expected " << test_utils::val_to_str(_a_val) \
                  << " == " << test_utils::val_to_str(_b_val) << std::endl; \
        return false; \
    } \
} while(0)

#define ASSERT_TRUE(cond) do { \
    if (!(cond)) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                  << " - Expected true" << std::endl; \
        return false; \
    } \
} while(0)

#define ASSERT_FALSE(cond) do { \
    if (cond) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                  << " - Expected false" << std::endl; \
        return false; \
    } \
} while(0)

#define ASSERT_MEM_EQ(a, b, size) do { \
    if (memcmp((a), (b), (size)) != 0) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                  << " - Memory comparison failed" << std::endl; \
        return false; \
    } \
} while(0)

// 测试辅助函数
namespace test_utils {

// 将任意值转换为可读字符串：整数以十六进制显示，其他类型使用流输出
template <typename T>
inline std::string val_to_str_impl(const T& v, std::true_type) {
    std::ostringstream oss;
    // integral path: print as hex with fixed width
    std::uint64_t uv = static_cast<std::uint64_t>(v);
    oss << "0x" << std::hex << std::uppercase << std::setfill('0')
        << std::setw(sizeof(T) * 2) << uv;
    return oss.str();
}

template <typename T>
inline std::string val_to_str_impl(const T& v, std::false_type) {
    std::ostringstream oss;
    oss << v;
    return oss.str();
}

template <typename T>
inline std::string val_to_str(const T& v) {
    return val_to_str_impl(v, std::is_integral<T>());
}

// 打印二进制数据（十六进制格式）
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

// 测试开始提示
inline void test_begin(const std::string& test_name) {
    // std::cout << "\n========================================\n";
    std::cout << "Test: " << test_name << "\n";
    // std::cout << "========================================\n";
}

// 测试成功提示
inline void test_pass(const std::string& test_name) {
    std::cout << "[PASS] " << test_name << "\n";
}

// 测试失败提示
inline void test_fail(const std::string& test_name) {
    std::cerr << "[FAIL] " << test_name << "\n";
}

} // namespace test_utils

#endif // TEST_FRAMEWORK_H

