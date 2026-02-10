<template>
  <div class="extreme-weather">
    <!-- 查询条件区 -->
    <el-card class="query-card">
      <el-form :model="queryForm" class="query-form" label-width="100px">
        <el-row :gutter="20">
          <el-col :span="8">
            <el-form-item label="天气类型">
              <el-select v-model="queryForm.weatherType" placeholder="请选择天气类型" style="width: 100%">
                <el-option label="台风" value="typhoon" />
                <el-option label="寒潮" value="coldWave" />
                <el-option label="高温" value="heatWave" />
                <el-option label="强降雨" value="heavyRain" />
                <el-option label="扬沙" value="sandstorm" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="查询日期">
              <el-date-picker
                v-model="queryForm.queryDate"
                type="date"
                placeholder="选择日期"
                format="YYYY-MM-DD"
                value-format="YYYY-MM-DD"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label-width="0">
              <el-button type="primary" @click="handleQuery" style="width: 120px">查询</el-button>
              <el-button @click="handleReset" style="width: 120px; margin-left: 10px">重置</el-button>
            </el-form-item>
          </el-col>
        </el-row>
      </el-form>
    </el-card>

    <!-- 动态展示区 -->
    <el-card class="chart-card">
      <template #header>
        <span>{{ getWeatherTypeName() }}动态展示</span>
      </template>
      <div ref="chartRef" class="chart-container"></div>
    </el-card>

    <!-- 预警信息 -->
    <el-card class="warning-card">
      <template #header>
        <span>预警信息</span>
      </template>
      <el-timeline>
        <el-timeline-item
          v-for="(item, index) in warningList"
          :key="index"
          :timestamp="item.time"
          :type="item.level"
          placement="top"
        >
          <el-card>
            <h4>{{ item.title }}</h4>
            <p>{{ item.content }}</p>
          </el-card>
        </el-timeline-item>
      </el-timeline>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onMounted, nextTick, watch } from 'vue'
import { ElMessage } from 'element-plus'
import * as echarts from 'echarts'

// 查询表单
const queryForm = ref({
  weatherType: 'typhoon',
  queryDate: null
})

// 图表实例
const chartRef = ref(null)
let chartInstance = null

// 预警列表
const warningList = ref([])

// 天气类型配置
const weatherTypeConfig = {
  typhoon: { name: '台风', color: '#ee6666' },
  coldWave: { name: '寒潮', color: '#5470c6' },
  heatWave: { name: '高温', color: '#fac858' },
  heavyRain: { name: '强降雨', color: '#91cc75' },
  sandstorm: { name: '扬沙', color: '#d4a373' }
}

// 获取天气类型名称
const getWeatherTypeName = () => {
  return weatherTypeConfig[queryForm.value.weatherType]?.name || '高影响天气'
}

// 初始化图表
const initChart = () => {
  if (!chartRef.value) return
  
  chartInstance = echarts.init(chartRef.value)
  updateChart()
}

// 生成台风路径数据
const generateTyphoonPath = (dataList) => {
  const path = []
  
  if (dataList && dataList.length > 0) {
    // 使用真实数据
    dataList.forEach((item, index) => {
      if (item.isTyphoon) {
        const lat = 15 + index * 0.5
        const lon = 120 + index * 0.3
        const intensity = item.windspeed ? parseFloat(item.windspeed) / 4 : 8
        path.push({
          coord: [lon, lat],
          value: intensity.toFixed(1),
          time: new Date(item.curtime).toLocaleString()
        })
      }
    })
  }
  
  // 如果没有真实数据或数据不足，生成模拟数据
  if (path.length < 5) {
    path.length = 0
    let lat = 15
    let lon = 120
    
    for (let i = 0; i < 20; i++) {
      lat += Math.random() * 2
      lon += Math.random() * 2 - 1
      const intensity = 8 + Math.random() * 8
      path.push({
        coord: [lon, lat],
        value: intensity.toFixed(1),
        time: `${i * 3}小时后`
      })
    }
  }
  
  return path
}

