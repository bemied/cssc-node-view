#ifndef PROTOCOL_RAW_H
#define PROTOCOL_RAW_H

#include "protocol_types.h"
#include <cstdint>
#include <string>
#include <vector>
#include <cstring>
#include <type_traits>
#include <utility>

namespace protocol_parser {

// ============================================================================
// Raw 层反序列化结果结构体（二进制 → 结构体）
// ============================================================================

/**
 * @brief Raw 层反序列化操作的返回结果
 *
 * 设计原则：
 * - POD 类型，可高效拷贝（约 32 字节）
 * - 不存储 Context 的位置快照（调用者可直接查询 Context）
 * - 成功和失败都会填充 bytes_consumed，便于流式解析
 *
 * 典型用法：
 * @code
 * RawDeserializeResult r = parser.parse_from(ctx);
 * if (!r.is_success()) {
 *     if (r.is_insufficient_data()) {
 *         // 需要等待更多数据，r.needed_bytes 表示至少还需要多少字节
 *     } else {
 *         // 其他错误，查看 r.code 和 r.message
 *     }
 * }
 * // 成功时，r.bytes_consumed 表示本次解析消费的字节数
 * @endcode
 */
struct RawDeserializeResult {
    ErrorCode code;             ///< 错误码，Success 表示成功
    size_t bytes_consumed;      ///< 已消费的字节数（成功/失败均有效）
    size_t needed_bytes;        ///< 仅当 code == InsufficientData 时有效：还需要多少字节
    const char* message;        ///< 可选的错误详情（静态字符串，无需释放）

    /**
     * @brief 默认构造函数，初始化为成功状态
     */
    RawDeserializeResult()
        : code(ErrorCode::Success),
          bytes_consumed(0),
          needed_bytes(0),
          message(nullptr) {}

    /**
     * @brief 显式构造函数，用于创建错误结果
     * @param ec 错误码
     * @param msg 错误消息（可选，必须是静态字符串）
     * @param needed 缺少的字节数（仅 InsufficientData 时使用）
     */
    explicit RawDeserializeResult(ErrorCode ec, const char* msg = nullptr, size_t needed = 0)
        : code(ec),
          bytes_consumed(0),
          needed_bytes(needed),
          message(msg) {}

    /**
     * @brief 判断操作是否成功
     * @return true 表示成功，false 表示失败
     */
    bool is_success() const {
        return code == ErrorCode::Success;
    }

    /**
     * @brief 判断是否因数据不足而失败
     *
     * 用于流式解析场景：如果返回 true，表示当前数据不完整，
     * 需要等待更多数据到达后重试。
     *
     * @return true 表示数据不足，false 表示其他情况
     */
    bool is_insufficient_data() const {
        return code == ErrorCode::InsufficientData;
    }

    /**
     * @brief 创建成功结果
     * @param consumed 本次解析消费的字节数
     * @return 成功状态的 RawDeserializeResult
     */
    static RawDeserializeResult success(size_t consumed) {
        RawDeserializeResult r;
        r.bytes_consumed = consumed;
        return r;
    }

    /**
     * @brief 创建失败结果
     * @param ec 错误码
     * @param msg 错误消息（可选）
     * @return 失败状态的 RawDeserializeResult
     */
    static RawDeserializeResult failure(ErrorCode ec, const char* msg = nullptr) {
        return RawDeserializeResult(ec, msg);
    }

    /**
     * @brief 创建数据不足的错误结果
     *
     * 专门用于 InsufficientData 错误，自动设置 needed_bytes。
     *
     * @param needed 至少还需要多少字节才能继续解析
     * @param consumed 已消费的字节数（默认 0）
     * @return InsufficientData 状态的 RawDeserializeResult
     */
    static RawDeserializeResult insufficient_data(size_t needed, size_t consumed = 0) {
        RawDeserializeResult r(ErrorCode::InsufficientData, "Need more bytes", needed);
        r.bytes_consumed = consumed;
        return r;
    }
};

// ============================================================================
// Raw 层反序列化上下文结构体（二进制读取）
// ============================================================================

/**
 * @brief Raw 层反序列化上下文，维护二进制数据流的读取状态
 *
 * 设计原则：
 * - 使用指针游标而非 base+offset 索引，减少运行时计算
 * - 支持位级别操作（bit_offset）
 * - 采用严格对齐策略：字节级操作必须在字节边界执行
 *
 * 重要约定：
 * - 整数、浮点、字符串等字节级操作前，必须确保 is_aligned() == true
 * - 位操作（如读取 3 bits）后，如需进行字节操作，必须先调用 align()
 * - 违反对齐约定将导致数据读取错误
 *
 * 典型用法：
 * @code
 * uint8_t buffer[] = {0x01, 0x02, 0x03, 0x04};
 * RawParseContext ctx(buffer, sizeof(buffer), ByteOrder::Big);
 *
 * uint16_t value;
 * if (ctx.can_read(2)) {
 *     value = read_with_byte_order<uint16_t>(ctx.ptr(), ctx.byte_order);
 *     ctx.advance_bytes(2);
 * }
 * @endcode
 */
struct RawParseContext {
    const uint8_t* start_ptr;   ///< 数据起始地址（不变）
    const uint8_t* current_ptr; ///< 当前读取位置（游标）
    const uint8_t* end_ptr;     ///< 数据结束地址（不变，指向最后一个字节的下一位置）
    uint8_t bit_offset;         ///< 当前位偏移 (0-7)，0 表示字节对齐
    ByteOrder byte_order;       ///< 数据的字节序

    /**
     * @brief 构造函数
     * @param data 二进制数据缓冲区指针
     * @param len 数据长度（字节）
     * @param order 字节序（默认大端）
     */
    RawParseContext(const uint8_t* data, size_t len, ByteOrder order = ByteOrder::Big)
        : start_ptr(data),
          current_ptr(data),
          end_ptr(data + len),
          bit_offset(0),
          byte_order(order) {}

    // -------------------------------------------------------------------------
    // 状态查询方法
    // -------------------------------------------------------------------------

    /**
     * @brief 获取剩余可读字节数
     * @return 从当前位置到数据末尾的字节数
     */
    size_t remaining_bytes() const {
        return static_cast<size_t>(end_ptr - current_ptr);
    }

    /**
     * @brief 获取已消费的字节数
     * @return 从起始位置到当前位置的字节数
     * @note 不考虑 bit_offset，仅计算完整字节
     */
    size_t consumed_bytes() const {
        return static_cast<size_t>(current_ptr - start_ptr);
    }

    /**
     * @brief 检查是否可以读取指定字节数
     * @param count 需要读取的字节数
     * @return true 表示有足够数据，false 表示数据不足
     * @note 如果当前有位偏移，会额外计算 1 字节的需求
     */
    bool can_read(size_t count) const {
        size_t extra = (bit_offset > 0) ? 1u : 0u;
        return (current_ptr + count + extra) <= end_ptr;
    }

    /**
     * @brief 检查当前是否处于字节对齐状态
     * @return true 表示字节对齐（bit_offset == 0），false 表示有位偏移
     */
    bool is_aligned() const {
        return bit_offset == 0;
    }

