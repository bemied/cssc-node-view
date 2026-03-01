#ifndef MESSAGEIDS_H
#define MESSAGEIDS_H

#include <cstdint>

/**
 * @brief 消息ID定义头文件
 *
 * 集中定义所有消息类型的ID，便于统一管理和扩展
 * 使用枚举类确保类型安全
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

namespace protocol_parser {

// ============================================================================
// 消息ID枚举
// ============================================================================

enum class MessageID : uint16_t {
    NewMessage_unsignedInt_9 = 0x1001,
    NewMessage_float_1       = 0x1002,
    NewMessage_float_4       = 0x1003
};

using MessageIDType = uint16_t;

/// 将枚举值转换为 uint16_t，便于在运行时比较和传递
constexpr MessageIDType to_id(MessageID id) {
    return static_cast<MessageIDType>(id);
}

} // namespace protocol_parser

#endif // MESSAGEIDS_H
