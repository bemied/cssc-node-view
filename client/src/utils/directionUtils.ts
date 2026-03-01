/**
 * 方向工具函数
 * 从 endpoint.direction 获取报文方向（禁止推导）
 */

/**
 * 获取方向，必须从 endpoint.direction 显式读取
 * @param {any} endpoint - 接口对象
 * @returns {'input' | 'output'} 方向
 * @throws {Error} 如果 endpoint.direction 不存在
 */
export function getDirection(endpoint: any): 'input' | 'output' {
  if (endpoint.direction === 'input' || endpoint.direction === 'output') {
    return endpoint.direction;
  }
  throw new Error(`endpoint.direction 缺失或无效，当前值: ${endpoint.direction}。请确保接口配置中包含有效的 direction 字段。`);
}
