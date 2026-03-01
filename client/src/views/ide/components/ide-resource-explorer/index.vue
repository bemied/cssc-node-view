<!--
  IDE 左侧资源管理器组件
  展示动态配置的层级树结构
  拆分后主组件仅负责数据管理和协调
-->
<template>
  <aside class="ide-explorer">
    <!-- 标题栏 -->
    <div class="ide-explorer-header">
      <span>资源管理器</span>

      <div class="ide-explorer-actions">
        <button
          class="ide-explorer-action-btn"
          :class="{ 'ide-explorer-action-btn--disabled': treeData.length === 0 }"
          title="导出"
          :disabled="treeData.length === 0"
          @click="treeData.length > 0 && (exportDialogVisible = true)"
        >
          <span>导出</span>

          <el-icon><Download /></el-icon>
        </button>

        <button
          class="ide-explorer-action-btn"
          :class="{ 'ide-explorer-action-btn--disabled': treeData.length === 0 }"
          title="导入"
          :disabled="treeData.length === 0"
          @click="treeData.length > 0 && (importDialogVisible = true)"
        >
          <span>导入</span>

          <el-icon><Upload /></el-icon>
        </button>
      </div>
    </div>

    <!-- 树形内容 -->
    <div class="ide-explorer-content">
      <!-- 系统层级树 -->
      <TreeNode
        v-for="node in treeData"
        :key="node.id"
        :node="node"
        :level="0"
        :selected-id="selectedIds"
        :hierarchy-level-map="hierarchyLevelMap"
        :context-menu-node-id="contextMenuNodeId"
        @node-click="handleNodeClick"
        @toggle="handleToggle"
        @contextmenu="handleContextMenu"
      />
    </div>

    <!-- 右键菜单 -->
    <TreeContextMenu
      :visible="contextMenu.visible"
      :comp-options="{
        x: contextMenu.x,
        y: contextMenu.y,
        targetNode: contextMenu.targetNode
      }"
      @close="closeContextMenu"
      @add-child-node="handleAddChildNode"
      @edit-node="handleEditNode"
      @delete-node="handleDeleteNode"
      @export-hierarchy-node="handleExportHierarchyNode"
      @add-packet-category="handleAddPacketCategory"
      @add-packet-message="handleAddPacketMessage"
      @edit-packet-category="handleEditPacketCategory"
      @delete-packet-category="handleDeletePacketCategory"
      @export-protocol-category="handleExportProtocolCategory"
      @open-packet-message="handleOpenPacketMessage"
      @delete-packet-message="handleDeletePacketMessage"
      @export-packet-message="handleExportPacketMessage"
    />

    <!-- 编辑对话框 -->
    <TreeNodeEditDialog
      v-model:visible="editDialog.visible"
      :comp-options="{
        mode: editDialog.mode,
        scope: editDialog.scope,
        nodeName: editDialog.nodeName
      }"
      @confirm="handleDialogConfirm"
    />

    <!-- 导出弹窗 -->
    <ExportDialog
      v-model:visible="exportDialogVisible"
      :preview-data="exportPreviewData"
      @export="handleExportData"
    />

    <!-- 导入弹窗 -->
    <ImportDialog
      v-model:visible="importDialogVisible"
      @import="handleImportData"
    />
  </aside>
</template>

<script setup lang="ts">
import { ref, computed, onMounted, onUnmounted, watch } from 'vue';
import { ElMessage } from 'element-plus';
import { Download, Upload } from '@element-plus/icons-vue';
import { useRouter, useRoute } from 'vue-router';
import { useSystemLevelDesignStore, useUserStore } from '@/stores';
import { useHierarchyConfigStore, type HierarchyLevel } from '@/stores/hierarchy-config';
import { getCategoryTree, createCategory, updateCategory, deleteCategory, getCategoryList } from '@/api/packetMessageCategory';
import { postMessageDraftCreate, deleteMessage, getPacketReferences, getPacketMessageList } from '@/api/messageManagement';
import { getExportPreview, exportData, importData as importDataApi } from '@/api/dataImportExport';
import TreeNode from '../ide-tree-node/index.vue';
import ExportDialog from '../shared-export-dialog/index.vue';
import ImportDialog from '../shared-import-dialog/index.vue';
import TreeContextMenu from './components/tree-context-menu/index.vue';
import TreeNodeEditDialog from './components/tree-node-edit-dialog/index.vue';
import type { TreeNodeData, HierarchyTreeNodeData } from '@/types';
import { NodeType } from '@/types';
import { parseEditorParams, buildEditorQuery } from '@/utils/routeParamHelper';
import { fileUtils } from '@/utils';
import {
  isIcdBundlesRoot,
  isPacketCategoryNode,
  isIcdMessageNode,
  isSystemHierarchyRoot,
  getNodeType
} from '@/utils/treeNodeUtils';
import { resolvePacketId, generateCategoryId } from '@/utils/idUtils';
import { useConfirmDialog } from '@/composables/useConfirmDialog';
import { useVisitedRoutes } from '@/composables/useVisitedRoutes';
import { eventBus } from '@/utils/event-bus';
import { getMessagesByIds } from '@/api/messageManagement';

