<template>
  <div class="simulation-comparison-container">
    <!-- 上部分：比对条件设置 (20%) -->
    <div class="condition-panel" :style="{ height: panelHeights.top + '%' }">
      <el-card class="condition-card">
        <template #header>
          <div class="card-header">
            <h3>仿真对比条件设置</h3>
          </div>
        </template>
        
        <el-row :gutter="20">
          <!-- 日期范围选择 -->
          <el-col :span="8">
            <div class="condition-group">
              <h4>日期范围</h4>
              <el-date-picker
                v-model="dateRange"
                type="datetimerange"
                range-separator="至"
                start-placeholder="开始日期时间"
                end-placeholder="结束日期时间"
                format="YYYY-MM-DD HH:mm:ss"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </div>
          </el-col>
          
          <!-- 对比数据类型选择 -->
          <el-col :span="12">
            <div class="condition-group">
              <h4>对比数据类型</h4>
              
              <!-- 气象数据 -->
              <el-collapse v-model="activeCollapse">
                <el-collapse-item title="气象数据" name="weather">
                  <el-row :gutter="10">
                    <el-col :span="8" v-for="item in weatherOptions" :key="item.value">
                      <el-checkbox v-model="item.checked" :label="item.label" />
                    </el-col>
                  </el-row>
                </el-collapse-item>
                
                <el-collapse-item title="功率数据" name="power">
                  <el-row :gutter="10">
                    <el-col :span="8" v-for="item in powerOptions" :key="item.value">
                      <el-checkbox v-model="item.checked" :label="item.label" />
                    </el-col>
                  </el-row>
                </el-collapse-item>
                
                <el-collapse-item title="储能数据" name="storage">
                  <el-row :gutter="10">
                    <el-col :span="8" v-for="item in storageOptions" :key="item.value">
                      <el-checkbox v-model="item.checked" :label="item.label" />
                    </el-col>
                  </el-row>
                </el-collapse-item>
              </el-collapse>
            </div>
          </el-col>
          
          <!-- 评估标准和查询按钮 -->
          <el-col :span="4">
            <div class="condition-group">
              <h4>评估标准</h4>
              <el-select v-model="evaluationStandard" placeholder="选择评估标准" style="width: 100%; margin-bottom: 10px;">
                <el-option label="均方根误差" value="rmse" />
                <el-option label="平均绝对误差" value="mae" />
                <el-option label="相关系数" value="correlation" />
                <el-option label="准确率" value="accuracy" />
                <el-option label="合格率" value="qualification" />
              </el-select>
              
              <el-button type="primary" @click="queryData" :loading="loading" style="width: 100%;">
                <el-icon><Search /></el-icon>
                查询
              </el-button>
            </div>
          </el-col>
        </el-row>
      </el-card>
    </div>
    
    <!-- 拖拽分隔条1 -->
    <div class="resize-bar horizontal" @mousedown="startResize('top')"></div>
    
    <!-- 中部分：曲线展示区域 (60%) -->
    <div class="chart-panel" :style="{ height: panelHeights.middle + '%' }">
      <el-row :gutter="10" style="height: 100%;">
        <!-- 左侧图表 -->
        <el-col :span="chartSplit.left" style="height: 100%;">
          <el-card class="chart-card" style="height: 100%;">
            <template #header>
              <h4>实测vs预测对比</h4>
            </template>
            <div ref="leftChartRef" class="chart-container"></div>
          </el-card>
        </el-col>
        
        <!-- 垂直拖拽分隔条 -->
        <div class="resize-bar vertical" @mousedown="startResize('chart')"></div>
        
        <!-- 右侧图表 -->
        <el-col :span="chartSplit.right" style="height: 100%;">
          <el-card class="chart-card" style="height: 100%;">
            <template #header>
              <h4>系统对比分析</h4>
            </template>
            <div ref="rightChartRef" class="chart-container"></div>
          </el-card>
        </el-col>
      </el-row>
    </div>
    
    <!-- 拖拽分隔条2 -->
    <div class="resize-bar horizontal" @mousedown="startResize('bottom')"></div>
    
    <!-- 下部分：分析结果区域 (20%) -->
    <div class="analysis-panel" :style="{ height: panelHeights.bottom + '%' }">
      <el-row :gutter="10" style="height: 100%;">
        <!-- 左侧：统计指标 -->
        <el-col :span="12" style="height: 100%;">
          <el-card class="analysis-card" style="height: 100%;">
            <template #header>
              <h4>统计指标</h4>
            </template>
            <el-table :data="statisticsData" height="100%" size="small">
              <el-table-column prop="metric" label="指标" width="120" />
              <el-table-column prop="value" label="数值" />
              <el-table-column prop="unit" label="单位" width="80" />
            </el-table>
          </el-card>
        </el-col>
        
        <!-- 右侧：对比评估 -->
        <el-col :span="12" style="height: 100%;">
          <el-card class="analysis-card" style="height: 100%;">
            <template #header>
              <h4>对比评估结果</h4>
            </template>
            <el-table :data="evaluationData" height="100%" size="small">
              <el-table-column prop="system" label="系统" width="120" />
              <el-table-column prop="score" label="评分" />
              <el-table-column prop="rank" label="排名" width="80" />
            </el-table>
          </el-card>
        </el-col>
      </el-row>
    </div>
  </div>
