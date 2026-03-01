<template>
  <el-dialog
    v-model="dialogVisible"
    :title="`接口连接配置 - ${connectionConfig.name}`"
    width="680px"
    destroy-on-close
  >
    <div class="connection-config-form">
      <!-- 接口名称 -->
      <div class="form-row">
        <div class="form-group">
          <label class="form-label">
            <span class="form-required">
              *
            </span>
            接口名称
          </label>

          <input
            v-model="connectionConfig.name"
            type="text"
            class="form-control"
            placeholder="请输入接口名称"
          />
        </div>

        <div class="form-group">
          <label class="form-label">
            <span class="form-required">
              *
            </span>
            连接方式
          </label>

          <el-select
            v-model="connectionConfig.type"
            placeholder="请选择连接方式"
            class="form-control-select"
            @change="handleConnectionTypeChange"
          >
            <el-option
              v-for="item in connectionTypeOptionList"
              :key="item.value"
              :label="item.label"
              :value="item.value"
            />
          </el-select>
        </div>
      </div>

      <!-- 方向选择（DDS 不需要，因为同一个 Participant 可以同时发布和订阅） -->
      <div v-if="connectionConfig.type !== 'DDS'" class="form-row">
        <div class="form-group">
          <label class="form-label">
            <span class="form-required">
              *
            </span>
            数据方向
          </label>

          <el-radio-group v-model="connectionConfig.direction" class="form-radio-group">
            <el-radio value="input">
              接收 (Input)
            </el-radio>

            <el-radio value="output">
              发送 (Output)
            </el-radio>
          </el-radio-group>
        </div>
      </div>

      <!-- TCP 配置 -->
      <template v-if="connectionConfig.type === 'TCP Server' || connectionConfig.type === 'TCP Client'">
        <div class="form-section-title">
          TCP 配置
        </div>

        <div class="form-row">
          <div class="form-group">
            <label class="form-label">
              {{ connectionConfig.type === 'TCP Server' ? '监听地址' : '目标地址' }}
            </label>

            <input
              v-model="currentConfig.host"
              type="text"
              class="form-control"
              :placeholder="connectionConfig.type === 'TCP Server' ? '0.0.0.0 表示所有网卡' : '请输入目标IP'"
            />
          </div>

          <div class="form-group">
            <label class="form-label">
              {{ connectionConfig.type === 'TCP Server' ? '监听端口' : '目标端口' }}
            </label>

            <el-input-number
              v-model="currentConfig.port"
              :min="1"
              :max="65535"
              controls-position="right"
              placeholder="端口号"
            />
          </div>
        </div>

        <div v-if="connectionConfig.type === 'TCP Client'" class="form-row">
          <div class="form-group">
            <label class="form-label">
              超时时间 (ms)
            </label>

            <el-input-number
              v-model="currentConfig.timeout"
              :min="0"
              :max="300000"
              :step="1000"
              controls-position="right"
              placeholder="连接超时"
            />
          </div>

          <div class="form-group">
            <label class="form-label">
              数据编码
            </label>

            <el-select v-model="currentConfig.encoding" class="form-control-select">
              <el-option label="UTF-8" value="utf8" />

              <el-option label="ASCII" value="ascii" />

              <el-option label="HEX" value="hex" />

              <el-option label="Base64" value="base64" />
            </el-select>
          </div>
        </div>
      </template>

      <!-- UDP 配置 -->
      <template v-if="connectionConfig.type === 'UDP' || connectionConfig.type === 'UDP Multicast'">
        <div class="form-section-title">
          UDP 配置
        </div>

        <div class="form-row">
          <div class="form-group">
            <label class="form-label">
              <span v-if="connectionConfig.type === 'UDP' && connectionConfig.direction === 'output'" class="form-required">*</span>
              {{ connectionConfig.type === 'UDP' && connectionConfig.direction === 'output' ? '源地址' : connectionConfig.type === 'UDP' ? '监听地址' : '监听地址' }}
            </label>

            <input
              v-model="currentConfig.host"
              type="text"
              class="form-control"
              :placeholder="connectionConfig.type === 'UDP' && connectionConfig.direction === 'output' ? '请输入源IP地址' : '0.0.0.0 表示所有网卡'"
            />
          </div>

          <div class="form-group">
            <label class="form-label">
              <span v-if="connectionConfig.type === 'UDP' && connectionConfig.direction === 'output'" class="form-required">*</span>
              {{ connectionConfig.type === 'UDP' && connectionConfig.direction === 'output' ? '源端口' : connectionConfig.type === 'UDP' ? '监听端口' : '监听端口' }}
            </label>

            <el-input-number
              v-model="currentConfig.port"
              :min="connectionConfig.type === 'UDP' && connectionConfig.direction === 'output' ? 0 : 1"
              :max="65535"
              controls-position="right"
              :placeholder="connectionConfig.type === 'UDP' && connectionConfig.direction === 'output' ? '源端口号' : '端口号'"
            />
          </div>
        </div>

        <!-- 组播地址字段仅在 UDP Multicast 模式下显示 -->
        <div v-if="connectionConfig.type === 'UDP Multicast'" class="form-row">
          <div class="form-group">
            <label class="form-label">
              组播地址
            </label>

            <input
              v-model="currentConfig.group"
              type="text"
              class="form-control"
              placeholder="例如: 239.1.1.100"
            />
          </div>

          <div class="form-group">
            <label class="form-label">
              数据编码
            </label>

            <el-select v-model="currentConfig.encoding" class="form-control-select">
              <el-option label="UTF-8" value="utf8" />

              <el-option label="ASCII" value="ascii" />

              <el-option label="HEX" value="hex" />

              <el-option label="Base64" value="base64" />
            </el-select>
          </div>
        </div>

        <!-- UDP 普通模式下的数据编码字段 -->
        <div v-if="connectionConfig.type === 'UDP'" class="form-row">
          <div class="form-group">
            <label class="form-label">
              数据编码
            </label>

            <el-select v-model="currentConfig.encoding" class="form-control-select">
              <el-option label="UTF-8" value="utf8" />

              <el-option label="ASCII" value="ascii" />

              <el-option label="HEX" value="hex" />

              <el-option label="Base64" value="base64" />
            </el-select>
          </div>
        </div>
      </template>

      <!-- Serial 配置 -->
      <template v-if="connectionConfig.type === 'Serial'">
        <div class="form-section-title">
          串口配置
        </div>

        <div class="form-row">
          <div class="form-group">
            <label class="form-label">
              串口名称
            </label>

            <input
              v-model="currentConfig.portName"
              type="text"
              class="form-control"
              placeholder="例如: /dev/ttyS0 或 COM1"
            />
          </div>

          <div class="form-group">
            <label class="form-label">
              波特率
            </label>

            <el-select v-model="currentConfig.baudRate" class="form-control-select">
              <el-option :label="9600" :value="9600" />

              <el-option :label="19200" :value="19200" />

              <el-option :label="38400" :value="38400" />

              <el-option :label="57600" :value="57600" />

              <el-option :label="115200" :value="115200" />

              <el-option :label="230400" :value="230400" />

              <el-option :label="460800" :value="460800" />

              <el-option :label="921600" :value="921600" />
            </el-select>
          </div>
        </div>

        <div class="form-row">
          <div class="form-group">
            <label class="form-label">
              数据位
            </label>

            <el-select v-model="currentConfig.dataBits" class="form-control-select">
              <el-option :label="7" :value="7" />

              <el-option :label="8" :value="8" />
            </el-select>
          </div>

          <div class="form-group">
            <label class="form-label">
              停止位
            </label>

            <el-select v-model="currentConfig.stopBits" class="form-control-select">
              <el-option :label="1" :value="1" />

              <el-option :label="2" :value="2" />
            </el-select>
          </div>
        </div>

        <div class="form-row">
          <div class="form-group">
            <label class="form-label">
              校验位
            </label>

            <el-select v-model="currentConfig.parity" class="form-control-select">
              <el-option label="无" value="none" />

              <el-option label="奇校验" value="odd" />

              <el-option label="偶校验" value="even" />
            </el-select>
          </div>
        </div>
      </template>

      <!-- CAN 配置 -->
      <template v-if="connectionConfig.type === 'CAN'">
        <div class="form-section-title">
          CAN 配置
        </div>

        <div class="form-row">
          <div class="form-group">
            <label class="form-label">
              CAN 通道
            </label>

            <input
              v-model="currentConfig.canChannel"
              type="text"
              class="form-control"
              placeholder="例如: can0"
            />
          </div>

          <div class="form-group">
            <label class="form-label">
              波特率
            </label>

            <el-select v-model="currentConfig.canBitrate" class="form-control-select">
              <el-option label="125 kbps" :value="125000" />

              <el-option label="250 kbps" :value="250000" />

              <el-option label="500 kbps" :value="500000" />

              <el-option label="1 Mbps" :value="1000000" />
            </el-select>
          </div>
        </div>
      </template>

      <!-- DDS 配置 -->
      <template v-if="connectionConfig.type === 'DDS'">
        <div class="form-section-title">
          DDS 配置
        </div>

        <div class="form-row">
          <div class="form-group">
            <label class="form-label">
              <span class="form-required">*</span>
              Domain ID
            </label>

            <el-input-number
              v-model="currentConfig.domainId"
              :min="0"
              :max="232"
              controls-position="right"
              placeholder="0-232"
            />
          </div>

          <div class="form-group">
            <label class="form-label">
              Participant 名称
            </label>

            <input
              v-model="currentConfig.participantName"
              type="text"
              class="form-control"
              placeholder="可选，用于标识"
            />
          </div>
        </div>

        <!-- DDS 高级配置（可折叠） -->
        <div class="form-advanced-section">
          <div
            class="form-advanced-header"
            @click="ddsAdvancedExpanded = !ddsAdvancedExpanded"
          >
            <el-icon><component :is="ddsAdvancedExpanded ? ArrowDown : ArrowRight" /></el-icon>
            <span>高级配置</span>
          </div>

          <div v-show="ddsAdvancedExpanded" class="form-advanced-body">
            <div class="form-row">
              <div class="form-group">
                <label class="form-label">
                  发现协议
                </label>

                <el-select v-model="currentConfig.discoveryProtocol" class="form-control-select">
                  <el-option label="Simple (SPDP)" value="simple" />
                  <el-option label="Discovery Server" value="server" />
                </el-select>
              </div>

              <div class="form-group">
                <label class="form-label">
                  传输层
                </label>

                <el-select v-model="currentConfig.transport" class="form-control-select">
                  <el-option label="UDP" value="udp" />
                  <el-option label="TCP" value="tcp" />
                  <el-option label="共享内存 (SHM)" value="shm" />
                </el-select>
              </div>
            </div>

            <div v-if="currentConfig.discoveryProtocol === 'server'" class="form-row">
              <div class="form-group">
                <label class="form-label">
                  Discovery Server 地址
                </label>

                <input
                  v-model="currentConfig.discoveryServer"
                  type="text"
                  class="form-control"
                  placeholder="例如: 192.168.1.100:11811"
                />
              </div>

              <div class="form-group" />
            </div>

            <div class="form-row">
              <div class="form-group">
                <label class="form-label">
                  网络接口
                </label>

                <input
                  v-model="currentConfig.networkInterface"
                  type="text"
                  class="form-control"
                  placeholder="留空使用所有接口"
                />
              </div>

              <div class="form-group" />
            </div>
          </div>
        </div>
      </template>
    </div>

    <template #footer>
      <div class="dialog-footer">
        <el-button type="primary" :loading="saving" @click="handleSave">
          <el-icon><Select /></el-icon>
          保存连接配置
        </el-button>
      </div>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { ref, reactive, nextTick, computed, onMounted } from 'vue';
