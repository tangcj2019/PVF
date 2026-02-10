<template>
  <div class="calc-evaluate-power">
    <el-card>
      <template #header>
        <div class="card-header">
          <span>⚡ 功率评估</span>
          <el-button size="small" @click="testConnection">测试连接</el-button>
        </div>
      </template>

      <el-form label-width="140px" size="default">
        <el-form-item label="预测类型">
          <el-radio-group v-model="powerType">
            <el-radio label="short">短期功率</el-radio>
            <el-radio label="ultrashort">超短期功率</el-radio>
          </el-radio-group>
        </el-form-item>

        <el-form-item label="评估时间范围">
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

        <el-form-item label="预测表">
          <el-input :value="forecastTable" readonly />
        </el-form-item>

        <el-form-item label="实测表">
          <el-input value="front_measure_power" readonly />
        </el-form-item>

        <el-form-item>
          <el-button type="primary" @click="executeEvaluation" :loading="loading" style="width: 200px">
            开始评估
          </el-button>
          <el-button @click="saveResult" :disabled="!result || !result.success" style="margin-left: 10px">
            保存结果
          </el-button>
        </el-form-item>
      </el-form>

      <!-- 进度显示 -->
      <el-divider v-if="showProgress" />
      <div v-if="showProgress" style="padding: 20px">
        <h4 style="color: #ffffff; margin-bottom: 15px">📊 评估进度</h4>
        <el-progress :percentage="progress" :status="progressStatus" />
        <div v-if="progressMessage" style="margin-top: 10px; color: #bfcbd9">
          {{ progressMessage }}
        </div>
      </div>

      <!-- 评估结果 -->
      <el-divider v-if="result && result.success" />
      <div v-if="result && result.success" style="padding: 20px">
        <h4 style="color: #ffffff; margin-bottom: 15px">📈 评估结果 - 5个核心指标</h4>
        
        <el-row :gutter="20" style="margin-bottom: 20px">
          <el-col :span="8">
            <el-card class="metric-card">
              <div class="metric-title">RMSE (均方根误差)</div>
              <div class="metric-value">{{ result.rmse.toFixed(2) }} kW</div>
              <div class="metric-desc">越小越好</div>
            </el-card>
          </el-col>
          <el-col :span="8">
            <el-card class="metric-card">
              <div class="metric-title">MAE (平均绝对误差)</div>
              <div class="metric-value">{{ result.mae.toFixed(2) }} kW</div>
              <div class="metric-desc">越小越好</div>
            </el-card>
          </el-col>
          <el-col :span="8">
            <el-card class="metric-card">
              <div class="metric-title">相关系数</div>
              <div class="metric-value">{{ result.correlation.toFixed(4) }}</div>
              <div class="metric-desc">越接近1越好</div>
            </el-card>
          </el-col>
        </el-row>

        <el-row :gutter="20">
          <el-col :span="12">
            <el-card class="metric-card">
              <div class="metric-title">准确率 (±15%)</div>
              <div class="metric-value">{{ result.accuracy.toFixed(2) }}%</div>
              <div class="metric-desc">误差在±15%以内的比例</div>
            </el-card>
          </el-col>
          <el-col :span="12">
            <el-card class="metric-card">
              <div class="metric-title">合格率 (±20%)</div>
              <div class="metric-value">{{ result.qualifiedRate.toFixed(2) }}%</div>
              <div class="metric-desc">误差在±20%以内的比例</div>
            </el-card>
          </el-col>
        </el-row>

        <el-descriptions :column="2" border style="margin-top: 20px">
          <el-descriptions-item label="预测类型">
            {{ powerType === 'short' ? '短期功率' : '超短期功率' }}
          </el-descriptions-item>
          <el-descriptions-item label="数据点数">
            {{ result.dataCount }} 个
          </el-descriptions-item>
          <el-descriptions-item label="开始时间">
            {{ result.startTime }}
          </el-descriptions-item>
          <el-descriptions-item label="结束时间">
            {{ result.endTime }}
          </el-descriptions-item>
        </el-descriptions>
      </div>

      <!-- 历史记录 -->
      <el-divider />
      <h4 style="color: #ffffff; margin-bottom: 10px">📋 评估历史</h4>
      <el-table :data="historyList" border stripe max-height="300">
        <el-table-column prop="powerType" label="类型" width="100" />
        <el-table-column prop="timeRange" label="时间范围" />
        <el-table-column prop="dataCount" label="数据点" width="80" />
        <el-table-column prop="rmse" label="RMSE" width="100" />
        <el-table-column prop="accuracy" label="准确率" width="100" />
        <el-table-column prop="executeTime" label="评估时间" width="180" />
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref, computed } from 'vue'
import { ElMessage } from 'element-plus'
import request from '@/utils/request'

const powerType = ref('short')
const timeRange = ref([])
const loading = ref(false)
const showProgress = ref(false)
const progress = ref(0)
const progressStatus = ref('')
const progressMessage = ref('')
const result = ref(null)
const historyList = ref([])

// 预测表名
const forecastTable = computed(() => {
  return powerType.value === 'short' ? 'front_forecast_power' : 'front_forecast_ultrashortpower'
})

// 测试连接
const testConnection = async () => {
  try {
    const res = await request.get('/api/power-evaluation/test-connection')
    ElMessage[res.success ? 'success' : 'error'](res.message)
  } catch (error) {
    ElMessage.error('连接测试失败')
  }
}

// 执行评估
const executeEvaluation = async () => {
  if (!timeRange.value || timeRange.value.length !== 2) {
    ElMessage.warning('请选择评估时间范围')
    return
  }

  loading.value = true
  showProgress.value = true
  progress.value = 0
  progressStatus.value = ''
  progressMessage.value = '正在评估功率预测...'
  result.value = null

  // 模拟进度
  const progressInterval = setInterval(() => {
    if (progress.value < 90) {
      progress.value += 10
    }
  }, 200)

  try {
    const endpoint = powerType.value === 'short' ? '/api/power-evaluation/short' : '/api/power-evaluation/ultrashort'
    const res = await request.post(endpoint, {
      startTime: timeRange.value[0],
      endTime: timeRange.value[1]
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
        powerType: powerType.value === 'short' ? '短期功率' : '超短期功率',
        timeRange: `${timeRange.value[0]} 至 ${timeRange.value[1]}`,
        dataCount: res.dataCount,
        rmse: res.rmse.toFixed(2),
        accuracy: res.accuracy.toFixed(2) + '%',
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
    progressMessage.value = '评估失败：' + error.message
    ElMessage.error('评估失败：' + error.message)
  } finally {
    loading.value = false
  }
}

// 保存结果
const saveResult = async () => {
  if (!result.value || !result.value.success) {
    ElMessage.warning('没有可保存的评估结果')
    return
  }

  try {
    const res = await request.post('/api/power-evaluation/save', result.value)
    if (res.success) {
      ElMessage.success(res.message)
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    ElMessage.error('保存失败：' + error.message)
  }
}
</script>

<style scoped>
.calc-evaluate-power {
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

.metric-card {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  text-align: center;
  padding: 10px;
}

.metric-title {
  color: #bfcbd9;
  font-size: 14px;
  margin-bottom: 10px;
}

.metric-value {
  color: #409EFF;
  font-size: 28px;
  font-weight: bold;
  margin-bottom: 5px;
}

.metric-desc {
  color: #888888;
  font-size: 12px;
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

:deep(.el-button:disabled) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
  color: #666666;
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
