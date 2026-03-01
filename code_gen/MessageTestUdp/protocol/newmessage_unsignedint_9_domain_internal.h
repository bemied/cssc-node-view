
/**
 * NewMessage_unsignedInt_9_domain_internal.h
 *
 * 小端序下，对无符号整数1、2、4、8字节进行有效条件设置和取值范围测试。
 *
 * Domain 层内部转换函数声明（Raw <-> Domain）
 * - 全局函数，供 Facade 层内部调用
 * - 终端用户不应直接使用本头文件
 *
 * 警告：本文件由代码生成器自动生成，请勿手动修改。
 */

#ifndef NEWMESSAGE_UNSIGNEDINT_9_DOMAIN_INTERNAL_H
#define NEWMESSAGE_UNSIGNEDINT_9_DOMAIN_INTERNAL_H

#include "newmessage_unsignedint_9_raw.h"
#include "newmessage_unsignedint_9_struct.h"
#include "protocol_types.h"

namespace protocol_parser {

/**
 * Raw -> Domain 转换（内部使用）
 *
 * @param raw Raw 结构体（已由 Raw 层解析完成）
 * @param result 输出的 Domain 结构体
 * @return 转换结果（仅包含成功/失败状态，不含字节计数）
 */
DomainConvertResult convert_NewMessage_unsignedInt_9_from_raw(
    const NewMessage_unsignedInt_9_Raw &raw,
    NewMessage_unsignedInt_9_Result &result);

/**
 * Domain -> Raw 转换（内部使用）
 *
 * @param result Domain 结构体
 * @param out_raw 输出的 Raw 结构体
 * @return 转换结果（仅包含成功/失败状态，不含字节计数）
 */
DomainConvertResult convert_NewMessage_unsignedInt_9_to_raw(
    const NewMessage_unsignedInt_9_Result &result,
    NewMessage_unsignedInt_9_Raw &out_raw);

} // namespace protocol_parser

#endif // NEWMESSAGE_UNSIGNEDINT_9_DOMAIN_INTERNAL_H
