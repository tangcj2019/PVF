<template>
  <div class="measured-power">
    <el-card class="main-card">
      <template #header>
        <div class="card-header">
          <h2>实测功率数据</h2>
          <div class="header-actions">
            <el-date-picker
              v-model="dateRange"
              type="daterange"
              range-separator="至"
              start-placeholder="开始日期"
              end-placeholder="结束日期"
              format="YYYY-MM-DD"
              value-format="YYYY-MM-DD"
              :shortcuts="dateShortcuts"
              @change="fetchMeasuredData"
            />
            <el-select v-model="dataInterval" placeholder="数据间隔" @change="fetchMeasuredData">
              <el-option label="15分钟" value="15min" />
              <el-option label="1小时" value="1hour" />
              <el-option label="1天" value="1day" />
            </el-select>
            <el-button type="primary" @click="fetchMeasuredData">
              <el-icon><Refresh /></el-icon>
              刷新数据
            </el-button>
            <el-button type="success" @click="exportData">
              <el-icon><Download /></el-icon>
              导出数据
            </el-button>
          </div>
        </div>
      </template>

      <div v-loading="loading" class="measured-content">
        <!-- 数据图表 -->
        <div class="chart-container">
          <div ref="powerChartRef" class="chart"></div>
        </div>

        <!-- 数据表格 -->
        <div class="table-container">
          <el-table :data="measuredData" border stripe style="width: 100%" height="400">
            <el-table-column prop="timestamp" label="时间" width="180" sortable />
            <el-table-column prop="power" label="功率 (kW)" sortable />
            <el-table-column prop="irradiance" label="辐照度 (W/m²)" sortable />
            <el-table-column prop="temperature" label="温度 (°C)" sortable />
            <el-table-column prop="efficiency" label="效率 (%)" sortable />
          </el-table>
          
          <div class="pagination-container">
            <el-pagination
              v-model:current-page="currentPage"
              v-model:page-size="pageSize"
              :page-sizes="[10, 20, 50, 100]"
              layout="total, sizes, prev, pager, next, jumper"
              :total="totalItems"
              @size-change="handleSizeChange"
              @current-change="handleCurrentChange"
            />
          </div>
        </div>

        <!-- 统计信息 -->
        <div class="statistics">
          <el-row :gutter="20">
            <el-col :span="6">
              <el-card class="stat-card">
                <div class="stat-title">平均功率</div>
                <div class="stat-value">{{ statistics.averagePower }} kW</div>
              </el-card>
            </el-col>
            <el-col :span="6">
              <el-card class="stat-card">
                <div class="stat-title">最大功率</div>
                <div class="stat-value">{{ statistics.maxPower }} kW</div>
              </el-card>
            </el-col>
            <el-col :span="6">
              <el-card class="stat-card">
                <div class="stat-title">总发电量</div>
                <div class="stat-value">{{ statistics.totalEnergy }} kWh</div>
              </el-card>
            </el-col>
            <el-col :span="6">
              <el-card class="stat-card">
                <div class="stat-title">平均效率</div>
                <div class="stat-value">{{ statistics.averageEfficiency }}%</div>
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
import { Refresh, Download } from '@element-plus/icons-vue'
import * as echarts from 'echarts'
import { ElMessage } from 'element-plus'

// 日期范围选择
const today = new Date()
const oneWeekAgo = new Date()
oneWeekAgo.setDate(today.getDate() - 7)

const dateRange = ref([
  oneWeekAgo.toISOString().split('T')[0],
  today.toISOString().split('T')[0]
])

// 日期快捷选项
const dateShortcuts = [
  {
    text: '最近一周',
    value: () => {
      const end = new Date()
      const start = new Date()
      start.setDate(start.getDate() - 7)
      return [start, end]
    }
  },
  {
    text: '最近一个月',
    value: () => {
      const end = new Date()
      const start = new Date()
      start.setMonth(start.getMonth() - 1)
      return [start, end]
    }
  },
  {
    text: '最近三个月',
    value: () => {
      const end = new Date()
      const start = new Date()
      start.setMonth(start.getMonth() - 3)
      return [start, end]
    }
  }
]

// 数据间隔
const dataInterval = ref('1hour')

// 加载状态
const loading = ref(false)

// 图表引用
const powerChartRef = ref(null)
let powerChart = null

// 测量数据
const measuredData = ref([])

