
/**
 * NewMessage_unsignedInt_9_codec.cpp
 *
 * 协议编解码接口实现
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#include "newmessage_unsignedint_9_codec.h"
#include "newmessage_unsignedint_9_domain_internal.h"

namespace protocol_parser {

/**
 * 一键反序列化 NewMessage_unsignedInt_9
 */
ParseResult
deserialize_NewMessage_unsignedInt_9(const uint8_t *buffer, size_t length,
                                     NewMessage_unsignedInt_9_Result &result,
                                     ByteOrder byte_order) {
  if (!buffer) {
    return ParseResult(ErrorCode::InvalidFormat, 0, "Null buffer");
  }

  // 阶段 1: Raw 层 - 二进制 → Raw 结构体
  NewMessage_unsignedInt_9_Raw raw;
  RawDeserializeResult raw_result = raw.parse_from(buffer, length, byte_order);
  if (!raw_result.is_success()) {
    // Raw 层失败：转换为 Facade 层类型
    return ParseResult(raw_result.code, raw_result.bytes_consumed,
                       raw_result.message);
  }

  // 阶段 2: Domain 层 - Raw 结构体 → Domain 结构体
  DomainConvertResult domain_result =
      convert_NewMessage_unsignedInt_9_from_raw(raw, result);
  if (!domain_result.is_success()) {
    // Domain 层失败：bytes_consumed 仍使用 Raw 层的值（表示解析到哪里）
    return ParseResult(domain_result.code, raw_result.bytes_consumed,
                       domain_result.message);
  }

  // 成功
  return ParseResult::success(raw_result.bytes_consumed);
}

/**
 * 一键序列化 NewMessage_unsignedInt_9
 */
WriteResult serialize_NewMessage_unsignedInt_9(
    const NewMessage_unsignedInt_9_Result &result, uint8_t *buffer,
    size_t buffer_size, ByteOrder byte_order) {
  if (!buffer) {
    return WriteResult(ErrorCode::InvalidFormat, 0, "Null buffer");
  }

  // 阶段 1: Domain 层 - Domain 结构体 → Raw 结构体
  NewMessage_unsignedInt_9_Raw raw{};
  DomainConvertResult domain_result =
      convert_NewMessage_unsignedInt_9_to_raw(result, raw);
  if (!domain_result.is_success()) {
    // Domain 层失败：尚未写入任何字节
    return WriteResult(domain_result.code, 0, domain_result.message);
  }

  // 阶段 2: Raw 层 - Raw 结构体 → 二进制
  RawSerializeResult raw_result =
      raw.serialize_to(buffer, buffer_size, byte_order);
  if (!raw_result.is_success()) {
    // Raw 层失败：返回失败前已写入的字节数
    return WriteResult(raw_result.code, raw_result.bytes_written,
                       raw_result.message);
  }

  // 成功
  return WriteResult::success(raw_result.bytes_written);
}

/**
 * 获取 NewMessage_unsignedInt_9 序列化后的实际大小
 *
 * 根据字段内容动态计算，正确处理变长字段
 */
size_t get_NewMessage_unsignedInt_9_serialized_size(
    const NewMessage_unsignedInt_9_Result &result) {
  size_t size = 0;

  // UnsignedInt: unsignedInt_1byte (1 字节)
  size += 1;

  // UnsignedInt: unsignedInt_2byte (2 字节)
  size += 2;

  // UnsignedInt: unsignedInt_4byte (4 字节)
  size += 4;

  // UnsignedInt: unsignedInt_8byte (8 字节)
  size += 8;

  return size;
}

} // namespace protocol_parser