    /**
     * @brief 获取当前读取位置的指针
     * @return 指向当前字节的指针
     * @warning 调用前应确保 is_aligned() 或正确处理位偏移
     */
    const uint8_t* ptr() const {
        return current_ptr;
    }

    /**
     * @brief 计算读取指定字节数时的缺口
     * @param count 需要读取的字节数
     * @return 缺少的字节数，0 表示数据充足
     */
    size_t missing_bytes_for_read(size_t count) const {
        size_t extra = (bit_offset > 0) ? 1u : 0u;
        const uint8_t* required_end = current_ptr + count + extra;
        if (required_end <= end_ptr) {
            return 0;
        }
        return static_cast<size_t>(required_end - end_ptr);
    }

    // -------------------------------------------------------------------------
    // 状态变更方法
    // -------------------------------------------------------------------------

    /**
     * @brief 对齐到字节边界
     *
     * 如果当前有位偏移（bit_offset > 0），跳过当前字节的剩余位，
     * 移动到下一个字节的起始位置。
     *
     * 使用场景：位域读取完毕后，需要读取字节类型数据前调用。
     */
    void align() {
        if (bit_offset != 0) {
            current_ptr += 1;
            bit_offset = 0;
        }
    }

    /**
     * @brief 前进指定字节数
     * @param count 要跳过的字节数
     * @pre 调用前应确保 is_aligned() == true，否则可能导致数据错位
     * @post bit_offset 将被重置为 0
     */
    void advance_bytes(size_t count) {
        current_ptr += count;
        bit_offset = 0;
    }

    /**
     * @brief 前进指定位数
     * @param count 要跳过的位数
     *
     * 自动处理跨字节边界的情况。例如：
     * - 当前 bit_offset=3，前进 10 位 → current_ptr += 1, bit_offset = 5
     */
    void advance_bits(size_t count) {
        size_t total_bits = bit_offset + count;
        current_ptr += total_bits / 8;
        bit_offset = static_cast<uint8_t>(total_bits % 8);
    }
};

// ============================================================================
// Raw 层序列化结果结构体
// ============================================================================

/**
 * @brief Raw 层序列化操作的返回结果
 *
 * 设计原则：
 * - POD 类型，可高效拷贝（约 24 字节）
 * - 成功时 bytes_written 表示实际写入的字节数
 * - 失败时 bytes_written 表示失败前已写入的字节数（便于回滚或调试）
 *
 * 典型用法：
 * @code
 * uint8_t buffer[256];
 * RawSerializeContext ctx(buffer, sizeof(buffer));
 * RawSerializeResult r = message.serialize_to(ctx);
 * if (r.is_success()) {
 *     send(buffer, r.bytes_written);
 * } else {
 *     // 处理错误，查看 r.code 和 r.message
 * }
 * @endcode
 */
struct RawSerializeResult {
    ErrorCode code;         ///< 错误码，Success 表示成功
    size_t bytes_written;   ///< 已写入的字节数（成功/失败均有效）
    const char* message;    ///< 可选的错误详情（静态字符串，无需释放）

    /**
     * @brief 默认构造函数，初始化为成功状态
     */
    RawSerializeResult()
        : code(ErrorCode::Success),
          bytes_written(0),
          message(nullptr) {}

    /**
     * @brief 显式构造函数，用于创建错误结果
     * @param ec 错误码
     * @param msg 错误消息（可选，必须是静态字符串）
     */
    explicit RawSerializeResult(ErrorCode ec, const char* msg = nullptr)
        : code(ec),
          bytes_written(0),
          message(msg) {}

    /**
     * @brief 判断操作是否成功
     * @return true 表示成功，false 表示失败
     */
    bool is_success() const {
        return code == ErrorCode::Success;
    }

    /**
     * @brief 创建成功结果
     * @param written 本次序列化写入的字节数
     * @return 成功状态的 RawSerializeResult
     */
    static RawSerializeResult success(size_t written) {
        RawSerializeResult r;
        r.bytes_written = written;
        return r;
    }

    /**
     * @brief 创建失败结果
     * @param ec 错误码
     * @param msg 错误消息（可选）
     * @return 失败状态的 RawSerializeResult
     */
    static RawSerializeResult failure(ErrorCode ec, const char* msg = nullptr) {
        return RawSerializeResult(ec, msg);
    }
};

// ============================================================================
// Raw 层序列化上下文结构体
// ============================================================================

/**
 * @brief Raw 层序列化上下文，维护二进制数据流的写入状态
 *
 * 设计原则：
 * - 使用指针游标而非 base+offset 索引，减少运行时计算
 * - 支持位级别操作（bit_offset）
 * - 采用严格对齐策略：字节级操作必须在字节边界执行
 *
 * 重要约定：
 * - 整数、浮点、字符串等字节级操作前，必须确保 is_aligned() == true
 * - 位操作（如写入 3 bits）后，如需进行字节操作，必须先调用 align()
 * - 违反对齐约定将导致数据写入错误
 *
 * 典型用法：
 * @code
 * uint8_t buffer[256];
 * RawSerializeContext ctx(buffer, sizeof(buffer), ByteOrder::Big);
 *
 * uint16_t value = 0x1234;
 * if (ctx.can_write(2)) {
 *     write_with_byte_order(ctx.ptr(), value, ctx.byte_order);
 *     ctx.advance_bytes(2);
 * }
 * @endcode
 */
struct RawSerializeContext {
    uint8_t* start_ptr;     ///< 缓冲区起始地址（不变）
    uint8_t* current_ptr;   ///< 当前写入位置（游标）
    uint8_t* end_ptr;       ///< 缓冲区结束地址（不变，指向最后一个字节的下一位置）
    uint8_t bit_offset;     ///< 当前位偏移 (0-7)，0 表示字节对齐
    ByteOrder byte_order;   ///< 输出数据的字节序

    /**
     * @brief 构造函数
     * @param buf 输出缓冲区指针
     * @param len 缓冲区长度（字节）
     * @param order 字节序（默认大端）
     */
    RawSerializeContext(uint8_t* buf, size_t len, ByteOrder order = ByteOrder::Big)
        : start_ptr(buf),
          current_ptr(buf),
          end_ptr(buf + len),
          bit_offset(0),
          byte_order(order) {}

    // -------------------------------------------------------------------------
    // 状态查询方法
    // -------------------------------------------------------------------------

    /**
     * @brief 获取剩余可写空间
     * @return 从当前位置到缓冲区末尾的字节数
     */
    size_t remaining_space() const {
        return static_cast<size_t>(end_ptr - current_ptr);
    }

    /**
     * @brief 获取已写入的字节数
     * @return 从起始位置到当前位置的字节数
     * @note 不考虑 bit_offset，仅计算完整字节
     */
    size_t written_bytes() const {
        return static_cast<size_t>(current_ptr - start_ptr);
    }

    /**
     * @brief 检查是否有足够空间写入指定字节数
     * @param count 需要写入的字节数
     * @return true 表示空间足够，false 表示空间不足
     * @note 如果当前有位偏移，会额外计算 1 字节的需求
     */
    bool can_write(size_t count) const {
        size_t extra = (bit_offset > 0) ? 1u : 0u;
        return (current_ptr + count + extra) <= end_ptr;
    }

