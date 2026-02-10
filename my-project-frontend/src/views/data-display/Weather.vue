<template>
  <div class="weather">
    <!-- 查询条件区 -->
    <el-card class="query-card">
      <el-form :model="queryForm" class="query-form" label-width="100px">
        <el-row :gutter="20">
          <el-col :span="5">
            <el-form-item label="电站">
              <el-select v-model="queryForm.stationId" placeholder="请选择电站" style="width: 100%">
                <el-option label="电站1" value="1" />
                <el-option label="电站2" value="2" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="5">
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
          <el-col :span="5">
            <el-form-item label="数据类型">
              <el-select v-model="queryForm.dataType" placeholder="选择数据类型" style="width: 100%">
                <el-option label="辐照度" value="irradiance" />
                <el-option label="散射" value="scatter" />
                <el-option label="温度" value="temperature" />
                <el-option label="气压" value="pressure" />
                <el-option label="湿度" value="humidity" />
                <el-option label="风向" value="windDirection" />
                <el-option label="风速" value="windSpeed" />
                <el-option label="云量" value="cloudCover" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="4">
            <el-form-item label="预测天数">
              <el-select v-model="queryForm.days" placeholder="选择天数" style="width: 100%">
                <el-option label="1天" :value="1" />
                <el-option label="3天" :value="3" />
                <el-option label="7天" :value="7" />
                <el-option label="10天" :value="10" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="5">
            <el-form-item label-width="0">
              <el-button type="primary" @click="handleQuery" style="width: 100px">查询</el-button>
              <el-button @click="handleReset" style="width: 100px; margin-left: 10px">重置</el-button>
            </el-form-item>
          </el-col>
        </el-row>
      </el-form>
    </el-card>

    <!-- 图表区 -->
    <el-card class="chart-card">
      <template #header>
        <span>{{ getDataTypeName() }}监测和预测曲线</span>
      </template>
      <div ref="chartRef" class="chart-container"></div>
    </el-card>

    <!-- 数据表格区 -->
    <el-card class="table-card">
      <template #header>
        <div class="table-header">
          <span>气象数据详情（共{{ tableData.length }}条）</span>
          <el-button type="primary" size="small" @click="handleSave">保存修改</el-button>
        </div>
      </template>
      <el-table :data="tableData" border stripe max-height="400">
        <el-table-column prop="dataTime" label="时间" width="180" fixed />
        <el-table-column prop="measureValue" label="实测值" width="120">
          <template #default="{ row }">
            <el-input-number
              v-model="row.measureValue"
              :precision="3"
              :step="0.1"
              size="small"
              @change="handleDataChange(row, 'measure')"
            />
          </template>
        </el-table-column>
        <el-table-column prop="forecastValue" label="预测值" width="120">
          <template #default="{ row }">
            <el-input-number
              v-model="row.forecastValue"
              :precision="3"
              :step="0.1"
              size="small"
              @change="handleDataChange(row, 'forecast')"
            />
          </template>
        </el-table-column>
        <el-table-column prop="qualified" label="合格判断" width="150">
          <template #default="{ row }">
            <el-tag :type="row.qualified === '合格' ? 'success' : 'danger'">
              {{ row.qualified }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="deviation" label="偏差" width="100">
          <template #default="{ row }">
            {{ formatNumber(row.deviation) }}
          </template>
        </el-table-column>
        <el-table-column prop="unit" label="单位" width="80" />
        <el-table-column prop="remark" label="备注(如手动修改本行数据，请在本栏中填写说明如：admin,YYYY_MM_DD hh:mm:00,修改预测温度异常值。)" min-width="300">
          <template #default="{ row }">
            <el-input v-model="row.remark" size="small" placeholder="admin,2026_02_08 10:00:00,修改说明" />
          </template>
        </el-table-column>
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onMounted, nextTick } from 'vue'
import { ElMessage } from 'element-plus'
import * as echarts from 'echarts'
import request from '@/utils/request'

