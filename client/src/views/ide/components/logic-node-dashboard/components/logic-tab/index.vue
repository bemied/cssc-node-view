<!--
  逻辑流 Tab
  显示节点的逻辑流列表，支持添加、配置逻辑流
-->
<template>
  <div class="ide-logic-list">
    <div class="ide-logic-header">
      <h3 class="ide-logic-title">
        逻辑流列表
      </h3>

      <button class="ide-logic-add-btn" @click="handleAddLogic">
        <el-icon><Plus /></el-icon>
        新建逻辑
      </button>
    </div>

    <div v-if="logicList.length > 0" class="ide-logic-items">
      <div
        v-for="logic in logicList"
        :key="logic.id"
        class="ide-logic-card"
      >
        <div class="ide-logic-card-left">
          <div class="ide-logic-icon">
            <TrendCharts class="ide-logic-icon-svg" />
          </div>

          <div class="ide-logic-info">
            <h4 class="ide-logic-name">
              {{ logic.name }}
            </h4>

            <p class="ide-logic-trigger">
              触发: {{ logic.trigger }}
            </p>
          </div>
        </div>

        <div class="ide-logic-card-right">
          <div class="ide-logic-actions">
            <el-tooltip content="查看逻辑流" placement="top" :show-after="500">
              <button class="ide-logic-config-btn btn-secondary" @click="handleViewLogic(logic)">
                <el-icon><View /></el-icon>
                查看
              </button>
            </el-tooltip>

            <el-tooltip content="编排逻辑流" placement="top" :show-after="500">
              <button class="ide-logic-config-btn btn-primary" @click="handleConfigLogic(logic)">
                <el-icon><Operation /></el-icon>
                编排
              </button>
            </el-tooltip>

            <el-tooltip content="删除逻辑流" placement="top" :show-after="500">
              <button class="ide-logic-config-btn btn-danger" @click="handleDeleteLogic(logic)">
                <el-icon><DeleteFilled /></el-icon>
                删除
              </button>
            </el-tooltip>
          </div>
        </div>
      </div>
    </div>

    <div v-else class="ide-list-empty">
      <p>暂无逻辑流配置</p>

      <button class="ide-logic-add-btn" @click="handleAddLogic">
        <el-icon><Plus /></el-icon>
        新建逻辑
      </button>
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, computed } from 'vue';
import { useRouter, useRoute } from 'vue-router';
import { ElMessage, ElMessageBox } from 'element-plus';
import { Plus, View, Operation, DeleteFilled, TrendCharts } from '@element-plus/icons-vue';

/**
 * 逻辑流数据结构
 */
interface LogicFlow {
  id: string;
  name: string;
  trigger: string;
  status: 'edit' | 'view';
}

const router = useRouter();
const route = useRoute();

const nodeId = computed(() => {
  return route.query.systemNodeId as string || '';
});

const logicList = ref<LogicFlow[]>([
  {
    id: 'lg-foc',
    name: 'FOC_Control_Loop',
    trigger: 'Cyclic (50μs)',
    status: 'edit'
  },
  {
    id: 'lg-thermal',
    name: 'Thermal_Monitor',
    trigger: 'Cyclic (100ms)',
    status: 'view'
  }
]);

/**
 * 查看逻辑流（只读模式）
 * 跳转到逻辑流编排页面，以查看模式打开
 * @param {LogicFlow} logic - 逻辑流对象
 * @returns {void} 无返回值
 */
function handleViewLogic(logic: LogicFlow) {
  const id = nodeId.value;
  if (!id) return;

  router.push({
    path: '/editor/ide/flow',
    query: {
      systemNodeId: id,
      logicId: logic.id,
      mode: 'view'
    }
  });
}

/**
 * 配置逻辑流（编辑模式）
 * 跳转到逻辑流编排页面，以编辑模式打开
 * @param {LogicFlow} logic - 逻辑流对象
 * @returns {void} 无返回值
 */
function handleConfigLogic(logic: LogicFlow) {
  const id = nodeId.value;
  if (!id) return;

  router.push({
    path: '/editor/ide/flow',
    query: {
      systemNodeId: id,
      logicId: logic.id,
      mode: 'edit'
    }
  });
}

/**
 * 删除逻辑流
 * 从列表中移除指定逻辑流，需要用户确认
 * @param {LogicFlow} logic - 要删除的逻辑流对象
 * @returns {Promise<void>} 无返回值
 */
async function handleDeleteLogic(logic: LogicFlow) {
  try {
    await ElMessageBox.confirm(
      `确定要删除逻辑流 "${logic.name}" 吗？此操作不可恢复。`,
      '删除确认',
      {
        confirmButtonText: '确定',
        cancelButtonText: '取消',
        type: 'warning'
      }
    );

    // TODO: 调用后端API删除逻辑流
    // const result = await logicAlgorithmApi.delete(logic.id);
    // if (result.status !== 'success') {
    //   throw new Error(result.message || '删除失败');
    // }

    // 临时处理：从mock数据中删除
    const index = logicList.value.findIndex(item => item.id === logic.id);
    if (index > -1) {
      logicList.value.splice(index, 1);
    }

    ElMessage.success('逻辑流删除成功');
    // await loadLogicList();  // 实际API调用后需要重新加载
  } catch (error: any) {
    if (error !== 'cancel') {
      console.error('删除逻辑流失败:', error);
      ElMessage.error(error.message || '删除逻辑流失败');
    }
  }
}

/**
 * 添加新逻辑流
 * 生成新的逻辑流 ID，然后跳转到编排页面
 * @returns {void} 无返回值
 */
function handleAddLogic() {
  const id = nodeId.value;
  if (!id) return;

  const newLogicId = `logic-${Date.now()}-${Math.random().toString(36).substr(2, 9)}`;

  router.push({
    path: '/editor/ide/flow',
    query: {
      systemNodeId: id,
      logicId: newLogicId,
      mode: 'edit'
    }
  });
}
</script>

<style lang="scss" scoped>
@use '../../../index.scss' as *;
@use './index.scss' as *;
</style>