    /**
     * @brief 检查当前是否处于字节对齐状态
     * @return true 表示字节对齐（bit_offset == 0），false 表示有位偏移
     */
    bool is_aligned() const {
        return bit_offset == 0;
    }

    /**
     * @brief 获取当前写入位置的指针
     * @return 指向当前字节的指针
     * @warning 调用前应确保 is_aligned() 或正确处理位偏移
     */
    uint8_t* ptr() {
        return current_ptr;
    }

    /**
     * @brief 计算写入指定字节数时的空间缺口
     * @param count 需要写入的字节数
     * @return 缺少的字节数，0 表示空间充足
     */
    size_t missing_bytes_for_write(size_t count) const {
        size_t extra = (bit_offset > 0) ? 1u : 0u;
        uint8_t* required_end = current_ptr + count + extra;
        if (required_end <= end_ptr) {
            return 0;
        }
        return static_cast<size_t>(required_end - end_ptr);
    }

    // -------------------------------------------------------------------------
    // 状态变更方法
    // -------------------------------------------------------------------------

    /**
     * @brief 对齐到字节边界
     *
     * 如果当前有位偏移（bit_offset > 0），当前字节的剩余位保持为 0，
     * 移动到下一个字节的起始位置。
     *
     * 使用场景：位域写入完毕后，需要写入字节类型数据前调用。
     */
    void align() {
        if (bit_offset != 0) {
            current_ptr += 1;
            bit_offset = 0;
        }
    }

    /**
     * @brief 前进指定字节数
     * @param count 要跳过的字节数
     * @pre 调用前应确保 is_aligned() == true，否则可能导致数据错位
     * @post bit_offset 将被重置为 0
     */
    void advance_bytes(size_t count) {
        current_ptr += count;
        bit_offset = 0;
    }

    /**
     * @brief 前进指定位数
     * @param count 要跳过的位数
     *
     * 自动处理跨字节边界的情况。例如：
     * - 当前 bit_offset=3，前进 10 位 → current_ptr += 1, bit_offset = 5
     */
    void advance_bits(size_t count) {
        size_t total_bits = bit_offset + count;
        current_ptr += total_bits / 8;
        bit_offset = static_cast<uint8_t>(total_bits % 8);
    }
};

// ============================================================================
// 辅助函数：创建带上下文信息的错误结果
// ============================================================================

/**
 * @brief 创建反序列化错误结果，自动填充已消费字节数
 *
 * 便捷函数，从 Context 中提取当前消费位置，避免手动填充。
 *
 * @param ctx 当前的反序列化上下文
 * @param code 错误码
 * @param message 错误消息（可选）
 * @param needed_bytes 缺少的字节数（仅 InsufficientData 时使用）
 * @return 填充了 bytes_consumed 的 RawDeserializeResult
 */
inline RawDeserializeResult make_deserialize_error(const RawParseContext& ctx,
                                                ErrorCode code,
                                                const char* message = nullptr,
                                                size_t needed_bytes = 0) {
    RawDeserializeResult r(code, message, needed_bytes);
    r.bytes_consumed = ctx.consumed_bytes();
    return r;
}

/**
 * @brief 创建序列化错误结果，自动填充已写入字节数
 *
 * 便捷函数，从 Context 中提取当前写入位置，避免手动填充。
 *
 * @param ctx 当前的序列化上下文
 * @param code 错误码
 * @param message 错误消息（可选）
 * @return 填充了 bytes_written 的 RawSerializeResult
 */
inline RawSerializeResult make_serialize_error(const RawSerializeContext& ctx,
                                            ErrorCode code,
                                            const char* message = nullptr) {
    RawSerializeResult r(code, message);
    r.bytes_written = ctx.written_bytes();
    return r;
}

// ============================================================================
// 字节序转换通用工具函数
// ============================================================================

/**
 * @brief 检测当前系统是否为小端字节序
 *
 * 通过检查一个已知值的内存布局来判断系统字节序。
 * 此函数在运行时执行，结果可被编译器内联优化。
 *
 * @return true 系统为小端序（x86/x64/ARM 等），false 系统为大端序（PowerPC/SPARC 等）
 *
 * @note 原理：将 0x0001 存入 uint16_t，检查低地址字节是否为 0x01
 *       - 小端序：低地址存放低位字节 → 低地址为 0x01
 *       - 大端序：低地址存放高位字节 → 低地址为 0x00
 */
inline bool is_system_little_endian() {
    uint16_t test = 0x0001;
    return *reinterpret_cast<uint8_t*>(&test) == 0x01;
}

/**
 * @brief 反转字节顺序
 *
 * 将任意类型的字节顺序进行反转。支持整数和浮点类型。
 * 例如：0x12345678 → 0x78563412
 *
 * @tparam T 数据类型（整数或浮点数）
 * @param value 输入值
 * @return 字节顺序反转后的值
 *
 * @note 使用 memcpy 确保类型双关（type punning）的安全性，
 *       避免违反严格别名规则（strict aliasing）
 */
template<typename T>
inline T reverse_bytes(T value) {
    uint8_t bytes[sizeof(T)];
    std::memcpy(bytes, &value, sizeof(T));
    
    // 首尾交换，实现字节反转
    for (size_t i = 0; i < sizeof(T) / 2; ++i) {
        std::swap(bytes[i], bytes[sizeof(T) - 1 - i]);
    }
    
    T result;
    std::memcpy(&result, bytes, sizeof(T));
    return result;
}

/**
 * @brief 按指定字节序从缓冲区读取数据
 *
 * 根据指定的字节序从内存中读取多字节数据，并在必要时进行字节序转换。
 *
 * @tparam T 数据类型（整数或浮点数）
 * @param data 源数据缓冲区指针
 * @param order 数据在缓冲区中的字节序
 * @return 转换为系统原生字节序后的值
 *
 * @note 字节序转换规则：
 *       - System: 不转换，直接 memcpy
 *       - Big: 如果系统是小端则反转
 *       - Little: 如果系统是大端则反转
 *       - Reverse: 无条件反转
 */
template<typename T>
inline T read_with_byte_order(const uint8_t* data, ByteOrder order) {
    T value;
    std::memcpy(&value, data, sizeof(T));
    
    // 根据字节序决定是否需要反转
    bool need_swap = false;
    switch (order) {
        case ByteOrder::System:
            need_swap = false;  // 不转换
            break;
        case ByteOrder::Big:
            need_swap = is_system_little_endian();  // 大端数据在小端系统需要反转
            break;
        case ByteOrder::Little:
            need_swap = !is_system_little_endian(); // 小端数据在大端系统需要反转
            break;
        case ByteOrder::Reverse:
            need_swap = true;   // 无条件反转
            break;
    }

    if (need_swap) {
        value = reverse_bytes(value);
    }

    return value;
}

/**
 * @brief 按指定字节序向缓冲区写入数据
 *
 * 将系统原生字节序的数据，按指定的目标字节序写入缓冲区。
 *
 * @tparam T 数据类型（整数或浮点数）
 * @param buffer 目标缓冲区指针
 * @param value 要写入的值（系统原生字节序）
 * @param order 目标字节序
 *
 * @note 与 read_with_byte_order 对称，使用相同的转换规则
 */
template<typename T>
inline void write_with_byte_order(uint8_t* buffer, T value, ByteOrder order) {
    // 根据字节序决定是否需要反转
    bool need_swap = false;
    switch (order) {
        case ByteOrder::System:
            need_swap = false;  // 不转换
            break;
        case ByteOrder::Big:
            need_swap = is_system_little_endian();  // 小端系统写大端数据需要反转
            break;
        case ByteOrder::Little:
            need_swap = !is_system_little_endian(); // 大端系统写小端数据需要反转
            break;
        case ByteOrder::Reverse:
            need_swap = true;   // 无条件反转
            break;
    }

    if (need_swap) {
        value = reverse_bytes(value);
    }

    std::memcpy(buffer, &value, sizeof(T));
}

// ============================================================================
// 通用反序列化函数模板（C++ 模板元编程实现，编译期展开，零运行时开销）
// ============================================================================

/**
 * @brief 反序列化无符号整数
 *
 * 从二进制流中读取指定大小的无符号整数，自动处理字节序转换。
 * 支持 1/2/4/8 字节的无符号整数类型。
 *
 * @tparam T 无符号整数类型（uint8_t, uint16_t, uint32_t, uint64_t）
 * @param ctx 反序列化上下文（会被修改：游标前进）
 * @param out_value 输出参数，存放读取的值
 * @return RawDeserializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true（必须在字节边界）
 * @pre ctx.can_read(sizeof(T)) == true（必须有足够数据）
 *
 * @note 编译期通过 static_assert 确保 T 是无符号类型
 * @note switch-case 在编译期会被优化，不产生运行时分支
 */
template<typename T>
inline RawDeserializeResult deserialize_unsigned_int_generic(RawParseContext& ctx, T& out_value) {
    static_assert(std::is_unsigned<T>::value, "T must be unsigned integer type");
    
    const size_t byte_length = sizeof(T);

    // 1. 对齐检查：字节级操作必须在字节边界
    if (!ctx.is_aligned()) {
        return make_deserialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 数据充足性检查
    if (!ctx.can_read(byte_length)) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for unsigned integer",
            ctx.missing_bytes_for_read(byte_length)
        );
    }

