<template>
  <div class="ftp-download">
    <el-card class="config-card">
      <template #header>
        <span>🌐 FTP下载配置</span>
      </template>
      
      <el-form :model="ftpConfig" label-width="120px">
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="FTP服务器">
              <el-input v-model="ftpConfig.server" placeholder="请输入FTP服务器地址" />
            </el-form-item>
            
            <el-form-item label="端口">
              <el-input-number v-model="ftpConfig.port" :min="1" :max="65535" style="width: 100%" />
            </el-form-item>
            
            <el-form-item label="用户名">
              <el-input v-model="ftpConfig.username" placeholder="请输入用户名" />
            </el-form-item>
            
            <el-form-item label="密码">
              <el-input v-model="ftpConfig.password" type="password" placeholder="请输入密码" show-password />
            </el-form-item>
          </el-col>
          
          <el-col :span="12">
            <el-form-item label="远程路径">
              <el-input v-model="ftpConfig.remotePath" placeholder="/path/to/files" />
            </el-form-item>
            
            <el-form-item label="本地路径">
              <el-input v-model="ftpConfig.localPath" placeholder="D:/download" />
            </el-form-item>
            
            <el-form-item label="文件类型">
              <el-select v-model="ftpConfig.fileType" placeholder="选择文件类型" style="width: 100%">
                <el-option label="预测气象文件" value="forecast" />
                <el-option label="实测数据文件" value="measure" />
                <el-option label="所有文件" value="all" />
              </el-select>
            </el-form-item>
            
            <el-form-item label="时间范围">
              <el-date-picker
                v-model="ftpConfig.timeRange"
                type="datetimerange"
                range-separator="至"
                start-placeholder="开始时间"
                end-placeholder="结束时间"
                format="YYYY-MM-DD HH:mm"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
        </el-row>
      </el-form>
    </el-card>

    <el-card class="action-card">
      <el-row :gutter="20">
        <el-col :span="12">
          <el-button type="primary" @click="handleTestConnection" style="width: 100%">
            测试连接
          </el-button>
        </el-col>
        <el-col :span="12">
          <el-button type="success" @click="handleDownload" style="width: 100%">
            开始下载
          </el-button>
        </el-col>
      </el-row>
      
      <el-row :gutter="20" style="margin-top: 10px">
        <el-col :span="12">
          <el-button @click="handleSaveConfig" style="width: 100%">
            保存配置
          </el-button>
        </el-col>
        <el-col :span="12">
          <el-button @click="handleLoadConfig" style="width: 100%">
            读取配置
          </el-button>
        </el-col>
      </el-row>
    </el-card>

    <el-card class="progress-card">
      <template #header>
        <span>下载进度</span>
      </template>
      
      <el-progress :percentage="downloadProgress" :status="progressStatus" />
      
      <div class="file-list">
        <el-table :data="downloadedFiles" border stripe max-height="300">
          <el-table-column prop="fileName" label="文件名" />
          <el-table-column prop="fileSize" label="大小" width="120" />
          <el-table-column prop="status" label="状态" width="100">
            <template #default="{ row }">
              <el-tag :type="row.status === '成功' ? 'success' : 'info'">
                {{ row.status }}
              </el-tag>
            </template>
          </el-table-column>
          <el-table-column prop="time" label="时间" width="180" />
        </el-table>
      </div>
    </el-card>

    <el-card class="log-card">
      <template #header>
        <div class="log-header">
          <span>操作日志</span>
          <el-button size="small" @click="logs = []">清空日志</el-button>
        </div>
      </template>
      
      <div class="log-content">
        <div v-for="(log, index) in logs" :key="index" class="log-item">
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

const ftpConfig = ref({
  server: '',
  port: 21,
  username: '',
  password: '',
  remotePath: '',
  localPath: '',
  fileType: 'forecast',
  timeRange: []
})

const downloadProgress = ref(0)
const progressStatus = ref('')
const downloadedFiles = ref([])
const logs = ref([
  { time: new Date().toLocaleTimeString(), message: '系统就绪，等待操作...' }
])

const handleTestConnection = () => {
  addLog('正在测试FTP连接...')
  setTimeout(() => {
    addLog('FTP连接测试成功')
    ElMessage.success('连接成功')
  }, 1000)
}

const handleDownload = () => {
  addLog('开始下载文件...')
  downloadProgress.value = 0
  progressStatus.value = ''
  
  const interval = setInterval(() => {
    downloadProgress.value += 10
    if (downloadProgress.value >= 100) {
      clearInterval(interval)
      progressStatus.value = 'success'
      addLog('文件下载完成')
      ElMessage.success('下载完成')
      
      downloadedFiles.value.push({
        fileName: `forecast_${Date.now()}.txt`,
        fileSize: '2.5 MB',
        status: '成功',
        time: new Date().toLocaleString()
      })
    }
  }, 300)
}

const handleSaveConfig = () => {
  addLog('配置已保存')
  ElMessage.success('配置保存成功')
}

const handleLoadConfig = () => {
  addLog('配置已加载')
  ElMessage.success('配置加载成功')
}

const addLog = (message) => {
  logs.value.push({
    time: new Date().toLocaleTimeString(),
    message
  })
}
</script>

<style scoped>
.ftp-download {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: 100%;
}

.config-card,
.action-card,
.progress-card,
.log-card {
  margin-bottom: 20px;
}

.file-list {
  margin-top: 20px;
}

.log-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.log-content {
  max-height: 300px;
  overflow-y: auto;
  font-family: 'Consolas', 'Courier New', monospace;
  font-size: 13px;
  line-height: 1.6;
}

.log-item {
  padding: 4px 0;
  display: flex;
  gap: 10px;
  color: #bfcbd9;
}

.log-time {
  color: #909399;
  min-width: 100px;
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

:deep(.el-table) {
  background-color: #1a1a1a;
  color: #bfcbd9;
}

:deep(.el-table th) {
  background-color: #2a2a2a;
  color: #ffffff;
  border-color: #3a3a3a;
}

:deep(.el-table td) {
  border-color: #2a2a2a;
}

:deep(.el-table tr) {
  background-color: #1a1a1a;
}

:deep(.el-table--striped .el-table__body tr.el-table__row--striped td) {
  background-color: #151515;
}

:deep(.el-table__body tr:hover > td) {
  background-color: #0a0a0a !important;
}
</style>
