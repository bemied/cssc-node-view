#include "MessageService.h"

// ── 内部头文件（不暴露给用户） ──
#include "protocol/protocol_types.h"
#include "protocol/protocol_raw.h"
#include "protocol/newmessage_unsignedint_9_codec.h"
#include "protocol/newmessage_float_1_codec.h"
#include "protocol/newmessage_float_4_codec.h"

/**
 * @file MessageService.cpp
 *
 * 软件聚合层核心类实现。
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

namespace protocol_parser {

// ============================================================================
// 匿名命名空间：dispatch_one 模板辅助（内部使用）
// ============================================================================

namespace {

/**
 * @brief 单类型解码+输出+回调（模板，消除 per-type 重复）
 *
 * @tparam TResult Domain 结构体类型
 * @param msg_id          本次路由到的 msgID（uint16_t）
 * @param data            完整二进制报文指针
 * @param size            报文长度
 * @param deserialize_fn  对应 codec 的反序列化函数指针
 * @param byte_order      字节序
 * @param decoded_member  DecodedMessage 中对应成员的指针
 * @param callback        用户注册的业务回调（可为空）
 * @param error_cb        解码失败兜底回调（可为空）
 * @param decoded         输出容器指针（可为 nullptr）
 * @return DispatchResult
 */
template<typename TResult>
DispatchResult dispatch_one(
    uint16_t msg_id,
    const uint8_t* data, size_t size,
    ParseResult(*deserialize_fn)(const uint8_t*, size_t, TResult&, ByteOrder),
    ByteOrder byte_order,
    TResult DecodedMessage::* decoded_member,
    const std::function<void(const TResult&)>& callback,
    const std::function<void(uint16_t, const std::string&)>& error_cb,
    DecodedMessage* decoded)
{
    TResult result;
    ParseResult pr = deserialize_fn(data, size, result, byte_order);

    if (!pr.is_success()) {
        if (error_cb) {
            std::string reason = pr.message ? pr.message : "deserialize failed";
            error_cb(msg_id, reason);
        }
        return DispatchResult(false, pr.message,
                              pr.bytes_consumed, msg_id, false);
    }

    if (decoded) {
        decoded->msg_id = msg_id;
        decoded->*decoded_member = result;
    }

    bool cb_invoked = false;
    if (callback) {
        callback(result);
        cb_invoked = true;
    }

    return DispatchResult::success(pr.bytes_consumed, msg_id, cb_invoked);
}

} // anonymous namespace

// ============================================================================
// 构造 / 析构
// ============================================================================

MessageService::MessageService() {}
MessageService::~MessageService() {}

// ============================================================================
// msgID 提取（仅用于 dispatch 路由）
// ============================================================================

MessageID MessageService::extract_msg_id(const uint8_t* data,
                                         size_t size) const {
    if (size < 0 + 4) {
        return static_cast<MessageID>(0);
    }
    return static_cast<MessageID>(
        protocol_parser::read_with_byte_order<uint32_t>(
            data + 0, protocol_parser::ByteOrder::Big));
}

// ============================================================================
// encode — Domain 结构体 → 完整二进制报文
// ============================================================================
// codec 的 serialize 已包含 MessageID，直接委托并转换返回类型。

EncodeResult MessageService::encode(
    const NewMessage_unsignedInt_9_Result& msg,
    uint8_t* buffer, size_t buffer_size) {
    WriteResult wr = serialize_NewMessage_unsignedInt_9(
        msg, buffer, buffer_size, ByteOrder::Little);
    return EncodeResult(wr.is_success(), wr.bytes_written, wr.message);
}

EncodeResult MessageService::encode(
    const NewMessage_float_1_Result& msg,
    uint8_t* buffer, size_t buffer_size) {
    WriteResult wr = serialize_NewMessage_float_1(
        msg, buffer, buffer_size, ByteOrder::Big);
    return EncodeResult(wr.is_success(), wr.bytes_written, wr.message);
}

EncodeResult MessageService::encode(
    const NewMessage_float_4_Result& msg,
    uint8_t* buffer, size_t buffer_size) {
    WriteResult wr = serialize_NewMessage_float_4(
        msg, buffer, buffer_size, ByteOrder::Little);
    return EncodeResult(wr.is_success(), wr.bytes_written, wr.message);
}

// ============================================================================
// dispatch — 完整二进制报文 → 提取 msgID 路由 → 解码 → 输出/回调
// ============================================================================

DispatchResult MessageService::dispatch(const uint8_t* data, size_t size,
                                         DecodedMessage* decoded)
{
    if (!data || size == 0) {
        return DispatchResult(false, "data is null or empty",
                              0, 0, false);
    }

    const uint16_t msg_id = static_cast<uint16_t>(extract_msg_id(data, size));

    if (msg_id == 0) {
        return DispatchResult(false, "data too short to extract msgID",
                              0, 0, false);
    }

    switch (msg_id) {
    case to_id(MessageID::NewMessage_unsignedInt_9):
        return dispatch_one(msg_id, data, size,
            deserialize_NewMessage_unsignedInt_9, ByteOrder::Little,
            &DecodedMessage::unsignedint9, m_cb_unsignedint9,
            m_cb_decode_error, decoded);

    case to_id(MessageID::NewMessage_float_1):
        return dispatch_one(msg_id, data, size,
            deserialize_NewMessage_float_1, ByteOrder::Big,
            &DecodedMessage::float1, m_cb_float1,
            m_cb_decode_error, decoded);

    case to_id(MessageID::NewMessage_float_4):
        return dispatch_one(msg_id, data, size,
            deserialize_NewMessage_float_4, ByteOrder::Little,
            &DecodedMessage::float4, m_cb_float4,
            m_cb_decode_error, decoded);

    default:
        if (decoded) {
            decoded->msg_id = msg_id;
        }
        if (m_cb_unknown) {
            m_cb_unknown(msg_id, data, size);
        }
        return DispatchResult(false, "unknown msgID", 0, msg_id, false);
    }
}

// ============================================================================
// 回调注册
// ============================================================================

void MessageService::on_unsignedint9(
    std::function<void(const NewMessage_unsignedInt_9_Result&)> cb) {
    m_cb_unsignedint9 = cb;
}

void MessageService::on_float1(
    std::function<void(const NewMessage_float_1_Result&)> cb) {
    m_cb_float1 = cb;
}

void MessageService::on_float4(
    std::function<void(const NewMessage_float_4_Result&)> cb) {
    m_cb_float4 = cb;
}

void MessageService::on_unknown(
    std::function<void(uint16_t, const uint8_t*, size_t)> cb) {
    m_cb_unknown = cb;
}

void MessageService::on_decode_error(
    std::function<void(uint16_t, const std::string&)> cb) {
    m_cb_decode_error = cb;
}

} // namespace protocol_parser
