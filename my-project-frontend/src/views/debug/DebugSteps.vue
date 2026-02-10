<template>
  <div class="debug-steps">
    <el-card class="header-card">
      <template #header>
        <span>🔧 调试步骤界面</span>
      </template>
      
      <el-steps :active="activeStep" finish-status="success" align-center>
        <el-step title="FTP下载" description="下载预测气象文件" />
        <el-step title="HTTP获取" description="获取实采数据" />
        <el-step title="计算参数" description="配置计算参数" />
        <el-step title="预测气象" description="计算预测气象" />
        <el-step title="可用气象" description="计算可用气象" />
        <el-step title="评估气象" description="评估气象数据" />
        <el-step title="评估功率" description="评估功率数据" />
        <el-step title="评估指标" description="计算评估指标" />
        <el-step title="调度上传" description="上传调度数据" />
      </el-steps>
    </el-card>

    <el-card class="control-card">
      <template #header>
        <span>控制面板</span>
      </template>
      
      <el-row :gutter="20">
        <el-col :span="12">
          <el-form label-width="120px">
            <el-form-item label="当前步骤">
              <el-select v-model="activeStep" placeholder="选择步骤" style="width: 100%">
                <el-option label="FTP下载" :value="0" />
                <el-option label="HTTP获取" :value="1" />
                <el-option label="计算参数" :value="2" />
                <el-option label="预测气象" :value="3" />
                <el-option label="可用气象" :value="4" />
                <el-option label="评估气象" :value="5" />
                <el-option label="评估功率" :value="6" />
                <el-option label="评估指标" :value="7" />
                <el-option label="调度上传" :value="8" />
              </el-select>
            </el-form-item>
            
            <el-form-item label="执行模式">
              <el-radio-group v-model="executeMode">
                <el-radio label="single">单步执行</el-radio>
                <el-radio label="auto">自动执行</el-radio>
              </el-radio-group>
            </el-form-item>
          </el-form>
        </el-col>
        
        <el-col :span="12">
          <div class="button-group">
            <el-button type="primary" @click="handleExecute">执行当前步骤</el-button>
            <el-button type="success" @click="handleExecuteAll">执行全部步骤</el-button>
            <el-button @click="handleReset">重置</el-button>
          </div>
        </el-col>
      </el-row>
    </el-card>

    <el-card class="log-card">
      <template #header>
        <div class="log-header">
          <span>执行日志</span>
          <el-button size="small" @click="handleClearLog">清空日志</el-button>
        </div>
      </template>
      
      <div class="log-content">
        <div v-for="(log, index) in logs" :key="index" :class="['log-item', `log-${log.type}`]">
          <span class="log-time">{{ log.time }}</span>
          <span class="log-message">{{ log.message }}</span>
        </div>
      </div>
    </el-card>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { ElMessage } from 'element-plus'

const activeStep = ref(0)
const executeMode = ref('single')
const logs = ref([
  { time: new Date().toLocaleTimeString(), type: 'info', message: '系统初始化完成' },
  { time: new Date().toLocaleTimeString(), type: 'info', message: '等待用户操作...' }
])

const handleExecute = () => {
  const stepNames = ['FTP下载', 'HTTP获取', '计算参数', '预测气象', '可用气象', '评估气象', '评估功率', '评估指标', '调度上传']
  addLog('info', `开始执行步骤: ${stepNames[activeStep.value]}`)
  
  setTimeout(() => {
    addLog('success', `步骤 ${stepNames[activeStep.value]} 执行成功`)
    if (activeStep.value < 8) {
      activeStep.value++
    }
  }, 1000)
}

const handleExecuteAll = () => {
  addLog('info', '开始执行全部步骤...')
  ElMessage.success('全部步骤执行中...')
}

const handleReset = () => {
  activeStep.value = 0
  addLog('warning', '已重置到初始状态')
}

const handleClearLog = () => {
  logs.value = []
}

const addLog = (type, message) => {
  logs.value.push({
    time: new Date().toLocaleTimeString(),
    type,
    message
  })
}
</script>

<style scoped>
.debug-steps {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: 100%;
}

.header-card {
  margin-bottom: 20px;
}

.control-card {
  margin-bottom: 20px;
}

.button-group {
  display: flex;
  gap: 10px;
  justify-content: center;
  align-items: center;
  height: 100%;
}

.log-card {
  margin-bottom: 20px;
}

.log-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.log-content {
  max-height: 400px;
  overflow-y: auto;
  font-family: 'Consolas', 'Courier New', monospace;
  font-size: 13px;
  line-height: 1.6;
}

.log-item {
  padding: 4px 0;
  display: flex;
  gap: 10px;
}

.log-time {
  color: #909399;
  min-width: 100px;
}

.log-message {
  flex: 1;
}

.log-info .log-message {
  color: #67c23a;
}

.log-success .log-message {
  color: #409eff;
}

.log-warning .log-message {
  color: #e6a23c;
}

.log-error .log-message {
  color: #f56c6c;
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

:deep(.el-steps) {
  padding: 20px 0;
}

:deep(.el-step__title) {
  color: #bfcbd9;
}

:deep(.el-step__description) {
  color: #909399;
}

:deep(.el-step__head.is-finish) {
  color: #67c23a;
  border-color: #67c23a;
}

:deep(.el-step__title.is-finish) {
  color: #67c23a;
}

:deep(.el-form-item__label) {
  color: #bfcbd9;
}

:deep(.el-select .el-input__inner) {
  background-color: #0a0a0a;
  color: #ffffff;
  border-color: #3a3a3a;
}

:deep(.el-radio__label) {
  color: #bfcbd9;
}

:deep(.el-button--primary) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

:deep(.el-button--primary:hover) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
}

:deep(.el-button) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-button:hover) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
}
</style>
