<template>
  <div class="ultra-short-power">
    <!-- 查询条件区 -->
    <el-card class="query-card">
      <el-form :model="queryForm" class="query-form" label-width="100px">
        <el-row :gutter="20">
          <el-col :span="8">
            <el-form-item label="电站">
              <el-select v-model="queryForm.stationId" placeholder="请选择电站" style="width: 100%">
                <el-option label="电站1" value="1" />
                <el-option label="电站2" value="2" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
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
          <el-col :span="8">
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
        <span>超短期功率预测曲线（未来4小时，16个点）</span>
      </template>
      <div ref="chartRef" class="chart-container"></div>
    </el-card>

    <!-- 数据表格区 -->
    <el-card class="table-card">
      <template #header>
        <div class="table-header">
          <span>预测数据详情</span>
          <el-button type="primary" size="small" @click="handleSave">保存修改</el-button>
        </div>
      </template>
      <el-table :data="tableData" border stripe>
        <el-table-column prop="dataTime" label="时间" width="180" />
        <el-table-column prop="measurePower" label="实测功率(MW)" width="150">
          <template #default="{ row }">
            <el-input-number
              v-model="row.measurePower"
              :precision="3"
              :step="0.1"
              size="small"
              @change="handleDataChange(row, 'measure')"
            />
          </template>
        </el-table-column>
        <el-table-column prop="forecastPower" label="预测功率(MW)" width="150">
          <template #default="{ row }">
            <el-input-number
              v-model="row.forecastPower"
              :precision="3"
              :step="0.1"
              size="small"
              @change="handleDataChange(row, 'forecast')"
            />
          </template>
        </el-table-column>
        <el-table-column prop="lowerLimit" label="下限(MW)" width="120">
          <template #default="{ row }">
            {{ formatNumber(row.lowerLimit) }}
          </template>
        </el-table-column>
        <el-table-column prop="upperLimit" label="上限(MW)" width="120">
          <template #default="{ row }">
            {{ formatNumber(row.upperLimit) }}
          </template>
        </el-table-column>
        <el-table-column prop="qualified" label="合格判断" width="150">
          <template #default="{ row }">
            <el-tag :type="row.qualified === '合格' ? 'success' : 'danger'">
              {{ row.qualified }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="deviation" label="偏差(MW)" width="120">
          <template #default="{ row }">
            {{ formatNumber(row.deviation) }}
          </template>
        </el-table-column>
        <el-table-column prop="remark" label="备注(如手动修改本行数据，请在本栏中填写说明如：admin,YYYY_MM_DD hh:mm:00,增加预测功率值。)" min-width="300">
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
  forecastTime: null
})

// 图表实例
const chartRef = ref(null)
let chartInstance = null

// 表格数据
const tableData = ref([])

// 初始化图表
const initChart = () => {
  if (!chartRef.value) return
  
  chartInstance = echarts.init(chartRef.value)
  
  const option = {
    title: {
      text: '超短期功率预测',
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
      data: ['实测功率', '预测功率', '下限', '上限'],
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
        color: '#bfcbd9'
      }
    },
    yAxis: {
      type: 'value',
      name: '功率(MW)',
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
        name: '实测功率',
        type: 'line',
        data: [],
        itemStyle: { color: '#5470c6' }
      },
      {
        name: '预测功率',
        type: 'line',
        data: [],
        itemStyle: { color: '#91cc75' }
      },
      {
        name: '下限',
        type: 'line',
        data: [],
        lineStyle: { type: 'dashed' },
        itemStyle: { color: '#fac858' }
      },
      {
        name: '上限',
        type: 'line',
        data: [],
        lineStyle: { type: 'dashed' },
        itemStyle: { color: '#ee6666' }
      }
    ]
  }
  
  chartInstance.setOption(option)
}

// 更新图表数据
const updateChart = (data) => {
  if (!chartInstance) return
  
  const times = data.map(item => item.dataTime.substring(11, 16))
  const measurePowers = data.map(item => item.measurePower)
  const forecastPowers = data.map(item => item.forecastPower)
  const lowerLimits = data.map(item => item.lowerLimit)
  const upperLimits = data.map(item => item.upperLimit)
  
  chartInstance.setOption({
    xAxis: {
      data: times
    },
    series: [
      { data: measurePowers },
      { data: forecastPowers },
      { data: lowerLimits },
      { data: upperLimits }
    ]
  })
}

