#ifndef PROTOCOL_TYPES_H
#define PROTOCOL_TYPES_H

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <limits>
#include <cmath>
#include <type_traits>
#include <utility>

namespace protocol_parser {

// ============================================================================
// 统一错误码
// ============================================================================

/**
 * @brief 统一错误码枚举
 *
 * 错误码按值范围分类，便于快速判断错误层级：
 * - 0x00:       成功
 * - 0x01~0x1F:  Raw/IO 层错误（二进制解析、缓冲区、校验等物理层问题）
 * - 0x20~0x3F:  Domain/业务 层错误（数值约束、逻辑校验等语义层问题）
 * - 0xFE~0xFF:  系统级错误（内部错误、不支持的操作）
 *
 * 使用 enum class 确保类型安全，避免隐式转换。
 * 使用 uint8_t 作为底层类型，最小化内存占用。
 */
enum class ErrorCode : uint8_t {
    // === 成功 ===
    Success = 0,                    ///< 操作成功

    // === Raw/IO 层错误 (0x01 ~ 0x1F) ===
    InsufficientData = 0x01,        ///< 数据不足，需要更多字节才能完成解析
    BufferOverflow = 0x02,          ///< 缓冲区溢出，写入空间不足
    InvalidFormat = 0x03,           ///< 格式无效，数据结构不符合协议定义
    InvalidChecksum = 0x04,         ///< 校验和错误，数据完整性校验失败
    DecompressionFailed = 0x05,     ///< 解压失败，压缩数据无法解码
    CompressionFailed = 0x06,       ///< 压缩失败，数据无法编码
    UnsupportedEncoding = 0x07,     ///< 不支持的编码/压缩算法
    AlignmentError = 0x08,          ///< 对齐错误，在非字节边界执行字节级操作

    // === Domain/业务 层错误 (0x20 ~ 0x3F) ===
    InvalidValue = 0x20,            ///< 无效值，不符合枚举定义或特定格式要求
    RangeViolation = 0x21,          ///< 数值范围违规，超出 min/max 约束
    ConstraintFailed = 0x22,        ///< 约束条件不满足，validWhen 校验失败
    LengthMismatch = 0x23,          ///< 长度不匹配，数组或字符串长度错误
    RequiredFieldMissing = 0x24,    ///< 必填字段缺失