// 更新图表
const updateChart = (dataList) => {
  if (!chartInstance) return
  
  const config = weatherTypeConfig[queryForm.value.weatherType]
  
  if (queryForm.value.weatherType === 'typhoon') {
    // 台风路径图
    const pathData = generateTyphoonPath(dataList)
    
    const option = {
      title: {
        text: '台风路径预报',
        left: 'center',
        textStyle: {
          color: '#ffffff'
        }
      },
      tooltip: {
        trigger: 'item',
        backgroundColor: '#1a1a1a',
        borderColor: '#2a2a2a',
        textStyle: {
          color: '#bfcbd9'
        },
        formatter: (params) => {
          return `${params.data.time}<br/>位置: ${params.data.coord[0].toFixed(2)}°E, ${params.data.coord[1].toFixed(2)}°N<br/>强度: ${params.data.value}级`
        }
      },
      xAxis: {
        type: 'value',
        name: '经度',
        min: 115,
        max: 135,
        nameTextStyle: {
          color: '#bfcbd9'
        },
        axisLine: {
          lineStyle: {
            color: '#3a3a3a'
          }
        },
        axisLabel: {
          color: '#bfcbd9'
        },
        splitLine: {
          lineStyle: {
            color: '#2a2a2a'
          }
        }
      },
      yAxis: {
        type: 'value',
        name: '纬度',
        min: 10,
        max: 40,
        nameTextStyle: {
          color: '#bfcbd9'
        },
        axisLine: {
          lineStyle: {
            color: '#3a3a3a'
          }
        },
        axisLabel: {
          color: '#bfcbd9'
        },
        splitLine: {
          lineStyle: {
            color: '#2a2a2a'
          }
        }
      },
      series: [
        {
          type: 'line',
          data: pathData.map(item => item.coord),
          lineStyle: {
            color: config.color,
            width: 3
          },
          symbol: 'circle',
          symbolSize: 10,
          itemStyle: {
            color: config.color
          }
        },
        {
          type: 'scatter',
          data: pathData,
          symbolSize: (val) => val.value * 2,
          itemStyle: {
            color: config.color,
            opacity: 0.6
          }
        }
      ]
    }
    chartInstance.setOption(option)
  } else {
    // 其他天气类型的简单展示
    const option = {
      title: {
        text: `${config.name}影响范围`,
        left: 'center',
        textStyle: {
          color: '#ffffff'
        }
      },
      tooltip: {
        trigger: 'item',
        backgroundColor: '#1a1a1a',
        borderColor: '#2a2a2a',
        textStyle: {
          color: '#bfcbd9'
        }
      },
      xAxis: {
        type: 'category',
        data: ['0时', '3时', '6时', '9时', '12时', '15时', '18时', '21时', '24时'],
        axisLine: {
          lineStyle: {
            color: '#3a3a3a'
          }
        },
        axisLabel: {
          color: '#bfcbd9'
        }
      },
      yAxis: {
        type: 'value',
        name: '影响强度',
        nameTextStyle: {
          color: '#bfcbd9'
        },
        axisLine: {
          lineStyle: {
            color: '#3a3a3a'
          }
        },
        axisLabel: {
          color: '#bfcbd9'
        },
        splitLine: {
          lineStyle: {
            color: '#2a2a2a'
          }
        }
      },
      series: [
        {
          type: 'line',
          data: Array.from({ length: 9 }, () => Math.random() * 100),
          smooth: true,
          areaStyle: {
            color: {
              type: 'linear',
              x: 0,
              y: 0,
              x2: 0,
              y2: 1,
              colorStops: [
                { offset: 0, color: config.color },
                { offset: 1, color: 'rgba(0, 0, 0, 0)' }
              ]
            }
          },
          lineStyle: {
            color: config.color,
            width: 3
          },
          itemStyle: {
            color: config.color
          }
        }
      ]
    }
    chartInstance.setOption(option)
  }
}