    // 3. 长度合法性检查（理论上不会触发，因为 sizeof(T) <= 8）
    if (byte_length > 8) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InvalidFormat,
            "Unsigned integer byte length too large"
        );
    }

    // 4. 根据字节长度选择对应的读取方式
    const uint8_t* ptr = ctx.ptr();
    T value = 0;
    
    switch (byte_length) {
        case 1:
            // 单字节无需字节序转换
            value = static_cast<T>(*ptr);
            break;
        case 2:
            value = static_cast<T>(read_with_byte_order<uint16_t>(ptr, ctx.byte_order));
            break;
        case 4:
            value = static_cast<T>(read_with_byte_order<uint32_t>(ptr, ctx.byte_order));
            break;
        case 8:
            value = static_cast<T>(read_with_byte_order<uint64_t>(ptr, ctx.byte_order));
            break;
    }
    
    // 5. 更新输出和上下文
    out_value = value;
    ctx.advance_bytes(byte_length);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 反序列化有符号整数
 *
 * 从二进制流中读取指定大小的有符号整数，自动处理字节序转换。
 * 支持 1/2/4/8 字节的有符号整数类型。
 *
 * @tparam T 有符号整数类型（int8_t, int16_t, int32_t, int64_t）
 * @param ctx 反序列化上下文（会被修改：游标前进）
 * @param out_value 输出参数，存放读取的值
 * @return RawDeserializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_read(sizeof(T)) == true
 *
 * @note 单字节使用 memcpy 确保符号扩展正确
 */
template<typename T>
inline RawDeserializeResult deserialize_signed_int_generic(RawParseContext& ctx, T& out_value) {
    static_assert(std::is_signed<T>::value, "T must be signed integer type");
    
    const size_t byte_length = sizeof(T);

    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_deserialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 数据充足性检查
    if (!ctx.can_read(byte_length)) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for signed integer",
            ctx.missing_bytes_for_read(byte_length)
        );
    }

    // 3. 长度合法性检查
    if (byte_length > 8) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InvalidFormat,
            "Signed integer byte length too large"
        );
    }

    // 4. 根据字节长度选择对应的读取方式
    const uint8_t* ptr = ctx.ptr();
    T value = 0;
    
    switch (byte_length) {
        case 1: {
            // 单字节：使用 memcpy 确保符号位正确处理
            int8_t v;
            std::memcpy(&v, ptr, 1);
            value = static_cast<T>(v);
            break;
        }
        case 2:
            value = static_cast<T>(read_with_byte_order<int16_t>(ptr, ctx.byte_order));
            break;
        case 4:
            value = static_cast<T>(read_with_byte_order<int32_t>(ptr, ctx.byte_order));
            break;
        case 8:
            value = static_cast<T>(read_with_byte_order<int64_t>(ptr, ctx.byte_order));
            break;
    }
    
    // 5. 更新输出和上下文
    out_value = value;
    ctx.advance_bytes(byte_length);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 反序列化浮点数
 *
 * 从二进制流中读取浮点数（float 或 double），自动处理字节序转换。
 * 假设浮点数采用 IEEE 754 标准格式。
 *
 * @tparam T 浮点类型（float 为 4 字节，double 为 8 字节）
 * @param ctx 反序列化上下文（会被修改：游标前进）
 * @param out_value 输出参数，存放读取的值
 * @return RawDeserializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_read(sizeof(T)) == true
 *
 * @note IEEE 754 格式在不同字节序系统间传输时，需要进行字节序转换
 */
template<typename T>
inline RawDeserializeResult deserialize_float_generic(RawParseContext& ctx, T& out_value) {
    static_assert(std::is_floating_point<T>::value, "T must be floating point type");
    
    const size_t byte_length = sizeof(T);

    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_deserialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 数据充足性检查
    if (!ctx.can_read(byte_length)) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for float",
            ctx.missing_bytes_for_read(byte_length)
        );
    }

    // 3. 读取并转换字节序
    const uint8_t* ptr = ctx.ptr();
    out_value = read_with_byte_order<T>(ptr, ctx.byte_order);
    
    // 4. 更新上下文
    ctx.advance_bytes(byte_length);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 反序列化 BCD 编码数据
 *
 * BCD（Binary-Coded Decimal）是一种用 4 位二进制表示一个十进制数字的编码。
 * 每个字节包含两个 BCD 数字（高 4 位和低 4 位各一个）。
 *
 * @param ctx 反序列化上下文（会被修改：游标前进）
 * @param out_value 输出参数，存放解码后的数字字符串
 * @param byte_length BCD 数据的字节数（结果字符串长度 = byte_length * 2）
 * @return RawDeserializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_read(byte_length) == true
 *
 * @note 如果遇到非法 BCD 值（nibble > 9），返回 InvalidValue 错误
 *
 * 示例：
 * - 输入字节 0x12 0x34 → 输出字符串 "1234"
 * - 输入字节 0x00 0x99 → 输出字符串 "0099"
 */
