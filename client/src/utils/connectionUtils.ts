import type { EndpointDescription } from '@/api/communicationNode';

// 连接配置类型定义 - 每种连接类型有独立配置，互不干扰
export interface ConnectionConfig {
  // 基础信息
  name: string;
  type: string;
  direction: 'input' | 'output';

  // 各类型独立配置（键值对唯一，互不影响）
  tcp_server: { host: string; port: number; timeout: number; encoding: string };
  tcp_client: { host: string; port: number; timeout: number; encoding: string };
  udp_input: { host: string; port: number; encoding: string };
  udp_output: { host: string; port: number; encoding: string };
  udp_multicast: { group: string; port: number; encoding: string };
  serial: { portName: string; baudRate: number; dataBits: number; stopBits: number; parity: string };
  can: { canChannel: string; canBitrate: number };
  dds: {
    domainId: number;
    participantName: string;
    discoveryProtocol: 'simple' | 'server';
    discoveryServer: string;
    transport: 'udp' | 'tcp' | 'shm';
    networkInterface: string;
  };
}

/**
 * 获取当前激活的配置对象
 * @param connectionConfig - 连接配置对象
 * @returns 当前类型的配置对象
 */
export function getCurrentConfig(connectionConfig: ConnectionConfig) {
  switch (connectionConfig.type) {
    case 'TCP Server':
      return connectionConfig.tcp_server;
    case 'TCP Client':
      return connectionConfig.tcp_client;
    case 'UDP':
      return connectionConfig.direction === 'output' ? connectionConfig.udp_output : connectionConfig.udp_input;
    case 'UDP Multicast':
      return connectionConfig.udp_multicast;
    case 'Serial':
      return connectionConfig.serial;
    case 'CAN':
      return connectionConfig.can;
    case 'DDS':
      return connectionConfig.dds;
    default:
      return connectionConfig.tcp_server;
  }
}

/**
 * 将连接配置转换为 endpoint_description 格式
 * @param connectionConfig - 连接配置对象
 * @returns endpoint_description 对象
 */
export function buildEndpointDescription(
  connectionConfig: ConnectionConfig
): EndpointDescription {
  const base: EndpointDescription = {
    interface_id: '',
    name: connectionConfig.name,
    type: connectionConfig.type,
    direction: connectionConfig.direction
  };

  const config = getCurrentConfig(connectionConfig);

  switch (connectionConfig.type) {
    case 'TCP Server':
      base.host = config.host;
      base.port = config.port;
      base.encoding = config.encoding;
      break;

    case 'TCP Client':
      base.remote_host = config.host;
      base.remote_port = config.port;
      base.timeout = config.timeout;
      base.encoding = config.encoding;
      break;

    case 'UDP Multicast':
      base.group = config.group;
      base.port = config.port;
      base.encoding = config.encoding;
      break;

    case 'UDP':
      if (connectionConfig.direction === 'output') {
        base.remote_host = config.host;
        base.remote_port = config.port;
      } else {
        base.host = config.host;
        base.port = config.port;
      }
      base.encoding = config.encoding;
      break;

    case 'Serial':
      base.port_name = config.portName;
      base.baud_rate = config.baudRate;
      base.data_bits = config.dataBits;
      base.stop_bits = config.stopBits;
      base.parity = config.parity;
      break;

    case 'CAN':
      base.can_channel = config.canChannel;
      base.can_bitrate = config.canBitrate;
      break;

    case 'DDS':
      base.domain_id = config.domainId;
      base.participant_name = config.participantName || '';
      base.discovery_protocol = config.discoveryProtocol || 'simple';
      if (config.discoveryProtocol === 'server' && config.discoveryServer) {
        base.discovery_server = config.discoveryServer;
      }
      base.transport = config.transport || 'udp';
      if (config.networkInterface) {
        base.network_interface = config.networkInterface;
      }
      break;
  }

  return base;
}

