<template>
  <div class="system-compare">
    <el-card class="query-card">
      <template #header>
        <div class="card-header">
          <span>查询条件</span>
        </div>
      </template>
      
      <el-form :model="queryForm" label-width="120px">
        <el-row :gutter="20">
          <el-col :span="8">
            <el-form-item label="季节">
              <el-select v-model="queryForm.season" placeholder="选择季节" style="width: 100%">
                <el-option label="春季" value="spring" />
                <el-option label="夏季" value="summer" />
                <el-option label="秋季" value="autumn" />
                <el-option label="冬季" value="winter" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="数据类型">
              <el-select v-model="queryForm.dataType" placeholder="选择数据类型" style="width: 100%" @change="handleDataTypeChange">
                <el-option label="实测功率" value="measure-power" />
                <el-option label="预测功率" value="forecast-power" />
                <el-option label="实测气象" value="measure-weather" />
                <el-option label="预测气象" value="forecast-weather" />
                <el-option label="评估结果" value="evaluate-result" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="8">
            <el-form-item label="对比系统">
              <el-select v-model="queryForm.compareSystem" placeholder="选择对比系统" style="width: 100%">
                <el-option label="系统A vs 系统B" value="ab" />
                <el-option label="仅系统A" value="a" />
                <el-option label="仅系统B" value="b" />
              </el-select>
            </el-form-item>
          </el-col>
        </el-row>
        
        <!-- 气象字段选择（仅当选择气象数据时显示） -->
        <el-row :gutter="20" v-if="isWeatherType">
          <el-col :span="24">
            <el-form-item label="气象字段">
              <el-checkbox-group v-model="queryForm.weatherFields">
                <el-checkbox label="temperature">温度</el-checkbox>
                <el-checkbox label="radiation">辐射</el-checkbox>
                <el-checkbox label="windspeed">风速</el-checkbox>
                <el-checkbox label="humidity">湿度</el-checkbox>
                <el-checkbox label="airpressure">气压</el-checkbox>
                <el-checkbox label="winddirection">风向</el-checkbox>
                <el-checkbox label="rainfall">降雨量</el-checkbox>
                <el-checkbox label="scatter">散射</el-checkbox>
              </el-checkbox-group>
            </el-form-item>
          </el-col>
        </el-row>
        
        <!-- 气候选项（仅当选择气象数据时显示） -->
        <el-row :gutter="20" v-if="isWeatherType">
          <el-col :span="24">
            <el-form-item label="气候条件">
              <el-checkbox-group v-model="queryForm.climateConditions">
                <el-checkbox label="typhoon">台风</el-checkbox>
                <el-checkbox label="snow">积雪</el-checkbox>
                <el-checkbox label="heavy_rain">强降雨</el-checkbox>
                <el-checkbox label="dust">扬沙</el-checkbox>
                <el-checkbox label="high_temp">高温</el-checkbox>
                <el-checkbox label="thunderstorm">雷暴</el-checkbox>
                <el-checkbox label="haze">雾霾</el-checkbox>
                <el-checkbox label="visibility">大气能见度</el-checkbox>
              </el-checkbox-group>
            </el-form-item>
          </el-col>
        </el-row>
        
        <!-- 评估标准选择（仅当选择评估结果时显示） -->
        <el-row :gutter="20" v-if="isEvaluateType">
          <el-col :span="12">
            <el-form-item label="评估标准">
              <el-select v-model="queryForm.evaluateStandard" placeholder="选择评估标准" style="width: 100%">
                <el-option label="均方根误差" value="rmse" />
                <el-option label="平均绝对误差" value="mae" />
                <el-option label="相关系数" value="correlation" />
                <el-option label="准确率" value="accuracy" />
                <el-option label="合格率" value="qualification" />
              </el-select>
            </el-form-item>
          </el-col>
        </el-row>
        
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="开始时间">
              <el-date-picker
                v-model="queryForm.startTime"
                type="datetime"
                placeholder="选择开始时间"
                format="YYYY-MM-DD HH:mm"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="结束时间">
              <el-date-picker
                v-model="queryForm.endTime"
                type="datetime"
                placeholder="选择结束时间"
                format="YYYY-MM-DD HH:mm"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
          </el-col>
        </el-row>

        <el-row>
          <el-col :span="24" style="text-align: center">
            <el-button type="primary" @click="handleQuery" :loading="loading">
              查询数据
            </el-button>
            <el-button @click="handleReset">重置</el-button>
            <el-button @click="handleExport" :disabled="chartData.length === 0">
              导出数据
            </el-button>
          </el-col>
        </el-row>
      </el-form>
    </el-card>

    <!-- 评估结果表格 -->
    <el-card class="table-card" v-if="isEvaluateType && evaluateData.length > 0">
      <template #header>
        <div class="card-header">
          <span>评估结果对比</span>
          <el-button size="small" @click="handleExportTable">导出表格</el-button>
        </div>
      </template>
      
      <el-table :data="evaluateData" border stripe style="width: 100%">
        <el-table-column prop="system_id" label="系统" width="100" />
        <el-table-column prop="season" label="季节" width="80" />
        <el-table-column prop="start_datetime" label="开始时间" width="180" />
        <el-table-column prop="end_datetime" label="结束时间" width="180" />
        <el-table-column prop="completeness_rate" label="完整率(%)" width="100" />
        <el-table-column prop="rmse_capacitybased" label="RMSE(容量)" width="120" />
        <el-table-column prop="rmse_powerbased" label="RMSE(功率)" width="120" />
        <el-table-column prop="mae" label="MAE" width="100" />
        <el-table-column prop="correlation_coefficient" label="相关系数" width="100" />
        <el-table-column prop="accuracy_capacitybased" label="准确率(容量)" width="120" />
        <el-table-column prop="accuracy_powerbased" label="准确率(功率)" width="120" />
        <el-table-column prop="qualification_rate" label="合格率(%)" width="100" />
      </el-table>
    </el-card>

    <el-card class="chart-card">
      <template #header>
        <div class="card-header">
          <span>数据曲线</span>
          <div>
            <el-radio-group v-model="chartType" size="small" @change="handleChartTypeChange">
              <el-radio-button label="line">折线图</el-radio-button>
              <el-radio-button label="bar">柱状图</el-radio-button>
            </el-radio-group>
            <span v-if="chartData.length > 0" style="margin-left: 20px">共 {{ chartData.length }} 条数据</span>
          </div>
        </div>
      </template>
      
      <div v-loading="loading">
        <div v-if="chartData.length === 0 && !loading" class="empty-chart">
          <el-empty description="请点击查询按钮获取数据" />
        </div>
        <div v-else class="chart-container">
          <div ref="chartRef" class="chart"></div>
        </div>
      </div>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onBeforeUnmount, nextTick, watch, computed } from 'vue'