inline RawDeserializeResult deserialize_bcd_generic(RawParseContext& ctx, std::string& out_value,
                                                 size_t byte_length) {
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_deserialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 数据充足性检查
    if (!ctx.can_read(byte_length)) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for BCD",
            ctx.missing_bytes_for_read(byte_length)
        );
    }

    // 3. 逐字节解码 BCD
    const uint8_t* ptr = ctx.ptr();
    std::string bcd_str;
    bcd_str.reserve(byte_length * 2);  // 预分配空间，避免多次重新分配
    
    for (size_t i = 0; i < byte_length; ++i) {
        uint8_t byte = ptr[i];
        uint8_t high = (byte >> 4) & 0x0F;  // 高 4 位
        uint8_t low = byte & 0x0F;           // 低 4 位
        
        // BCD 每个 nibble 必须是 0-9
        if (high > 9 || low > 9) {
            return make_deserialize_error(
                ctx,
                ErrorCode::InvalidValue,
                "Invalid BCD value"
            );
        }
        
        bcd_str += ('0' + high);
        bcd_str += ('0' + low);
    }
    
    // 4. 更新输出和上下文
    out_value = bcd_str;
    ctx.advance_bytes(byte_length);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 反序列化字符串
 *
 * 支持两种字符串格式：
 * 1. 定长字符串（length > 0）：读取固定字节数，遇到 '\0' 截断
 * 2. 变长字符串（length == 0）：读取到 '\0' 终止符为止
 *
 * @param ctx 反序列化上下文（会被修改：游标前进）
 * @param out_value 输出参数，存放读取的字符串
 * @param length 字符串长度：0 表示变长（C-style），>0 表示固定长度
 * @param encoding 字符编码（预留参数，当前未实现转换）
 * @return RawDeserializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 *
 * @note 定长字符串：始终消费 length 字节，但输出字符串可能更短（遇到 '\0'）
 * @note 变长字符串：消费内容 + '\0' 共 (strlen + 1) 字节
 * @note encoding 参数预留，当前直接使用原始字节，不进行字符集转换
 */
inline RawDeserializeResult deserialize_string_generic(RawParseContext& ctx, std::string& out_value,
                                                    size_t length, const std::string& encoding) {
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_deserialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    const uint8_t* ptr = ctx.ptr();
    size_t bytes_consumed = 0;

    if (length == 0) {
        // ========== 变长字符串：读取到 '\0' 截止 ==========
        size_t remaining = ctx.remaining_bytes();
        size_t str_len = 0;
        
        // 查找 '\0' 终止符
        while (str_len < remaining && ptr[str_len] != '\0') {
            str_len++;
        }
        
        // 检查是否找到终止符
        if (str_len == remaining) {
            return make_deserialize_error(
                ctx,
                ErrorCode::InvalidFormat,
                "Variable-length string missing null terminator"
            );
        }
        
        // 读取字符串内容（不包含 '\0'）
        out_value.assign(reinterpret_cast<const char*>(ptr), str_len);
        // 消费字符串内容 + '\0' 终止符
        bytes_consumed = str_len + 1;
    } else {
        // ========== 定长字符串：读取固定字节数 ==========
        if (!ctx.can_read(length)) {
            return make_deserialize_error(
                ctx,
                ErrorCode::InsufficientData,
                "Not enough data for fixed-length string",
                ctx.missing_bytes_for_read(length)
            );
        }
        
        // 查找实际内容长度（到第一个 '\0' 或到 length）
        size_t actual_length = 0;
        for (size_t i = 0; i < length; ++i) {
            if (ptr[i] == '\0') {
                break;
            }
            actual_length++;
        }
        
        out_value.assign(reinterpret_cast<const char*>(ptr), actual_length);
        bytes_consumed = length;  // 无论实际内容多长，都消费 length 字节
    }
    
    // TODO: 根据 encoding 进行字符集转换
    // ASCII: 直接使用
    // UTF-8: 验证编码合法性
    // GBK: 转换为内部编码（UTF-8 或宽字符）
    
    // 2. 更新上下文
    ctx.advance_bytes(bytes_consumed);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 反序列化原始字节数组
 *
 * 从二进制流中读取指定长度的原始字节，不进行任何转换。
 * 适用于需要保持原样数据的场景（如校验和、密钥、图像数据等）。
 *
 * @param ctx 反序列化上下文（会被修改：游标前进）
 * @param out_buffer 输出缓冲区指针，必须有足够空间存放 byte_length 字节
 * @param byte_length 要读取的字节数
 * @return RawDeserializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_read(byte_length) == true
 * @pre out_buffer 指向至少 byte_length 字节的有效内存
 *
 * @note byte_length == 0 时直接返回成功，不读取任何数据
 */
inline RawDeserializeResult deserialize_bytes_generic(RawParseContext& ctx, uint8_t* out_buffer,
                                                   size_t byte_length) {
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_deserialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 数据充足性检查
    if (!ctx.can_read(byte_length)) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for bytes",
            ctx.missing_bytes_for_read(byte_length)
        );
    }

    // 3. 零长度快速返回
    if (byte_length == 0) {
        return RawDeserializeResult::success(ctx.consumed_bytes());
    }

    // 4. 拷贝数据
    std::memcpy(out_buffer, ctx.ptr(), byte_length);
    ctx.advance_bytes(byte_length);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 跳过填充字节
 *
 * 在协议中，填充字节（Padding）用于对齐或保留空间。
 * 此函数跳过指定数量的字节，不读取内容。
 *
 * @param ctx 反序列化上下文（会被修改：游标前进）
 * @param byte_length 要跳过的字节数
 * @return RawDeserializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_read(byte_length) == true
 */
inline RawDeserializeResult skip_padding_generic(RawParseContext& ctx, size_t byte_length) {
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_deserialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 数据充足性检查
    if (!ctx.can_read(byte_length)) {
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for padding",
            ctx.missing_bytes_for_read(byte_length)
        );
    }

    // 3. 直接前进，不读取内容
    ctx.advance_bytes(byte_length);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 跳过填充位
 *
 * 在位级别协议中，填充位用于对齐到字节边界或特定位置。
 * 此函数跳过指定数量的位，不读取内容。
 *
 * @param ctx 反序列化上下文（会被修改：游标和位偏移前进）
 * @param bit_count 要跳过的位数
 * @return RawDeserializeResult 操作结果
 *
 * @note 此函数允许在非字节对齐状态下调用
 * @note 跳过后可能处于非字节对齐状态
 */
