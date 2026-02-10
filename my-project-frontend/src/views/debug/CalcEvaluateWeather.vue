<template>
  <div class="calc-evaluate-weather">
    <el-card>
      <template #header><span>🌡️ 计算-评估气象</span></template>
      <el-form label-width="120px">
        <el-form-item label="电站"><el-select v-model="stationId" style="width: 100%"><el-option label="电站1" value="1" /><el-option label="电站2" value="2" /></el-select></el-form-item>
        <el-form-item label="时间范围"><el-date-picker v-model="timeRange" type="datetimerange" style="width: 100%" /></el-form-item>
        <el-button type="primary" @click="handleCalc" style="width: 100%">开始评估</el-button>
      </el-form>
      <el-progress :percentage="progress" :status="status" style="margin-top: 20px" />
    </el-card>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
const stationId = ref('1'), timeRange = ref([]), progress = ref(0), status = ref('')
const handleCalc = () => {
  progress.value = 0; status.value = ''
  const interval = setInterval(() => {
    progress.value += 10
    if (progress.value >= 100) { clearInterval(interval); status.value = 'success'; ElMessage.success('评估完成') }
  }, 300)
}
</script>

<style scoped>
.calc-evaluate-weather { padding: 20px; background-color: #0a0a0a; min-height: 100%; }
:deep(.el-card) { background-color: #1a1a1a; border-color: #2a2a2a; }
:deep(.el-card__header) { background-color: #1a1a1a; border-bottom-color: #2a2a2a; color: #ffffff; }
:deep(.el-form-item__label) { color: #bfcbd9; }
:deep(.el-input__inner) { background-color: #2a2a2a; border-color: #3a3a3a; color: #ffffff; }
:deep(.el-select .el-input__inner) { background-color: #0a0a0a; }
:deep(.el-button--primary) { background-color: #1a1a1a; border-color: #2a2a2a; }
</style>