import * as echarts from 'echarts'
import request from '@/utils/request'
import { ElMessage } from 'element-plus'

const queryForm = ref({
  season: 'spring',
  dataType: 'measure-power',
  compareSystem: 'ab',
  startTime: '2015-02-11 00:00:00',
  endTime: '2015-02-12 00:00:00',
  weatherFields: ['temperature', 'radiation', 'windspeed', 'humidity'], // 默认选中的气象字段
  climateConditions: [], // 气候条件
  evaluateStandard: 'rmse' // 评估标准
})

// 季节时间范围映射
const seasonTimeRanges = {
  spring: { start: '2015-02-11 00:00:00', end: '2015-05-31 23:59:59' },
  summer: { start: '2015-06-01 00:00:00', end: '2015-09-01 23:59:59' },
  autumn: { start: '2015-09-02 00:00:00', end: '2015-11-25 23:59:59' },
  winter: { start: '2015-11-26 00:00:00', end: '2016-02-10 23:59:59' }
}

// 监听季节变化，自动更新时间范围
watch(() => queryForm.value.season, (newSeason) => {
  const range = seasonTimeRanges[newSeason]
  if (range) {
    queryForm.value.startTime = range.start
    queryForm.value.endTime = range.end
  }
})

const loading = ref(false)
const chartData = ref([])
const evaluateData = ref([]) // 评估结果数据
const chartRef = ref(null)
const chartType = ref('line')
let chartInstance = null

// 计算属性：是否为气象类型
const isWeatherType = computed(() => {
  return queryForm.value.dataType === 'measure-weather' || queryForm.value.dataType === 'forecast-weather'
})

// 计算属性：是否为评估类型
const isEvaluateType = computed(() => {
  return queryForm.value.dataType === 'evaluate-result'
})

const initChart = () => {
  if (!chartRef.value) return
  chartInstance = echarts.init(chartRef.value, 'dark')
  
  const option = {
    title: {
      text: '数据曲线',
      left: 'center',
      textStyle: { color: '#fff' }
    },
    tooltip: {
      trigger: 'axis'
    },
    legend: {
      data: ['系统A', '系统B'],
      top: 30,
      textStyle: { color: '#bfcbd9' }
    },
    grid: {
      left: '3%',
      right: '4%',
      bottom: '3%',
      containLabel: true
    },
    xAxis: {
      type: 'category',
      data: [],
      axisLabel: {
        color: '#bfcbd9',
        rotate: 45
      }
    },
    yAxis: [{
      type: 'value',
      name: '功率(kW)',
      axisLabel: {
        color: '#bfcbd9'
      }
    }],
    series: [{
      name: '系统A',
      type: 'line',
      data: [],
      smooth: true
    }]
  }
  
  chartInstance.setOption(option)
  window.addEventListener('resize', () => {
    if (chartInstance) {
      chartInstance.resize()
    }
  })
}

