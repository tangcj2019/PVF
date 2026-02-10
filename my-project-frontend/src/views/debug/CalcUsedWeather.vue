<template>
  <div class="calc-power-fill">
    <el-card>
      <template #header>
        <div class="card-header">
          <span>⚡ 功率补数据</span>
          <el-button size="small" @click="testConnection">测试连接</el-button>
        </div>
      </template>

      <el-form label-width="140px" size="default">
        <el-form-item label="数据类型">
          <el-radio-group v-model="dataType">
            <el-radio label="short">短期功率</el-radio>
            <el-radio label="ultrashort">超短期功率</el-radio>
          </el-radio-group>
        </el-form-item>

        <el-form-item label="时间范围">
          <el-date-picker
            v-model="timeRange"
            type="datetimerange"
            range-separator="至"
            start-placeholder="开始时间"
            end-placeholder="结束时间"
            format="YYYY-MM-DD HH:mm:ss"
            value-format="YYYY-MM-DD HH:mm:ss"
            style="width: 100%"
          />
        </el-form-item>

        <el-form-item label="补充算法">
          <el-radio-group v-model="algorithm">
            <el-radio label="forward">前值填充</el-radio>
            <el-radio label="linear">线性插值</el-radio>
          </el-radio-group>
          <div style="margin-top: 8px; color: #bfcbd9; font-size: 12px">
            <div v-if="algorithm === 'forward'">前值填充：使用前一个有效值填充缺失数据</div>
            <div v-if="algorithm === 'linear'">线性插值：根据前后有效值进行线性插值</div>
          </div>
        </el-form-item>

        <el-form-item label="数据表">
          <el-input :value="currentTable" readonly />
        </el-form-item>

        <el-form-item>
          <el-button type="primary" @click="executeFill" :loading="loading" style="width: 200px">
            开始补充数据
          </el-button>
        </el-form-item>
      </el-form>

      <!-- 进度显示 -->
      <el-divider v-if="showProgress" />
      <div v-if="showProgress" style="padding: 20px">
        <h4 style="color: #ffffff; margin-bottom: 15px">📊 补充进度</h4>
        <el-progress :percentage="progress" :status="progressStatus" />
        <div v-if="progressMessage" style="margin-top: 10px; color: #bfcbd9">
          {{ progressMessage }}
        </div>
      </div>

      <!-- 结果统计 -->
      <el-divider v-if="result" />
      <div v-if="result" style="padding: 20px">
        <h4 style="color: #ffffff; margin-bottom: 15px">📈 补充结果</h4>
        <el-descriptions :column="2" border>
          <el-descriptions-item label="数据类型">
            {{ dataType === 'short' ? '短期功率' : '超短期功率' }}
          </el-descriptions-item>
          <el-descriptions-item label="补充算法">
            {{ algorithm === 'forward' ? '前值填充' : '线性插值' }}
          </el-descriptions-item>
          <el-descriptions-item label="时间范围">
            {{ timeRange ? timeRange[0] + ' 至 ' + timeRange[1] : '-' }}
          </el-descriptions-item>
          <el-descriptions-item label="缺失数据">
            {{ result.totalMissing }} 条
          </el-descriptions-item>
          <el-descriptions-item label="成功补充">
            {{ result.filled }} 条
          </el-descriptions-item>
          <el-descriptions-item label="补充率">
            {{ result.totalMissing > 0 ? ((result.filled / result.totalMissing) * 100).toFixed(2) : 0 }}%
          </el-descriptions-item>
        </el-descriptions>
      </div>

      <!-- 历史记录 -->
      <el-divider />
      <h4 style="color: #ffffff; margin-bottom: 10px">📋 补充历史</h4>
      <el-table :data="historyList" border stripe max-height="300">
        <el-table-column prop="dataType" label="数据类型" width="120" />
        <el-table-column prop="algorithm" label="算法" width="100" />
        <el-table-column prop="timeRange" label="时间范围" />
        <el-table-column prop="totalMissing" label="缺失" width="80" />
        <el-table-column prop="filled" label="补充" width="80" />
        <el-table-column prop="executeTime" label="执行时间" width="180" />
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref, computed } from 'vue'
import { ElMessage } from 'element-plus'
import request from '@/utils/request'

const dataType = ref('short')
const timeRange = ref([])
const algorithm = ref('forward')
const loading = ref(false)
const showProgress = ref(false)
const progress = ref(0)
const progressStatus = ref('')
const progressMessage = ref('')
const result = ref(null)
const historyList = ref([])

// 当前数据表
const currentTable = computed(() => {
  return dataType.value === 'short' ? 'front_forecast_power' : 'front_forecast_ultrashortpower'
})

// 测试连接
const testConnection = async () => {
  try {
    const res = await request.get('/api/power-fill/test-connection')
    ElMessage[res.success ? 'success' : 'error'](res.message)
  } catch (error) {
    ElMessage.error('连接测试失败')
  }
}

// 执行补充
const executeFill = async () => {
  if (!timeRange.value || timeRange.value.length !== 2) {
    ElMessage.warning('请选择时间范围')
    return
  }

  loading.value = true
  showProgress.value = true
  progress.value = 0
  progressStatus.value = ''
  progressMessage.value = '正在补充数据...'
  result.value = null

  // 模拟进度
  const progressInterval = setInterval(() => {
    if (progress.value < 90) {
      progress.value += 10
    }
  }, 200)

  try {
    const endpoint = dataType.value === 'short' ? '/api/power-fill/short' : '/api/power-fill/ultrashort'
    const res = await request.post(endpoint, {
      startTime: timeRange.value[0],
      endTime: timeRange.value[1],
      algorithm: algorithm.value
    })

    clearInterval(progressInterval)
    progress.value = 100

    if (res.success) {
      progressStatus.value = 'success'
      progressMessage.value = res.message
      result.value = res
      ElMessage.success(res.message)

      // 添加到历史记录
      historyList.value.unshift({
        dataType: dataType.value === 'short' ? '短期功率' : '超短期功率',
        algorithm: algorithm.value === 'forward' ? '前值填充' : '线性插值',
        timeRange: `${timeRange.value[0]} 至 ${timeRange.value[1]}`,
        totalMissing: res.totalMissing,
        filled: res.filled,
        executeTime: new Date().toLocaleString()
      })
    } else {
      progressStatus.value = 'exception'
      progressMessage.value = res.message
      ElMessage.error(res.message)
    }
  } catch (error) {
    clearInterval(progressInterval)
    progress.value = 100
    progressStatus.value = 'exception'
    progressMessage.value = '补充失败：' + error.message
    ElMessage.error('补充失败：' + error.message)
  } finally {
    loading.value = false
  }
}
</script>

<style scoped>
.calc-power-fill {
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

:deep(.el-form-item__label) {
  color: #bfcbd9;
}

:deep(.el-input__inner) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-radio__label) {
  color: #ffffff;
}

:deep(.el-radio__input.is-checked + .el-radio__label) {
  color: #409EFF;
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

:deep(.el-divider) {
  border-color: #2a2a2a;
}

:deep(.el-descriptions) {
  background-color: #1a1a1a;
}

:deep(.el-descriptions__label) {
  background-color: #2a2a2a;
  color: #bfcbd9;
}

:deep(.el-descriptions__content) {
  background-color: #1a1a1a;
  color: #ffffff;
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

h4 {
  color: #ffffff;
  margin-bottom: 10px;
}
</style>