import { ElMessage } from 'element-plus';
import { ArrowDown, ArrowRight, Select } from '@element-plus/icons-vue';
import { useRoute } from 'vue-router';
import { communicationNodeApi } from '@/api/communicationNode';
import { buildEndpointDescription, loadFromEndpointDescription, getCurrentConfig } from '@/utils/connectionUtils';

/**
 * 连接配置对话框选项
 */
interface ConnectionConfigDialogOptions {
  interfaceName: string;
  interfaceId: string;
  nodeId: string;
}

const props = defineProps<{
  compOptions: ConnectionConfigDialogOptions;
  visible: boolean;
}>();

const emit = defineEmits<{
  (e: 'saved'): void;
  (e: 'update:visible', value: boolean): void;
}>();

// 直接从 URL 读取参数
const route = useRoute();
const systemNodeId = computed(() => props.compOptions.nodeId || route.query.systemNodeId as string || '');
const interfaceId = computed(() => props.compOptions.interfaceId || route.query.interfaceId as string || '');

// 弹窗显示状态：双向绑定
const dialogVisible = computed({
  get: () => props.visible,
  set: (val: boolean) => emit('update:visible', val)
});

const saving = ref(false);

// 连接方式选项
const connectionTypeOptionList = [
  { value: 'TCP Server', label: 'TCP Server' },
  { value: 'TCP Client', label: 'TCP Client' },
  { value: 'UDP', label: 'UDP' },
  { value: 'UDP Multicast', label: 'UDP Multicast' },
  { value: 'DDS', label: 'DDS' },
  { value: 'Serial', label: '串口 (Serial)' },
  { value: 'CAN', label: 'CAN 总线' }
];