// 生成预警信息
const generateWarnings = (dataList) => {
  const types = ['danger', 'warning', 'primary', 'success']
  const warnings = []
  
  if (dataList && dataList.length > 0) {
    // 使用真实数据生成预警
    dataList.slice(0, 5).forEach((item, index) => {
      let level = 'primary'
      if (item.weatherLevel === '严重' || item.weatherLevel === '极端') {
        level = 'danger'
      } else if (item.weatherLevel === '中等') {
        level = 'warning'
      }
      
      warnings.push({
        time: new Date(item.curtime).toLocaleString(),
        level: level,
        title: `${item.weatherType || getWeatherTypeName()}预警 - ${item.weatherLevel || '轻微'}`,
        content: item.weatherDescription || `预计未来${(index + 1) * 3}小时内，${getWeatherTypeName()}将影响本地区，请做好防范措施。`
      })
    })
  } else {
    // 生成模拟预警
    for (let i = 0; i < 5; i++) {
      warnings.push({
        time: new Date(Date.now() - i * 3600000).toLocaleString(),
        level: types[Math.floor(Math.random() * types.length)],
        title: `${getWeatherTypeName()}预警 - ${i + 1}级`,
        content: `预计未来${(i + 1) * 3}小时内，${getWeatherTypeName()}将影响本地区，请做好防范措施。`
      })
    }
  }
  
  warningList.value = warnings
}

// 查询数据
const handleQuery = async () => {
  try {
    // 调用后端API获取极端天气实测数据
    const response = await fetch(`http://localhost:8080/api/extreme-weather/measure?stationId=1&queryDate=${queryForm.value.queryDate}`)
    const result = await response.json()
    
    if (result.success && result.data && result.data.dataList) {
      updateChart(result.data.dataList)
      generateWarnings(result.data.dataList)
      ElMessage.success('查询成功')
    } else {
      ElMessage.warning('暂无数据，显示模拟数据')
      updateChart()
      generateWarnings()
    }
  } catch (error) {
    console.error('查询失败:', error)
    ElMessage.error('查询失败，显示模拟数据')
    updateChart()
    generateWarnings()
  }
}

// 重置查询
const handleReset = () => {
  queryForm.value = {
    weatherType: 'typhoon',
    queryDate: null
  }
  warningList.value = []
  if (chartInstance) {
    chartInstance.clear()
  }
}

// 监听天气类型变化
watch(() => queryForm.value.weatherType, () => {
  handleQuery()
})

// 页面加载
onMounted(() => {
  nextTick(() => {
    initChart()
    queryForm.value.queryDate = new Date().toISOString().substring(0, 10)
    generateWarnings()
  })
  
  window.addEventListener('resize', () => {
    if (chartInstance) {
      chartInstance.resize()
    }
  })
})
</script>

<style scoped>
.extreme-weather {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: 100%;
}

.query-card {
  margin-bottom: 20px;
}

.query-form {
  margin: 0;
}

.query-form :deep(.el-form-item) {
  margin-bottom: 0;
}

.chart-card {
  margin-bottom: 20px;
}

.chart-container {
  width: 100%;
  height: 500px;
  background-color: #1a1a1a;
}

.warning-card {
  margin-bottom: 20px;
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

:deep(.el-select .el-input__inner) {
  background-color: #0a0a0a;
  color: #ffffff;
  border-color: #3a3a3a;
}

:deep(.el-select-dropdown) {
  background-color: #0a0a0a;
  border-color: #2a2a2a;
}

:deep(.el-select-dropdown__item) {
  background-color: #0a0a0a;
  color: #bfcbd9;
}

:deep(.el-select-dropdown__item:hover) {
  background-color: #1a1a1a;
}

:deep(.el-date-editor .el-input__inner) {
  background-color: #0a0a0a;
  color: #ffffff;
  border-color: #3a3a3a;
}

:deep(.el-button--primary) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
  color: #ffffff;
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

:deep(.el-timeline-item__wrapper) {
  color: #bfcbd9;
}

:deep(.el-timeline-item__timestamp) {
  color: #bfcbd9;
}

:deep(.el-timeline-item__content .el-card) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

:deep(.el-timeline-item__content .el-card h4) {
  color: #ffffff;
  margin: 0 0 10px 0;
}

:deep(.el-timeline-item__content .el-card p) {
  color: #bfcbd9;
  margin: 0;
}
</style>
