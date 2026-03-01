
/**
 * NewMessage_unsignedInt_9_codec.h
 *
 * 小端序下，对无符号整数1、2、4、8字节进行有效条件设置和取值范围测试。
 *
 * 协议编解码接口（Codec）
 * - 包含业务结构体定义（通过 include struct.h）
 * - 提供一键式序列化/反序列化入口
 * - 终端用户只需 include 本文件即可使用全部公开 API
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#ifndef NEWMESSAGE_UNSIGNEDINT_9_CODEC_H
#define NEWMESSAGE_UNSIGNEDINT_9_CODEC_H

#include "newmessage_unsignedint_9_struct.h"
#include "protocol_types.h"
#include <cstddef>
#include <cstdint>

namespace protocol_parser {

/**
 * 一键反序列化 NewMessage_unsignedInt_9
 *
 * 处理流程：
 * Binary Stream → Raw Deserialize → Domain Convert → Business Object
 *
 * @param buffer 二进制数据缓冲区
 * @param length 缓冲区长度
 * @param result 输出的业务对象
 * @return 反序列化结果（包含错误码、消费字节数、定位信息等）
 */
ParseResult
deserialize_NewMessage_unsignedInt_9(const uint8_t *buffer, size_t length,
                                     NewMessage_unsignedInt_9_Result &result,
                                     ByteOrder byte_order = ByteOrder::Little);

/**
 * 一键序列化 NewMessage_unsignedInt_9
 *
 * 处理流程：
 * Business Object → Domain Convert → Raw Serialize → Binary Stream
 *
 * @param result 待序列化的业务对象
 * @param buffer 输出缓冲区
 * @param buffer_size 缓冲区最大长度
 * @return 序列化结果（bytes_written 为实际写入长度）
 */
WriteResult serialize_NewMessage_unsignedInt_9(
    const NewMessage_unsignedInt_9_Result &result, uint8_t *buffer,
    size_t buffer_size, ByteOrder byte_order = ByteOrder::Little);

/**
 * 获取 NewMessage_unsignedInt_9 序列化后的预估大小
 *
 * @param result 待序列化的业务对象
 * @return 预估的字节数
 */
size_t get_NewMessage_unsignedInt_9_serialized_size(
    const NewMessage_unsignedInt_9_Result &result);

} // namespace protocol_parser

#endif // NEWMESSAGE_UNSIGNEDINT_9_CODEC_H