// 连接配置数据 - 每种连接类型有独立配置，互不干扰
const connectionConfig = reactive({
  // 基础信息
  name: '',
  type: 'TCP Server' as string,
  direction: 'input' as 'input' | 'output',

  // 各类型独立配置（键值对唯一，互不影响）
  tcp_server: { host: '0.0.0.0', port: 8080, timeout: 30000, encoding: 'utf8' },
  tcp_client: { host: '', port: 8080, timeout: 30000, encoding: 'utf8' },
  udp_input: { host: '0.0.0.0', port: 8080, encoding: 'utf8' },
  udp_output: { host: '', port: 0, encoding: 'utf8' },
  udp_multicast: { group: '', port: 8080, encoding: 'utf8' },
  serial: { portName: '', baudRate: 115200, dataBits: 8, stopBits: 1, parity: 'none' },
  can: { canChannel: '', canBitrate: 500000 },
  dds: { domainId: 0, participantName: '', discoveryProtocol: 'simple' as 'simple' | 'server', discoveryServer: '', transport: 'udp' as 'udp' | 'tcp' | 'shm', networkInterface: '' }
});

// 计算当前激活的配置对象，复用工具函数
const currentConfig = computed(() => getCurrentConfig(connectionConfig));

// DDS 高级配置展开状态
const ddsAdvancedExpanded = ref(false);

