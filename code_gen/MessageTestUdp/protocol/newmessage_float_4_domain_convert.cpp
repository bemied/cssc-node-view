
/**
 * NewMessage_float_4_domain_convert.cpp
 *
 * 业务层（Domain Layer）转换实现
 * - Raw <-> Domain 全局转换函数
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#include "newmessage_float_4_domain_internal.h"

namespace protocol_parser {

/**
 * Raw -> Domain 转换
 */
DomainConvertResult
convert_NewMessage_float_4_from_raw(const NewMessage_float_4_Raw &raw,
                                    NewMessage_float_4_Result &result) {

  {
    // 转换字段: float_4byte
    static const std::vector<std::pair<float, float>> float_4byte_ranges = {
        {-10, 50}, {60, 100}};
    if (!validate_multi_range<float>(raw.float_4byte, float_4byte_ranges)) {
      return DomainConvertResult(ErrorCode::RangeViolation,
                                 "Value out of allowed ranges");
    }
    result.float_4byte = raw.float_4byte;
  }

  {
    // 转换字段: float_8byte
    static const std::vector<std::pair<double, double>> float_8byte_ranges = {
        {-100, 200}, {400, 500}};
    if (!validate_multi_range<double>(raw.float_8byte, float_8byte_ranges)) {
      return DomainConvertResult(ErrorCode::RangeViolation,
                                 "Value out of allowed ranges");
    }
    result.float_8byte = raw.float_8byte;
  }

  // Domain 转换成功
  return DomainConvertResult::success();
}

/**
 * Domain -> Raw 转换
 */
DomainConvertResult
convert_NewMessage_float_4_to_raw(const NewMessage_float_4_Result &result,
                                  NewMessage_float_4_Raw &out_raw) {

  return DomainConvertResult::success();
}

} // namespace protocol_parser
