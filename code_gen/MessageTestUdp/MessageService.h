#ifndef MESSAGESERVICE_H
#define MESSAGESERVICE_H

#include <cstdint>
#include <cstddef>
#include <functional>
#include <string>

#include "export.h"
#include "MessageIDs.h"
#include "protocol/newmessage_unsignedint_9_struct.h"
#include "protocol/newmessage_float_1_struct.h"
#include "protocol/newmessage_float_4_struct.h"

/**
 * @file MessageService.h
 *
 * 软件聚合层核心类，提供三个能力：
 * 1. 发送：Domain 结构体 → 完整二进制报文
 * 2. 接收：完整二进制报文 → 解码 → 输出结构体 / 触发回调
 * 3. 回调注册：用户可注册 per-type 业务处理回调
 *
 * 注意：codec 层的 serialize/deserialize 处理的是包含 MessageID 在内的
 *       整条报文，本层不做帧头拆分。
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

namespace protocol_parser {

// ============================================================================
// EncodeResult — encode 返回值
// ============================================================================

/**
 * @brief encode 操作的返回结果
 */
struct EncodeResult {
    bool ok;                ///< 是否成功
    size_t bytes_written;   ///< 成功时写入的字节数
    const char* message;    ///< 失败时的错误详情（静态字符串）

    EncodeResult()
        : ok(false), bytes_written(0), message(nullptr) {}

    EncodeResult(bool ok_, size_t written_, const char* msg_)
        : ok(ok_), bytes_written(written_), message(msg_) {}

    static EncodeResult success(size_t written) {
        return EncodeResult(true, written, nullptr);
    }
};

// ============================================================================
// DecodedMessage — 解码输出容器
// ============================================================================

/**
 * @brief 解码结果容器
 *
 * dispatch 解码后，将结果填充到本结构体中。
 * 使用 msg_id 判断哪个成员有效（仅 msg_id 对应的成员被赋值）。
 */
struct DecodedMessage {
    uint16_t msg_id = 0;

    NewMessage_unsignedInt_9_Result unsignedint9;
    NewMessage_float_1_Result      float1;
    NewMessage_float_4_Result      float4;

    bool is_unsignedint9() const {
        return msg_id == to_id(MessageID::NewMessage_unsignedInt_9);
    }
    bool is_float1() const {
        return msg_id == to_id(MessageID::NewMessage_float_1);
    }
    bool is_float4() const {
        return msg_id == to_id(MessageID::NewMessage_float_4);
    }
};

// ============================================================================
// DispatchResult — dispatch 返回值
// ============================================================================

/**
 * @brief dispatch 操作的返回结果
 */
struct DispatchResult {
    bool ok;                ///< 是否成功
    const char* message;    ///< 失败时的错误详情（静态字符串）
    size_t bytes_consumed;  ///< 消费的字节数
    uint16_t msg_id;        ///< 本次提取到的 msgID
    bool callback_invoked;  ///< 是否触发了用户回调

    DispatchResult()
        : ok(false)
        , message(nullptr)
        , bytes_consumed(0)
        , msg_id(0)
        , callback_invoked(false) {}

    DispatchResult(bool ok_, const char* msg_,
                   size_t consumed_, uint16_t id_, bool cb_invoked_)
        : ok(ok_)
        , message(msg_)
        , bytes_consumed(consumed_)
        , msg_id(id_)
        , callback_invoked(cb_invoked_) {}

    static DispatchResult success(size_t consumed, uint16_t id, bool cb) {
        return DispatchResult(true, nullptr, consumed, id, cb);
    }
};

// ============================================================================
// MessageService — 核心类
// ============================================================================

/**
 * @brief 消息服务核心类
 *
 * 提供编码（encode）、解码分发（dispatch）、回调注册三个核心能力。
 * 与传输层解耦：不包含任何 UDP/TCP/串口 代码。
 *
 * @par 线程安全
 * 本类 **非线程安全**。所有成员函数（encode / dispatch / on_xxx）之间
 * 不进行内部同步。典型使用模式为：
 * - 初始化阶段调用 on_xxx() 注册回调；
 * - 运行阶段在同一线程（或用户自行加锁后）调用 encode() / dispatch()。
 *
 * 若需在多线程环境中使用，调用方须自行保证对同一 MessageService 实例的
 * 互斥访问，例如使用 std::mutex 保护。
 */
class PROTOCOL_CONVERT_API MessageService {
public:
    MessageService();
    ~MessageService();

    // ─────────────────────────────────────────────
    //  发送侧：Domain 结构体 → 完整二进制报文
    // ─────────────────────────────────────────────

    EncodeResult encode(const NewMessage_unsignedInt_9_Result& msg,
                        uint8_t* buffer, size_t buffer_size);

    EncodeResult encode(const NewMessage_float_1_Result& msg,
                        uint8_t* buffer, size_t buffer_size);

    EncodeResult encode(const NewMessage_float_4_Result& msg,
                        uint8_t* buffer, size_t buffer_size);

    // ─────────────────────────────────────────────
    //  接收侧：完整二进制报文 → 解码 → 输出/回调
    // ─────────────────────────────────────────────
    //  库从报文中提取 msgID 进行路由，再将完整报文交给 codec 解码。
    //  decoded 为 nullptr 时：仅触发回调
    //  decoded 不为 nullptr 时：填充结构体（同时也触发回调）

    DispatchResult dispatch(const uint8_t* data, size_t size,
                            DecodedMessage* decoded = nullptr);

    // ─────────────────────────────────────────────
    //  回调注册（可选，Push 通道）
    // ─────────────────────────────────────────────
    //  单回调，后注册覆盖前注册

    void on_unsignedint9(
        std::function<void(const NewMessage_unsignedInt_9_Result&)> cb);

    void on_float1(
        std::function<void(const NewMessage_float_1_Result&)> cb);

    void on_float4(
        std::function<void(const NewMessage_float_4_Result&)> cb);

    /// 未知 msgID 兜底回调
    void on_unknown(
        std::function<void(uint16_t msg_id,
                           const uint8_t* data, size_t size)> cb);

    /// 解码失败兜底回调
    void on_decode_error(
        std::function<void(uint16_t msg_id,
                           const std::string& reason)> cb);

private:
    // ── msgID 提取（仅用于路由） ──
    MessageID extract_msg_id(const uint8_t* data, size_t size) const;

    // ── 回调存储 ──
    std::function<void(const NewMessage_unsignedInt_9_Result&)> m_cb_unsignedint9;
    std::function<void(const NewMessage_float_1_Result&)>       m_cb_float1;
    std::function<void(const NewMessage_float_4_Result&)>       m_cb_float4;
    std::function<void(uint16_t, const uint8_t*, size_t)>       m_cb_unknown;
    std::function<void(uint16_t, const std::string&)>           m_cb_decode_error;
};

} // namespace protocol_parser

#endif // MESSAGESERVICE_H
