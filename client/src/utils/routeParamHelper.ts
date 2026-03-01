/**
 * 路由参数辅助工具
 */

import type { LocationQuery } from 'vue-router';

// 有效编辑器类型
export const VALID_EDITOR_TYPES = ['logic', 'protocol', 'flow'] as const;
export type EditorType = typeof VALID_EDITOR_TYPES[number];

// 路由参数映射：每种编辑器类型对应的 ID 参数名
const PARAM_MAP: Record<string, string> = {
  logic: 'systemNodeId',
  protocol: 'protocolAlgorithmId',
  flow: 'logicId',
};

/**
 * 从路径获取编辑器类型：/editor/ide/logic -> 'logic'
 */
export function inferEditorTypeFromPath(path: string): string | undefined {
  const match = path.match(/\/editor\/ide\/([^/?]+)/);
  if (match) {
    const type = match[1];
    if (VALID_EDITOR_TYPES.includes(type as EditorType)) {
      return type;
    }
  }
  return undefined;
}

// 从 query 获取编辑器 ID
function getIdFromQuery(type: string, query: LocationQuery): string | undefined {
  const param_name = PARAM_MAP[type];
  if (param_name) {
    return query[param_name] as string | undefined;
  }
  return undefined;
}

/**
 * 解析路由参数
 */
export function parseEditorParams(
  query: LocationQuery,
  path?: string
): { type: string; id: string } | null {
  const type = inferEditorTypeFromPath(path || '');
  if (!type) return null;

  const id = getIdFromQuery(type, query);
  if (!id) return null;

  return { type, id };
}

/**
 * 构建编辑器路径
 */
export function buildEditorPath(type: string): string {
  return `/editor/ide/${type}`;
}

/**
 * 构建 query 参数
 */
export function buildEditorQuery(
  type: string,
  id: string,
  extra_params?: Record<string, any>
): Record<string, string> {
  const param_name = PARAM_MAP[type] || 'id';
  return {
    [param_name]: id,
    ...extra_params,
  };
}

/**
 * 生成 Tab key（用于唯一标识 Tab）
 * 只根据 ID 参数（systemNodeId 或 protocolAlgorithmId）识别唯一标签
 */
export function buildEditorTabKey(
  path: string,
  query: Record<string, any>
): string {
  const idParamMap: Record<string, string> = {
    '/editor/ide/logic': 'systemNodeId',
    '/editor/ide/protocol': 'protocolAlgorithmId',
  };

  // 查找匹配的 ID 参数名
  let idParam: string | undefined;
  for (const [prefix, paramName] of Object.entries(idParamMap)) {
    if (path.startsWith(prefix)) {
      idParam = paramName;
      break;
    }
  }

  const id = idParam ? query[idParam] : undefined;
  if (id) {
    return `${path}?${idParam}=${id}`;
  }
  return path;
}
