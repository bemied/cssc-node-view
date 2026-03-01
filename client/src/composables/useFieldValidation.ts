/**
 * 字段验证相关逻辑
 * 提供字段必填项校验和错误格式化功能
 */

/**
 * 字段类型定义（简化版，仅包含验证所需字段）
 */
interface PacketField {
  type: string;
  fields?: PacketField[];
  cases?: Record<string, any>;
  [key: string]: any;
}

/**
 * 验证错误接口
 */
export interface ValidationError {
  field_name: string;
  fieldType: string;
  missingFields: string[];
  path: string;
}

/**
 * MessageId 字段信息
 */
interface MessageIdFieldInfo {
  field_name: string;
  path: string;
}

/**
 * 递归统计所有 MessageId 类型字段
 * @param {PacketField[]} fields - 字段列表
 * @param {string} parentPath - 父字段路径
 * @returns {MessageIdFieldInfo[]} MessageId 字段信息列表
 */
function collectMessageIdFields(fields: PacketField[], parentPath: string = ''): MessageIdFieldInfo[] {
  const result: MessageIdFieldInfo[] = [];

  if (!Array.isArray(fields)) return result;

  fields.forEach((field, index) => {
    const field_name = field.field_name || `[${index}]`;
    const currentPath = parentPath ? `${parentPath}.${field_name}` : field_name;

    // 如果是 MessageId 类型，记录
    if (field.type === 'MessageId') {
      result.push({ field_name, path: currentPath });
    }

    // 递归检查子字段
    if (field.fields && Array.isArray(field.fields)) {
      result.push(...collectMessageIdFields(field.fields, currentPath));
    }

    // 递归检查 Command 的 cases
    if (field.type === 'Command' && field.cases) {
      Object.entries(field.cases).forEach(([caseKey, caseValue]: [string, any]) => {
        if (caseValue && caseValue.fields) {
          result.push(...collectMessageIdFields(caseValue.fields, `${currentPath}.cases[${caseKey}]`));
        }
      });
    }
  });

  return result;
}

/**
 * 校验字段必填项
 * 根据协议规范检查每个字段的必填属性是否已填写
 * @param {PacketField[]} fields - 字段列表
 * @param {string} parentPath - 父字段路径
 * @returns {ValidationError[]} 校验错误列表
 */