</template>

<script setup>
import { ref, reactive, onMounted, nextTick } from 'vue'
import { Search } from '@element-plus/icons-vue'
import * as echarts from 'echarts'
import { simulationComparisonApi } from '@/api/simulationComparisonApi'

// 面板高度控制
const panelHeights = reactive({
  top: 20,
  middle: 60,
  bottom: 20
})

// 图表分割比例
const chartSplit = reactive({
  left: 12,
  right: 12
})

// 表单数据
const dateRange = ref(['2026-01-01 00:00:00', '2026-01-31 23:59:59'])
const evaluationStandard = ref('rmse')
const activeCollapse = ref(['weather', 'power'])
const loading = ref(false)

// 数据选项
const weatherOptions = reactive([
  { value: 'temp_measure_predict', label: '实测-温度，预测-温度', checked: true },
  { value: 'humidity_measure_predict', label: '实测-湿度，预测-湿度', checked: false },
  { value: 'cloud_measure_predict', label: '实测-云量，预测-云量', checked: false },
  { value: 'typhoon', label: '台风', checked: false },
  { value: 'snow', label: '积雪', checked: false },
  { value: 'heavy_rain', label: '强降雨', checked: false },
  { value: 'dust', label: '扬沙', checked: false },
  { value: 'high_temp', label: '高温', checked: false },
  { value: 'thunder', label: '雷暴', checked: false },
  { value: 'haze', label: '雾霾', checked: false },
  { value: 'visibility', label: '大气能见度', checked: false }
])

const powerOptions = reactive([
  { value: 'power_measure_predict', label: '实测-功率，预测-功率', checked: true },
  { value: 'power_spring', label: '实测-功率-春，预测-功率-春', checked: false },
  { value: 'power_summer', label: '实测-功率-夏，预测-功率-夏', checked: false },
  { value: 'power_autumn', label: '实测-功率-秋，预测-功率-秋', checked: false },
  { value: 'power_winter', label: '实测-功率-冬，预测-功率-冬', checked: false },
  { value: 'power_peak1', label: '实测-功率顶峰1，预测-功率顶峰1', checked: false },
  { value: 'power_peak2', label: '实测-功率顶峰2，预测-功率顶峰2', checked: false },
  { value: 'power_peak3', label: '实测-功率顶峰3，预测-功率顶峰3', checked: false }
])

const storageOptions = reactive([
  { value: 'storage_capacity', label: '储能容量预测', checked: false },
  { value: 'storage_soc', label: 'SOC状态', checked: false },
  { value: 'storage_power', label: '储能功率', checked: false },
  { value: 'storage_efficiency', label: '储能效率', checked: false },
  { value: 'storage_peak_contribution', label: '顶峰贡献', checked: false },
  { value: 'storage_reliable_capacity', label: '可靠容量', checked: false }
])

// 图表和数据
const leftChartRef = ref(null)
const rightChartRef = ref(null)
let leftChart = null
let rightChart = null

const statisticsData = ref([])
const evaluationData = ref([])

// 拖拽相关
let isResizing = false
let resizeType = ''
let startY = 0
let startX = 0