const updateChart = (data) => {
  if (!chartInstance) return
  
  const times = data.map(item => {
    const d = new Date(item.time)
    return `${d.getMonth()+1}/${d.getDate()} ${d.getHours()}:${String(d.getMinutes()).padStart(2,'0')}`
  })
  
  const series = []
  let yAxisName = '功率(kW)'
  
  // 根据数据类型显示不同的图表
  if (queryForm.value.dataType === 'measure-weather' || queryForm.value.dataType === 'forecast-weather') {
    // 气象数据：显示温度、辐射、风速、湿度
    series.push(
      { name: '温度(℃)', type: chartType.value, data: data.map(item => item.temperature), smooth: true, yAxisIndex: 0 },
      { name: '辐射(W/m²)', type: chartType.value, data: data.map(item => item.radiation), smooth: true, yAxisIndex: 1 },
      { name: '风速(m/s)', type: chartType.value, data: data.map(item => item.windspeed), smooth: true, yAxisIndex: 0 },
      { name: '湿度(%)', type: chartType.value, data: data.map(item => item.humidity), smooth: true, yAxisIndex: 0 }
    )
    
    chartInstance.setOption({
      legend: { data: ['温度(℃)', '辐射(W/m²)', '风速(m/s)', '湿度(%)'] },
      xAxis: { data: times },
      yAxis: [
        { type: 'value', name: '温度/风速/湿度', axisLabel: { color: '#bfcbd9' } },
        { type: 'value', name: '辐射(W/m²)', axisLabel: { color: '#bfcbd9' } }
      ],
      series: series
    })
  } else {
    // 功率数据：根据对比系统选择显示的数据
    if (queryForm.value.compareSystem === 'ab' || queryForm.value.compareSystem === 'a') {
      series.push({
        name: '系统A',
        type: chartType.value,
        data: data.map(item => item.nbq1P || item.totalP),
        smooth: true
      })
    }
    
    if (queryForm.value.compareSystem === 'ab' || queryForm.value.compareSystem === 'b') {
      series.push({
        name: '系统B',
        type: chartType.value,
        data: data.map(item => item.nbq2P || item.totalP),
        smooth: true
      })
    }
    
    const legendData = series.map(s => s.name)
    
    chartInstance.setOption({
      legend: { data: legendData },
      xAxis: { data: times },
      yAxis: [{ type: 'value', name: yAxisName, axisLabel: { color: '#bfcbd9' } }],
      series: series
    })
  }
}

const handleQuery = async () => {
  if (!queryForm.value.startTime || !queryForm.value.endTime) {
    ElMessage.warning('请选择时间范围')
    return
  }
  
  loading.value = true
  try {
    // 如果是评估结果类型，调用评估数据接口
    if (queryForm.value.dataType === 'evaluate-result') {
      await queryEvaluateData()
    } else {
      await queryChartData()
    }
  } catch (error) {
    ElMessage.error('查询失败：' + error.message)
  } finally {
    loading.value = false
  }
}

// 查询图表数据
const queryChartData = async () => {
  const url = `/api/simulation/compare/query`
  const response = await request.get(url, {
    params: {
      season: queryForm.value.season,
      dataType: queryForm.value.dataType,
      startTime: queryForm.value.startTime,
      endTime: queryForm.value.endTime,
      weatherFields: queryForm.value.weatherFields.join(','),
      climateConditions: queryForm.value.climateConditions.join(',')
    }
  })
  
  if (response.success) {
    chartData.value = response.data
    
    await nextTick()
    if (!chartInstance) {
      initChart()
    }
    updateChart(response.data)
    
    ElMessage.success(`查询成功，共 ${response.total} 条数据`)
  } else {
    ElMessage.error(response.message || '查询失败')
  }
}

// 查询评估数据
const queryEvaluateData = async () => {
  const url = `/api/simulation/compare/evaluate`
  const response = await request.get(url, {
    params: {
      season: queryForm.value.season,
      compareSystem: queryForm.value.compareSystem,
      evaluateStandard: queryForm.value.evaluateStandard
    }
  })
  
  if (response.success) {
    evaluateData.value = response.data
    ElMessage.success(`查询成功，共 ${response.data.length} 条评估数据`)
  } else {
    ElMessage.error(response.message || '查询失败')
  }
}