// 查询表单
const queryForm = ref({
  stationId: '1',
  forecastTime: null,
  dataType: 'irradiance',
  days: 1
})

// 图表实例
const chartRef = ref(null)
let chartInstance = null

// 表格数据
const tableData = ref([])

// 数据类型配置
const dataTypeConfig = {
  irradiance: { name: '辐照度', unit: 'W/m²', range: [0, 1000] },
  scatter: { name: '散射', unit: 'W/m²', range: [0, 500] },
  temperature: { name: '温度', unit: '°C', range: [-20, 50] },
  pressure: { name: '气压', unit: 'hPa', range: [900, 1100] },
  humidity: { name: '湿度', unit: '%', range: [0, 100] },
  windDirection: { name: '风向', unit: '°', range: [0, 360] },
  windSpeed: { name: '风速', unit: 'm/s', range: [0, 30] },
  cloudCover: { name: '云量', unit: '%', range: [0, 100] }
}

// 获取数据类型名称
const getDataTypeName = () => {
  return dataTypeConfig[queryForm.value.dataType]?.name || '气象数据'
}

// 获取数据单位
const getDataUnit = () => {
  return dataTypeConfig[queryForm.value.dataType]?.unit || ''
}

// 初始化图表
const initChart = () => {
  if (!chartRef.value) return
  
  chartInstance = echarts.init(chartRef.value)
  
  const option = {
    title: {
      text: '气象数据监测和预测',
      left: 'center',
      textStyle: {
        color: '#ffffff'
      }
    },
    tooltip: {
      trigger: 'axis',
      axisPointer: {
        type: 'cross'
      },
      backgroundColor: '#1a1a1a',
      borderColor: '#2a2a2a',
      textStyle: {
        color: '#bfcbd9'
      }
    },
    legend: {
      data: ['实测值', '预测值'],
      bottom: 10,
      textStyle: {
        color: '#bfcbd9'
      }
    },
    grid: {
      left: '3%',
      right: '4%',
      bottom: '15%',
      containLabel: true
    },
    dataZoom: [
      {
        type: 'slider',
        show: true,
        start: 0,
        end: 10,
        backgroundColor: '#2a2a2a',
        fillerColor: 'rgba(64, 158, 255, 0.2)',
        borderColor: '#3a3a3a',
        textStyle: {
          color: '#bfcbd9'
        }
      },
      {
        type: 'inside'
      }
    ],
    xAxis: {
      type: 'category',
      boundaryGap: false,
      data: [],
      axisLine: {
        lineStyle: {
          color: '#3a3a3a'
        }
      },
      axisLabel: {
        color: '#bfcbd9',
        rotate: 45
      }
    },
    yAxis: {
      type: 'value',
      name: '',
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
        name: '实测值',
        type: 'line',
        data: [],
        itemStyle: { color: '#5470c6' },
        sampling: 'lttb'
      },
      {
        name: '预测值',
        type: 'line',
        data: [],
        itemStyle: { color: '#91cc75' },
        sampling: 'lttb'
      }
    ]
  }
  
  chartInstance.setOption(option)
}

// 更新图表数据
const updateChart = (data) => {
  if (!chartInstance) return
  
  const times = data.map(item => item.dataTime.substring(5, 16))
  const measureValues = data.map(item => item.measureValue)
  const forecastValues = data.map(item => item.forecastValue)
  
  const config = dataTypeConfig[queryForm.value.dataType]
  
  chartInstance.setOption({
    yAxis: {
      name: `${config.name}(${config.unit})`
    },
    xAxis: {
      data: times
    },
    series: [
      { data: measureValues },
      { data: forecastValues }
    ]
  })
}

// 计算偏差
const calculateDeviation = (measured, predicted) => {
  if (!measured || !predicted) return 0
  return Math.abs(predicted - measured).toFixed(3)
}

