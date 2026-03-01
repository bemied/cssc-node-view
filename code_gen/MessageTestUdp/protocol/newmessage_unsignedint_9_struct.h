
/**
 * NewMessage_unsignedInt_9_struct.h
 *
 * 小端序下，对无符号整数1、2、4、8字节进行有效条件设置和取值范围测试。
 *
 * 业务层（Domain Layer）结构体定义
 * - 对开发者友好的业务结构体
 * - 包含 validWhen 标志、范围校验等业务语义
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#ifndef NEWMESSAGE_UNSIGNEDINT_9_STRUCT_H
#define NEWMESSAGE_UNSIGNEDINT_9_STRUCT_H

#include <cstdint>
#include <string>
#include <vector>

namespace protocol_parser {

/**
 * NewMessage_unsignedInt_9 Domain 结构体
 *
 * 业务层数据结构，包含语义化字段
 */
struct NewMessage_unsignedInt_9_Result {

  uint8_t unsignedInt_1byte = 0; //

  uint16_t unsignedInt_2byte = 0;       //
  bool unsignedInt_2byte_valid = false; // unsignedInt_2byte 有效性标志

  uint32_t unsignedInt_4byte = 0;       //
  bool unsignedInt_4byte_valid = false; // unsignedInt_4byte 有效性标志

  uint64_t unsignedInt_8byte = 0;       //
  bool unsignedInt_8byte_valid = false; // unsignedInt_8byte 有效性标志

  NewMessage_unsignedInt_9_Result() = default;
};

} // namespace protocol_parser

#endif // NEWMESSAGE_UNSIGNEDINT_9_STRUCT_H
