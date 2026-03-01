
/**
 * NewMessage_unsignedInt_9_domain_convert.cpp
 *
 * 业务层（Domain Layer）转换实现
 * - Raw <-> Domain 全局转换函数
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#include "newmessage_unsignedint_9_domain_internal.h"

namespace protocol_parser {

/**
 * Raw -> Domain 转换
 */
DomainConvertResult convert_NewMessage_unsignedInt_9_from_raw(
    const NewMessage_unsignedInt_9_Raw &raw,
    NewMessage_unsignedInt_9_Result &result) {

  {
    // 转换字段: unsignedInt_1byte
    // 无 validWhen 条件，直接转换
    // 范围校验
    // 多范围校验
    static const std::vector<std::pair<uint8_t, uint8_t>>
        unsignedInt_1byte_ranges = {{0, 50}, {100, 120}};
    if (!validate_multi_range<uint8_t>(raw.unsignedInt_1byte,
                                       unsignedInt_1byte_ranges)) {
      return DomainConvertResult(ErrorCode::RangeViolation,
                                 "Value out of allowed ranges");
    }
    result.unsignedInt_1byte = raw.unsignedInt_1byte;
  }

  {
    // 转换字段: unsignedInt_2byte
    // 应用 validWhen 条件：当 unsignedInt_1byte == 2 时有效
    if (raw.unsignedInt_1byte == 2) {
      result.unsignedInt_2byte_valid = true;

      // 范围校验
      // 多范围校验
      static const std::vector<std::pair<uint16_t, uint16_t>>
          unsignedInt_2byte_ranges = {{50, 100}, {200, 220}};
      if (!validate_multi_range<uint16_t>(raw.unsignedInt_2byte,
                                          unsignedInt_2byte_ranges)) {
        return DomainConvertResult(ErrorCode::RangeViolation,
                                   "Value out of allowed ranges");
      }

      result.unsignedInt_2byte = raw.unsignedInt_2byte;
    } else {
      result.unsignedInt_2byte_valid = false;
      result.unsignedInt_2byte = raw.unsignedInt_2byte;
    }
  }

  {
    // 转换字段: unsignedInt_4byte
    // 应用 validWhen 条件：当 unsignedInt_1byte == 4 时有效
    if (raw.unsignedInt_1byte == 4) {
      result.unsignedInt_4byte_valid = true;

      // 范围校验
      // 多范围校验
      static const std::vector<std::pair<uint32_t, uint32_t>>
          unsignedInt_4byte_ranges = {{300, 400}, {500, 1000}};
      if (!validate_multi_range<uint32_t>(raw.unsignedInt_4byte,
                                          unsignedInt_4byte_ranges)) {
        return DomainConvertResult(ErrorCode::RangeViolation,
                                   "Value out of allowed ranges");
      }

      result.unsignedInt_4byte = raw.unsignedInt_4byte;
    } else {
      result.unsignedInt_4byte_valid = false;
      result.unsignedInt_4byte = raw.unsignedInt_4byte;
    }
  }

  {
    // 转换字段: unsignedInt_8byte
    // 应用 validWhen 条件：当 unsignedInt_1byte == 8 时有效
    if (raw.unsignedInt_1byte == 8) {
      result.unsignedInt_8byte_valid = true;

      // 范围校验
      // 多范围校验
      static const std::vector<std::pair<uint64_t, uint64_t>>
          unsignedInt_8byte_ranges = {{200, 400}, {500, 600}};
      if (!validate_multi_range<uint64_t>(raw.unsignedInt_8byte,
                                          unsignedInt_8byte_ranges)) {
        return DomainConvertResult(ErrorCode::RangeViolation,
                                   "Value out of allowed ranges");
      }

      result.unsignedInt_8byte = raw.unsignedInt_8byte;
    } else {
      result.unsignedInt_8byte_valid = false;
      result.unsignedInt_8byte = raw.unsignedInt_8byte;
    }
  }

  // Domain 转换成功
  return DomainConvertResult::success();
}

/**
 * Domain -> Raw 转换
 */
DomainConvertResult convert_NewMessage_unsignedInt_9_to_raw(
    const NewMessage_unsignedInt_9_Result &result,
    NewMessage_unsignedInt_9_Raw &out_raw) {

  {
    // 转换字段: unsignedInt_1byte
    // validWhen 条件不影响数据转换，始终执行转换
    out_raw.unsignedInt_1byte = result.unsignedInt_1byte;
  }

  {
    // 转换字段: unsignedInt_2byte
    // validWhen 条件不影响数据转换，始终执行转换
    out_raw.unsignedInt_2byte = result.unsignedInt_2byte;
  }

  {
    // 转换字段: unsignedInt_4byte
    // validWhen 条件不影响数据转换，始终执行转换
    out_raw.unsignedInt_4byte = result.unsignedInt_4byte;
  }

  {
    // 转换字段: unsignedInt_8byte
    // validWhen 条件不影响数据转换，始终执行转换
    out_raw.unsignedInt_8byte = result.unsignedInt_8byte;
  }

  return DomainConvertResult::success();
}

} // namespace protocol_parser