    // === 系统级错误 (0xFE ~ 0xFF) ===
    NotSupported = 0xFE,            ///< 不支持的操作或功能
    InternalError = 0xFF,           ///< 内部错误，通常表示代码 Bug
    Unknown = InternalError         ///< 未知错误（别名，等同于 InternalError）
};

// ============================================================================
// 字节序枚举
// ============================================================================

/**
 * @brief 字节序枚举
 *
 * 用于指定多字节数据（整数、浮点数）在二进制流中的存储顺序。
 * 使用 enum class 确保类型安全。
 */
enum class ByteOrder : uint8_t {
    Big,        ///< 大端序（MSB first）：高位字节在低地址，网络字节序
    Little,     ///< 小端序（LSB first）：低位字节在低地址，x86/x64 常用
    System,     ///< 系统原生字节序：不进行任何转换，直接使用内存布局
    Reverse     ///< 反转字节序：无论系统是大端还是小端，都进行字节反转
};

// ============================================================================
// LSB 缩放（整数 ↔ 实际值）
//
// 命名约定（避免混用"阶段词/类型词"）：
// - to_actual: 表示从"协议中的整数表达（encoded integer）"换算到"实际值（double）"
// - from_actual_trunc: 表示从 double 实际值反算回整数，并使用"向 0 截断"语义
//
// 说明：
// - lsb 是缩放因子，不等同于 unit；用于将整数值与 double 实际值做线性换算
// - 模板应调用本运行时函数，避免在模板内联通用算法
// - 返回 false 表示换算失败（lsb 非法 / 结果非有限 / 目标整型溢出）
// ============================================================================

/**
 * @brief 将整数值按 lsb 缩放为 double 实际值
 *
 * @tparam TInt 整数类型（int8/16/32/64 或 uint8/16/32/64）
 * @param int_value 协议/配置中的整数表达
 * @param lsb 缩放因子（>0 且 finite）
 * @param out_actual 输出的实际值（double）
 * @return true 成功；false 表示 lsb 非法或结果非有限
 */
template <typename TInt>
inline bool lsb_to_actual(TInt int_value, double lsb, double& out_actual) {
    static_assert(std::numeric_limits<TInt>::is_integer, "TInt must be an integer type");
    if (!std::isfinite(lsb) || lsb <= 0.0) {
        out_actual = 0.0;
        return false;
    }

    out_actual = static_cast<double>(int_value) * lsb;
    if (!std::isfinite(out_actual)) {
        out_actual = 0.0;
        return false;
    }
    return true;
}

/**
 * @brief 将 double 实际值按 lsb 反算为整数（向 0 截断）
 *
 * @tparam TInt 整数类型（int8/16/32/64 或 uint8/16/32/64）
 * @param actual 实际值（double）
 * @param lsb 缩放因子（>0 且 finite）
 * @param out_int 输出的整数值（向 0 截断）
 * @return true 成功；false 表示参数非法、结果非有限、或超出 TInt 可表示范围
 */
template <typename TInt>
inline bool lsb_from_actual_trunc(double actual, double lsb, TInt& out_int) {
    static_assert(std::numeric_limits<TInt>::is_integer, "TInt must be an integer type");
    if (!std::isfinite(actual) || !std::isfinite(lsb) || lsb <= 0.0) {
        out_int = static_cast<TInt>(0);
        return false;
    }

    const double int_double = actual / lsb;
    if (!std::isfinite(int_double)) {
        out_int = static_cast<TInt>(0);
        return false;
    }

    // C++ 浮点 -> 整型转换在不可表示时是未定义行为；这里先做范围检查
    const double min_v = static_cast<double>(std::numeric_limits<TInt>::min());
    const double max_v = static_cast<double>(std::numeric_limits<TInt>::max());
    if (int_double < min_v || int_double > max_v) {
        out_int = static_cast<TInt>(0);
        return false;
    }

    // 向 0 截断（等价于 static_cast<TInt>(int_double) 的语义）
    out_int = static_cast<TInt>(int_double);
    return true;
}

// ============================================================================
// 范围验证辅助函数
// ============================================================================

/**
 * @brief 验证值是否在单个范围内
 *
 * @tparam T 数值类型（整数或浮点数）
 * @param value 待验证的值
 * @param min 范围最小值（包含）
 * @param max 范围最大值（包含）
 * @return true 值在 [min, max] 范围内，false 值越界
 */
template<typename T>
inline bool validate_range_single(T value, T min, T max) {
    return value >= min && value <= max;
}

/**
 * @brief 验证值是否在多个范围之一内
 *
 * 用于验证非连续的有效值范围（如枚举值、保留区间等）。
 *
 * @tparam T 数值类型（整数或浮点数）
 * @param value 待验证的值
 * @param ranges 有效范围列表，每个元素是 (min, max) 对
 * @return true 值在任一范围内，false 值不在任何范围内
 *
 * 示例：
 * - ranges = [(0,10), (20,30), (100,200)]
 * - value=5 → true, value=15 → false, value=150 → true
 */
template<typename T>
inline bool validate_multi_range(T value, const std::vector<std::pair<T, T>>& ranges) {
    for (const auto& range : ranges) {
        if (value >= range.first && value <= range.second) {
            return true;
        }
    }
    return false;
}

// ============================================================================
// 错误消息辅助函数（通用错误消息，与具体数据类型无关）
// ============================================================================

/**
 * @brief 获取错误码对应的人类可读消息
 *
 * 将 ErrorCode 枚举值转换为英文错误描述字符串。
 * 主要用于日志输出和调试。
 *
 * @param error 错误码
 * @return 对应的错误消息字符串
 *
 * @note 返回的是 std::string，会产生堆分配。
 *       如果在性能敏感场景，建议直接使用 Result 中的 message 字段。
 */
inline std::string get_error_message(ErrorCode error) {
    switch (error) {
        case ErrorCode::Success: return "Success";
        case ErrorCode::InsufficientData: return "Insufficient data";
        case ErrorCode::BufferOverflow: return "Buffer overflow";
        case ErrorCode::InvalidFormat: return "Invalid format";
        case ErrorCode::InvalidChecksum: return "Invalid checksum";
        case ErrorCode::DecompressionFailed: return "Decompression failed";
        case ErrorCode::CompressionFailed: return "Compression failed";
        case ErrorCode::UnsupportedEncoding: return "Unsupported encoding";
        case ErrorCode::AlignmentError: return "Alignment error";
        case ErrorCode::InvalidValue: return "Invalid value";
        case ErrorCode::RangeViolation: return "Range violation";
        case ErrorCode::ConstraintFailed: return "Constraint failed";
        case ErrorCode::LengthMismatch: return "Length mismatch";
        case ErrorCode::RequiredFieldMissing: return "Required field missing";
        case ErrorCode::NotSupported: return "Not supported";
        case ErrorCode::InternalError: return "Internal error";
        default: return "Unknown error";
    }
}

// ============================================================================
// Domain 层结果（内部使用）
// ============================================================================

/**
 * @brief Domain 层转换结果
 *
 * 仅包含转换状态，不包含字节计数信息（那是 Raw 层的职责）。
 * 用于 from_raw（Raw → Domain）和 to_raw（Domain → Raw）转换。
 */
struct DomainConvertResult {
    ErrorCode code;          ///< 转换结果：Success 或业务校验错误
    const char* message;     ///< 可选的错误详情（静态字符串，无需释放）