// 查询数据
const queryData = async () => {
  loading.value = true
  
  try {
    // 构建查询参数
    const queryParams = {
      startTime: dateRange.value[0],
      endTime: dateRange.value[1],
      evaluationStandard: evaluationStandard.value,
      selectedOptions: {
        weather: weatherOptions.filter(item => item.checked),
        power: powerOptions.filter(item => item.checked),
        storage: storageOptions.filter(item => item.checked)
      }
    }
    
    // 调用API查询数据
    const response = await simulationComparisonApi.queryComparisonData(queryParams)
    
    // 更新图表
    updateCharts(response.data)
    
    // 更新统计数据
    updateStatistics(response.data.statistics)
    updateEvaluation(response.data.evaluation)
    
  } catch (error) {
    console.error('查询数据失败:', error)
    ElMessage.error('查询数据失败，请重试')
  } finally {
    loading.value = false
  }
}

// 更新图表
const updateCharts = (data) => {
  // 更新左侧图表（实测vs预测对比）
  if (leftChart && data.leftChart) {
    const leftOption = {
      backgroundColor: 'transparent',
      title: {
        text: '实测vs预测对比',
        textStyle: { color: '#ffffff' }
      },
      tooltip: {
        trigger: 'axis',
        backgroundColor: '#0d1f3c',
        borderColor: '#1e3a5f',
        textStyle: { color: '#ffffff' }
      },
      legend: {
        data: data.leftChart.series.map(s => s.name),
        textStyle: { color: '#94a3b8' }
      },
      grid: {
        left: '3%',
        right: '4%',
        bottom: '10%',
        containLabel: true
      },
      xAxis: {
        type: 'category',
        data: data.leftChart.xAxis,
        axisLine: { lineStyle: { color: '#1e3a5f' } },
        axisLabel: { color: '#94a3b8' }
      },
      yAxis: {
        type: 'value',
        axisLine: { lineStyle: { color: '#1e3a5f' } },
        axisLabel: { color: '#94a3b8' },
        splitLine: { lineStyle: { color: '#1e3a5f' } }
      },
      series: data.leftChart.series.map((series, index) => ({
        ...series,
        type: 'line',
        smooth: true,
        lineStyle: {
          color: ['#3b82f6', '#00d4ff', '#10b981', '#f59e0b', '#ef4444'][index % 5]
        }
      }))
    }
    leftChart.setOption(leftOption)
  }
  
  // 更新右侧图表（系统对比分析）
  if (rightChart && data.rightChart) {
    const rightOption = {
      backgroundColor: 'transparent',
      title: {
        text: '系统对比分析',
        textStyle: { color: '#ffffff' }
      },
      tooltip: {
        trigger: 'axis',
        backgroundColor: '#0d1f3c',
        borderColor: '#1e3a5f',
        textStyle: { color: '#ffffff' }
      },
      legend: {
        data: data.rightChart.series.map(s => s.name),
        textStyle: { color: '#94a3b8' }
      },
      grid: {
        left: '3%',
        right: '4%',
        bottom: '10%',
        containLabel: true
      },
      xAxis: {
        type: 'category',
        data: data.rightChart.xAxis,
        axisLine: { lineStyle: { color: '#1e3a5f' } },
        axisLabel: { color: '#94a3b8' }
      },
      yAxis: {
        type: 'value',
        axisLine: { lineStyle: { color: '#1e3a5f' } },
        axisLabel: { color: '#94a3b8' },
        splitLine: { lineStyle: { color: '#1e3a5f' } }
      },
      series: data.rightChart.series.map((series, index) => ({
        ...series,
        type: 'line',
        smooth: true,
        lineStyle: {
          color: ['#ff6b6b', '#00d4ff', '#10b981', '#f59e0b', '#ef4444'][index % 5]
        }
      }))
    }
    rightChart.setOption(rightOption)
  }
}

// 更新统计数据
const updateStatistics = (stats) => {
  statisticsData.value = [
    { metric: '均方根误差', value: stats?.rmse || '0.00', unit: '%' },
    { metric: '平均绝对误差', value: stats?.mae || '0.00', unit: '%' },
    { metric: '相关系数', value: stats?.correlation || '0.00', unit: '' },
    { metric: '准确率', value: stats?.accuracy || '0.00', unit: '%' },
    { metric: '合格率', value: stats?.qualification || '0.00', unit: '%' }
  ]
}