inline RawDeserializeResult skip_bits_generic(RawParseContext& ctx, size_t bit_count) {
    // 计算剩余可用位数
    // 剩余字节数 * 8 - 已使用的位偏移
    size_t bits_remaining = (ctx.remaining_bytes() * 8);
    if (ctx.bit_offset > 0 && bits_remaining >= ctx.bit_offset) {
        bits_remaining -= ctx.bit_offset;
    }
    
    // 检查是否有足够的位
    if (bit_count > bits_remaining) {
        size_t missing_bits = bit_count - bits_remaining;
        size_t needed_bytes = (missing_bits + 7) / 8;  // 向上取整
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for bit padding",
            needed_bytes
        );
    }
    
    // 直接前进位偏移
    ctx.advance_bits(bit_count);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * @brief 反序列化位域数据
 *
 * 从二进制流中读取指定位数的数据，按 MSB（Most Significant Bit）优先顺序。
 * 支持跨字节边界读取，输出数据左对齐存储在缓冲区中。
 *
 * @param ctx 反序列化上下文（会被修改：游标和位偏移前进）
 * @param out_buffer 输出缓冲区，大小至少为 (bit_count + 7) / 8 字节
 * @param bit_count 要读取的位数
 * @return RawDeserializeResult 操作结果
 *
 * @note 此函数允许在非字节对齐状态下调用
 * @note 输出数据按 MSB 优先，左对齐存储
 *
 * 示例（读取 12 位）：
 * - 源数据：[0xAB, 0xCD]，从 bit_offset=0 开始
 * - 读取：1010 1011 1100（前 12 位）
 * - 输出：[0xAB, 0xC0]（左对齐，低 4 位填 0）
 */
inline RawDeserializeResult deserialize_bits_generic(RawParseContext& ctx, uint8_t* out_buffer,
                                                  size_t bit_count) {
    // 零位快速返回
    if (bit_count == 0) {
        return RawDeserializeResult::success(ctx.consumed_bytes());
    }

    // 1. 计算剩余可用位数
    size_t bits_remaining = (ctx.remaining_bytes() * 8);
    if (ctx.bit_offset > 0 && bits_remaining >= ctx.bit_offset) {
        bits_remaining -= ctx.bit_offset;
    }
    
    // 2. 检查是否有足够的位
    if (bit_count > bits_remaining) {
        size_t missing_bits = bit_count - bits_remaining;
        size_t needed_bytes = (missing_bits + 7) / 8;
        return make_deserialize_error(
            ctx,
            ErrorCode::InsufficientData,
            "Not enough data for bit read",
            needed_bytes
        );
    }

    // 3. 初始化输出缓冲区
    size_t out_bytes = (bit_count + 7) / 8;
    std::memset(out_buffer, 0, out_bytes);

    // 4. 逐位读取（MSB 优先）
    size_t bits_to_read = bit_count;
    const uint8_t* src_ptr = ctx.ptr();
    size_t src_offset = 0;              // 源字节偏移
    uint8_t src_bit = ctx.bit_offset;   // 源位偏移 (0-7)
    size_t dst_offset = 0;              // 目标字节偏移
    uint8_t dst_bit = 0;                // 目标位偏移 (0-7)

    while (bits_to_read > 0) {
        // 读取源位：MSB 在位 7，LSB 在位 0
        uint8_t src_byte = src_ptr[src_offset];
        uint8_t bit = (src_byte >> (7 - src_bit)) & 0x01;
        
        // 写入目标位
        if (bit) {
            out_buffer[dst_offset] |= (1 << (7 - dst_bit));
        }

        // 前进源位置
        src_bit++;
        if (src_bit == 8) {
            src_bit = 0;
            src_offset++;
        }

        // 前进目标位置
        dst_bit++;
        if (dst_bit == 8) {
            dst_bit = 0;
            dst_offset++;
        }

        bits_to_read--;
    }

    // 5. 更新上下文
    ctx.advance_bits(bit_count);
    return RawDeserializeResult::success(ctx.consumed_bytes());
}

// ============================================================================
// 通用序列化函数模板（与反序列化函数对称）
// ============================================================================

/**
 * @brief 序列化无符号整数
 *
 * 将无符号整数按指定字节序写入二进制流。
 * 支持 1/2/4/8 字节的无符号整数类型。
 *
 * @tparam T 无符号整数类型（uint8_t, uint16_t, uint32_t, uint64_t）
 * @param ctx 序列化上下文（会被修改：游标前进）
 * @param value 要写入的值
 * @return RawSerializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true（必须在字节边界）
 * @pre ctx.can_write(sizeof(T)) == true（必须有足够空间）
 */
template<typename T>
inline RawSerializeResult serialize_unsigned_int_generic(RawSerializeContext& ctx, T value) {
    static_assert(std::is_unsigned<T>::value, "T must be unsigned integer type");

    const size_t byte_length = sizeof(T);

    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_serialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 空间检查
    if (!ctx.can_write(byte_length)) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for unsigned integer"
        );
    }

    // 3. 长度合法性检查
    if (byte_length > 8) {
        return make_serialize_error(
            ctx,
            ErrorCode::InvalidFormat,
            "Unsigned integer byte length too large"
        );
    }

    // 4. 根据字节长度选择写入方式
    uint8_t* ptr = ctx.ptr();

    switch (byte_length) {
        case 1:
            // 单字节无需字节序转换
            *ptr = static_cast<uint8_t>(value);
            break;
        case 2:
            write_with_byte_order(ptr, static_cast<uint16_t>(value), ctx.byte_order);
            break;
        case 4:
            write_with_byte_order(ptr, static_cast<uint32_t>(value), ctx.byte_order);
            break;
        case 8:
            write_with_byte_order(ptr, static_cast<uint64_t>(value), ctx.byte_order);
            break;
    }

    // 5. 更新上下文
    ctx.advance_bytes(byte_length);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 序列化有符号整数
 *
 * 将有符号整数按指定字节序写入二进制流。
 * 支持 1/2/4/8 字节的有符号整数类型。
 *
 * @tparam T 有符号整数类型（int8_t, int16_t, int32_t, int64_t）
 * @param ctx 序列化上下文（会被修改：游标前进）
 * @param value 要写入的值
 * @return RawSerializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_write(sizeof(T)) == true
 */
template<typename T>
inline RawSerializeResult serialize_signed_int_generic(RawSerializeContext& ctx, T value) {
    static_assert(std::is_signed<T>::value, "T must be signed integer type");

    const size_t byte_length = sizeof(T);

    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_serialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 空间检查
    if (!ctx.can_write(byte_length)) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for signed integer"
        );
    }

    // 3. 长度合法性检查
    if (byte_length > 8) {
        return make_serialize_error(
            ctx,
            ErrorCode::InvalidFormat,
            "Signed integer byte length too large"
        );
    }

    // 4. 根据字节长度选择写入方式
    uint8_t* ptr = ctx.ptr();

    switch (byte_length) {
        case 1: {
            // 单字节：使用 memcpy 确保正确写入
            int8_t v = static_cast<int8_t>(value);
            std::memcpy(ptr, &v, 1);
            break;
        }
        case 2:
            write_with_byte_order(ptr, static_cast<int16_t>(value), ctx.byte_order);
            break;
        case 4:
            write_with_byte_order(ptr, static_cast<int32_t>(value), ctx.byte_order);
            break;
        case 8:
            write_with_byte_order(ptr, static_cast<int64_t>(value), ctx.byte_order);
            break;
    }

    // 5. 更新上下文
    ctx.advance_bytes(byte_length);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 序列化浮点数
 *
 * 将浮点数按指定字节序写入二进制流。
 * 假设目标采用 IEEE 754 标准格式。
 *
 * @tparam T 浮点类型（float 为 4 字节，double 为 8 字节）
 * @param ctx 序列化上下文（会被修改：游标前进）
 * @param value 要写入的值
 * @return RawSerializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_write(sizeof(T)) == true
 */
