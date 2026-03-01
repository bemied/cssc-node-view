/**
 * 访问路由管理 Composable
 * 对 visitedRoutes Store 的便捷封装
 * 提供 Tab 工作台的访问路由列表管理功能
 */
import { storeToRefs } from 'pinia';
import { useVisitedRoutesStore } from '@/stores/visited-routes';
import type { RouteLocationNormalized } from 'vue-router';

// 导出类型定义（保持向后兼容）
export type { VisitedRoute } from '@/stores/visited-routes';

/**
 * 访问路由管理 Hook
 * 对 Store 的便捷封装，保持原有 API 不变
 */
export function useVisitedRoutes() {
  const store = useVisitedRoutesStore();
  // 使用 storeToRefs 解构状态，保持响应性
  const { visitedRoutes } = storeToRefs(store);

  return {
    // 状态 - 保持响应性
    visitedRoutes,

    // 方法 - 直接代理到 Store
    restore: store.restore,
    addOrUpdate: store.addOrUpdate,
    remove: store.remove,
    removeAt: store.removeAt,

    // 兼容旧命名：removeWhere -> removeAllMatching
    removeWhere: store.removeAllMatching,

    clear: store.clear,
    reorder: store.reorder,
    keepOnly: store.keepOnly,
    truncateAfter: store.truncateAfter,
    shouldRecord: store.shouldRecord,
  };
}