// 计算合格判断：实测与预测值的差值的绝对值是否在[0.85*实测，1.15*实测]
const calculateQualified = (measured, predicted) => {
  if (!measured || measured === 0) return '无法判断'
  
  const lower = measured * 0.85
  const upper = measured * 1.15
  
  if (predicted >= lower && predicted <= upper) {
    return '合格'
  } else {
    return '不合格'
  }
}

// 格式化数字：保留3位小数
const formatNumber = (value) => {
  if (value === null || value === undefined) return '-'
  return Number(value).toFixed(3)
}

// 数据修改处理
const handleDataChange = (row, type) => {
  // 重新计算合格判断和偏差
  row.qualified = calculateQualified(row.measureValue, row.forecastValue)
  row.deviation = calculateDeviation(row.measureValue, row.forecastValue)
  
  // 标记数据已修改
  row.modified = true
  row.modifyType = type
}

// 查询数据
const handleQuery = async () => {
  try {
    const response = await request.get('/api/weather/query', {
      params: {
        stationId: queryForm.value.stationId,
        forecastTime: queryForm.value.forecastTime,
        days: queryForm.value.days,
        dataType: queryForm.value.dataType
      }
    })
    
    if (response.success && response.data) {
      tableData.value = response.data.map(item => ({
        ...item,
        remark: '',
        modified: false,
        modifyType: null
      }))
      updateChart(response.data)
      ElMessage.success('查询成功')
    } else {
      ElMessage.warning(response.message || '查询失败')
    }
  } catch (error) {
    console.error('查询失败:', error)
    ElMessage.error('查询失败: ' + (error.message || '网络错误'))
  }
}

// 重置查询
const handleReset = () => {
  queryForm.value = {
    stationId: '1',
    forecastTime: null,
    dataType: 'irradiance',
    days: 1
  }
  tableData.value = []
  if (chartInstance) {
    chartInstance.clear()
  }
}

// 保存修改
const handleSave = async () => {
  try {
    // 过滤出已修改的数据
    const modifiedData = tableData.value.filter(row => row.modified).map(row => ({
      dataTime: row.dataTime,
      forecastTime: row.forecastTime, // 添加预测时间
      measureValue: row.measureValue,
      forecastValue: row.forecastValue,
      dataQualified: row.qualified,
      dataModificationRecord: row.remark,
      modifyType: row.modifyType,
      dataType: queryForm.value.dataType
    }))
    
    if (modifiedData.length === 0) {
      ElMessage.warning('没有修改的数据')
      return
    }
    
    const response = await request.post('/api/weather/save', modifiedData)
    
    if (response.success) {
      ElMessage.success(`保存成功，共${modifiedData.length}条数据`)
      // 清除修改标记
      tableData.value.forEach(row => {
        row.modified = false
      })
    } else {
      ElMessage.error(response.message || '保存失败')
    }
  } catch (error) {
    console.error('保存失败:', error)
    ElMessage.error('保存失败: ' + (error.message || '网络错误'))
  }
}

// 页面加载
onMounted(() => {
  nextTick(() => {
    initChart()
    queryForm.value.forecastTime = new Date().toISOString().substring(0, 19).replace('T', ' ')
    handleQuery()
  })
  
  window.addEventListener('resize', () => {
    if (chartInstance) {
      chartInstance.resize()
    }
  })
})
</script>

<style scoped>
.weather {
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

.table-card {
  margin-bottom: 20px;
}

.table-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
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
  color: #bfcbd9;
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

:deep(.el-input-number) {
  background-color: #0a0a0a;
}

:deep(.el-input-number .el-input__inner) {
  background-color: #0a0a0a;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-input-number__decrease),
:deep(.el-input-number__increase) {
  background-color: #0a0a0a;
  border-color: #3a3a3a;
  color: #bfcbd9;
}

:deep(.el-tag) {
  background-color: transparent;
  border: 1px solid;
}

:deep(.el-tag.el-tag--success) {
  color: #67c23a;
  border-color: #67c23a;
}

:deep(.el-tag.el-tag--danger) {
  color: #f56c6c;
  border-color: #f56c6c;
}
</style>