// 分页
const currentPage = ref(1)
const pageSize = ref(20)
const totalItems = ref(0)

// 统计信息
const statistics = reactive({
  averagePower: '450.5',
  maxPower: '980.2',
  totalEnergy: '10,560.8',
  averageEfficiency: '21.3'
})

// 处理页面大小变化
const handleSizeChange = (val) => {
  pageSize.value = val
  fetchMeasuredData()
}

// 处理页码变化
const handleCurrentChange = (val) => {
  currentPage.value = val
  fetchMeasuredData()
}

// 模拟获取测量数据
const fetchMeasuredData = async () => {
  loading.value = true
  
  try {
    // 这里应该是实际的API调用
    // const response = await api.getMeasuredData({
    //   startDate: dateRange.value[0],
    //   endDate: dateRange.value[1],
    //   interval: dataInterval.value,
    //   page: currentPage.value,
    //   pageSize: pageSize.value
    // })
    // measuredData.value = response.data.items
    // totalItems.value = response.data.total
    
    // 模拟数据
    await new Promise(resolve => setTimeout(resolve, 1000))
    
    const data = []
    const startDate = new Date(dateRange.value[0])
    const endDate = new Date(dateRange.value[1])
    
    // 根据选择的间隔设置时间步长
    let timeStep = 60 * 60 * 1000 // 默认1小时
    if (dataInterval.value === '15min') {
      timeStep = 15 * 60 * 1000
    } else if (dataInterval.value === '1day') {
      timeStep = 24 * 60 * 60 * 1000
    }
    
    // 生成模拟数据
    const totalItems = Math.floor((endDate - startDate) / timeStep)
    const startIndex = (currentPage.value - 1) * pageSize.value
    const endIndex = Math.min(startIndex + pageSize.value, totalItems)
    
    for (let i = startIndex; i < endIndex; i++) {
      const timestamp = new Date(startDate.getTime() + i * timeStep)
      
      // 根据时间生成不同的功率值（白天高，晚上低）
      const hour = timestamp.getHours()
      let powerBase = 0
      if (hour >= 6 && hour <= 18) {
        // 白天 6:00-18:00
        powerBase = 500 + Math.sin((hour - 6) / 12 * Math.PI) * 500
      } else {
        // 晚上
        powerBase = 50
      }
      
      const power = Math.round(powerBase + Math.random() * 100 - 50)
      const irradiance = Math.round(power * 1.2 + Math.random() * 100)
      const temperature = Math.round(20 + Math.random() * 15)
      const efficiency = (power / irradiance * 100).toFixed(1)
      
      data.push({
        timestamp: timestamp.toLocaleString('zh-CN'),
        power,
        irradiance,
        temperature,
        efficiency
      })
    }
    
    measuredData.value = data
    totalItems.value = totalItems
    
    // 更新图表
    updateChart()
  } catch (error) {
    console.error('获取测量数据失败:', error)
  } finally {
    loading.value = false
  }
}

// 导出数据
const exportData = () => {
  ElMessage.success('数据导出成功')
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
  if (!powerChart || !measuredData.value.length) return
  
  const timestamps = measuredData.value.map(item => item.timestamp)
  const powerData = measuredData.value.map(item => item.power)
  const irradianceData = measuredData.value.map(item => item.irradiance)
  
  const option = {
    title: {
      text: '实测功率与辐照度',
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
      data: ['功率', '辐照度'],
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
      data: timestamps
    },
    yAxis: [
      {
        type: 'value',
        name: '功率 (kW)',
        position: 'left'
      },
      {
        type: 'value',
        name: '辐照度 (W/m²)',
        position: 'right'
      }
    ],
    series: [
      {
        name: '功率',
        type: 'line',
        data: powerData,
        smooth: true,
        yAxisIndex: 0,
        lineStyle: {
          width: 3,
          color: '#67C23A'
        },
        symbol: 'circle',
        symbolSize: 8
      },
      {
        name: '辐照度',
        type: 'line',
        data: irradianceData,
        smooth: true,
        yAxisIndex: 1,
        lineStyle: {
          width: 3,
          color: '#E6A23C'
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
  fetchMeasuredData()
})
</script>

<style scoped>
.measured-power {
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

.measured-content {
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

.pagination-container {
  margin-top: 20px;
  display: flex;
  justify-content: flex-end;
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
  color: #67C23A;
}
</style>