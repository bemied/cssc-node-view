
/**
 * NewMessage_unsignedInt_9_raw.h
 *
 * 小端序下，对无符号整数1、2、4、8字节进行有效条件设置和取值范围测试。
 *
 * 协议层（Raw Layer）结构体定义
 * - 与二进制流 1:1 物理映射
 * - 不包含业务逻辑
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#ifndef NEWMESSAGE_UNSIGNEDINT_9_RAW_H
#define NEWMESSAGE_UNSIGNEDINT_9_RAW_H

#include "protocol_raw.h"
#include <cstdint>
#include <string>
#include <vector>

namespace protocol_parser {

/**
 * NewMessage_unsignedInt_9 Raw 结构体
 *
 * 物理层数据结构，与二进制报文 1:1 映射
 */
struct NewMessage_unsignedInt_9_Raw {

  uint8_t unsignedInt_1byte = 0; //

  uint16_t unsignedInt_2byte = 0; //

  uint32_t unsignedInt_4byte = 0; //

  uint64_t unsignedInt_8byte = 0; //

  NewMessage_unsignedInt_9_Raw() = default;

  /**
   * 从反序列化上下文解析数据（核心 API）
   *
   * @param ctx 反序列化上下文
   * @return 反序列化结果（包含错误码、消费字节数、定位信息等）
   */
  RawDeserializeResult parse_from(RawParseContext &ctx);

  /**
   * 从二进制缓冲区解析数据（便捷包装）
   *
   * @param buffer 二进制数据缓冲区
   * @param len 缓冲区长度
   * @param byte_order 字节序
   * @return 反序列化结果
   */
  RawDeserializeResult parse_from(const uint8_t *buffer, size_t len,
                                  ByteOrder byte_order);

  /**
   * 序列化到序列化上下文（核心 API）
   *
   * @param ctx 序列化上下文
   * @return 序列化结果（包含错误码、写入字节数、定位信息等）
   */
  RawSerializeResult serialize_to(RawSerializeContext &ctx) const;

  /**
   * 序列化到二进制缓冲区（便捷包装）
   *
   * @param buffer 输出缓冲区
   * @param buffer_size 缓冲区大小
   * @param byte_order 字节序
   * @return 序列化结果
   */
  RawSerializeResult serialize_to(uint8_t *buffer, size_t buffer_size,
                                  ByteOrder byte_order) const;
};

} // namespace protocol_parser

#endif // NEWMESSAGE_UNSIGNEDINT_9_RAW_H