export function validateFields(fields: PacketField[], parentPath: string = ''): ValidationError[] {
  const errorList: ValidationError[] = [];

  if (!Array.isArray(fields)) return errorList;

  fields.forEach((field, index) => {
    const field_name = field.field_name;
    const currentPath = parentPath ? `${parentPath}.${field_name || `[${index}]`}` : (field_name || `[${index}]`);
    const missingFields: string[] = [];

    // 通用必填项：field_name（除了 Padding/Reserved）
    if (!['Padding', 'Reserved'].includes(field.type) && !field_name) {
      missingFields.push('字段名称(field_name)');
    }

    // 根据字段类型检查特定必填项
    switch (field.type) {
      case 'SignedInt':
      case 'UnsignedInt':
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        } else if (typeof field.byte_length === 'number' && field.byte_length < 0) {
          missingFields.push('字节长度(byte_length)不能为负数');
        } else if (field.byte_length !== undefined && ![1, 2, 4, 8].includes(field.byte_length)) {
          missingFields.push('字节长度(byte_length)必须为1、2、4、8之一');
        }
        if (field.default_value !== undefined && field.default_value !== null && field.default_value !== '' && typeof field.default_value !== 'number') {
          missingFields.push('默认值必须为数字');
        }
        break;

      case 'MessageId':
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        } else if (typeof field.byte_length === 'number' && field.byte_length < 0) {
          missingFields.push('字节长度(byte_length)不能为负数');
        } else if (field.byte_length !== undefined && ![1, 2, 4, 8].includes(field.byte_length)) {
          missingFields.push('字节长度(byte_length)必须为1、2、4、8之一');
        }
        if (!field.base_type) {
          missingFields.push('数据类型(base_type)');
        }
        if (field.message_id_value === undefined || field.message_id_value === null) {
          missingFields.push('报文标识值(message_id_value)');
        }
        break;

      case 'Float':
        if (!field.precision) {
          missingFields.push('数据精度(precision)');
        }
        if (field.default_value !== undefined && field.default_value !== null && field.default_value !== '' && typeof field.default_value !== 'number') {
          missingFields.push('默认值必须为数字');
        }
        break;

      case 'Bcd':
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        }
        if (field.default_value !== undefined && field.default_value !== null && typeof field.default_value !== 'string') {
          missingFields.push('默认值必须为字符串');
        }
        break;

      case 'Timestamp':
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        }
        if (!field.unit) {
          missingFields.push('时间单位(unit)');
        }
        break;

      case 'String':
        if (field.length === undefined || field.length === null) {
          missingFields.push('字段长度(length)');
        }
        break;

      case 'Bitfield':
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        }
        if (!field.sub_fields || !Array.isArray(field.sub_fields) || field.sub_fields.length === 0) {
          missingFields.push('子字段(sub_fields)');
        } else {
          field.sub_fields.forEach((subField: any, subIdx: number) => {
            const subMissing: string[] = [];
            if (!subField.name) subMissing.push('name');
            if (subField.start_bit === undefined || subField.start_bit === null) subMissing.push('start_bit');
            if (subField.end_bit === undefined || subField.end_bit === null) subMissing.push('end_bit');
            if (subMissing.length > 0) {
              errorList.push({
                field_name: subField.name || `sub_fields[${subIdx}]`,
                fieldType: 'Bitfield.subField',
                missingFields: subMissing,
                path: `${currentPath}.sub_fields[${subIdx}]`
              });
            }
          });
        }
        break;

      case 'Encode':
        if (!field.base_type) {
          missingFields.push('基础类型(base_type)');
        }
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        }
        if (!field.maps || !Array.isArray(field.maps) || field.maps.length === 0) {
          missingFields.push('值映射表(maps)');
        }
        break;

      case 'Struct':
        if (!field.fields || !Array.isArray(field.fields) || field.fields.length === 0) {
          missingFields.push('子字段(fields)');
        } else {
          const childErrors = validateFields(field.fields, currentPath);
          errorList.push(...childErrors);
        }
        break;

      case 'Array': {
        const hasCount = field.count !== undefined && field.count !== null;
        const hasCountFromField = !!field.count_from_field;
        const hasBytesInTrailer = field.bytes_in_trailer !== undefined && field.bytes_in_trailer !== null;
        const selectedCount = [hasCount, hasCountFromField, hasBytesInTrailer].filter(Boolean).length;
        if (selectedCount === 0) {
          missingFields.push('长度定义(count/count_from_field/bytes_in_trailer 必须选择一个)');
        } else if (selectedCount > 1) {
          missingFields.push('长度定义冲突(count/count_from_field/bytes_in_trailer 只能选择一个)');
        }
        if (!field.element && (!field.fields || field.fields.length === 0)) {
          missingFields.push('元素定义(element)');
        }
        if (field.fields && Array.isArray(field.fields) && field.fields.length > 0) {
          const childErrors = validateFields(field.fields, `${currentPath}.element`);
          errorList.push(...childErrors);
        }
        break;
      }

      case 'Command':
        if (!field.base_type) {
          missingFields.push('基础类型(base_type)');
        }
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        }
        if (!field.cases || Object.keys(field.cases).length === 0) {
          missingFields.push('分支定义(cases)');
        } else {
          Object.entries(field.cases).forEach(([caseKey, caseValue]: [string, any]) => {
            if (caseValue && caseValue.fields) {
              const childErrors = validateFields(caseValue.fields, `${currentPath}.cases[${caseKey}]`);
              errorList.push(...childErrors);
            }
          });
        }
        break;

      case 'Padding':
      case 'Reserved': {
        const hasByteLength = field.byte_length !== undefined && field.byte_length !== null;
        const hasBitLength = field.bit_length !== undefined && field.bit_length !== null;
        if (!hasByteLength && !hasBitLength) {
          missingFields.push('长度定义(byte_length/bit_length 二选一)');
        }
        break;
      }

      case 'Checksum':
        if (!field.algorithm) {
          missingFields.push('校验算法(algorithm)');
        }
        if (field.byte_length === undefined || field.byte_length === null) {
          missingFields.push('字节长度(byte_length)');
        }
        break;
    }

    // 验证有效性条件
    if (field.valid_when) {
      const fieldRef = field.valid_when.field;
      const valueRef = field.valid_when.value;
      const hasField = typeof fieldRef === 'string' && fieldRef.trim() !== '';
      const hasValue = valueRef !== undefined && valueRef !== null && valueRef !== '' &&
        !(typeof valueRef === 'number' && Number.isNaN(valueRef));

      if (hasField && !hasValue) {
        missingFields.push('有效性条件的引用字段值(valid_when.value)');
      }
      if (hasValue && !hasField) {
        missingFields.push('有效性条件的引用字段名称(valid_when.field)');
      }
    }

    if (missingFields.length > 0) {
      errorList.push({
        field_name: field_name || `[${index}]`,
        fieldType: field.type,
        missingFields,
        path: currentPath
      });
    }
  });

  // 根级别验证：检查 MessageId 字段数量（一个报文中最多只能有1个 MessageId）
  if (parentPath === '') {
    const messageIdFields = collectMessageIdFields(fields);
    if (messageIdFields.length > 1) {
      const fieldPaths = messageIdFields.map(f => f.path).join(', ');
      errorList.push({
        field_name: 'MessageId',
        fieldType: 'PacketRule',
        missingFields: [`一个报文中最多只能有1个报文标识(MessageId)字段，当前有${messageIdFields.length}个: ${fieldPaths}`],
        path: '报文规则'
      });
    }
  }

  return errorList;
}

/**
 * 格式化校验错误信息
 * @param {ValidationError[]} errors - 校验错误列表
 * @returns {string} 格式化后的错误信息字符串
 */
export function formatValidationErrors(errors: ValidationError[]): string {
  if (errors.length === 0) return '';

  const lines = errors.map(err => {
    const location = err.path || err.field_name;
    return `• ${location} (${err.fieldType}): 缺少 ${err.missingFields.join(', ')}`;
  });

  return lines.join('\n');
}
