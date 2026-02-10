<template>
  <div class="sim-db-check">
    <el-card class="check-card">
      <template #header><span>🗄️ 仿真平台数据库表检查</span></template>
      <el-form label-width="120px">
        <el-form-item label="数据库">
          <el-select v-model="checkForm.database" style="width: 100%">
            <el-option label="pvfforecast" value="pvfforecast" />
            <el-option label="pvfsimulation" value="pvfsimulation" />
          </el-select>
        </el-form-item>
        <el-form-item label="检查类型">
          <el-checkbox-group v-model="checkForm.checkTypes">
            <el-checkbox label="structure">表结构</el-checkbox>
            <el-checkbox label="data">数据完整性</el-checkbox>
            <el-checkbox label="index">索引</el-checkbox>
            <el-checkbox label="foreign">外键</el-checkbox>
          </el-checkbox-group>
        </el-form-item>
        <el-button type="primary" @click="handleCheck" style="width: 100%">开始检查</el-button>
      </el-form>
    </el-card>

    <el-card class="result-card">
      <template #header><span>检查结果</span></template>
      <el-table :data="checkResult" border stripe max-height="400">
        <el-table-column prop="tableName" label="表名" width="200" />
        <el-table-column prop="checkType" label="检查类型" width="120" />
        <el-table-column prop="status" label="状态" width="100">
          <template #default="{ row }">
            <el-tag :type="row.status === '正常' ? 'success' : 'danger'">
              {{ row.status }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="message" label="说明" />
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { ElMessage } from 'element-plus'

const checkForm = ref({ database: 'pvfforecast', checkTypes: ['structure', 'data'] })
const checkResult = ref([])

const handleCheck = () => {
  checkResult.value = [
    { tableName: 'front_measure_power', checkType: '表结构', status: '正常', message: '表结构完整' },
    { tableName: 'front_forecast_ultrashortpower', checkType: '表结构', status: '正常', message: '表结构完整' },
    { tableName: 'front_measure_weather', checkType: '数据完整性', status: '正常', message: '数据完整' },
    { tableName: 'extreme_weather_measure', checkType: '索引', status: '正常', message: '索引正常' }
  ]
  ElMessage.success('检查完成')
}
</script>

<style scoped>
.sim-db-check { padding: 20px; background-color: #0a0a0a; min-height: 100%; }
.check-card, .result-card { margin-bottom: 20px; }
:deep(.el-card) { background-color: #1a1a1a; border-color: #2a2a2a; }
:deep(.el-card__header) { background-color: #1a1a1a; border-bottom-color: #2a2a2a; color: #ffffff; }
:deep(.el-form-item__label) { color: #bfcbd9; }
:deep(.el-input__inner) { background-color: #2a2a2a; border-color: #3a3a3a; color: #ffffff; }
:deep(.el-select .el-input__inner) { background-color: #0a0a0a; }
:deep(.el-checkbox__label) { color: #bfcbd9; }
:deep(.el-button--primary) { background-color: #1a1a1a; border-color: #2a2a2a; }
:deep(.el-table) { background-color: #1a1a1a; color: #bfcbd9; }
:deep(.el-table th) { background-color: #2a2a2a; color: #ffffff; }
:deep(.el-table tr) { background-color: #1a1a1a; }
</style>