// 连接方式变更处理（独立配置，无需重置逻辑）
function handleConnectionTypeChange() {
  // 各种配置独立存储，切换连接类型时自动使用对应配置
}

/**
 * 加载接口连接配置
 * @returns {Promise<void>} 无返回值
 */
async function loadConfig() {
  // 新建模式：使用父组件传入的名称
  if (interfaceId.value === 'new') {
    connectionConfig.name = props.compOptions.interfaceName;
    // 各类型配置对象已有默认值，无需额外处理
    return;
  }

  // 编辑模式：从后端加载现有配置
  try {
    const ensureRes = await communicationNodeApi.ensureNodeInterfaceContainer(systemNodeId.value);

    if (ensureRes.status !== 'success') {
      throw new Error(ensureRes.message || '确保节点接口容器失败');
    }
    if (!ensureRes.datum?.id) {
      throw new Error('返回数据缺少节点ID');
    }
    const container = ensureRes.datum as any;
    const endpointList = Array.isArray(container.endpoint_description) ? container.endpoint_description : [];
    const endpoint = endpointList.find((e: any) => String(e?.interface_id || '').trim() === interfaceId.value);

    if (endpoint) {
      loadFromEndpointDescription(endpoint, connectionConfig);
      // 如果后端 name 为空，使用父组件传入的名称作为后备
      if (!connectionConfig.name) {
        connectionConfig.name = props.compOptions.interfaceName;
      }
    } else {
      // 接口不存在，使用父组件传入的名称
      connectionConfig.name = props.compOptions.interfaceName;
    }
  } catch (error) {
    // 如果获取失败（可能节点不存在），使用接口名称作为默认值
    connectionConfig.name = props.compOptions.interfaceName;
    console.warn('加载接口连接配置失败，使用默认值:', error);
  }
}