// 后端返回的报文分类树节点类型
interface BackendCategoryTreeNode {
  id: string
  name: string
  type: 'packet' | 'category'
  packet_id?: string
  message_id?: string
  description?: string
  version?: string
  field_count?: number
  is_draft?: boolean
  children?: BackendCategoryTreeNode[]
}

// 后端返回的体系层级节点类型
interface BackendHierarchyNode {
  id: string
  name?: string
  node_type_id?: string
  expanded?: boolean
  children?: BackendHierarchyNode[]
  properties?: Record<string, unknown>
  parent_id?: string | null
  [key: string]: unknown
}

const emit = defineEmits<{
  (e: 'node-click', node: TreeNodeData): void
}>();

const router = useRouter();
const route = useRoute();
const systemDesignStore = useSystemLevelDesignStore();
const hierarchyConfigStore = useHierarchyConfigStore();
const userStore = useUserStore();
const { confirmDelete } = useConfirmDialog();
const { visitedRoutes, removeWhere } = useVisitedRoutes();

// 导航锁：防止快速点击导致路由竞态
let isNavigating = false;

// message_id 缓存：packet_id -> message_id 映射
// 用于草稿模式：URL 中的 protocolAlgorithmId 是原始已发布版本的 ID，
// 需要通过这个映射找到对应的 message_id，然后在树中找到草稿节点
const messageIdCache = ref<Map<string, string>>(new Map());

/**
 * 获取报文的 message_id 并缓存
 * @param {string} packetId - 报文 ID
 */
async function loadMessageId(packetId: string): Promise<string | null> {
  if (messageIdCache.value.has(packetId)) {
    return messageIdCache.value.get(packetId) || null;
  }

  try {
    const res = await getMessagesByIds({ ids: [packetId] });
    if (res?.status === 'success' && Array.isArray(res.datum) && res.datum.length > 0) {
      const messageId = String(res.datum[0]?.message_id || '').trim();
      if (messageId) {
        messageIdCache.value.set(packetId, messageId);
        // 触发重新计算：更新 cacheVersion
        cacheVersion.value++;
        return messageId;
      }
    }
  } catch (error) {
    console.error('[IDE Explorer] 获取 message_id 失败:', error);
  }
  return null;
}

// 层级配置映射表
const hierarchyLevelMap = computed(() => {
  const map: Record<string, HierarchyLevel> = {};
  hierarchyConfigStore.hierarchyLevels.forEach(level => {
    map[level.id] = level;
    map[level.type_name] = level;
  });
  return map;
});

/**
 * 获取节点的显示字段名
 * @param {string} nodeTypeId - 节点类型ID
 * @returns {string} 显示字段名
 */
function getDisplayFieldName(nodeTypeId: string): string {
  const level = hierarchyLevelMap.value[nodeTypeId];
  if (level?.fields && level.fields.length > 0) {
    const sortedFields = [...level.fields].sort((a, b) => (a.order || 0) - (b.order || 0));
    return sortedFields[0].name;
  }
  return 'id';
}

/**
 * 获取节点的显示值
 * @param {TreeNodeData} node - 节点数据
 * @param {string} nodeTypeId - 节点类型ID
 * @returns {string} 节点显示值
 */
function getNodeDisplayValue(node: TreeNodeData, nodeTypeId: string): string {
  if (node.properties && node.properties.name) {
    return node.properties.name;
  }
  const displayField = getDisplayFieldName(nodeTypeId);
  if (displayField !== 'id' && node[displayField]) {
    return node[displayField];
  }
  return node.id;
}

// 树数据
const treeData = ref<TreeNodeData[]>([]);

// 从路由获取类型和 ID
const routeParams = computed(() => parseEditorParams(route.query, route.path));

/**
 * 在树中递归查找匹配的报文节点（通过 packet_id）
 * @param {TreeNodeData[]} node_list - 节点列表
 * @param {string} packetId - 报文ID
 * @returns {TreeNodeData | null} 找到的节点或null
 */
function findNodeByPacketId(node_list: TreeNodeData[], packetId: string): TreeNodeData | null {
  for (const node of node_list) {
    if (node.type === NodeType.ICD_MESSAGE) {
      const nodePacketId = resolvePacketId(node);
      if (nodePacketId === packetId) {
        return node;
      }
    }
    if (node.children && node.children.length > 0) {
      const found = findNodeByPacketId(node.children, packetId);
      if (found) return found;
    }
  }
  return null;
}

/**
 * 在树中递归查找匹配的报文节点（通过 message_id）
 * 用于草稿模式：URL 中的 protocolAlgorithmId 是原始已发布版本的 ID，
 * 但树中只显示草稿节点（新的 ID），需要通过 message_id 来关联两者
 * @param {TreeNodeData[]} node_list - 节点列表
 * @param {string} messageId - 报文 message_id
 * @returns {TreeNodeData | null} 找到的节点或null
 */
