<!-- 数值类型字段编辑器 (SignedInt/UnsignedInt) -->
<template>
  <div class="form-section">
    <div class="form-section-title">
      数值类型属性
    </div>

    <div class="form-group">
      <label class="form-label">
        最低有效位
      </label>

      <input
        :value="typeof field.lsb === 'number' ? field.lsb : ''"
        type="number"
        class="form-control"
        placeholder="原始值每单位对应的物理值，例如：0.1"
        @input="handleLsbInput"
      />
    </div>

    <div class="form-group">
      <label class="form-label">
        单位
      </label>

      <input
        type="text"
        class="form-control"
        :value="field.unit"
        placeholder="例如：km、kg 等"
        @input="$emit('update', { path: '', property: 'unit', value: $event.target.value })"
      />
    </div>

    <div class="form-group">
      <label class="form-label">
        取值范围
      </label>

      <ValueRangeList
        :ranges="field.value_range || []"
        :default-range="{ min: 0, max: 0 }"
        @update="(idx, prop, val) => $emit('update', { path: `value_range.${idx}`, property: prop, value: val })"
        @remove="$emit('remove', { path: 'value_range', index: $event })"
        @add="$emit('add', { path: 'value_range', item: { min: 0, max: 0 } })"
      />
    </div>

    <div class="form-group">
      <label class="form-label">
        默认值
      </label>

      <input
        :value="typeof field.default_value === 'number' ? field.default_value : ''"
        type="number"
        class="form-control"
        placeholder="请输入默认值"
        @input="handleDefaultValueInput"
      />
    </div>
  </div>
</template>

<script setup lang="ts">
import ValueRangeList from '../value-range-list/index.vue';

defineProps<{
  field: any;
}>();

const emit = defineEmits<{
  (e: 'update', payload: { path: string; property: string; value: any }): void;
  (e: 'remove', payload: { path: string; index: number }): void;
  (e: 'add', payload: { path: string; item: any }): void;
}>();

function handleLsbInput(e: Event) {
  const raw = (e.target as HTMLInputElement | null)?.value ?? '';

  // 空输入：视为未配置（保存时应从 JSON 中省略该属性）
  if (raw === '') {
    emit('update', { path: '', property: 'lsb', value: undefined });
    return;
  }

  const parsed = parseFloat(raw);
  if (!Number.isFinite(parsed)) {
    emit('update', { path: '', property: 'lsb', value: undefined });
    return;
  }

  emit('update', { path: '', property: 'lsb', value: parsed });
}

function handleDefaultValueInput(e: Event) {
  const raw = (e.target as HTMLInputElement | null)?.value ?? '';

  // v-model.number 的语义：空字符串时保留空字符串
  if (raw === '') {
    emit('update', { path: '', property: 'default_value', value: '' });
    return;
  }

  const parsed = parseFloat(raw);
  if (!Number.isFinite(parsed)) {
    emit('update', { path: '', property: 'default_value', value: raw });
    return;
  }

  emit('update', { path: '', property: 'default_value', value: parsed });
}
</script>

<style lang="scss" src="./index.scss"></style>