/**
 * 从 endpoint_description 加载连接配置
 * @param endpoint - endpoint_description 对象
 * @param connectionConfig - 连接配置对象（将被修改）
 */
export function loadFromEndpointDescription(
  endpoint: EndpointDescription,
  connectionConfig: ConnectionConfig
): void {
  // 读取基础字段
  connectionConfig.name = String(endpoint?.name || '').trim() || '';
  connectionConfig.type = String(endpoint?.type || '').trim() || '';

  // 读取 direction 字段
  if (endpoint.direction === 'input' || endpoint.direction === 'output') {
    connectionConfig.direction = endpoint.direction;
  } else {
    throw new Error(`endpoint.direction 缺失或无效，当前值: ${endpoint.direction}。请确保接口配置中包含有效的 direction 字段。`);
  }

  // 根据 type 设置连接配置到对应的独立配置对象
  if (endpoint.type === 'TCP Server') {
    connectionConfig.type = 'TCP Server';
    connectionConfig.tcp_server.host = endpoint.host || '0.0.0.0';
    connectionConfig.tcp_server.port = endpoint.port || 8080;
    connectionConfig.tcp_server.encoding = endpoint.encoding || 'utf8';
  } else if (endpoint.type === 'TCP Client') {
    connectionConfig.type = 'TCP Client';
    connectionConfig.tcp_client.host = endpoint.remote_host || '';
    connectionConfig.tcp_client.port = endpoint.remote_port || 8080;
    connectionConfig.tcp_client.timeout = endpoint.timeout || 30000;
    connectionConfig.tcp_client.encoding = endpoint.encoding || 'utf8';
  } else if (endpoint.type === 'UDP Multicast') {
    connectionConfig.type = 'UDP Multicast';
    connectionConfig.udp_multicast.group = endpoint.group || '';
    connectionConfig.udp_multicast.port = endpoint.port || 8080;
    connectionConfig.udp_multicast.encoding = endpoint.encoding || 'utf8';
  } else if (endpoint.type === 'UDP') {
    connectionConfig.type = 'UDP';
    if (endpoint.direction === 'output') {
      connectionConfig.udp_output.host = endpoint.remote_host || '';
      connectionConfig.udp_output.port = endpoint.remote_port || 0;
      connectionConfig.udp_output.encoding = endpoint.encoding || 'utf8';
    } else {
      connectionConfig.udp_input.host = endpoint.host || '0.0.0.0';
      connectionConfig.udp_input.port = endpoint.port || 8080;
      connectionConfig.udp_input.encoding = endpoint.encoding || 'utf8';
    }
  } else if (endpoint.type === 'Serial') {
    connectionConfig.type = 'Serial';
    connectionConfig.serial.portName = endpoint.port_name || '';
    connectionConfig.serial.baudRate = endpoint.baud_rate || 115200;
    connectionConfig.serial.dataBits = endpoint.data_bits || 8;
    connectionConfig.serial.stopBits = endpoint.stop_bits || 1;
    connectionConfig.serial.parity = endpoint.parity || 'none';
  } else if (endpoint.type === 'CAN') {
    connectionConfig.type = 'CAN';
    connectionConfig.can.canChannel = endpoint.can_channel || '';
    connectionConfig.can.canBitrate = endpoint.can_bitrate || 500000;
  } else if (endpoint.type === 'DDS') {
    connectionConfig.type = 'DDS';
    connectionConfig.dds.domainId = endpoint.domain_id ?? 0;
    connectionConfig.dds.participantName = endpoint.participant_name || '';
    connectionConfig.dds.discoveryProtocol = (endpoint.discovery_protocol as 'simple' | 'server') || 'simple';
    connectionConfig.dds.discoveryServer = endpoint.discovery_server || '';
    connectionConfig.dds.transport = (endpoint.transport as 'udp' | 'tcp' | 'shm') || 'udp';
    connectionConfig.dds.networkInterface = endpoint.network_interface || '';
  }
}