function findNodeByMessageId(node_list: TreeNodeData[], messageId: string): TreeNodeData | null {
  for (const node of node_list) {
    if (node.type === NodeType.ICD_MESSAGE) {
      const nodeMessageId = String((node as any).message_id || '').trim();
      if (nodeMessageId === messageId) {
        return node;
      }
    }
    if (node.children && node.children.length > 0) {
      const found = findNodeByMessageId(node.children, messageId);
      if (found) return found;
    }
  }
  return null;
}

// 用于强制触发 selectedIds 重新计算
const cacheVersion = ref(0);

// 当前选中的节点 ID 集合（根据路由计算，支持多选）
const selectedIds = computed<Set<string>>(() => {
  // 读取 cacheVersion 以建立依赖关系
  const _version = cacheVersion.value;

  const ids = new Set<string>();
  const params = routeParams.value;
  if (!params) return ids;

  const { type, id } = params;

  // protocol 类型：只高亮报文节点
  if (type === 'protocol') {
    const packetId = route.query.packetId as string || id;
    const mode = String(route.query.mode || '').trim();

    // 草稿模式：需要通过 message_id 匹配
    // URL 中的 protocolAlgorithmId 是原始已发布版本的 ID（如 8），
    // 但树中只显示草稿节点（新的 ID），需要通过 message_id 来关联
    if (mode === 'draft') {
      // 先尝试通过 packet_id 直接查找（可能草稿和已发布版本 ID 相同）
      let packetNode = findNodeByPacketId(treeData.value, packetId);

      if (!packetNode) {
        // 如果没找到，说明草稿节点有新的 ID
        // 需要通过后端 API 获取原始报文的 message_id，然后用 message_id 在树中查找草稿节点
        // 这里使用一个异步加载的 message_id 缓存
        const messageId = messageIdCache.value.get(packetId);
        if (messageId) {
          packetNode = findNodeByMessageId(treeData.value, messageId);
        }
      }

      if (packetNode?.id) {
        ids.add(packetNode.id);
      }
    } else {
      // 非草稿模式：直接通过 packet_id 匹配
      const packetNode = findNodeByPacketId(treeData.value, packetId);
      if (packetNode?.id) {
        ids.add(packetNode.id);
      }
    }
    return ids;
  }

  // logic 类型：高亮体系层级节点
  if (type === 'logic') {
    ids.add(id);
    return ids;
  }

  // icd 类型：高亮报文分类节点
  if (type === 'icd') {
    ids.add(id);
    return ids;
  }

  return ids;
});

const HIERARCHY_EDITOR_PATHS = new Set(['/editor/ide/logic', '/editor/ide/flow']);

function collectHierarchyNodeIds(node: TreeNodeData): Set<string> {
  const ids = new Set<string>();
  const walk = (currentNode: TreeNodeData) => {
    const nodeId = String(currentNode?.id || '').trim();
    if (nodeId) {
      ids.add(nodeId);
    }
    currentNode.children?.forEach(child => walk(child));
  };
  walk(node);
  return ids;
}

function shouldCloseHierarchyRoute(
  targetRoute: { path: string; query?: Record<string, unknown> },
  nodeIds: Set<string>
): boolean {
  if (!HIERARCHY_EDITOR_PATHS.has(targetRoute.path)) return false;
  const nodeId = String(targetRoute.query?.systemNodeId ?? '').trim();
  return !!nodeId && nodeIds.has(nodeId);
}

function closeHierarchyEditorTabs(node: TreeNodeData) {
  const nodeIds = collectHierarchyNodeIds(node);
  const shouldCloseCurrent = shouldCloseHierarchyRoute(route, nodeIds);

  removeWhere((targetRoute) => shouldCloseHierarchyRoute(targetRoute, nodeIds));

  if (shouldCloseCurrent) {
    // 优先选择"下一个"，没有则选择"上一个"
    const fallback = visitedRoutes.value[visitedRoutes.value.length - 1];
    if (fallback) {
      router.push({ path: fallback.path, query: fallback.query });
    } else {
      router.push('/editor/ide/dashboard');
    }
  }
}

// 右键菜单状态
const contextMenu = ref({
  visible: false,
  x: 0,
  y: 0,
  targetNode: null as TreeNodeData | null
});

// 当前右键菜单的目标节点 ID（用于轮廓显示）
const contextMenuNodeId = computed(() => {
  return contextMenu.value.targetNode?.id || null;
});

// 编辑对话框状态
const editDialog = ref({
  visible: false,
  mode: 'add' as 'add' | 'edit',
  nodeName: '',
  targetNode: null as TreeNodeData | null,
  nextLevelId: '',
  scope: 'hierarchy' as 'hierarchy' | 'packet-category' | 'packet-message',
  parentCategoryId: null as string | null,
  targetCategoryId: null as string | null,
  packetCategoryId: null as string | null
});

// 导入导出弹窗状态
const exportDialogVisible = ref(false);
const importDialogVisible = ref(false);
const exportPreviewData = ref<{
  hierarchy?: { count: number; tree: TreeNodeData[] };
  protocols?: { count: number; tree: TreeNodeData[] };
}>({});