// 计算合格判断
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

// 计算偏差
const calculateDeviation = (measured, predicted) => {
  if (!measured || !predicted) return 0
  return Math.abs(predicted - measured).toFixed(3)
}

// 格式化数字：保留3位小数
const formatNumber = (value) => {
  if (value === null || value === undefined) return '-'
  return Number(value).toFixed(3)
}

// 数据修改处理
const handleDataChange = (row, type) => {
  // 重新计算合格判断和偏差
  row.qualified = calculateQualified(row.measurePower, row.forecastPower)
  row.deviation = calculateDeviation(row.measurePower, row.forecastPower)
  row.lowerLimit = row.measurePower * 0.85
  row.upperLimit = row.measurePower * 1.15
  
  // 标记数据已修改
  row.modified = true
  row.modifyType = type
}

// 查询数据
const handleQuery = async () => {
  try {
    const response = await request.get('/api/power/ultrashort', {
      params: {
        stationId: queryForm.value.stationId,
        forecastTime: queryForm.value.forecastTime
      }
    })
    
    if (response.success) {
      tableData.value = response.data.map(item => ({
        ...item,
        remark: '',
        modified: false,
        modifyType: null
      }))
      updateChart(tableData.value)
      ElMessage.success('查询成功')
    } else {
      ElMessage.error(response.message || '查询失败')
    }
  } catch (error) {
    console.error('查询失败:', error)
    ElMessage.error('查询失败')
  }
}

// 重置查询
const handleReset = () => {
  queryForm.value = {
    stationId: '1',
    forecastTime: null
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
      measurePower: row.measurePower,
      forecastPower: row.forecastPower,
      dataQualified: row.qualified,
      dataModificationRecord: row.remark,
      modifyType: row.modifyType
    }))
    
    if (modifiedData.length === 0) {
      ElMessage.warning('没有修改的数据')
      return
    }
    
    const response = await request.post('/api/power/ultrashort/save', modifiedData)
    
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
    // 自动查询当前时间的数据
    queryForm.value.forecastTime = new Date().toISOString().substring(0, 19).replace('T', ' ')
    handleQuery()
  })
  
  // 窗口大小改变时重新渲染图表
  window.addEventListener('resize', () => {
    if (chartInstance) {
      chartInstance.resize()
    }
  })
})
</script>

<style scoped>
.ultra-short-power {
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

/* 电站下拉框宽度加倍 */
.station-select {
  width: 400px;
}

.chart-card {
  margin-bottom: 20px;
}

.chart-container {
  width: 100%;
  height: 400px;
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

/* 下拉框样式 */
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

:deep(.el-select-dropdown__item.selected) {
  background-color: #2a2a2a;
  color: #409EFF;
}

/* 日期选择器 */
:deep(.el-date-editor .el-input__inner) {
  background-color: #0a0a0a;
  color: #ffffff;
  border-color: #3a3a3a;
}

/* 日期选择器下拉面板 */
:deep(.el-picker-panel) {
  background-color: #0a0a0a;
  border-color: #2a2a2a;
}

:deep(.el-date-picker__header) {
  color: #ffffff;
}

:deep(.el-picker-panel__content) {
  color: #bfcbd9;
}

:deep(.el-date-table td.available:hover) {
  background-color: #2a2a2a;
}

:deep(.el-date-table td.current:not(.disabled)) {
  background-color: #2a2a2a;
  color: #409EFF;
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

/* 表格行悬浮效果 - 变深而不是变白 */
:deep(.el-table__body tr:hover > td) {
  background-color: #0a0a0a !important;
}

/* 表格内的输入框数字加减按钮背景 */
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

:deep(.el-input-number__decrease:hover),
:deep(.el-input-number__increase:hover) {
  color: #409EFF;
}

/* 合格标签无白底 */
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
