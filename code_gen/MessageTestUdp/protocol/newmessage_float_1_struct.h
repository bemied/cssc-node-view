
/**
 * NewMessage_float_1_struct.h
 *
 * 大端序下，对浮点数4、8字节进行测试。
 *
 * 业务层（Domain Layer）结构体定义
 * - 对开发者友好的业务结构体
 * - 包含 validWhen 标志、范围校验等业务语义
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#ifndef NEWMESSAGE_FLOAT_1_STRUCT_H
#define NEWMESSAGE_FLOAT_1_STRUCT_H

#include <cstdint>
#include <string>
#include <vector>

namespace protocol_parser {

/**
 * NewMessage_float_1 Domain 结构体
 *
 * 业务层数据结构，包含语义化字段
 */
struct NewMessage_float_1_Result {

  float float_4byte = 0; //

  double float_8byte = 0; //

  NewMessage_float_1_Result() = default;
};

} // namespace protocol_parser

#endif // NEWMESSAGE_FLOAT_1_STRUCT_H