template<typename T>
inline RawSerializeResult serialize_float_generic(RawSerializeContext& ctx, T value) {
    static_assert(std::is_floating_point<T>::value, "T must be floating point type");

    const size_t byte_length = sizeof(T);

    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_serialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 空间检查
    if (!ctx.can_write(byte_length)) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for float"
        );
    }

    // 3. 写入并转换字节序
    uint8_t* ptr = ctx.ptr();
    write_with_byte_order(ptr, value, ctx.byte_order);

    // 4. 更新上下文
    ctx.advance_bytes(byte_length);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 序列化 BCD 编码数据
 *
 * 将数字字符串编码为 BCD 格式写入二进制流。
 * 如果字符串长度不足，在高位填充 '0'。
 *
 * @param ctx 序列化上下文（会被修改：游标前进）
 * @param value 数字字符串（只能包含 '0'-'9'）
 * @param byte_length 目标 BCD 数据的字节数
 * @return RawSerializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_write(byte_length) == true
 * @pre value.length() <= byte_length * 2
 *
 * 示例：
 * - value="1234", byte_length=2 → 输出 [0x12, 0x34]
 * - value="34", byte_length=2 → 输出 [0x00, 0x34]（高位填充 0）
 */
inline RawSerializeResult serialize_bcd_generic(RawSerializeContext& ctx, const std::string& value,
                                             size_t byte_length) {
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_serialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 空间检查
    if (!ctx.can_write(byte_length)) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for BCD"
        );
    }

    // 3. 长度检查：每字节 2 位数字
    size_t required_digits = byte_length * 2;
    if (value.length() > required_digits) {
        return make_serialize_error(
            ctx,
            ErrorCode::InvalidValue,
            "BCD string too long"
        );
    }

    // 4. 填充前导零使长度对齐
    std::string padded_value = value;
    while (padded_value.length() < required_digits) {
        padded_value = "0" + padded_value;
    }

    // 5. 逐字节编码 BCD
    uint8_t* ptr = ctx.ptr();

    for (size_t i = 0; i < byte_length; ++i) {
        char high_char = padded_value[i * 2];
        char low_char = padded_value[i * 2 + 1];

        // 验证字符合法性
        if (high_char < '0' || high_char > '9' || low_char < '0' || low_char > '9') {
            return make_serialize_error(
                ctx,
                ErrorCode::InvalidValue,
                "Invalid BCD character"
            );
        }

        // 编码：高 4 位 + 低 4 位
        uint8_t high = high_char - '0';
        uint8_t low = low_char - '0';
        ptr[i] = (high << 4) | low;
    }

    // 6. 更新上下文
    ctx.advance_bytes(byte_length);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 序列化字符串
 *
 * 支持两种字符串格式：
 * 1. 定长字符串（fixed_length > 0）：写入固定字节数，不足补 '\0'，超长截断
 * 2. 变长字符串（fixed_length == 0）：写入内容 + '\0' 终止符
 *
 * @param ctx 序列化上下文（会被修改：游标前进）
 * @param value 要写入的字符串
 * @param fixed_length 固定长度：0 表示变长（C-style），>0 表示固定长度
 * @param encoding 字符编码（预留参数，当前未实现转换）
 * @return RawSerializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 *
 * @note encoding 参数预留，当前直接写入原始字节，不进行字符集转换
 */
inline RawSerializeResult serialize_string_generic(RawSerializeContext& ctx, const std::string& value,
                                                size_t fixed_length, const std::string& encoding) {
    // TODO: 根据 encoding 进行字符集转换
    // ASCII: 直接使用
    // UTF-8: 直接使用（假设输入已是UTF-8）
    // GBK: 从内部编码转换为 GBK
    
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_serialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    uint8_t* ptr = ctx.ptr();
    size_t bytes_written = 0;
    
    if (fixed_length == 0) {
        // ========== 变长字符串：写入内容 + '\0' 终止符 ==========
        size_t write_length = value.length() + 1;
        
        if (!ctx.can_write(write_length)) {
            return make_serialize_error(
                ctx,
                ErrorCode::BufferOverflow,
                "Not enough space for variable-length string"
            );
        }
        
        std::memcpy(ptr, value.data(), value.length());
        ptr[value.length()] = '\0';  // 添加终止符
        bytes_written = write_length;
    } else {
        // ========== 定长字符串：写入固定字节数 ==========
        if (!ctx.can_write(fixed_length)) {
            return make_serialize_error(
                ctx,
                ErrorCode::BufferOverflow,
                "Not enough space for fixed-length string"
            );
        }
        
        // 计算实际拷贝长度：不足则全部拷贝，超长则截断
        size_t copy_len = (value.length() < fixed_length) ? value.length() : fixed_length;
        std::memcpy(ptr, value.data(), copy_len);
        
        // 填充剩余部分为 '\0'
        if (copy_len < fixed_length) {
            std::memset(ptr + copy_len, 0, fixed_length - copy_len);
        }
        
        bytes_written = fixed_length;
    }

    // 2. 更新上下文
    ctx.advance_bytes(bytes_written);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 序列化原始字节数组
 *
 * 将原始字节数据写入二进制流，不进行任何转换。
 * 适用于需要保持原样数据的场景。
 *
 * @param ctx 序列化上下文（会被修改：游标前进）
 * @param data 源数据指针
 * @param byte_length 要写入的字节数
 * @return RawSerializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_write(byte_length) == true
 *
 * @note byte_length == 0 时直接返回成功，不写入任何数据
 */
inline RawSerializeResult serialize_bytes_generic(RawSerializeContext& ctx, const uint8_t* data,
                                               size_t byte_length) {
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_serialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 空间检查
    if (!ctx.can_write(byte_length)) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for bytes"
        );
    }

    // 3. 零长度快速返回
    if (byte_length == 0) {
        return RawSerializeResult::success(ctx.written_bytes());
    }

    // 4. 拷贝数据
    std::memcpy(ctx.ptr(), data, byte_length);
    ctx.advance_bytes(byte_length);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 写入填充字节
 *
 * 在协议中，填充字节用于对齐或保留空间。
 * 此函数写入指定数量的填充字节。
 *
 * @param ctx 序列化上下文（会被修改：游标前进）
 * @param byte_length 要写入的字节数
 * @param fill_value 填充值（默认 0x00）
 * @return RawSerializeResult 操作结果
 *
 * @pre ctx.is_aligned() == true
 * @pre ctx.can_write(byte_length) == true
 */