const handleReset = () => {
  queryForm.value = {
    season: 'spring',
    dataType: 'measure-power',
    compareSystem: 'ab',
    startTime: '2015-02-11 00:00:00',
    endTime: '2015-05-31 23:59:59',
    weatherFields: ['temperature', 'radiation', 'windspeed', 'humidity'],
    climateConditions: [],
    evaluateStandard: 'rmse'
  }
  chartData.value = []
  evaluateData.value = []
  if (chartInstance) {
    chartInstance.clear()
  }
}

// 数据类型变化处理
const handleDataTypeChange = () => {
  // 清空之前的数据
  chartData.value = []
  evaluateData.value = []
  if (chartInstance) {
    chartInstance.clear()
  }
}

// 导出评估表格
const handleExportTable = () => {
  if (evaluateData.value.length === 0) {
    ElMessage.warning('没有数据可导出')
    return
  }
  
  let csvContent = '系统,季节,开始时间,结束时间,完整率(%),RMSE(容量),RMSE(功率),MAE,相关系数,准确率(容量),准确率(功率),合格率(%)\n'
  evaluateData.value.forEach(item => {
    csvContent += `${item.system_id},${item.season || ''},${item.start_datetime},${item.end_datetime},${item.completeness_rate || ''},${item.rmse_capacitybased || ''},${item.rmse_powerbased || ''},${item.mae || ''},${item.correlation_coefficient || ''},${item.accuracy_capacitybased || ''},${item.accuracy_powerbased || ''},${item.qualification_rate || ''}\n`
  })
  
  const blob = new Blob(['\ufeff' + csvContent], { type: 'text/csv;charset=utf-8;' })
  const link = document.createElement('a')
  const url = URL.createObjectURL(blob)
  link.setAttribute('href', url)
  link.setAttribute('download', `评估结果_${queryForm.value.season}_${new Date().getTime()}.csv`)
  link.style.visibility = 'hidden'
  document.body.appendChild(link)
  link.click()
  document.body.removeChild(link)
  
  ElMessage.success('表格导出成功')
}

const handleExport = () => {
  if (chartData.value.length === 0) {
    ElMessage.warning('没有数据可导出')
    return
  }
  
  let csvContent = ''
  
  // 根据数据类型生成不同的CSV头
  if (queryForm.value.dataType === 'measure-weather' || queryForm.value.dataType === 'forecast-weather') {
    csvContent = '时间,温度(℃),辐射(W/m²),风速(m/s),湿度(%)\n'
    chartData.value.forEach(item => {
      csvContent += `${item.time},${item.temperature || ''},${item.radiation || ''},${item.windspeed || ''},${item.humidity || ''}\n`
    })
  } else {
    csvContent = '时间,系统A功率(kW),系统B功率(kW)\n'
    chartData.value.forEach(item => {
      csvContent += `${item.time},${item.nbq1P || item.totalP || ''},${item.nbq2P || ''}\n`
    })
  }
  
  // 创建下载链接
  const blob = new Blob(['\ufeff' + csvContent], { type: 'text/csv;charset=utf-8;' })
  const link = document.createElement('a')
  const url = URL.createObjectURL(blob)
  link.setAttribute('href', url)
  link.setAttribute('download', `系统对比数据_${queryForm.value.season}_${queryForm.value.dataType}_${new Date().getTime()}.csv`)
  link.style.visibility = 'hidden'
  document.body.appendChild(link)
  link.click()
  document.body.removeChild(link)
  
  ElMessage.success('数据导出成功')
}

const handleChartTypeChange = () => {
  if (chartData.value.length > 0) {
    updateChart(chartData.value)
  }
}

onBeforeUnmount(() => {
  if (chartInstance) {
    chartInstance.dispose()
    chartInstance = null
  }
})
</script>

<style scoped>
.system-compare {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: calc(100vh - 120px);
}

.query-card,
.chart-card,
.table-card {
  margin-bottom: 20px;
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

:deep(.el-card__header) {
  background-color: #1a1a1a;
  border-bottom-color: #2a2a2a;
}

.card-header {
  display: flex;
  justify-content: space-between;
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

.chart-card {
  min-height: 500px;
}

.empty-chart {
  height: 400px;
  display: flex;
  align-items: center;
  justify-content: center;
}

.chart-container {
  width: 100%;
  height: 500px;
}

.chart {
  width: 100%;
  height: 100%;
}
</style>
