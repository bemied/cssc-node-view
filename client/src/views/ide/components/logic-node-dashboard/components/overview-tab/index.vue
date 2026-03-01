<!--
  节点概览 Tab
  根据层级配置动态显示节点字段，支持编辑保存
-->
<template>
  <div class="ide-dashboard-overview">
    <div class="ide-dashboard-info-section">
      <div class="ide-dashboard-info-form">
        <div
          v-for="field in displayFields"
          :key="field.name"
          class="ide-dashboard-info-field"
        >
          <label class="ide-dashboard-info-label">
            <span v-if="field.name === 'name'" class="ide-dashboard-info-required">*</span>
            <span v-if="field.required && field.name !== 'name'" class="ide-dashboard-info-required">*</span>
            {{ field.label }}：
          </label>

          <input
            v-if="field.type === 'string'"
            v-model="formData[field.name]"
            type="text"
            class="ide-dashboard-info-input"
            :placeholder="field.placeholder"
            @change="handleSaveInfo"
          />

          <textarea
            v-else-if="field.type === 'textarea'"
            v-model="formData[field.name]"
            class="ide-dashboard-info-textarea"
            rows="4"
            :placeholder="field.placeholder"
            @change="handleSaveInfo"
          />

          <input
            v-else-if="field.type === 'number'"
            v-model.number="formData[field.name]"
            type="number"
            class="ide-dashboard-info-input"
            :placeholder="field.placeholder"
            @change="handleSaveInfo"
          />
        </div>
      </div>
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, watch, computed, onMounted } from 'vue';
import { ElMessage } from 'element-plus';
import { useSystemLevelDesignStore, useHierarchyConfigStore } from '@/stores';
import { MESSAGE } from '@/constants';
import type { HierarchyField } from '@/stores/hierarchy-config';

const props = defineProps<{
  nodeId: string;
  nodeData?: any;
}>();

const emit = defineEmits<{
  (e: 'error', error: any): void;
}>();

const systemDesignStore = useSystemLevelDesignStore();
const hierarchyConfigStore = useHierarchyConfigStore();

const formData = ref<Record<string, any>>({});
const is_loading_config = ref(false);

/**
 * 确保层级配置已加载
 */
async function ensureHierarchyConfigLoaded() {
  if (hierarchyConfigStore.hierarchyLevels.length === 0 && !is_loading_config.value) {
    is_loading_config.value = true;
    try {
      await hierarchyConfigStore.loadLevels();
    } finally {
      is_loading_config.value = false;
    }
  }
}

onMounted(ensureHierarchyConfigLoaded);

/**
 * 内置字段名称映射
 * name 是内置字段，其他字段从 properties 中获取
 */
const BUILTIN_FIELD_LABELS: Record<string, string> = {
  name: '名称'
};

/**
 * 字段类型映射
 * 将后端字段类型映射到前端组件类型
 */
const FIELD_TYPE_MAP: Record<string, 'string' | 'textarea' | 'number' | 'date' | 'select'> = {
  string: 'string',
  text: 'string',
  textarea: 'textarea',
  number: 'number',
  date: 'date',
  select: 'select'
};

/**
 * 获取显示字段列表
 * 根据 node_type_id 获取层级配置，合并内置字段和自定义字段
 */
const displayFields = computed(() => {
  const nodeTypeId = props.nodeData?.node_type_id;
  console.log('[OverviewTab] node_type_id:', nodeTypeId);
  console.log('[OverviewTab] hierarchyLevels length:', hierarchyConfigStore.hierarchyLevels.length);

  if (!nodeTypeId) {
    console.warn('[OverviewTab] node_type_id is empty, using default fields');
    return [{ name: 'name', label: '名称', type: 'string', required: true, placeholder: '请输入名称' }];
  }

  const levelConfig = hierarchyConfigStore.hierarchyLevels.find(l => l.id === nodeTypeId);
  console.log('[OverviewTab] levelConfig:', levelConfig);

  if (!levelConfig || !levelConfig.fields) {
    console.warn('[OverviewTab] levelConfig or fields not found, using default fields');
    return [{ name: 'name', label: '名称', type: 'string', required: true, placeholder: '请输入名称' }];
  }

  const fields: Array<{
    name: string
    label: string
    type: 'string' | 'textarea' | 'number' | 'date' | 'select'
    required: boolean
    placeholder: string
  }> = [];

  // 添加内置字段 name（始终存在）
  fields.push({
    name: 'name',
    label: BUILTIN_FIELD_LABELS.name,
    type: 'string',
    required: true,
    placeholder: '请输入名称'
  });

  // 添加层级配置的自定义字段（按 order 排序）
  const sortedFields = [...levelConfig.fields].sort((a, b) => (a.order || 0) - (b.order || 0));
  for (const field of sortedFields) {
    fields.push({
      name: field.name,
      label: field.name,
      type: FIELD_TYPE_MAP[field.type] || 'string',
      required: field.required,
      placeholder: field.placeholder || `请输入${field.name}`
    });
  }

  console.log('[OverviewTab] displayFields:', fields);
  return fields;
});

/**
 * 初始化表单数据
 * 从 props.nodeData 中提取节点信息，填充表单
 */
function initFormData() {
  console.log('[OverviewTab] initFormData called, nodeData:', props.nodeData);
  const newFormData: Record<string, any> = {};

  if (props.nodeData) {
    const props_data = props.nodeData.properties || {};
    console.log('[OverviewTab] props_data:', props_data);

    // name 是内置字段，存储在 properties.name 中
    newFormData.name = props_data.name || props.nodeData.name || '';

    // 其他字段从 properties 中获取
    for (const field of displayFields.value) {
      if (field.name !== 'name') {
        newFormData[field.name] = props_data[field.name] ?? '';
      }
    }
  } else {
    for (const field of displayFields.value) {
      newFormData[field.name] = '';
    }
  }

  console.log('[OverviewTab] formData initialized:', newFormData);
  formData.value = newFormData;
}

/**
 * 保存节点基本信息
 * 将表单数据更新到系统层级设计节点
 */
async function handleSaveInfo() {
  try {
    const updateData: Record<string, any> = {};

    // 构建 customFields 对象
    for (const field of displayFields.value) {
      if (field.name === 'name') {
        updateData.name = formData.value.name;
      } else {
        updateData[field.name] = formData.value[field.name];
      }
    }

    await systemDesignStore.updateHierarchyNode(props.nodeId, updateData);
    ElMessage.success(MESSAGE.SAVE_SUCCESS);
  } catch (error) {
    console.error('保存失败:', error);
    ElMessage.error(MESSAGE.SAVE_FAILED);
  }
}

watch(() => props.nodeData, initFormData, { immediate: true });
watch(() => displayFields.value.length, initFormData);
</script>

<style lang="scss" scoped>
@use '../../../index.scss' as *;
@use './index.scss' as *;
</style>
