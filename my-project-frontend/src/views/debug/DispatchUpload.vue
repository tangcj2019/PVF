<template>
  <div class="dispatch-upload">
    <el-card>
      <template #header>
        <div class="card-header">
          <span>📤 调度文件生成</span>
          <el-button size="small" @click="testConnection">测试连接</el-button>
        </div>
      </template>

      <el-collapse v-model="activeNames" accordion>
        <!-- 超短期功率文件 -->
        <el-collapse-item title="⚡ 超短期功率文件 (4小时)" name="ultrashort">
          <el-form label-width="140px" size="small">
            <el-form-item label="生成时间">
              <el-date-picker
                v-model="ultrashortTime"
                type="datetime"
                placeholder="选择生成时间"
                format="YYYY-MM-DD HH:mm:ss"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="数据表">
              <el-input v-model="ultrashortTable" placeholder="front_forecast_ultrashortpower" />
            </el-form-item>
            <el-form-item label="文件名预览">
              <el-input :value="ultrashortFilename" readonly />
            </el-form-item>
            <el-form-item>
              <el-button type="primary" @click="generateUltrashort" :loading="ultrashortLoading">
                生成文件
              </el-button>
              <el-button @click="downloadUltrashort" :disabled="!ultrashortContent">
                下载文件
              </el-button>
            </el-form-item>
          </el-form>
        </el-collapse-item>

        <!-- 短期功率文件 -->
        <el-collapse-item title="📊 短期功率文件 (72小时)" name="short">
          <el-form label-width="140px" size="small">
            <el-form-item label="生成时间">
              <el-date-picker
                v-model="shortTime"
                type="datetime"
                placeholder="选择生成时间"
                format="YYYY-MM-DD HH:mm:ss"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="数据表">
              <el-input v-model="shortTable" placeholder="front_forecast_power" />
            </el-form-item>
            <el-form-item label="文件名预览">
              <el-input :value="shortFilename" readonly />
            </el-form-item>
            <el-form-item>
              <el-button type="primary" @click="generateShort" :loading="shortLoading">
                生成文件
              </el-button>
              <el-button @click="downloadShort" :disabled="!shortContent">
                下载文件
              </el-button>
            </el-form-item>
          </el-form>
        </el-collapse-item>

        <!-- 昨日容量文件 - 暂未实现 -->
        <el-collapse-item title="📅 昨日容量文件 (暂未实现)" name="yesterday" disabled>
          <el-alert
            title="此功能暂未实现"
            type="info"
            description="昨日容量文件生成功能将在后续版本中提供"
            :closable="false"
          />
        </el-collapse-item>

        <!-- 24小时气象文件 - 暂未实现 -->
        <el-collapse-item title="🌤️ 24小时气象文件 (暂未实现)" name="weather24" disabled>
          <el-alert
            title="此功能暂未实现"
            type="info"
            description="24小时气象文件生成功能将在后续版本中提供"
            :closable="false"
          />
        </el-collapse-item>

        <!-- 72小时气象文件 - 暂未实现 -->
        <el-collapse-item title="🌦️ 72小时气象文件 (暂未实现)" name="weather72" disabled>
          <el-alert
            title="此功能暂未实现"
            type="info"
            description="72小时气象文件生成功能将在后续版本中提供"
            :closable="false"
          />
        </el-collapse-item>

        <!-- 中期功率文件 - 暂未实现 -->
        <el-collapse-item title="📈 中期功率文件 (暂未实现)" name="medium" disabled>
          <el-alert
            title="此功能暂未实现"
            type="info"
            description="中期功率文件生成功能将在后续版本中提供"
            :closable="false"
          />
        </el-collapse-item>
      </el-collapse>

      <!-- 生成历史 -->
      <el-divider />
      <h4 style="color: #ffffff; margin-bottom: 10px">📋 生成历史</h4>
      <el-table :data="historyList" border stripe max-height="300">
        <el-table-column prop="fileType" label="文件类型" width="150" />
        <el-table-column prop="filename" label="文件名" />
        <el-table-column prop="generateTime" label="生成时间" width="180" />
        <el-table-column label="操作" width="100">
          <template #default="scope">
            <el-button size="small" @click="downloadHistory(scope.row)">下载</el-button>
          </template>
        </el-table-column>
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref, computed, onMounted } from 'vue'
import { ElMessage } from 'element-plus'
import request from '@/utils/request'

const activeNames = ref(['ultrashort'])

// 超短期功率配置
const ultrashortTime = ref('')
const ultrashortTable = ref('front_forecast_ultrashortpower')
const ultrashortContent = ref('')
const ultrashortFilename = ref('')
const ultrashortLoading = ref(false)

// 短期功率配置
const shortTime = ref('')
const shortTable = ref('front_forecast_power')
const shortContent = ref('')
const shortFilename = ref('')
const shortLoading = ref(false)

// 生成历史
const historyList = ref([])

