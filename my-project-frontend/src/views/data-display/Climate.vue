<template>
  <div class="climate">
    <!-- 查询条件区 -->
    <el-card class="query-card">
      <el-form :model="queryForm" class="query-form" label-width="100px">
        <el-row :gutter="20">
          <el-col :span="6">
            <el-form-item label="电站">
              <el-select v-model="queryForm.stationId" placeholder="请选择电站" style="width: 100%">
                <el-option label="电站1" value="1" />
                <el-option label="电站2" value="2" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="6">
            <el-form-item label="预测时间">
              <el-date-picker
                v-model="queryForm.forecastTime"
                type="datetime"
                placeholder="选择预测时间"
                format="YYYY-MM-DD HH:mm"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
          <el-col :span="6">
            <el-form-item label="图表类型">
              <el-select v-model="queryForm.chartType" placeholder="选择图表类型" style="width: 100%">
                <el-option label="等值线图" value="contour" />
                <el-option label="色斑图" value="heatmap" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="6">
            <el-form-item label-width="0">
              <el-button type="primary" @click="handleQuery" style="width: 120px">查询</el-button>
              <el-button @click="handleReset" style="width: 120px; margin-left: 10px">重置</el-button>
            </el-form-item>
          </el-col>
        </el-row>
      </el-form>
    </el-card>

    <!-- 图表区 -->
    <el-card class="chart-card">
      <template #header>
        <span>{{ queryForm.chartType === 'contour' ? '气候预报等值线图' : '气候预报色斑图' }}</span>
      </template>
      <div ref="chartRef" class="chart-container"></div>
    </el-card>

    <!-- 说明区 -->
    <el-card class="info-card">
      <template #header>
        <span>数据说明</span>
      </template>
      <el-descriptions :column="2" border>
        <el-descriptions-item label="数据来源">气候预报网格数据</el-descriptions-item>
        <el-descriptions-item label="更新频率">每6小时</el-descriptions-item>
        <el-descriptions-item label="网格分辨率">0.1° × 0.1°</el-descriptions-item>
        <el-descriptions-item label="预报范围">未来7天</el-descriptions-item>
      </el-descriptions>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onMounted, nextTick, watch } from 'vue'
import { ElMessage } from 'element-plus'
import * as echarts from 'echarts'

// 查询表单
const queryForm = ref({
  stationId: '1',
  forecastTime: null,
  chartType: 'contour'
})

// 图表实例
const chartRef = ref(null)
let chartInstance = null

// 初始化图表
const initChart = () => {
  if (!chartRef.value) return
  
  chartInstance = echarts.init(chartRef.value)
  updateChart()
}

// 生成网格数据
const generateGridData = (dataList) => {
  const data = []
  const rows = 20
  const cols = 30
  
  if (dataList && dataList.length > 0) {
    // 使用真实数据生成网格
    for (let i = 0; i < rows; i++) {
      for (let j = 0; j < cols; j++) {
        const index = (i * cols + j) % dataList.length
        const item = dataList[index]
        // 使用温度或其他气象参数作为网格值
        const value = item.temperature || (Math.sin(i / 5) * Math.cos(j / 5) * 50 + 50)
        data.push([j, i, parseFloat(value).toFixed(2)])
      }
    }
  } else {
    // 模拟数据
    for (let i = 0; i < rows; i++) {
      for (let j = 0; j < cols; j++) {
        const value = Math.sin(i / 5) * Math.cos(j / 5) * 50 + 50 + Math.random() * 10
        data.push([j, i, value.toFixed(2)])
      }
    }
  }
  return data
}

