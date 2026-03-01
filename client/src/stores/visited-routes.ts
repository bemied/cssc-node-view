/**
 * 访问路由状态管理 Store
 * 管理 Tab 工作台的访问路由列表，支持 sessionStorage 持久化
 */
import { defineStore } from 'pinia';
import { ref, triggerRef } from 'vue';
import type { RouteLocationNormalized } from 'vue-router';
import { ElMessage } from 'element-plus';
import { buildEditorTabKey } from '@/utils/routeParamHelper';

// sessionStorage key
const STORAGE_KEY = 'ide-tabs-visited-routes';

// Tab 最大缓存时间（1 小时）
const TAB_MAX_AGE = 60 * 60 * 1000;

// 访问路由的简化类型（只保存必要信息）
export interface VisitedRoute {
  path: string;
  query: Record<string, unknown>;
  name: string;
  meta: Record<string, unknown>;
  timestamp?: number;
}

export const useVisitedRoutesStore = defineStore('visitedRoutes', () => {
  // ==================== 状态定义 ====================

  // 访问过的路由列表
  const visited_routes = ref<VisitedRoute[]>([]);

  // ==================== 私有方法 ====================

  /**
   * 保存访问路由列表到 sessionStorage
   */
  function save(): void {
    try {
      sessionStorage.setItem(STORAGE_KEY, JSON.stringify(visited_routes.value));
    } catch (e) {
      console.warn('[useVisitedRoutes] 保存失败', e);
    }
  }

  /**
   * 从当前路由创建简化对象
   * @param {RouteLocationNormalized} route - 路由对象
   * @returns {VisitedRoute} 简化的路由对象
   */
  function createVisitedRoute(route: RouteLocationNormalized): VisitedRoute {
    return {
      path: route.path,
      query: (route.query || {}) as Record<string, unknown>,
      name: route.name as string,
      meta: (route.meta || {}) as Record<string, unknown>,
      timestamp: Date.now()
    };
  }

  /**
   * 生成路由的唯一标识（使用统一的工具函数）
   * @param {VisitedRoute | RouteLocationNormalized} route - 路由对象
   * @returns {string} 唯一标识
   */
  function getRouteKey(route: VisitedRoute | RouteLocationNormalized): string {
    return buildEditorTabKey(route.path, route.query || {});
  }

  // ==================== 公共方法 ====================

  /**
   * 从 sessionStorage 恢复访问路由列表
   */
  function restore(): void {
    try {
      const stored = sessionStorage.getItem(STORAGE_KEY);
      if (!stored) {
        visited_routes.value = [];
        return;
      }

      const parsed = JSON.parse(stored);
      if (!Array.isArray(parsed)) {
        visited_routes.value = [];
        return;
      }

      // 清理无效数据和重复项
      const valid_routes: VisitedRoute[] = [];
      const seen_paths = new Set<string>();
      const now = Date.now();

      for (const item of parsed) {
        if (!item || typeof item !== 'object' || !item.path) {
          continue;
        }

        // 生成唯一标识（使用统一的工具函数）
        const unique_key = buildEditorTabKey(item.path, item.query || {});

        if (seen_paths.has(unique_key)) {
          continue;
        }

        // 检查是否过期
        if (item.timestamp && (now - item.timestamp > TAB_MAX_AGE)) {
          continue;
        }

        // 只支持新格式（query 参数）
        if (typeof item.path === 'string' && item.path.startsWith('/editor/')) {
          seen_paths.add(unique_key);
          valid_routes.push({
            path: item.path,
            query: item.query || {},
            name: item.name || '',
            meta: item.meta || {},
            timestamp: item.timestamp || now
          });
        }
      }

      visited_routes.value = valid_routes;

      // 如果清理后有变化，保存清理后的数据
      if (valid_routes.length !== parsed.length) {
        save();
      }
    } catch (e) {
      console.warn('[useVisitedRoutes] 恢复失败', e);
      ElMessage.warning('访问路由数据已损坏，已重置');
      sessionStorage.removeItem(STORAGE_KEY);
      visited_routes.value = [];
    }
  }

  /**
   * 添加或更新访问路由
   * @param {RouteLocationNormalized} route - 路由对象
   * @returns {boolean} 是否是新添加的路由
   */
  function addOrUpdate(route: RouteLocationNormalized): boolean {
    const route_key = getRouteKey(route);
    const existing_index = visited_routes.value.findIndex(r => getRouteKey(r) === route_key);

    if (existing_index === -1) {
      visited_routes.value.push(createVisitedRoute(route));
      save();
      return true;
    } else {
      // 更新时也更新时间戳
      visited_routes.value[existing_index] = createVisitedRoute(route);
      save();
      return false;
    }
  }

  /**
   * 移除指定路由的访问记录
   * @param {RouteLocationNormalized} route - 要移除的路由
   * @returns {boolean} 是否成功移除
   */
  function remove(route: RouteLocationNormalized): boolean {
    const route_key = getRouteKey(route);
    const index = visited_routes.value.findIndex(r => getRouteKey(r) === route_key);
    if (index >= 0) {
      visited_routes.value.splice(index, 1);
      save();
      return true;
    }
    return false;
  }

  /**
   * 移除指定索引的访问路由
   * @param {number} index - 索引
   * @returns {boolean} 是否成功移除
   */
  function removeAt(index: number): boolean {
    if (index >= 0 && index < visited_routes.value.length) {
      visited_routes.value.splice(index, 1);
      save();
      return true;
    }
    return false;
  }

  /**
   * 按条件移除访问路由
   * @param {(route: VisitedRoute) => boolean} predicate - 过滤条件
   * @returns {number} 移除数量
   */
  function removeAllMatching(predicate: (route: VisitedRoute) => boolean): number {
    const original_length = visited_routes.value.length;
    visited_routes.value = visited_routes.value.filter(route => !predicate(route));
    const removed_count = original_length - visited_routes.value.length;
    if (removed_count > 0) {
      save();
    }
    return removed_count;
  }

  /**
   * 清空所有访问路由
   */
  function clear(): void {
    visited_routes.value = [];
    save();
  }

  /**
   * 重新排序访问路由（用于拖拽排序）
   * @param {number} fromIndex - 源索引
   * @param {number} toIndex - 目标索引
   */
  function reorder(fromIndex: number, toIndex: number): void {
    if (fromIndex >= 0 && fromIndex < visited_routes.value.length &&
        toIndex >= 0 && toIndex < visited_routes.value.length &&
        fromIndex !== toIndex) {
      const [removed] = visited_routes.value.splice(fromIndex, 1);
      visited_routes.value.splice(toIndex, 0, removed);
      save();
    }
  }

  /**
   * 只保留指定的路由（用于"关闭其他"操作）
   * @param {RouteLocationNormalized | VisitedRoute} routeToKeep - 要保留的路由
   */
  function keepOnly(routeToKeep: RouteLocationNormalized | VisitedRoute): void {
    const route_key = getRouteKey(routeToKeep);
    const target = visited_routes.value.find(r => getRouteKey(r) === route_key);
    if (target) {
      visited_routes.value = [target];
      save();
    }
  }

  /**
   * 截断指定索引之后的所有路由（用于"关闭右侧"操作）
   * @param {number} index - 截断位置
   */
  function truncateAfter(index: number): void {
    if (index >= 0 && index < visited_routes.value.length - 1) {
      visited_routes.value.splice(index + 1);
      save();
    }
  }

  /**
   * 检查路由是否应该被记录为 Tab
   * @param {string} path - 路由路径
   * @param {Record<string, any>} query - 路由 query 参数
   * @param {boolean} hasTitle - 是否有标题
   * @returns {boolean} 是否应该记录
   */
  function shouldRecord(path: string, query: Record<string, unknown>, hasTitle: boolean): boolean {
    // 只处理逻辑节点和协议算法编辑器
    if (path.startsWith('/editor/ide/logic')) {
      return !!query.systemNodeId && hasTitle;
    } else if (path.startsWith('/editor/ide/protocol')) {
      return !!query.protocolAlgorithmId && hasTitle;
    }
    return false;
  }

  return {
    // 状态
    visitedRoutes: visited_routes,

    // 方法
    restore,
    addOrUpdate,
    remove,
    removeAt,
    removeAllMatching,
    clear,
    reorder,
    keepOnly,
    truncateAfter,
    shouldRecord,
  };
});