/** 加载树数据 */
async function loadTreeData() {
  try {
    await hierarchyConfigStore.loadLevels();
    await systemDesignStore.loadHierarchyNodes();

    const nodes = systemDesignStore.hierarchyNodes || [];
    const hierarchyNodes = transformNodes(nodes);

    let packet_node_list: TreeNodeData[] = [];
    try {
      packet_node_list = await loadPacketList();
    } catch (e) {
      console.warn('Failed to load packets for tree:', e);
    }

    if (packet_node_list.length === 0) {
      packet_node_list.push({
        id: 'no-packets-tip',
        name: '暂无报文数据',
        type: NodeType.FILE,
        selectable: false,
        children: []
      });
    }

    treeData.value = [
      {
        id: 'system-hierarchy',
        name: '体系层级',
        type: NodeType.FOLDER,
        expanded: true,
        children: hierarchyNodes
      },
      {
        id: 'protocols-data',
        name: '协议与算法',
        type: NodeType.FOLDER,
        expanded: true,
        children: [
          {
            id: 'dict-structs',
            name: '公共数据字典',
            type: NodeType.DICTIONARY,
            children: []
          },
          {
            id: 'icd-bundles',
            name: '协议集',
            type: NodeType.FOLDER,
            expanded: true,
            children: packet_node_list
          }
        ]
      }
    ];
  } catch (error) {
    console.error('加载树数据失败:', error);
    treeData.value = [];
  }
}

/**
 * 从 API 加载报文分类树
 * @returns {Promise<TreeNodeData[]>} 报文分类树节点列表
 */
async function loadPacketList(): Promise<TreeNodeData[]> {
  try {
    const response = await getCategoryTree();
    if (response?.status !== 'success') {
      return [];
    }
    const tree_list = Array.isArray(response.datum) ? response.datum : [];
    return transformCategoryTree(tree_list);
  } catch (error) {
    console.error('加载报文分类树失败:', error);
    return [];
  }
}

/**
 * 转换报文分类树为前端树节点格式
 * @param {BackendCategoryTreeNode[]} node_list - 后端返回的分类树节点列表
 * @returns {TreeNodeData[]} 前端树节点列表
 */
function transformCategoryTree(node_list: BackendCategoryTreeNode[]): TreeNodeData[] {
  return node_list.map((node: BackendCategoryTreeNode) => {
    if (node.type === 'packet') {
      return {
        id: node.id,
        name: node.name,
        type: NodeType.ICD_MESSAGE,
        packet_id: node.packet_id,
        message_id: node.message_id,
        description: node.description,
        version: node.version || '1.0',
        field_count: node.field_count || 0,
        is_draft: node.is_draft === true,
        children: []
      };
    }
    return {
      id: node.id,
      name: node.name,
      type: NodeType.PACKET_CATEGORY,
      description: node.description,
      expanded: true,
      children: node.children ? transformCategoryTree(node.children) : []
    };
  });
}

/** 转换节点数据格式 */
function transformNodes(nodes: BackendHierarchyNode[]): TreeNodeData[] {
  return nodes.map(node => {
    const displayValue = getNodeDisplayValue(node as TreeNodeData, node.node_type_id || '');
    const result: HierarchyTreeNodeData = {
      id: node.id,
      name: displayValue,
      type: node.node_type_id?.toLowerCase() || getNodeType(node),
      node_type_id: node.node_type_id,
      expanded: node.expanded ?? true,
      children: node.children ? transformNodes(node.children) : []
    };

    Object.keys(node).forEach(key => {
      if (key !== 'name' && key !== 'children' && !(key in result)) {
        (result as Record<string, unknown>)[key] = node[key];
      }
    });

    return result;
  });
}

/** 处理节点点击，路由跳转逻辑已移到 TreeNode 组件内部直接处理，此方法仅用于向上传递事件 */
function handleNodeClick(node: TreeNodeData) {
  emit('node-click', node);
}

/**
 * 切换节点展开/折叠状态
 * @param {TreeNodeData} node - 树节点
 */
function handleToggle(node: TreeNodeData) {
  node.expanded = !node.expanded;
}

/**
 * 处理右键菜单
 * @param {MouseEvent} event - 鼠标事件
 * @param {TreeNodeData} node - 树节点
 */
function handleContextMenu(event: MouseEvent, node: TreeNodeData) {
  const disableIds = ['protocols-data', 'dict-structs', 'no-packets-tip'];
  if (disableIds.includes(node.id)) return;

  const nodeType = node.type;
  if (nodeType === NodeType.DICTIONARY) return;

  event.stopPropagation();
  event.preventDefault();

  const is_hierarchy_root = isSystemHierarchyRoot(node);
  const is_icd_root = isIcdBundlesRoot(node);
  const is_packet_category = isPacketCategoryNode(node);
  const is_icd_message = isIcdMessageNode(node);
  const menuWidth = 140;
  const menuHeight = is_hierarchy_root
    ? 40
    : (is_icd_root ? 80 : (is_packet_category ? 160 : (is_icd_message ? 80 : 120)));
  let x = event.clientX;
  let y = event.clientY;

  if (x + menuWidth > window.innerWidth) {
    x = window.innerWidth - menuWidth - 8;
  }
  if (y + menuHeight > window.innerHeight) {
    y = window.innerHeight - menuHeight - 8;
  }

  contextMenu.value = {
    visible: true,
    x,
    y,
    targetNode: node
  };
}