// 初始化时间为当前时间
onMounted(() => {
  const now = new Date()
  const formatTime = (date) => {
    const year = date.getFullYear()
    const month = String(date.getMonth() + 1).padStart(2, '0')
    const day = String(date.getDate()).padStart(2, '0')
    const hour = String(date.getHours()).padStart(2, '0')
    const minute = String(date.getMinutes()).padStart(2, '0')
    const second = String(date.getSeconds()).padStart(2, '0')
    return `${year}-${month}-${day} ${hour}:${minute}:${second}`
  }
  ultrashortTime.value = formatTime(now)
  shortTime.value = formatTime(now)
})

// 测试连接
const testConnection = async () => {
  try {
    const res = await request.get('/api/dispatch-file/test-connection')
    ElMessage[res.success ? 'success' : 'error'](res.message)
  } catch (error) {
    ElMessage.error('连接测试失败')
  }
}

// 生成超短期功率文件
const generateUltrashort = async () => {
  if (!ultrashortTime.value) {
    ElMessage.warning('请选择生成时间')
    return
  }
  
  ultrashortLoading.value = true
  try {
    const res = await request.post('/api/dispatch-file/generate/ultrashort', {
      generateTime: ultrashortTime.value
    })
    
    if (res.success) {
      ultrashortContent.value = res.content
      ultrashortFilename.value = res.filename
      ElMessage.success(res.message)
      
      // 添加到历史记录
      historyList.value.unshift({
        fileType: '超短期功率',
        filename: res.filename,
        generateTime: ultrashortTime.value,
        content: res.content
      })
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    ElMessage.error('生成失败：' + error.message)
  } finally {
    ultrashortLoading.value = false
  }
}

// 下载超短期功率文件
const downloadUltrashort = () => {
  if (!ultrashortContent.value) {
    ElMessage.warning('请先生成文件')
    return
  }
  downloadFile(ultrashortContent.value, ultrashortFilename.value)
}

// 生成短期功率文件
const generateShort = async () => {
  if (!shortTime.value) {
    ElMessage.warning('请选择生成时间')
    return
  }
  
  shortLoading.value = true
  try {
    const res = await request.post('/api/dispatch-file/generate/short', {
      generateTime: shortTime.value
    })
    
    if (res.success) {
      shortContent.value = res.content
      shortFilename.value = res.filename
      ElMessage.success(res.message)
      
      // 添加到历史记录
      historyList.value.unshift({
        fileType: '短期功率',
        filename: res.filename,
        generateTime: shortTime.value,
        content: res.content
      })
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    ElMessage.error('生成失败：' + error.message)
  } finally {
    shortLoading.value = false
  }
}

// 下载短期功率文件
const downloadShort = () => {
  if (!shortContent.value) {
    ElMessage.warning('请先生成文件')
    return
  }
  downloadFile(shortContent.value, shortFilename.value)
}

// 下载历史文件
const downloadHistory = (row) => {
  downloadFile(row.content, row.filename)
}

// 通用下载函数
const downloadFile = (content, filename) => {
  const blob = new Blob([content], { type: 'text/plain;charset=utf-8' })
  const url = window.URL.createObjectURL(blob)
  const link = document.createElement('a')
  link.href = url
  link.download = filename
  document.body.appendChild(link)
  link.click()
  document.body.removeChild(link)
  window.URL.revokeObjectURL(url)
  ElMessage.success('文件下载成功')
}
</script>

<style scoped>
.dispatch-upload {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: 100%;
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

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

:deep(.el-collapse) {
  border-color: #2a2a2a;
}

:deep(.el-collapse-item__header) {
  background-color: #1a1a1a;
  border-bottom-color: #2a2a2a;
  color: #ffffff;
  font-size: 16px;
  font-weight: bold;
}

:deep(.el-collapse-item__content) {
  background-color: #1a1a1a;
  color: #ffffff;
  padding: 20px;
}

:deep(.el-collapse-item.is-disabled .el-collapse-item__header) {
  color: #666666;
}

:deep(.el-form-item__label) {
  color: #bfcbd9;
}

:deep(.el-input__inner) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-button--primary) {
  background-color: #409EFF;
  border-color: #409EFF;
}

:deep(.el-button) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-button:hover) {
  background-color: #3a3a3a;
  border-color: #4a4a4a;
}

:deep(.el-button:disabled) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
  color: #666666;
}

:deep(.el-table) {
  background-color: #1a1a1a;
  color: #ffffff;
}

:deep(.el-table th) {
  background-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-table tr) {
  background-color: #1a1a1a;
}

:deep(.el-table--striped .el-table__body tr.el-table__row--striped td) {
  background-color: #252525;
}

:deep(.el-divider) {
  border-color: #2a2a2a;
}

:deep(.el-alert) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
}

:deep(.el-alert__title) {
  color: #ffffff;
}

:deep(.el-alert__description) {
  color: #bfcbd9;
}

h4 {
  color: #ffffff;
  margin-bottom: 10px;
}
</style>
