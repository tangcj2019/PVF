<template>
  <div class="power-prediction">
    <el-card class="main-card">
      <template #header>
        <div class="card-header">
          <h2>功率预测超短期</h2>
          <div class="header-actions">
            <el-date-picker
              v-model="selectedDate"
              type="date"
              placeholder="选择日期"
              format="YYYY-MM-DD"
              value-format="YYYY-MM-DD"
              @change="fetchPredictionData"
            />
            <el-button type="primary" @click="fetchPredictionData">
              <el-icon><Refresh /></el-icon>
              刷新数据
            </el-button>
          </div>
        </div>
      </template>

      <div v-loading="loading" class="prediction-content">
        <!-- 数据图表 -->
        <div class="chart-container">
          <div ref="powerChartRef" class="chart"></div>
        </div>

        <!-- 数据表格 -->
        <div class="table-container">
          <el-table :data="predictionData" border stripe style="width: 100%">
            <el-table-column prop="time" label="时间" width="180" />
            <el-table-column prop="predictedPower" label="预测功率 (kW)" />
            <el-table-column prop="actualPower" label="实际功率 (kW)" />
            <el-table-column prop="error" label="误差 (%)" />
            <el-table-column prop="irradiance" label="辐照度 (W/m²)" />
            <el-table-column prop="temperature" label="温度 (°C)" />
          </el-table>
        </div>

        <!-- 统计信息 -->
        <div class="statistics">
          <el-row :gutter="20">
            <el-col :span="8">
              <el-card class="stat-card">
                <div class="stat-title">平均误差</div>
                <div class="stat-value">{{ statistics.averageError }}%</div>
              </el-card>
            </el-col>
            <el-col :span="8">
              <el-card class="stat-card">
                <div class="stat-title">最大误差</div>
                <div class="stat-value">{{ statistics.maxError }}%</div>
              </el-card>
            </el-col>
            <el-col :span="8">
              <el-card class="stat-card">
                <div class="stat-title">预测准确率</div>
                <div class="stat-value">{{ statistics.accuracy }}%</div>
              </el-card>
            </el-col>
          </el-row>
        </div>
      </div>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onMounted, reactive } from 'vue'
import { Refresh } from '@element-plus/icons-vue'
import * as echarts from 'echarts'

// 日期选择
const selectedDate = ref(new Date().toISOString().split('T')[0]) // 默认今天

// 加载状态
const loading = ref(false)

// 图表引用
const powerChartRef = ref(null)
let powerChart = null

// 预测数据
const predictionData = ref([])

// 统计信息
const statistics = reactive({
  averageError: '2.5',
  maxError: '5.8',
  accuracy: '97.5'
})

// 模拟获取预测数据
const fetchPredictionData = async () => {
  loading.value = true
  
  try {
    // 这里应该是实际的API调用
    // const response = await api.getPredictionData(selectedDate.value)
    // predictionData.value = response.data
    
    // 模拟数据
    await new Promise(resolve => setTimeout(resolve, 1000))
    
    const baseTime = new Date(`${selectedDate.value}T00:00:00`)
    const data = []
    
    for (let i = 0; i < 24; i++) {
      const time = new Date(baseTime)
      time.setHours(i)
      
      const timeStr = time.toLocaleTimeString('zh-CN', { hour: '2-digit', minute: '2-digit' })
      const predictedPower = Math.round(Math.random() * 800 + 200)
      const actualPower = Math.round(predictedPower * (1 + (Math.random() * 0.1 - 0.05)))
      const error = Math.abs(((predictedPower - actualPower) / actualPower * 100)).toFixed(2)
      const irradiance = Math.round(Math.random() * 400 + 600)
      const temperature = Math.round(Math.random() * 15 + 15)
      
      data.push({
        time: timeStr,
        predictedPower,
        actualPower,
        error,
        irradiance,
        temperature
      })
    }
    
    predictionData.value = data
    
    // 更新图表
    updateChart()
  } catch (error) {
    console.error('获取预测数据失败:', error)
  } finally {
    loading.value = false
  }
}

// 初始化图表
const initChart = () => {
  if (powerChartRef.value) {
    powerChart = echarts.init(powerChartRef.value)
    updateChart()
    
    // 响应窗口大小变化
    window.addEventListener('resize', () => {
      powerChart && powerChart.resize()
    })
  }
}

// 更新图表数据
const updateChart = () => {
  if (!powerChart || !predictionData.value.length) return
  
  const times = predictionData.value.map(item => item.time)
  const predictedPowerData = predictionData.value.map(item => item.predictedPower)
  const actualPowerData = predictionData.value.map(item => item.actualPower)
  
  const option = {
    title: {
      text: '功率预测与实际对比',
      left: 'center'
    },
    tooltip: {
      trigger: 'axis',
      axisPointer: {
        type: 'cross',
        label: {
          backgroundColor: '#6a7985'
        }
      }
    },
    legend: {
      data: ['预测功率', '实际功率'],
      bottom: '0%'
    },
    grid: {
      left: '3%',
      right: '4%',
      bottom: '10%',
      containLabel: true
    },
    xAxis: {
      type: 'category',
      boundaryGap: false,
      data: times
    },
    yAxis: {
      type: 'value',
      name: '功率 (kW)'
    },
    series: [
      {
        name: '预测功率',
        type: 'line',
        data: predictedPowerData,
        smooth: true,
        lineStyle: {
          width: 3,
          color: '#409EFF'
        },
        symbol: 'circle',
        symbolSize: 8
      },
      {
        name: '实际功率',
        type: 'line',
        data: actualPowerData,
        smooth: true,
        lineStyle: {
          width: 3,
          color: '#67C23A'
        },
        symbol: 'circle',
        symbolSize: 8
      }
    ]
  }
  
  powerChart.setOption(option)
}

// 组件挂载时初始化
onMounted(() => {
  initChart()
  fetchPredictionData()
})
</script>

<style scoped>
.power-prediction {
  padding: 20px;
}

.main-card {
  margin-bottom: 20px;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.header-actions {
  display: flex;
  gap: 10px;
}

.prediction-content {
  min-height: 500px;
}

.chart-container {
  margin-bottom: 30px;
}

.chart {
  width: 100%;
  height: 400px;
}

.table-container {
  margin-bottom: 30px;
}

.statistics {
  margin-top: 20px;
}

.stat-card {
  text-align: center;
  padding: 20px;
}

.stat-title {
  font-size: 16px;
  color: #606266;
  margin-bottom: 10px;
}

.stat-value {
  font-size: 24px;
  font-weight: bold;
  color: #409EFF;
}
</style>