/**
 * 关闭右键菜单
 */
function closeContextMenu() {
  contextMenu.value.visible = false;
  contextMenu.value.targetNode = null;
}

/** 协议集：新增分类 */
async function handleAddPacketCategory(parentNode: TreeNodeData) {
  const parentCategoryId = isIcdBundlesRoot(parentNode) ? null : String(parentNode.id || '').trim() || null;
  editDialog.value = {
    visible: true,
    mode: 'add',
    nodeName: '',
    targetNode: parentNode,
    nextLevelId: '',
    scope: 'packet-category',
    parentCategoryId,
    targetCategoryId: null,
    packetCategoryId: null
  };
  closeContextMenu();
}

/** 协议集：新增报文 */
async function handleAddPacketMessage(parentNode: TreeNodeData) {
  const categoryId = isPacketCategoryNode(parentNode) ? String(parentNode.id || '').trim() || null : null;
  editDialog.value = {
    visible: true,
    mode: 'add',
    nodeName: '',
    targetNode: parentNode,
    nextLevelId: '',
    scope: 'packet-message',
    parentCategoryId: null,
    targetCategoryId: null,
    packetCategoryId: categoryId
  };
  closeContextMenu();
}

/** 协议集：编辑分类 */
async function handleEditPacketCategory(node: TreeNodeData) {
  editDialog.value = {
    visible: true,
    mode: 'edit',
    nodeName: String(node.name || '').trim(),
    targetNode: node,
    nextLevelId: '',
    scope: 'packet-category',
    parentCategoryId: null,
    targetCategoryId: String(node.id || '').trim() || null,
    packetCategoryId: null
  };
  closeContextMenu();
}

/** 协议集：打开报文编辑器 */
function handleOpenPacketMessage(node: TreeNodeData) {
  if (isNavigating) {
    closeContextMenu();
    return;
  }

  const packet_id = resolvePacketId(node);
  if (!packet_id) {
    ElMessage.warning('报文ID不合法，无法打开编辑器');
    closeContextMenu();
    return;
  }
  isNavigating = true;
  router.push({
    path: '/editor/ide/protocol',
    query: buildEditorQuery('protocol', packet_id)
  }).finally(() => {
    isNavigating = false;
  });
  closeContextMenu();
}

/** 协议集：删除报文 */
async function handleDeletePacketMessage(node: TreeNodeData) {
  const packet_id = resolvePacketId(node);
  if (!packet_id) {
    ElMessage.warning('报文ID不合法，无法删除');
    closeContextMenu();
    return;
  }

  const packetIdNumber = Number(packet_id);
  if (!Number.isFinite(packetIdNumber)) {
    ElMessage.warning('报文ID不合法，无法删除');
    closeContextMenu();
    return;
  }

  // 先检查报文是否被引用
  let has_references = false;
  let reference_message = '确定删除该报文吗？';
  let reference_list: any[] = [];

  try {
    const res = await getPacketReferences(packetIdNumber);
    if (res?.status === 'success' && res.datum) {
      const datum = res.datum as any;
      reference_list = Array.isArray(datum.referenceList) ? datum.referenceList : [];
      if (reference_list.length > 0) {
        has_references = true;
        // 构建引用信息提示
        const ref_items = reference_list.slice(0, 5).map((ref: any) => {
          const node_name = ref.nodeName || ref.nodeId || '未知节点';
          const interface_name = ref.interfaceName || ref.interfaceId || '未知接口';
          const role = ref.role === 'Pub' ? '发送方' : '接收方';
          return `- ${node_name} / ${interface_name} (${role})`;
        }).join('\n');
        const more_count = Math.max(0, reference_list.length - 5);
        reference_message = `该报文被 ${reference_list.length} 个节点引用，删除后将自动解除引用关系：\n\n${ref_items}${more_count > 0 ? `\n...还有 ${more_count} 个引用` : ''}\n\n确定要删除该报文吗？`;
      }
    }
  } catch (e) {
    // 检查引用失败，不影响删除流程
    console.warn('[IDE Explorer] 检查报文引用失败:', e);
  }

  await confirmDelete({
    title: '确认删除',
    message: reference_message,
    onConfirm: async () => {
      const res = await deleteMessage(packetIdNumber);
      if (res?.status !== 'success') {
        throw new Error(res?.message || '删除失败');
      }

      // 关闭协议编辑器相关的 tab
      const PROTOCOL_EDITOR_PATH = '/editor/ide/protocol';

      function shouldCloseProtocolRoute(
        targetRoute: { path: string; query?: Record<string, unknown> },
        packetId: string
      ): boolean {
        if (targetRoute.path !== PROTOCOL_EDITOR_PATH) return false;
        const routePacketId = String(targetRoute.query?.protocolAlgorithmId ?? '').trim();
        return routePacketId === packetId;
      }

      const shouldCloseCurrent = shouldCloseProtocolRoute(route, packet_id);

      removeWhere((targetRoute) => shouldCloseProtocolRoute(targetRoute, packet_id));

      if (shouldCloseCurrent) {
        router.push('/editor/ide/dashboard');
      }

      await loadTreeData();
    },
    successMessage: '删除成功'
  });

  closeContextMenu();
}

