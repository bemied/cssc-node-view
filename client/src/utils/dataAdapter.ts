/**
 * 数据适配器工具
 * 提供后端数据到前端视图模型的数据转换函数
 */

import type { CommunicationNode } from '@/api/communicationNode';
import { INTERFACE_TYPE } from '@/views/ide/constants';

// ========== 类型定义 ==========

/**
 * 前端接口列表项接口
 */
export interface InterfaceItem {
  id: string;
  name: string;
  category: string;
  type: string;
  detail: string;
  packetCount: number;
  direction: 'input' | 'output';
  raw?: any;
}

// ========== 数据转换函数 ==========

/**
 * 将后端通信节点数据转换为前端接口列表格式
 * @param {CommunicationNode} node - 后端通信节点数据，包含 id、name、endpoint_description 等字段
 * @returns {InterfaceItem} 前端接口列表项，包含 category、type、direction、detail 等视图所需字段
 */
export function convertNodeToInterfaceItem(node: CommunicationNode): InterfaceItem {
  let category = 'msg';
  let type = 'Msg';
  let detail = 'Internal Message';
  let direction: 'input' | 'output' = 'input';

  if (node.endpoint_description && node.endpoint_description.length > 0) {
    const endpoint = node.endpoint_description[0];
    type = String(endpoint.type || '');

    // 读取 direction 字段
    if (endpoint.direction === 'input' || endpoint.direction === 'output') {
      direction = endpoint.direction;
    } else {
      throw new Error(`endpoint.direction 缺失或无效，当前值: ${endpoint.direction}。请确保接口配置中包含有效的 direction 字段。`);
    }

    // 根据类型确定 category 和 detail
    if (type.includes('TCP')) {
      category = INTERFACE_TYPE.TCP;
      if (type === 'TCP Server') {
        detail = `Server ${endpoint.host || '0.0.0.0'}:${endpoint.port || '-'}`;
      } else {
        detail = `Client ${endpoint.remote_host || '-'}:${endpoint.remote_port || '-'}`;
      }
    } else if (type.includes('UDP')) {
      category = INTERFACE_TYPE.UDP;
      if (type === 'UDP Multicast') {
        detail = `Multicast ${endpoint.group || '-'}:${endpoint.port || '-'}`;
      } else {
        detail = `${endpoint.host || '-'}:${endpoint.port || '-'}`;
      }
    } else if (type === 'Serial') {
      category = 'serial';
      detail = `${endpoint.port_name || '(未设置)'} @ ${endpoint.baud_rate || '-'} baud`;
    } else if (type === 'CAN') {
      category = 'can';
      detail = `${endpoint.can_channel || '(未设置)'} @ ${endpoint.can_bitrate || '-'} bps`;
    }
  }

  return {
    id: node.id,
    name: node.name,
    category,
    type,
    detail,
    direction,
    packetCount: 0,
    raw: node
  };
}