/**
 * 保存配置
 * @returns {Promise<void>} 无返回值
 */
async function handleSave() {
  // 校验必填字段
  if (!connectionConfig.name) {
    ElMessage.warning('请输入接口名称');
    return;
  }

  // UDP 发送模式校验源地址和源端口
  if (connectionConfig.type === 'UDP' && connectionConfig.direction === 'output') {
    if (!currentConfig.host) {
      ElMessage.warning('UDP 发送模式下，源地址为必填项');
      return;
    }
    if (!currentConfig.port) {
      ElMessage.warning('UDP 发送模式下，源端口为必填项');
      return;
    }
  }

  if (!systemNodeId.value) {
    ElMessage.warning('缺少节点ID，无法保存');
    return;
  }

  saving.value = true;

  try {
    const ensureRes = await communicationNodeApi.ensureNodeInterfaceContainer(systemNodeId.value);

    if (ensureRes.status !== 'success') {
      throw new Error(ensureRes.message || '确保节点接口容器失败');
    }
    if (!ensureRes.datum?.id) {
      throw new Error('返回数据缺少节点ID');
    }

    const container = ensureRes.datum as any;
    const containerId = String(container.id);
    const endpointList = Array.isArray(container.endpoint_description) ? container.endpoint_description : [];

    const endpointDescription = buildEndpointDescription(connectionConfig) as any;
    // 设置 interface_id：新建生成，编辑复用
    const newInterfaceId =
      interfaceId.value === 'new'
        ? (globalThis.crypto && 'randomUUID' in globalThis.crypto ? (globalThis.crypto as any).randomUUID() : `iface-${Date.now()}-${Math.random().toString(36).slice(2, 10)}`)
        : interfaceId.value;

    endpointDescription.interface_id = newInterfaceId;
    endpointDescription.name = connectionConfig.name;

    // 编辑时保留 packet_ref_list（避免覆盖掉接口-报文关联）
    const oldIndex = endpointList.findIndex((e: any) => String(e?.interface_id || '').trim() === newInterfaceId);
    if (oldIndex >= 0) {
      const oldEndpoint = endpointList[oldIndex];
      if (Array.isArray(oldEndpoint?.packet_ref_list)) {
        endpointDescription.packet_ref_list = oldEndpoint.packet_ref_list;
      }
    }
    if (!Array.isArray(endpointDescription.packet_ref_list)) {
      endpointDescription.packet_ref_list = [];
    }

    const new_endpoint_list = [...endpointList];
    if (oldIndex >= 0) {
      new_endpoint_list.splice(oldIndex, 1, endpointDescription);
    } else {
      new_endpoint_list.push(endpointDescription);
    }

    const updateEndpointsResponse = await communicationNodeApi.updateEndpoints(containerId, new_endpoint_list);
    if (updateEndpointsResponse.status !== 'success') {
      throw new Error(updateEndpointsResponse.message || '保存接口配置失败');
    }

    ElMessage.success(interfaceId.value === 'new' ? '接口创建成功' : '接口连接配置保存成功');
    emit('saved');
  } catch (error: any) {
    console.error('保存接口连接配置失败:', error);
    ElMessage.error(error.message || '保存失败');
  } finally {
    saving.value = false;
  }
}

// 组件挂载时直接加载配置
onMounted(async () => {
  await nextTick();
  await loadConfig();
});
</script>

<style lang="scss" src="./index.scss"></style>