/** 协议集：删除分类 */
async function handleDeletePacketCategory(node: TreeNodeData) {
  await confirmDelete({
    title: '确认删除',
    message: '确定删除该分类吗？（不会级联删除子分类，分类下报文将自动变为未分类）',
    onConfirm: async () => {
      const res = await deleteCategory([String(node.id)]);
      if (res?.status !== 'success') {
        throw new Error(res?.message || '删除失败');
      }
      await loadTreeData();
    },
    successMessage: '删除成功'
  });

  closeContextMenu();
}

/** 导出体系层级节点 */
async function handleExportHierarchyNode(node: TreeNodeData) {
  closeContextMenu();
  try {
    const res = await exportData({ hierarchy: [node.id] });
    if (res?.status === 'success' && res.datum?.download_url) {
      downloadFile(res.datum.download_url, res.datum.file_name || 'hierarchy-export.zip');
      ElMessage.success('导出成功');
    } else {
      throw new Error(res?.message || '导出失败');
    }
  } catch (error) {
    console.error('导出失败:', error);
    ElMessage.error(error instanceof Error ? error.message : '导出失败');
  }
}

/** 导出协议分类 */
async function handleExportProtocolCategory(node: TreeNodeData) {
  closeContextMenu();
  try {
    const res = await exportData({ protocols: [node.id] });
    if (res?.status === 'success' && res.datum?.download_url) {
      downloadFile(res.datum.download_url, res.datum.file_name || 'protocol-export.zip');
      ElMessage.success('导出成功');
    } else {
      throw new Error(res?.message || '导出失败');
    }
  } catch (error) {
    console.error('导出失败:', error);
    ElMessage.error(error instanceof Error ? error.message : '导出失败');
  }
}

/** 导出报文 */
async function handleExportPacketMessage(node: TreeNodeData) {
  closeContextMenu();
  try {
    const res = await exportData({ protocols: [node.id] });
    if (res?.status === 'success' && res.datum?.download_url) {
      downloadFile(res.datum.download_url, res.datum.file_name || 'packet-export.zip');
      ElMessage.success('导出成功');
    } else {
      throw new Error(res?.message || '导出失败');
    }
  } catch (error) {
    console.error('导出失败:', error);
    ElMessage.error(error instanceof Error ? error.message : '导出失败');
  }
}

/**
 * 下载文件辅助函数
 * @param {string} url - 文件下载URL
 * @param {string} fileName - 文件名
 */
async function downloadFile(url: string, fileName: string) {
  const response = await fetch(url, {
    headers: userStore.token ? { 'Authorization': `Bearer ${userStore.token}` } : {}
  });

  if (!response.ok) {
    throw new Error('下载失败');
  }

  const blob = await response.blob();
  fileUtils.downloadBlob(blob, fileName);
}

/** 新增子节点 */
async function handleAddChildNode(parentNode: TreeNodeData) {
  const isRoot = isSystemHierarchyRoot(parentNode);
  const nextLevelId = isRoot ? getFirstLevelTypeId() : getNextLevelTypeId(parentNode);

  if (!nextLevelId) {
    ElMessage.warning(isRoot
      ? '请先在层级设置中配置根层级'
      : '当前层级已是最末级，无法继续添加子节点'
    );
    closeContextMenu();
    return;
  }

  parentNode.expanded = true;

  // name 是内置字段，存储在 properties.name 中
  editDialog.value = {
    visible: true,
    mode: 'add',
    scope: 'hierarchy',
    nodeName: '',
    targetNode: { ...parentNode },
    nextLevelId,
    parentCategoryId: null,
    targetCategoryId: null,
    packetCategoryId: null
  };

  closeContextMenu();
}

/** 编辑节点 */
async function handleEditNode(node: TreeNodeData) {
  // name 是内置字段，存储在 properties.name 中
  const nodeName = node.name || node.properties?.name || '';
  editDialog.value = {
    visible: true,
    mode: 'edit',
    scope: 'hierarchy',
    nodeName,
    targetNode: node,
    nextLevelId: '',
    parentCategoryId: null,
    targetCategoryId: null,
    packetCategoryId: null
  };
  closeContextMenu();
}