inline RawSerializeResult write_padding_generic(RawSerializeContext& ctx, size_t byte_length,
                                             uint8_t fill_value = 0x00) {
    // 1. 对齐检查
    if (!ctx.is_aligned()) {
        return make_serialize_error(ctx, ErrorCode::AlignmentError, "Unaligned byte access");
    }

    // 2. 空间检查
    if (!ctx.can_write(byte_length)) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for padding"
        );
    }

    // 3. 填充数据
    uint8_t* ptr = ctx.ptr();
    std::memset(ptr, fill_value, byte_length);

    // 4. 更新上下文
    ctx.advance_bytes(byte_length);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 序列化位域数据
 *
 * 将指定位数的数据写入二进制流，按 MSB（Most Significant Bit）优先顺序。
 * 支持跨字节边界写入，源数据应左对齐存储。
 *
 * @param ctx 序列化上下文（会被修改：游标和位偏移前进）
 * @param data 源数据缓冲区（数据应左对齐）
 * @param bit_count 要写入的位数
 * @return RawSerializeResult 操作结果
 *
 * @note 此函数允许在非字节对齐状态下调用
 * @note 写入后可能处于非字节对齐状态
 *
 * 示例（写入 12 位）：
 * - 源数据：[0xAB, 0xC0]（左对齐，12 位有效）
 * - 写入：1010 1011 1100（前 12 位）
 */
inline RawSerializeResult serialize_bits_generic(RawSerializeContext& ctx, const uint8_t* data,
                                              size_t bit_count) {
    // 零位快速返回
    if (bit_count == 0) {
        return RawSerializeResult::success(ctx.written_bytes());
    }

    // 1. 计算剩余可用位数
    size_t bits_remaining = (ctx.remaining_space() * 8);
    if (ctx.bit_offset > 0 && bits_remaining >= ctx.bit_offset) {
        bits_remaining -= ctx.bit_offset;
    }
    
    // 2. 空间检查
    if (bit_count > bits_remaining) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for bit write"
        );
    }

    // 3. 逐位写入（MSB 优先）
    size_t bits_to_write = bit_count;
    size_t src_offset = 0;              // 源字节偏移
    uint8_t src_bit = 0;                // 源位偏移 (0-7)
    uint8_t* dst_ptr = ctx.ptr();
    size_t dst_offset = 0;              // 目标字节偏移
    uint8_t dst_bit = ctx.bit_offset;   // 目标位偏移 (0-7)

    while (bits_to_write > 0) {
        // 读取源位
        uint8_t bit = (data[src_offset] >> (7 - src_bit)) & 0x01;
        
        // 写入目标位：1 则置位，0 则清位
        uint8_t* ptr = dst_ptr + dst_offset;
        if (bit) {
            *ptr |= (1 << (7 - dst_bit));
        } else {
            *ptr &= ~(1 << (7 - dst_bit));
        }

        // 前进源位置
        src_bit++;
        if (src_bit == 8) {
            src_bit = 0;
            src_offset++;
        }

        // 前进目标位置
        dst_bit++;
        if (dst_bit == 8) {
            dst_bit = 0;
            dst_offset++;
        }

        bits_to_write--;
    }

    // 4. 更新上下文
    ctx.advance_bits(bit_count);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 写入填充位
 *
 * 在位级别协议中，填充位用于对齐到字节边界或特定位置。
 * 支持跨字节边界写入。
 *
 * @param ctx 序列化上下文（会被修改：游标和位偏移前进）
 * @param bit_count 要写入的位数
 * @param fill_bit 填充值：0 填充 0，非 0 填充 1（默认 0）
 * @return RawSerializeResult 操作结果
 *
 * @note 此函数允许在非字节对齐状态下调用
 * @note 当前实现采用逐位写入，适用于小规模填充
 *       大规模填充可优化为：非对齐部分 + memset + 非对齐部分
 */
inline RawSerializeResult write_padding_bits_generic(RawSerializeContext& ctx, size_t bit_count,
                                                  uint8_t fill_bit = 0) {
    // 1. 计算剩余空间（位）
    size_t bits_remaining = (ctx.remaining_space() * 8);
    if (ctx.bit_offset > 0 && bits_remaining >= ctx.bit_offset) {
        bits_remaining -= ctx.bit_offset;
    }
    
    // 2. 空间检查
    if (bit_count > bits_remaining) {
        return make_serialize_error(
            ctx,
            ErrorCode::BufferOverflow,
            "Not enough space for bit padding"
        );
    }

    // 3. 逐位写入填充值
    // 注：当前采用简单的逐位写入，确保正确性
    // 性能优化留待后续：先处理非对齐部分，memset 中间字节，最后处理剩余非对齐部分
    size_t bits_to_write = bit_count;
    uint8_t fill = fill_bit ? 1 : 0;
    
    uint8_t* base_ptr = ctx.ptr();
    size_t current_offset = 0;
    uint8_t current_bit = ctx.bit_offset;
    
    while (bits_to_write > 0) {
        uint8_t* ptr = base_ptr + current_offset;
        if (fill) {
            *ptr |= (1 << (7 - current_bit));   // 置 1
        } else {
            *ptr &= ~(1 << (7 - current_bit));  // 清 0
        }
        
        current_bit++;
        if (current_bit == 8) {
            current_bit = 0;
            current_offset++;
        }
        bits_to_write--;
    }

    // 4. 更新上下文
    ctx.advance_bits(bit_count);
    return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * @brief 按位模式填充缓冲区
 *
 * 将单字节模式（pattern）按位重复填充到缓冲区中。
 * 这是一个独立的工具函数，不依赖 Context。
 *
 * @param buffer 目标缓冲区，大小至少为 (bit_count + 7) / 8 字节
 * @param bit_count 要填充的位数
 * @param pattern 填充模式（8 位循环）
 *
 * @note 缓冲区会先被清零，然后按 pattern 的位模式填充
 *
 * 示例：
 * - pattern=0xAA (10101010), bit_count=12
 * - 输出：[0xAA, 0xA0]（即 1010 1010 1010）
 */
inline void fill_bits_pattern_generic(uint8_t* buffer, size_t bit_count, uint8_t pattern) {
    // 零位快速返回
    if (bit_count == 0) {
        return;
    }

    // 1. 初始化缓冲区
    size_t total_bytes = (bit_count + 7) / 8;
    std::memset(buffer, 0, total_bytes);

    // 2. 逐位填充
    size_t bits_to_write = bit_count;
    size_t dst_offset = 0;
    uint8_t dst_bit = 0;
    uint8_t pattern_bit = 0;  // 当前使用 pattern 的第几位

    while (bits_to_write > 0) {
        // 从 pattern 中取位（MSB 优先）
        uint8_t bit = (pattern >> (7 - pattern_bit)) & 0x01;
        if (bit) {
            buffer[dst_offset] |= (1 << (7 - dst_bit));
        }

        // 循环使用 pattern 的 8 位
        pattern_bit++;
        if (pattern_bit == 8) {
            pattern_bit = 0;
        }

        // 前进目标位置
        dst_bit++;
        if (dst_bit == 8) {
            dst_bit = 0;
            dst_offset++;
        }

        bits_to_write--;
    }
}

} // namespace protocol_parser

#endif // PROTOCOL_RAW_H