// 更新评估数据
const updateEvaluation = (evaluation) => {
  evaluationData.value = evaluation || [
    { system: '系统A', score: '95.2', rank: '1' },
    { system: '系统B', score: '92.8', rank: '2' },
    { system: '系统C', score: '89.5', rank: '3' }
  ]
}

// 初始化图表
const initCharts = () => {
  if (leftChartRef.value) {
    leftChart = echarts.init(leftChartRef.value)
  }
  if (rightChartRef.value) {
    rightChart = echarts.init(rightChartRef.value)
  }
  
  // 窗口大小变化时重新调整图表
  window.addEventListener('resize', () => {
    leftChart?.resize()
    rightChart?.resize()
  })
}

// 拖拽功能
const startResize = (type) => {
  isResizing = true
  resizeType = type
  document.addEventListener('mousemove', handleResize)
  document.addEventListener('mouseup', stopResize)
}

const handleResize = (e) => {
  if (!isResizing) return
  
  if (resizeType === 'top') {
    const containerHeight = document.querySelector('.simulation-comparison-container').clientHeight
    const newTopHeight = (e.clientY / containerHeight) * 100
    if (newTopHeight > 10 && newTopHeight < 40) {
      panelHeights.top = newTopHeight
      panelHeights.middle = 80 - newTopHeight
    }
  } else if (resizeType === 'bottom') {
    const containerHeight = document.querySelector('.simulation-comparison-container').clientHeight
    const newBottomHeight = ((containerHeight - e.clientY) / containerHeight) * 100
    if (newBottomHeight > 10 && newBottomHeight < 40) {
      panelHeights.bottom = newBottomHeight
      panelHeights.middle = 80 - newBottomHeight
    }
  } else if (resizeType === 'chart') {
    const chartPanel = document.querySelector('.chart-panel')
    const newLeftWidth = (e.clientX / chartPanel.clientWidth) * 24
    if (newLeftWidth > 6 && newLeftWidth < 18) {
      chartSplit.left = Math.round(newLeftWidth)
      chartSplit.right = 24 - chartSplit.left
    }
  }
  
  // 重新调整图表大小
  nextTick(() => {
    leftChart?.resize()
    rightChart?.resize()
  })
}

const stopResize = () => {
  isResizing = false
  resizeType = ''
  document.removeEventListener('mousemove', handleResize)
  document.removeEventListener('mouseup', stopResize)
}

// 组件挂载
onMounted(() => {
  nextTick(() => {
    initCharts()
    // 初始化时加载默认数据
    queryData()
  })
})
</script>

<style scoped>
.simulation-comparison-container {
  height: 100vh;
  display: flex;
  flex-direction: column;
  background-color: var(--pvf-background);
  padding: 10px;
}

.condition-panel,
.chart-panel,
.analysis-panel {
  width: 100%;
  overflow: hidden;
}

.condition-card,
.chart-card,
.analysis-card {
  height: 100%;
  background-color: var(--pvf-card);
  border: 1px solid var(--pvf-border);
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.condition-group {
  margin-bottom: 15px;
}

.condition-group h4 {
  margin: 0 0 8px 0;
  color: var(--pvf-foreground);
  font-size: 14px;
}

.chart-container {
  width: 100%;
  height: calc(100% - 60px);
  min-height: 300px;
}

.resize-bar {
  background-color: var(--pvf-border);
  cursor: row-resize;
  z-index: 10;
}

.resize-bar.horizontal {
  height: 4px;
  width: 100%;
  cursor: row-resize;
}

.resize-bar.vertical {
  width: 4px;
  height: 100%;
  cursor: col-resize;
  position: absolute;
  left: 50%;
  transform: translateX(-50%);
}

.resize-bar:hover {
  background-color: var(--pvf-accent);
}

/* Element Plus 组件样式覆盖 */
:deep(.el-collapse-item__header) {
  background-color: var(--pvf-secondary);
  color: var(--pvf-foreground);
  border-bottom: 1px solid var(--pvf-border);
}

:deep(.el-collapse-item__content) {
  background-color: var(--pvf-card);
  color: var(--pvf-foreground);
}

:deep(.el-checkbox__label) {
  color: var(--pvf-foreground);
}

:deep(.el-table) {
  background-color: var(--pvf-card);
}

:deep(.el-table th) {
  background-color: var(--pvf-secondary);
  color: var(--pvf-foreground);
}

:deep(.el-table td) {
  color: var(--pvf-foreground);
}
</style>