/** 删除节点 */
async function handleDeleteNode(node: TreeNodeData) {
  const hasChildren = node.children && node.children.length > 0;
  const message = hasChildren
    ? '该节点包含子节点，是否同时删除所有子节点？'
    : '确定删除该节点吗？';

  await confirmDelete({
    title: '确认删除',
    message,
    onConfirm: async () => {
      try {
        await systemDesignStore.deleteHierarchyNode(node.id);
        await loadTreeData();
        closeHierarchyEditorTabs(node);
      } catch (error) {
        throw error;
      }
    },
    successMessage: '删除成功'
  });

  closeContextMenu();
}

/**
 * 获取下一个层级的类型ID
 * @param {TreeNodeData} currentNode - 当前节点
 * @returns {string} 下一层级的类型ID
 */
function getNextLevelTypeId(currentNode: TreeNodeData): string {
  const hierarchyNode = currentNode as HierarchyTreeNodeData;
  const levelId = String(hierarchyNode.node_type_id || '').trim();
  if (!levelId) return '';
  const childLevels = hierarchyConfigStore.getChildLevels(levelId);
  return childLevels[0]?.id || '';
}

/**
 * 获取第一个层级的类型ID
 * @returns {string} 第一个层级的类型ID
 */
function getFirstLevelTypeId(): string {
  return hierarchyConfigStore.rootLevels[0]?.id || '';
}

/**
 * 检查节点名称是否重复
 * @param name 待检查的节点名称（已去空格）
 * @param parentId 父节点ID
 * @param excludeNodeId 排除的节点ID（编辑时排除自己）
 * @returns 是否重复
 */
function isNodeNameDuplicate(name: string, parentId: string | null, excludeNodeId?: string): boolean {
  // 从缓存中获取所有节点数据
  const allNodes = systemDesignStore.hierarchyNodes || [];

  // 找出同级节点（父节点相同的节点）
  const siblings = allNodes.filter(node => {
    if (excludeNodeId && node.id === excludeNodeId) return false; // 排除自己
    return node.parent_id === parentId;
  });

  // 检查是否有重复名称（去空格后比较）
  // name 是内置字段，存储在 properties.name 中
  return siblings.some(node => {
    const nodeName = String(node.name || node.properties?.name || '').trim();
    return nodeName === name;
  });
}

/**
 * 检查分组名是否重复
 * @param name 待检查的分组名称（已去空格）
 * @param excludeId 排除的分类ID（编辑时排除自己）
 * @returns 是否重复
 */
async function isPacketCategoryDuplicate(name: string, excludeId?: string): Promise<boolean> {
  try {
    const res = await getCategoryList();
    if (res?.status !== 'success' || !res.datum) {
      return false;
    }
    const category_list = Array.isArray(res.datum) ? res.datum : (res.datum.list || res.datum.data || []);
    return category_list.some((cat: any) => {
      if (excludeId && String(cat.id || '') === excludeId) return false;
      return String(cat.name || '').trim() === name;
    });
  } catch (error) {
    console.error('检查分组名重复失败:', error);
    return false;
  }
}

/**
 * 检查协议名称是否重复
 * @param name 待检查的协议名称（已去空格）
 * @param excludeId 排除的报文ID（编辑时排除自己）
 * @returns 是否重复
 */
async function isPacketMessageDuplicate(name: string, excludeId?: string): Promise<boolean> {
  try {
    const res = await getPacketMessageList({ current_page: 1, page_size: 10000 });
    if (res?.status !== 'success' || !res.datum) {
      return false;
    }
    const packet_list = Array.isArray(res.datum.list) ? res.datum.list : [];
    return packet_list.some((packet: any) => {
      if (excludeId && String(packet.id || '') === excludeId) return false;
      return String(packet.name || '').trim() === name;
    });
  } catch (error) {
    console.error('检查协议名称重复失败:', error);
    return false;
  }
}

