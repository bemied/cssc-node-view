
/**
 * NewMessage_unsignedInt_9_raw.cpp
 *
 * 协议层（Raw Layer）序列化/反序列化实现
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#include "newmessage_unsignedint_9_raw.h"

namespace protocol_parser {

/**
 * 从反序列化上下文解析数据（核心 API）
 */
RawDeserializeResult
NewMessage_unsignedInt_9_Raw::parse_from(RawParseContext &ctx) {
  if (!ctx.start_ptr) {
    return make_deserialize_error(ctx, ErrorCode::InvalidFormat, "Null buffer");
  }

  // 反序列化字段: unsignedInt_1byte
  {
    RawDeserializeResult r =
        deserialize_unsigned_int_generic<uint8_t>(ctx, unsignedInt_1byte);
    if (!r.is_success()) {
      return r;
    }
  }

  // 反序列化字段: unsignedInt_2byte
  {
    RawDeserializeResult r =
        deserialize_unsigned_int_generic<uint16_t>(ctx, unsignedInt_2byte);
    if (!r.is_success()) {
      return r;
    }
  }

  // 反序列化字段: unsignedInt_4byte
  {
    RawDeserializeResult r =
        deserialize_unsigned_int_generic<uint32_t>(ctx, unsignedInt_4byte);
    if (!r.is_success()) {
      return r;
    }
  }

  // 反序列化字段: unsignedInt_8byte
  {
    RawDeserializeResult r =
        deserialize_unsigned_int_generic<uint64_t>(ctx, unsignedInt_8byte);
    if (!r.is_success()) {
      return r;
    }
  }

  return RawDeserializeResult::success(ctx.consumed_bytes());
}

/**
 * 从二进制缓冲区解析数据（便捷包装）
 */
RawDeserializeResult
NewMessage_unsignedInt_9_Raw::parse_from(const uint8_t *buffer, size_t len,
                                         ByteOrder byte_order) {
  if (!buffer) {
    return RawDeserializeResult(ErrorCode::InvalidFormat, "Null buffer");
  }

  RawParseContext ctx(buffer, len, byte_order);
  return parse_from(ctx);
}

/**
 * 序列化到序列化上下文（核心 API）
 */
RawSerializeResult
NewMessage_unsignedInt_9_Raw::serialize_to(RawSerializeContext &ctx) const {
  if (!ctx.start_ptr) {
    return make_serialize_error(ctx, ErrorCode::InvalidFormat, "Null buffer");
  }

  // 序列化字段: unsignedInt_1byte
  {
    RawSerializeResult r =
        serialize_unsigned_int_generic<uint8_t>(ctx, unsignedInt_1byte);
    if (!r.is_success()) {
      return r;
    }
  }

  // 序列化字段: unsignedInt_2byte
  {
    RawSerializeResult r =
        serialize_unsigned_int_generic<uint16_t>(ctx, unsignedInt_2byte);
    if (!r.is_success()) {
      return r;
    }
  }

  // 序列化字段: unsignedInt_4byte
  {
    RawSerializeResult r =
        serialize_unsigned_int_generic<uint32_t>(ctx, unsignedInt_4byte);
    if (!r.is_success()) {
      return r;
    }
  }

  // 序列化字段: unsignedInt_8byte
  {
    RawSerializeResult r =
        serialize_unsigned_int_generic<uint64_t>(ctx, unsignedInt_8byte);
    if (!r.is_success()) {
      return r;
    }
  }

  return RawSerializeResult::success(ctx.written_bytes());
}

/**
 * 序列化到二进制缓冲区（便捷包装）
 */
RawSerializeResult
NewMessage_unsignedInt_9_Raw::serialize_to(uint8_t *buffer, size_t buffer_size,
                                           ByteOrder byte_order) const {
  if (!buffer) {
    return RawSerializeResult(ErrorCode::InvalidFormat, "Null buffer");
  }

  RawSerializeContext ctx(buffer, buffer_size, byte_order);
  return serialize_to(ctx);
}

} // namespace protocol_parser
