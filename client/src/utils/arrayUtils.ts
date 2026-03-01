/**
 * 数组工具函数
 */

/**
 * 规范化包含 ID 字段的列表
 *
 * 功能：
 * - 确保 ID 是有效的正数
 * - 去重（使用 Set）
 * - 支持自定义 ID 字段名
 * - 验证 direction 字段必须是 'input' 或 'output'
 *
 * @param list - 原始列表（可能是非数组）
 * @param id_key - ID 字段名（如 'packet_id'）
 * @returns 规范化后的数组
 * @throws {Error} 当 direction 字段存在且值不是 'input' 或 'output' 时抛出错误
 */
export function normalizeNumberedList<T extends { packet_id: number; direction?: string }>(
  list: any,
  id_key: string = 'packet_id'
): Array<T> {
  const source_list = Array.isArray(list) ? list : [];
  const result: Array<T> = [];
  const seen = new Set<number>();

  for (const item of source_list) {
    // 提取并验证 ID
    const id_number = typeof item?.[id_key] === 'number' ? item[id_key] : Number(item?.[id_key]);

    // 跳过无效 ID
    if (!Number.isFinite(id_number) || id_number <= 0) {
      continue;
    }

    // 跳过重复 ID
    if (seen.has(id_number)) {
      continue;
    }

    // 验证 direction 字段
    if ('direction' in item && item.direction !== undefined) {
      if (item.direction !== 'input' && item.direction !== 'output') {
        throw new Error(`direction 字段值必须是 'input' 或 'output'，当前值: ${item.direction}`);
      }
    }

    // 构建结果项
    const normalized_item: any = {
      ...item,
      [id_key]: id_number,
    };

    seen.add(id_number);
    result.push(normalized_item);
  }

  return result;
}
