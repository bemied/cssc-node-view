/**
 * 接口报文引用管理 composable
 * 处理节点接口视图中的报文引用列表加载、添加、删除、升级等操作
 */
import { ref, watch } from 'vue';
import { ElMessage } from 'element-plus';
import { communicationNodeApi } from '@/api/communicationNode';
import { getMessagesByIds } from '@/api/messageManagement';
import type { PacketData } from '../types';
import { normalizeNumberedList } from '@/utils';
import { resolve_numeric_id } from '@/utils/validationUtils';

export interface CompOptions {
  // interfaceInfo 相关
  interfaceId?: string;
  interfaceName?: string;
  nodeId?: string;

  // sourceContext 相关
  protocolId?: string;
  packetId?: string;
  sourceType?: 'hierarchy' | 'protocol';
  sourceId?: string;

  // EditorOptions 相关
  showPacketList?: boolean;
  selectedPacketId?: string;
  packetData?: PacketData;
  preloadedPackets?: Array<{
    id: number;
    name: string;
    message_id: string;
    version: string;
    direction: 'input' | 'output';
    fields: any[];
  }>;
  readonly?: boolean;
}

export function useInterfacePacketRefs(
  props: CompOptions
) {
  // 可编辑的引用列表
  const packetRefListLocal = ref<Array<{ packet_id: number; direction: 'input' | 'output' }>>([]);
  const loadingPacketRefs = ref(false);
  const initialLoadDone = ref(false);

  // 当前列表展示数据（不做缓存复用）
  const packetList = ref<PacketData[]>([]);

  async function reloadPacketListFromRefs(): Promise<void> {
    if (!props.showPacketList) {
      packetList.value = [];
      return;
    }

    const refList = Array.isArray(packetRefListLocal.value) ? packetRefListLocal.value : [];
    if (refList.length === 0) {
      packetList.value = [];
      return;
    }

    // 使用批量查询接口一次性获取所有报文名称
    const result: PacketData[] = [];
    if (refList.length > 0) {
      const packetIds = refList.map(ref => ref.packet_id);
      try {
        const messagesRes = await getMessagesByIds({ ids: packetIds });
        if (messagesRes?.status === 'success' && Array.isArray(messagesRes.datum)) {
          // 构建 packet_id -> name 的映射
          const packetNameMap = new Map<number, string>();
          for (const msg of messagesRes.datum) {
            if (msg?.id && msg?.name) {
              packetNameMap.set(Number(msg.id), msg.name);
            }
          }
          // 按 refList 顺序构建结果列表
          for (const ref of refList) {
            const name = packetNameMap.get(ref.packet_id);
            if (name) {
              result.push({
                id: ref.packet_id,
                name: name,
                direction: ref.direction,
                fields: []
              });
            }
            // 如果没有找到对应名称，说明报文已被删除，不添加到列表
          }
        }
      } catch (error) {
        console.error('[useInterfacePacketRefs] 批量查询报文名称失败:', error);
        // 降级：显示 ID
        for (const ref of refList) {
          result.push({
            id: ref.packet_id,
            name: `报文 ${ref.packet_id}`,
            direction: ref.direction,
            fields: []
          });
        }
      }
    }

    packetList.value = result;
  }

  /**
   * 从后端加载接口的报文引用列表
   * @param overrideInterfaceId 可选，覆盖 props.interfaceId
   * @param overrideNodeId 可选，覆盖 props.nodeId
   */
  async function loadInterfacePacketRefs(overrideInterfaceId?: string, overrideNodeId?: string): Promise<void> {
    const targetInterfaceId = overrideInterfaceId || props.interfaceId;
    const targetNodeId = overrideNodeId || props.nodeId;

    console.log('[useInterfacePacketRefs] loadInterfacePacketRefs 被调用', {
      showPacketList: props.showPacketList,
      nodeId: targetNodeId,
      interfaceId: targetInterfaceId,
      hasPreloadedPackets: !!props.preloadedPackets,
      preloadedPacketsLength: props.preloadedPackets?.length
    });

    if (!props.showPacketList) return;
    if (!targetNodeId || !targetInterfaceId) return;

    initialLoadDone.value = false;

    // 优先使用预加载数据
    if (props.preloadedPackets && props.preloadedPackets.length > 0) {
      console.log('[useInterfacePacketRefs] 使用预加载数据:', props.preloadedPackets);
      loadingPacketRefs.value = true;
      try {
        const refList: Array<{ packet_id: number; direction: 'input' | 'output' }> = [];
        for (const packet of props.preloadedPackets) {
          const id = typeof packet.id === 'number' ? packet.id : Number(packet.id);
          if (Number.isFinite(id) && id > 0) {
            // 验证 direction 字段
            if (!packet.direction || (packet.direction !== 'input' && packet.direction !== 'output')) {
              throw new Error(`报文 #${id} 缺少 direction 字段或值无效，必须是 'input' 或 'output'`);
            }
            refList.push({
              packet_id: id,
              direction: packet.direction
            });
          }
        }
        packetRefListLocal.value = refList;
        console.log('[useInterfacePacketRefs] 预加载数据处理完成，refList:', refList);
        await reloadPacketListFromRefs();
      } catch (error) {
        console.error('[InterfaceEditor] 使用预加载数据失败:', error);
      } finally {
        loadingPacketRefs.value = false;
        initialLoadDone.value = true;
      }
      return;
    }

    // 从后端加载
    console.log('[useInterfacePacketRefs] 从后端加载数据');
    try {
      loadingPacketRefs.value = true;

      const ensureRes = await communicationNodeApi.ensureNodeInterfaceContainer(targetNodeId);
      if (ensureRes.status !== 'success' || !ensureRes.datum?.id) {
        throw new Error(ensureRes.message || '获取节点接口容器失败');
      }

      const container = ensureRes.datum as any;
      const endpointList = Array.isArray(container.endpoint_description) ? container.endpoint_description : [];
      console.log('[useInterfacePacketRefs] 获取到 endpointList:', endpointList);

      const endpoint = endpointList.find((e: any) => String(e?.interface_id || '').trim() === String(targetInterfaceId));
      console.log('[useInterfacePacketRefs] 找到的 endpoint:', endpoint);

      if (endpoint && endpoint.packet_ref_list) {
        packetRefListLocal.value = normalizeNumberedList<{ packet_id: number; direction: 'input' | 'output' }>(
          endpoint.packet_ref_list,
          'packet_id'
        );
        console.log('[useInterfacePacketRefs] 加载成功，packetRefListLocal:', packetRefListLocal.value);
      } else {
        packetRefListLocal.value = [];
        console.log('[useInterfacePacketRefs] 未找到 endpoint 或 packet_ref_list 为空');
      }
      await reloadPacketListFromRefs();
    } catch (error) {
      console.error('[InterfaceEditor] 加载报文引用列表失败:', error);
      ElMessage.error('加载报文列表失败');
      packetRefListLocal.value = [];
      packetList.value = [];
    } finally {
      loadingPacketRefs.value = false;
      initialLoadDone.value = true;
    }
  }

  /**
   * 回写 packet_ref_list 到后端
   * @param overrideInterfaceId 可选，覆盖 props.interfaceId
   * @param overrideNodeId 可选，覆盖 props.nodeId
   */
  async function savePacketRefListToBackend(overrideInterfaceId?: string, overrideNodeId?: string): Promise<void> {
    const targetInterfaceId = overrideInterfaceId || props.interfaceId;
    const targetNodeId = overrideNodeId || props.nodeId;

    if (!targetNodeId) {
      ElMessage.warning('缺少节点ID，无法保存');
      return;
    }
    if (!targetInterfaceId) {
      ElMessage.warning('缺少接口ID，无法保存');
      return;
    }

    const ensureRes = await communicationNodeApi.ensureNodeInterfaceContainer(targetNodeId);
    if (ensureRes.status !== 'success' || !ensureRes.datum?.id) {
      throw new Error(ensureRes.message || '确保节点接口容器失败');
    }

    const container = ensureRes.datum as any;
    const containerId = String(container.id);
    const endpointList = Array.isArray(container.endpoint_description) ? container.endpoint_description : [];
    let idx = endpointList.findIndex((e: any) => String(e?.interface_id || '').trim() === String(targetInterfaceId));

    // 如果找不到接口配置，自动创建一个默认接口
    if (idx < 0) {
      const newEndpoint = {
        interface_id: String(targetInterfaceId),
        name: `接口_${targetInterfaceId}`,
        type: 'TCP Server',
        packet_ref_list: []
      };
      endpointList.push(newEndpoint);
      idx = endpointList.length - 1;
    }

    const newEndpoint = Object.assign({}, endpointList[idx], {
      packet_ref_list: packetRefListLocal.value.map((r) => ({ packet_id: r.packet_id, direction: r.direction }))
    });
    const newEndpointList = [...endpointList];
    newEndpointList.splice(idx, 1, newEndpoint);

    const updateRes = await communicationNodeApi.updateEndpoints(containerId, newEndpointList);
    if (updateRes.status !== 'success') {
      throw new Error(updateRes.message || '保存报文关联失败');
    }
  }

  // 监听引用列表变化，按需刷新（不缓存）
  watch(
    () => packetRefListLocal.value,
    async () => {
      await reloadPacketListFromRefs();
    },
    { immediate: true, deep: true }
  );

  // 获取报文方向文本
  function getPacketDirectionText(packet: PacketData): string {
    const resolved_id = resolve_numeric_id(packet.id);
    if (!resolved_id) return '';
    const ref = packetRefListLocal.value.find((r) => r.packet_id === Number(resolved_id));
    if (!ref) return '';
    return ref.direction === 'output' ? '发送' : '接收';
  }

  return {
    packetRefListLocal,
    loadingPacketRefs,
    initialLoadDone,
    packetList,
    loadInterfacePacketRefs,
    savePacketRefListToBackend,
    getPacketDirectionText,
  };
}
