
/**
 * NewMessage_float_1_domain_convert.cpp
 *
 * 业务层（Domain Layer）转换实现
 * - Raw <-> Domain 全局转换函数
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#include "newmessage_float_1_domain_internal.h"

namespace protocol_parser {

/**
 * Raw -> Domain 转换
 */
DomainConvertResult
convert_NewMessage_float_1_from_raw(const NewMessage_float_1_Raw &raw,
                                    NewMessage_float_1_Result &result) {

  {
    // 转换字段: float_4byte
    result.float_4byte = raw.float_4byte;
  }

  {
    // 转换字段: float_8byte
    result.float_8byte = raw.float_8byte;
  }

  // Domain 转换成功
  return DomainConvertResult::success();
}

/**
 * Domain -> Raw 转换
 */
DomainConvertResult
convert_NewMessage_float_1_to_raw(const NewMessage_float_1_Result &result,
                                  NewMessage_float_1_Raw &out_raw) {

  return DomainConvertResult::success();
}

} // namespace protocol_parser