    /**
     * @brief 默认构造函数，初始化为成功状态
     */
    DomainConvertResult()
        : code(ErrorCode::Success), message(nullptr) {}

    /**
     * @brief 显式构造函数，用于创建错误结果
     * @param ec 错误码
     * @param msg 错误消息（可选，必须是静态字符串）
     */
    explicit DomainConvertResult(ErrorCode ec, const char* msg = nullptr)
        : code(ec), message(msg) {}

    /**
     * @brief 判断操作是否成功
     * @return true 表示成功，false 表示失败
     */
    bool is_success() const { return code == ErrorCode::Success; }

    /**
     * @brief 创建成功结果
     * @return 成功状态的 DomainConvertResult
     */
    static DomainConvertResult success() { return DomainConvertResult(); }
};

// ============================================================================
// Facade 层结果（对外接口）
// ============================================================================

/**
 * @brief Facade 层反序列化结果
 *
 * 对外接口的统一返回类型，屏蔽内部两阶段的实现细节。
 */
struct ParseResult {
    ErrorCode code;           ///< 错误码
    size_t bytes_consumed;    ///< 成功时：消费的字节数；失败时：失败前的位置
    const char* message;      ///< 可选的错误详情

    /**
     * @brief 默认构造函数，初始化为成功状态
     */
    ParseResult()
        : code(ErrorCode::Success), bytes_consumed(0), message(nullptr) {}

    /**
     * @brief 显式构造函数
     * @param ec 错误码
     * @param consumed 已消费的字节数
     * @param msg 错误消息（可选）
     */
    ParseResult(ErrorCode ec, size_t consumed, const char* msg = nullptr)
        : code(ec), bytes_consumed(consumed), message(msg) {}

    /**
     * @brief 判断操作是否成功
     * @return true 表示成功，false 表示失败
     */
    bool is_success() const { return code == ErrorCode::Success; }

    /**
     * @brief 创建成功结果
     * @param consumed 消费的字节数
     * @return 成功状态的 ParseResult
     */
    static ParseResult success(size_t consumed) {
        return ParseResult(ErrorCode::Success, consumed, nullptr);
    }
};

/**
 * @brief Facade 层序列化结果
 */
struct WriteResult {
    ErrorCode code;           ///< 错误码
    size_t bytes_written;     ///< 成功时：写入的字节数；失败时：失败前已写入的字节数
    const char* message;      ///< 可选的错误详情

    /**
     * @brief 默认构造函数，初始化为成功状态
     */
    WriteResult()
        : code(ErrorCode::Success), bytes_written(0), message(nullptr) {}

    /**
     * @brief 显式构造函数
     * @param ec 错误码
     * @param written 已写入的字节数
     * @param msg 错误消息（可选）
     */
    WriteResult(ErrorCode ec, size_t written, const char* msg = nullptr)
        : code(ec), bytes_written(written), message(msg) {}

    /**
     * @brief 判断操作是否成功
     * @return true 表示成功，false 表示失败
     */
    bool is_success() const { return code == ErrorCode::Success; }

    /**
     * @brief 创建成功结果
     * @param written 写入的字节数
     * @return 成功状态的 WriteResult
     */
    static WriteResult success(size_t written) {
        return WriteResult(ErrorCode::Success, written, nullptr);
    }
};

} // namespace protocol_parser

#endif // PROTOCOL_TYPES_H