// 更新图表
const updateChart = (dataList) => {
  if (!chartInstance) return
  
  const gridData = generateGridData(dataList)
  
  if (queryForm.value.chartType === 'contour') {
    // 等值线图
    const option = {
      title: {
        text: '气候预报等值线图',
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
          return `经度: ${params.data[0]}<br/>纬度: ${params.data[1]}<br/>数值: ${params.data[2]}`
        }
      },
      visualMap: {
        min: 0,
        max: 100,
        calculable: true,
        realtime: false,
        inRange: {
          color: ['#313695', '#4575b4', '#74add1', '#abd9e9', '#e0f3f8', '#ffffbf', '#fee090', '#fdae61', '#f46d43', '#d73027', '#a50026']
        },
        textStyle: {
          color: '#bfcbd9'
        }
      },
      xAxis: {
        type: 'value',
        name: '经度',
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
          type: 'scatter',
          data: gridData,
          symbolSize: 8,
          itemStyle: {
            opacity: 0.8
          }
        }
      ]
    }
    chartInstance.setOption(option)
  } else {
    // 色斑图（热力图）
    const option = {
      title: {
        text: '气候预报色斑图',
        left: 'center',
        textStyle: {
          color: '#ffffff'
        }
      },
      tooltip: {
        position: 'top',
        backgroundColor: '#1a1a1a',
        borderColor: '#2a2a2a',
        textStyle: {
          color: '#bfcbd9'
        },
        formatter: (params) => {
          return `经度: ${params.data[0]}<br/>纬度: ${params.data[1]}<br/>数值: ${params.data[2]}`
        }
      },
      visualMap: {
        min: 0,
        max: 100,
        calculable: true,
        orient: 'horizontal',
        left: 'center',
        bottom: '5%',
        inRange: {
          color: ['#313695', '#4575b4', '#74add1', '#abd9e9', '#e0f3f8', '#ffffbf', '#fee090', '#fdae61', '#f46d43', '#d73027', '#a50026']
        },
        textStyle: {
          color: '#bfcbd9'
        }
      },
      grid: {
        height: '60%',
        top: '15%'
      },
      xAxis: {
        type: 'category',
        data: Array.from({ length: 30 }, (_, i) => i),
        name: '经度',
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
        splitArea: {
          show: true
        }
      },
      yAxis: {
        type: 'category',
        data: Array.from({ length: 20 }, (_, i) => i),
        name: '纬度',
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
        splitArea: {
          show: true
        }
      },
      series: [
        {
          type: 'heatmap',
          data: gridData,
          label: {
            show: false
          },
          emphasis: {
            itemStyle: {
              shadowBlur: 10,
              shadowColor: 'rgba(0, 0, 0, 0.5)'
            }
          }
        }
      ]
    }
    chartInstance.setOption(option)
  }
}

// 查询数据
const handleQuery = async () => {
  try {
    // 调用后端API获取极端天气预测数据
    const response = await fetch(`http://localhost:8080/api/extreme-weather/forecast?stationId=${queryForm.value.stationId}&forecastTime=${queryForm.value.forecastTime}`)
    const result = await response.json()
    
    if (result.success && result.data) {
      // 使用真实数据更新图表
      updateChart(result.data.dataList)
      ElMessage.success('查询成功')
    } else {
      ElMessage.warning('暂无数据')
      updateChart()
    }
  } catch (error) {
    console.error('查询失败:', error)
    ElMessage.error('查询失败')
    updateChart()
  }
}

// 重置查询
const handleReset = () => {
  queryForm.value = {
    stationId: '1',
    forecastTime: null,
    chartType: 'contour'
  }
  if (chartInstance) {
    chartInstance.clear()
  }
}

// 监听图表类型变化
watch(() => queryForm.value.chartType, () => {
  updateChart()
})

// 页面加载
onMounted(() => {
  nextTick(() => {
    initChart()
    queryForm.value.forecastTime = new Date().toISOString().substring(0, 19).replace('T', ' ')
  })
  
  window.addEventListener('resize', () => {
    if (chartInstance) {
      chartInstance.resize()
    }
  })
})
</script>

<style scoped>
.climate {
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
  height: 600px;
  background-color: #1a1a1a;
}

.info-card {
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

:deep(.el-input__inner) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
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

:deep(.el-descriptions) {
  background-color: #1a1a1a;
}

:deep(.el-descriptions__label) {
  background-color: #2a2a2a;
  color: #bfcbd9;
}

:deep(.el-descriptions__content) {
  background-color: #1a1a1a;
  color: #bfcbd9;
}

:deep(.el-descriptions__cell) {
  border-color: #2a2a2a;
}
</style>