/** 确认对话框 */
async function handleDialogConfirm(name: string) {
  // 添加空值检查，防止按回车时传递空值
  const trimmedName = String(name || '').trim();

  if (!trimmedName) {
    ElMessage.warning('请输入节点名称');
    return;
  }

  const { mode, targetNode, nextLevelId, scope, parentCategoryId, targetCategoryId, packetCategoryId } = editDialog.value;

  if (!targetNode) {
    ElMessage.warning('目标节点缺失');
    return;
  }

  if (scope === 'packet-message') {
    // 检查协议名称是否重复
    const isDuplicate = await isPacketMessageDuplicate(trimmedName);
    if (isDuplicate) {
      ElMessage.error(`协议名称"${trimmedName}"已存在，请使用其他名称`);
      return;
    }
    const createdRes = await postMessageDraftCreate({
      name: trimmedName,
      category_id: packetCategoryId || null,
      description: '',
      fields: []
    });
    const createdDatum = (createdRes as unknown as { datum?: { id?: unknown } })?.datum;
    if (createdRes?.status !== 'success' || !createdDatum?.id) {
      throw new Error(createdRes?.message || '创建报文草稿失败');
    }
    const draft_id = String(createdDatum.id);
    ElMessage.success('新增成功');
    editDialog.value.visible = false;
    isNavigating = true;
    router.push({
      path: '/editor/ide/protocol',
      query: buildEditorQuery('protocol', draft_id, { mode: 'draft' })
    }).finally(() => {
      isNavigating = false;
    });
    await loadTreeData();
    return;
  }

  if (scope === 'packet-category') {
    // 检查分组名是否重复
    const isDuplicate = await isPacketCategoryDuplicate(trimmedName, mode === 'edit' ? targetCategoryId : undefined);
    if (isDuplicate) {
      ElMessage.error(`分组名"${trimmedName}"已存在，请使用其他名称`);
      return;
    }
    if (mode === 'add') {
      const id = generateCategoryId();
      const res = await createCategory({
        id,
        parent_id: parentCategoryId,
        name: trimmedName,
        description: '',
        sort_order: 0
      });
      if (res?.status !== 'success') {
        throw new Error(res?.message || '创建分类失败');
      }
      ElMessage.success('新增成功');
    } else {
      if (!targetCategoryId) {
        ElMessage.warning('分类ID缺失，无法编辑');
        return;
      }
      const res = await updateCategory({
        id: targetCategoryId,
        name: trimmedName
      });
      if (res?.status !== 'success') {
        throw new Error(res?.message || '更新分类失败');
      }
      ElMessage.success('编辑成功');
    }
    editDialog.value.visible = false;
    await loadTreeData();
    return;
  }

  // 体系层级 - 检查节点名称重复
  if (scope === 'hierarchy') {
    // 确定父节点ID
    const parentId = mode === 'add'
      ? targetNode.id
      : ((targetNode as unknown as { parent_id?: string | null }).parent_id ?? null);

    // 检查重复
    const isDuplicate = isNodeNameDuplicate(trimmedName, parentId, mode === 'edit' ? targetNode.id : undefined);

    if (isDuplicate) {
      ElMessage.error(`节点名称"${trimmedName}"已存在，请使用其他名称`);
      return;
    }

    // 执行新增或编辑操作
    // name 是内置字段，存储在 properties.name 中
    if (mode === 'add') {
      await systemDesignStore.addHierarchyNode(
        targetNode.id,
        nextLevelId,
        { name: trimmedName }
      );
    } else {
      await systemDesignStore.updateHierarchyNode(
        targetNode.id,
        { name: trimmedName }
      );
    }

    ElMessage.success(mode === 'add' ? '新增成功' : '编辑成功');
    editDialog.value.visible = false;
    await loadTreeData();
  }
}

/** 处理导出数据 */
async function handleExportData(data: { hierarchy?: string[]; protocols?: string[] }) {
  try {
    const res = await exportData(data);
    if (res?.status === 'success' && res.datum?.download_url) {
      downloadFile(res.datum.download_url, res.datum.file_name || 'data-export.zip');
      ElMessage.success('导出成功');
      exportDialogVisible.value = false;
    } else {
      throw new Error(res?.message || '导出失败');
    }
  } catch (error) {
    console.error('导出失败:', error);
    ElMessage.error(error instanceof Error ? error.message : '导出失败');
  }
}

/** 处理导入数据 */
async function handleImportData(file: File, strategy: string) {
  try {
    const res = await importDataApi(file, strategy);
    if (res?.status === 'success') {
      const summary = res.datum || {};
      const parts = [];
      if (summary.hierarchy) {
        parts.push(`体系层级：新增 ${summary.hierarchy.created} 条，更新 ${summary.hierarchy.updated} 条`);
      }
      if (summary.protocols) {
        parts.push(`协议集：新增 ${summary.protocols.created} 条，更新 ${summary.protocols.updated} 条`);
      }
      ElMessage.success(`导入成功！${parts.join('；')}`);
      importDialogVisible.value = false;
      await loadTreeData();
    } else {
      throw new Error(res?.message || '导入失败');
    }
  } catch (error) {
    console.error('导入失败:', error);
    ElMessage.error(error instanceof Error ? error.message : '导入失败');
  }
}

onMounted(() => {
  loadTreeData();

  // 监听协议发布事件，刷新树数据
  eventBus.on('protocol:published', loadTreeData);
});

onUnmounted(() => {
  // 移除协议发布事件监听
  eventBus.off('protocol:published', loadTreeData);
});

// 监听路由参数变化，预加载 message_id（用于草稿模式）
watch(
  () => [routeParams.value?.type, routeParams.value?.id, route.query.mode],
  async ([type, id, mode]) => {
    if (type === 'protocol' && String(mode || '').trim() === 'draft' && id) {
      await loadMessageId(String(id));
    }
  },
  { immediate: true }
);

// 监听导出弹窗打开
watch(exportDialogVisible, async (visible) => {
  if (visible) {
    try {
      const res = await getExportPreview();
      if (res?.status === 'success' && res.datum) {
        exportPreviewData.value = res.datum as unknown as {
          hierarchy?: { count: number; tree: TreeNodeData[] };
          protocols?: { count: number; tree: TreeNodeData[] };
        };
      } else {
        exportPreviewData.value = {};
      }
    } catch (error) {
      console.error('获取导出预览失败:', error);
      exportPreviewData.value = {};
    }
  }
});
</script>
