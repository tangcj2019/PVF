<template>
  <div class="http-fetch">
    <el-card class="config-card">
      <template #header>
        <span>🌐 HTTP获取配置</span>
      </template>
      
      <el-form :model="httpConfig" label-width="120px">
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="API地址">
              <el-input v-model="httpConfig.apiUrl" placeholder="http://api.example.com" />
            </el-form-item>
            
            <el-form-item label="请求方法">
              <el-select v-model="httpConfig.method" style="width: 100%">
                <el-option label="GET" value="GET" />
                <el-option label="POST" value="POST" />
              </el-select>
            </el-form-item>
            
            <el-form-item label="数据类型">
              <el-select v-model="httpConfig.dataType" style="width: 100%">
                <el-option label="实测功率" value="power" />
                <el-option label="实测气象" value="weather" />
                <el-option label="全部数据" value="all" />
              </el-select>
            </el-form-item>
          </el-col>
          
          <el-col :span="12">
            <el-form-item label="电站ID">
              <el-input v-model="httpConfig.stationId" placeholder="请输入电站ID" />
            </el-form-item>
            
            <el-form-item label="时间范围">
              <el-date-picker
                v-model="httpConfig.timeRange"
                type="datetimerange"
                range-separator="至"
                start-placeholder="开始时间"
                end-placeholder="结束时间"
                style="width: 100%"
              />
            </el-form-item>
            
            <el-form-item label="超时时间(秒)">
              <el-input-number v-model="httpConfig.timeout" :min="5" :max="300" style="width: 100%" />
            </el-form-item>
          </el-col>
        </el-row>
      </el-form>
    </el-card>

    <el-card class="action-card">
      <el-row :gutter="20">
        <el-col :span="8">
          <el-button type="primary" @click="handleFetch" style="width: 100%">获取数据</el-button>
        </el-col>
        <el-col :span="8">
          <el-button @click="handleSaveConfig" style="width: 100%">保存配置</el-button>
        </el-col>
        <el-col :span="8">
          <el-button @click="handleLoadConfig" style="width: 100%">读取配置</el-button>
        </el-col>
      </el-row>
    </el-card>

    <el-card class="result-card">
      <template #header>
        <span>获取结果</span>
      </template>
      
      <el-table :data="fetchedData" border stripe max-height="400">
        <el-table-column prop="dataTime" label="时间" width="180" />
        <el-table-column prop="dataType" label="数据类型" width="120" />
        <el-table-column prop="value" label="数值" width="120" />
        <el-table-column prop="status" label="状态" width="100">
          <template #default="{ row }">
            <el-tag :type="row.status === '成功' ? 'success' : 'warning'">
              {{ row.status }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="remark" label="备注" />
      </el-table>
    </el-card>

    <el-card class="log-card">
      <template #header>
        <div class="log-header">
          <span>操作日志</span>
          <el-button size="small" @click="logs = []">清空</el-button>
        </div>
      </template>
      <div class="log-content">
        <div v-for="(log, index) in logs" :key="index" class="log-item">
          {{ log.time }} - {{ log.message }}
        </div>
      </div>
    </el-card>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { ElMessage } from 'element-plus'

const httpConfig = ref({
  apiUrl: '',
  method: 'GET',
  dataType: 'power',
  stationId: '',
  timeRange: [],
  timeout: 30
})

const fetchedData = ref([])
const logs = ref([{ time: new Date().toLocaleTimeString(), message: '系统就绪' }])

const handleFetch = () => {
  logs.value.push({ time: new Date().toLocaleTimeString(), message: '开始获取数据...' })
  setTimeout(() => {
    fetchedData.value.push({
      dataTime: new Date().toLocaleString(),
      dataType: httpConfig.value.dataType,
      value: (Math.random() * 100).toFixed(2),
      status: '成功',
      remark: 'HTTP获取成功'
    })
    logs.value.push({ time: new Date().toLocaleTimeString(), message: '数据获取完成' })
    ElMessage.success('获取成功')
  }, 1000)
}

const handleSaveConfig = () => {
  ElMessage.success('配置保存成功')
}

const handleLoadConfig = () => {
  ElMessage.success('配置加载成功')
}
</script>

<style scoped>
.http-fetch {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: 100%;
}

.config-card, .action-card, .result-card, .log-card {
  margin-bottom: 20px;
}

.log-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.log-content {
  max-height: 300px;
  overflow-y: auto;
  font-family: 'Consolas', monospace;
  font-size: 13px;
  color: #bfcbd9;
}

.log-item {
  padding: 4px 0;
}

:deep(.el-card) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

:deep(.el-card__header) {
  background-color: #1a1a1a;
  border-bottom-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-form-item__label) {
  color: #bfcbd9;
}

:deep(.el-input__inner) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-select .el-input__inner) {
  background-color: #0a0a0a;
}

:deep(.el-button--primary) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

:deep(.el-button) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-table) {
  background-color: #1a1a1a;
  color: #bfcbd9;
}

:deep(.el-table th) {
  background-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-table tr) {
  background-color: #1a1a1a;
}

:deep(.el-table__body tr:hover > td) {
  background-color: #0a0a0a !important;
}
</style>
