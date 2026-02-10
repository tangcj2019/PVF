<template>
  <div class="sim-config-exec">
    <el-card class="config-card">
      <template #header>
        <div class="card-header">
          <span>⚙️ 仿真平台配置与执行</span>
          <el-button size="small" @click="testConnection">测试连接</el-button>
        </div>
      </template>
      
      <!-- 场景选择 -->
      <el-form label-width="140px" size="default">
        <el-form-item label="场景模板">
          <el-select v-model="config.templateId" @change="onScenarioChange" style="width: 100%">
            <el-option
              v-for="scenario in scenarios"
              :key="scenario.templateId"
              :label="scenario.scenarioName"
              :value="scenario.templateId"
            />
          </el-select>
        </el-form-item>
        
        <el-form-item label="场景描述" v-if="currentScenario">
          <el-alert :title="currentScenario.description" type="info" :closable="false" />
        </el-form-item>
      </el-form>

      <!-- 配置标签页 -->
      <el-tabs v-model="activeTab">
        <!-- 时间驱动配置 -->
        <el-tab-pane label="⏰ 时间驱动配置" name="time">
          <el-form label-width="140px" size="default">
            <el-form-item label="仿真开始时间">
              <el-date-picker
                v-model="config.startTime"
                type="datetime"
                format="YYYY-MM-DD HH:mm:ss"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="仿真结束时间">
              <el-date-picker
                v-model="config.endTime"
                type="datetime"
                format="YYYY-MM-DD HH:mm:ss"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="时间步长(秒)">
              <el-input-number v-model="config.timeStep" :min="1" :max="3600" style="width: 100%" />
            </el-form-item>
            <el-form-item label="动画倍速">
              <el-input-number v-model="config.speedFactor" :min="1" :max="10" style="width: 100%" />
            </el-form-item>
          </el-form>
        </el-tab-pane>
        
        <!-- 场景参数配置 -->
        <el-tab-pane label="📋 场景参数配置" name="params">
          <el-form label-width="180px" size="default" v-if="scenarioParameters.length > 0">
            <el-form-item
              v-for="param in scenarioParameters"
              :key="param.paramId"
              :label="param.paramLabel"
            >
              <!-- 数字类型 -->
              <el-input-number
                v-if="param.paramType === 'int' || param.paramType === 'float'"
                v-model="paramValues[param.paramName]"
                :min="param.minValue"
                :max="param.maxValue"
                :precision="param.paramType === 'float' ? 2 : 0"
                style="width: 100%"
              />
              <!-- 字符串类型 -->
              <el-input
                v-else-if="param.paramType === 'string'"
                v-model="paramValues[param.paramName]"
              />
              <!-- 布尔类型 -->
              <el-switch
                v-else-if="param.paramType === 'boolean'"
                v-model="paramValues[param.paramName]"
              />
              <!-- 日期时间类型 -->
              <el-date-picker
                v-else-if="param.paramType === 'datetime'"
                v-model="paramValues[param.paramName]"
                type="datetime"
                format="YYYY-MM-DD HH:mm:ss"
                value-format="YYYY-MM-DD HH:mm:ss"
                style="width: 100%"
              />
              <div v-if="param.helpText" style="font-size: 12px; color: #909399; margin-top: 4px">
                {{ param.helpText }}
              </div>
            </el-form-item>
          </el-form>
          <el-empty v-else description="请先选择场景模板" />
        </el-tab-pane>
        
        <!-- 事件注入配置 -->
        <el-tab-pane label="⚡ 事件注入配置" name="events">
          <el-form label-width="140px" size="default">
            <el-form-item label="一级分类">
              <el-select v-model="eventConfig.category" @change="onEventCategoryChange" style="width: 100%">
                <el-option
                  v-for="cat in rootEventTypes"
                  :key="cat.typeId"
                  :label="cat.typeName"
                  :value="cat.typeId"
                />
              </el-select>
            </el-form-item>
            
            <el-form-item label="二级分类" v-if="subEventTypes.length > 0">
              <el-select v-model="eventConfig.subCategory" @change="onEventSubCategoryChange" style="width: 100%">
                <el-option
                  v-for="sub in subEventTypes"
                  :key="sub.typeId"
                  :label="sub.typeName"
                  :value="sub.typeId"
                />
              </el-select>
            </el-form-item>
            
            <el-form-item label="具体事件" v-if="leafEventTypes.length > 0">
              <el-select v-model="eventConfig.eventType" @change="onEventTypeChange" style="width: 100%">
                <el-option
                  v-for="event in leafEventTypes"
                  :key="event.typeId"
                  :label="event.typeName"
                  :value="event.typeId"
                />
              </el-select>
            </el-form-item>
            
            <!-- 事件参数 -->
            <div v-if="eventParameters.length > 0">
              <el-divider content-position="left">事件参数</el-divider>
              <el-form-item
                v-for="param in eventParameters"
                :key="param.paramId"
                :label="param.paramLabel"
              >
                <el-input-number
                  v-if="param.paramType === 'int' || param.paramType === 'float'"
                  v-model="eventParamValues[param.paramName]"
                  :min="param.minValue"
                  :max="param.maxValue"
                  :precision="param.paramType === 'float' ? 2 : 0"
                  style="width: 100%"
                />
                <el-input
                  v-else
                  v-model="eventParamValues[param.paramName]"
                />
              </el-form-item>
              
              <el-form-item label="触发时间">
                <el-date-picker
                  v-model="eventConfig.triggerTime"
                  type="datetime"
                  format="YYYY-MM-DD HH:mm:ss"
                  value-format="YYYY-MM-DD HH:mm:ss"
                  style="width: 100%"
                />
              </el-form-item>
              
              <el-form-item label="持续时间(秒)">
                <el-input-number v-model="eventConfig.duration" :min="1" style="width: 100%" />
              </el-form-item>
              
              <el-form-item>
                <el-button type="primary" @click="addEvent">添加事件</el-button>
              </el-form-item>
            </div>
          </el-form>
          
          <!-- 已配置事件列表 -->
          <el-divider content-position="left">已配置事件</el-divider>
          <el-table :data="configuredEvents" border stripe max-height="300">
            <el-table-column prop="eventName" label="事件名称" />
            <el-table-column prop="triggerTime" label="触发时间" width="180" />
            <el-table-column prop="duration" label="持续时间(秒)" width="120" />
            <el-table-column label="操作" width="100">
              <template #default="scope">
                <el-button size="small" type="danger" @click="removeEvent(scope.$index)">删除</el-button>
              </template>
            </el-table-column>
          </el-table>
        </el-tab-pane>
      </el-tabs>
      
      <!-- 控制按钮 -->
      <el-row :gutter="20" style="margin-top: 20px">
        <el-col :span="6">
          <el-button type="primary" @click="startSimulation" :loading="isRunning" style="width: 100%">
            开始仿真
          </el-button>
        </el-col>
        <el-col :span="6">
          <el-button @click="stopSimulation" :disabled="!isRunning" style="width: 100%">
            停止仿真
          </el-button>
        </el-col>
        <el-col :span="6">
          <el-button @click="saveConfig" style="width: 100%">保存配置</el-button>
        </el-col>
        <el-col :span="6">
          <el-button @click="loadConfig" style="width: 100%">加载配置</el-button>
        </el-col>
      </el-row>
      
      <!-- 进度条 -->
      <el-progress
        :percentage="progress"
        :status="progressStatus"
        style="margin-top: 20px"
      />
    </el-card>

    <!-- 结果展示 -->
    <el-card class="result-card">
      <template #header><span>📊 仿真结果</span></template>
      
      <el-tabs v-model="resultTab">
        <!-- 功率曲线 -->
        <el-tab-pane label="功率曲线" name="power">
          <div ref="powerChart" style="width: 100%; height: 400px"></div>
        </el-tab-pane>
        
        <!-- 指标表格 -->
        <el-tab-pane label="指标统计" name="metrics">
          <el-table :data="metricsData" border stripe>
            <el-table-column prop="name" label="指标名称" />
            <el-table-column prop="value" label="数值" />
            <el-table-column prop="unit" label="单位" />
          </el-table>
        </el-tab-pane>
      </el-tabs>
    </el-card>
  </div>
</template>

<script setup>
import { ref, reactive, onMounted, nextTick } from 'vue'
import { ElMessage } from 'element-plus'
import request from '@/utils/request'
import * as echarts from 'echarts'

const activeTab = ref('time')
const resultTab = ref('power')
const isRunning = ref(false)
const progress = ref(0)
const progressStatus = ref('')
const currentRunId = ref('')

// 场景相关
const scenarios = ref([])
const currentScenario = ref(null)
const scenarioParameters = ref([])
const paramValues = reactive({})

// 事件相关
const rootEventTypes = ref([])
const subEventTypes = ref([])
const leafEventTypes = ref([])
const eventParameters = ref([])
const eventParamValues = reactive({})
const configuredEvents = ref([])

// 配置
const config = reactive({
  templateId: '',
  startTime: '',
  endTime: '',
  timeStep: 60,
  speedFactor: 1
})

const eventConfig = reactive({
  category: '',
  subCategory: '',
  eventType: '',
  triggerTime: '',
  duration: 300
})

// 结果数据
const metricsData = ref([])
const powerChart = ref(null)
let chartInstance = null

// 初始化
onMounted(async () => {
  // 设置默认时间
  const now = new Date()
  config.startTime = formatDateTime(now)
  config.endTime = formatDateTime(new Date(now.getTime() + 3600000))
  eventConfig.triggerTime = formatDateTime(new Date(now.getTime() + 1800000))
  
  // 加载数据
  await loadScenarios()
  await loadRootEventTypes()
})

// 格式化时间
const formatDateTime = (date) => {
  const year = date.getFullYear()
  const month = String(date.getMonth() + 1).padStart(2, '0')
  const day = String(date.getDate()).padStart(2, '0')
  const hour = String(date.getHours()).padStart(2, '0')
  const minute = String(date.getMinutes()).padStart(2, '0')
  const second = String(date.getSeconds()).padStart(2, '0')
  return `${year}-${month}-${day} ${hour}:${minute}:${second}`
}

// 测试连接
const testConnection = async () => {
  try {
    const res = await request.get('/api/simulation/test-connection')
    ElMessage[res.success ? 'success' : 'error'](res.message)
  } catch (error) {
    ElMessage.error('连接测试失败')
  }
}

// 加载场景列表
const loadScenarios = async () => {
  try {
    const res = await request.get('/api/simulation/scenarios')
    if (res.success) {
      scenarios.value = res.data
    }
  } catch (error) {
    ElMessage.error('加载场景失败')
  }
}

// 场景切换
const onScenarioChange = async () => {
  try {
    // 加载场景详情
    const res = await request.get(`/api/simulation/scenarios/${config.templateId}`)
    if (res.success) {
      currentScenario.value = res.data
    }
    
    // 加载场景参数
    const paramRes = await request.get(`/api/simulation/scenarios/${config.templateId}/parameters`)
    if (paramRes.success) {
      scenarioParameters.value = paramRes.data
      // 初始化参数值
      paramRes.data.forEach(param => {
        paramValues[param.paramName] = param.defaultValue
      })
    }
  } catch (error) {
    ElMessage.error('加载场景参数失败')
  }
}

// 加载根事件类型
const loadRootEventTypes = async () => {
  try {
    const res = await request.get('/api/simulation/events/root')
    if (res.success) {
      rootEventTypes.value = res.data
    }
  } catch (error) {
    ElMessage.error('加载事件类型失败')
  }
}

// 事件分类切换
const onEventCategoryChange = async () => {
  try {
    const res = await request.get(`/api/simulation/events/${eventConfig.category}/children`)
    if (res.success) {
      subEventTypes.value = res.data
      leafEventTypes.value = []
      eventParameters.value = []
    }
  } catch (error) {
    ElMessage.error('加载子分类失败')
  }
}

const onEventSubCategoryChange = async () => {
  try {
    const res = await request.get(`/api/simulation/events/${eventConfig.subCategory}/children`)
    if (res.success) {
      leafEventTypes.value = res.data
      eventParameters.value = []
    }
  } catch (error) {
    ElMessage.error('加载事件失败')
  }
}

const onEventTypeChange = async () => {
  try {
    const res = await request.get(`/api/simulation/events/${eventConfig.eventType}/parameters`)
    if (res.success) {
      eventParameters.value = res.data
      // 初始化事件参数值
      res.data.forEach(param => {
        eventParamValues[param.paramName] = param.defaultValue
      })
    }
  } catch (error) {
    ElMessage.error('加载事件参数失败')
  }
}

// 添加事件
const addEvent = () => {
  const selectedEvent = leafEventTypes.value.find(e => e.typeId === eventConfig.eventType)
  if (!selectedEvent) {
    ElMessage.warning('请选择事件')
    return
  }
  
  configuredEvents.value.push({
    typeId: eventConfig.eventType,
    eventName: selectedEvent.typeName,
    triggerTime: eventConfig.triggerTime,
    duration: eventConfig.duration,
    parameters: { ...eventParamValues }
  })
  
  ElMessage.success('事件已添加')
}

// 删除事件
const removeEvent = (index) => {
  configuredEvents.value.splice(index, 1)
  ElMessage.success('事件已删除')
}

// 启动仿真
const startSimulation = async () => {
  if (!config.templateId) {
    ElMessage.warning('请选择场景模板')
    return
  }
  
  isRunning.value = true
  progress.value = 0
  progressStatus.value = ''
  
  try {
    const res = await request.post('/api/simulation/start', {
      runName: `仿真_${new Date().getTime()}`,
      templateId: config.templateId,
      startTime: config.startTime,
      endTime: config.endTime,
      timeStep: config.timeStep,
      speedFactor: config.speedFactor,
      scenarioParams: JSON.stringify(paramValues),
      events: configuredEvents.value
    })
    
    if (res.success) {
      currentRunId.value = res.runId
      ElMessage.success(res.message)
      // 开始轮询进度
      startProgressPolling()
    } else {
      ElMessage.error(res.message)
      isRunning.value = false
    }
  } catch (error) {
    ElMessage.error('启动失败')
    isRunning.value = false
  }
}

// 停止仿真
const stopSimulation = async () => {
  try {
    const res = await request.post('/api/simulation/stop', {
      runId: currentRunId.value
    })
    
    if (res.success) {
      ElMessage.success(res.message)
      isRunning.value = false
      stopProgressPolling()
    }
  } catch (error) {
    ElMessage.error('停止失败')
  }
}

// 进度轮询
let progressTimer = null
const startProgressPolling = () => {
  progressTimer = setInterval(async () => {
    try {
      const res = await request.get(`/api/simulation/progress/${currentRunId.value}`)
      if (res.success) {
        progress.value = res.progress || 0
        if (res.status === 'completed') {
          progress.value = 100
          progressStatus.value = 'success'
          isRunning.value = false
          stopProgressPolling()
          loadSimulationResult()
          ElMessage.success('仿真完成')
        }
      }
    } catch (error) {
      console.error('获取进度失败', error)
    }
  }, 2000)
}

const stopProgressPolling = () => {
  if (progressTimer) {
    clearInterval(progressTimer)
    progressTimer = null
  }
}

// 加载仿真结果
const loadSimulationResult = async () => {
  try {
    const res = await request.get(`/api/simulation/result/${currentRunId.value}`)
    if (res.success) {
      renderPowerChart(res.powerData)
      calculateMetrics(res.powerData)
    }
  } catch (error) {
    ElMessage.error('加载结果失败')
  }
}

// 渲染功率曲线
const renderPowerChart = (data) => {
  nextTick(() => {
    if (!chartInstance) {
      chartInstance = echarts.init(powerChart.value)
    }
    
    const timestamps = data.map(d => d.timestamp)
    const theoretical = data.map(d => d.theoretical_power)
    const actual = data.map(d => d.actual_power)
    const predicted = data.map(d => d.predicted_power)
    
    const option = {
      title: { text: '功率曲线' },
      tooltip: { trigger: 'axis' },
      legend: { data: ['理论功率', '实际功率', '预测功率'] },
      xAxis: { type: 'category', data: timestamps },
      yAxis: { type: 'value', name: '功率(MW)' },
      series: [
        { name: '理论功率', type: 'line', data: theoretical, smooth: true },
        { name: '实际功率', type: 'line', data: actual, smooth: true },
        { name: '预测功率', type: 'line', data: predicted, smooth: true }
      ]
    }
    
    chartInstance.setOption(option)
  })
}

// 计算指标
const calculateMetrics = (data) => {
  if (data.length === 0) return
  
  const totalTheoretical = data.reduce((sum, d) => sum + (d.theoretical_power || 0), 0)
  const totalActual = data.reduce((sum, d) => sum + (d.actual_power || 0), 0)
  const avgTheoretical = totalTheoretical / data.length
  const avgActual = totalActual / data.length
  
  metricsData.value = [
    { name: '平均理论功率', value: avgTheoretical.toFixed(2), unit: 'MW' },
    { name: '平均实际功率', value: avgActual.toFixed(2), unit: 'MW' },
    { name: '功率损失', value: (avgTheoretical - avgActual).toFixed(2), unit: 'MW' },
    { name: '损失比例', value: ((1 - avgActual / avgTheoretical) * 100).toFixed(2), unit: '%' }
  ]
}

// 保存配置
const saveConfig = async () => {
  try {
    const res = await request.post('/api/simulation/config/save', {
      runId: currentRunId.value || 'default',
      recordName: `配置_${new Date().getTime()}`,
      templateId: config.templateId,
      scenarioParams: JSON.stringify(paramValues),
      notes: ''
    })
    
    if (res.success) {
      ElMessage.success(res.message)
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    ElMessage.error('保存失败')
  }
}

// 加载配置
const loadConfig = async () => {
  const runId = currentRunId.value || 'default'
  try {
    const res = await request.get(`/api/simulation/config/load/${runId}`)
    if (res.success) {
      ElMessage.success('配置加载成功')
    } else {
      ElMessage.warning(res.message)
    }
  } catch (error) {
    ElMessage.error('加载失败')
  }
}
</script>

<style scoped>
.sim-config-exec {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: 100%;
}

.config-card, .result-card {
  margin-bottom: 20px;
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

:deep(.el-card__header) {
  background-color: #1a1a1a;
  border-bottom-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-tabs__item) {
  color: #bfcbd9;
}

:deep(.el-tabs__item.is-active) {
  color: #409eff;
}

:deep(.el-form-item__label) {
  color: #bfcbd9;
}

:deep(.el-input__inner) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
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

:deep(.el-table) {
  background-color: #1a1a1a;
  color: #ffffff;
}

:deep(.el-table th) {
  background-color: #2a2a2a;
  color: #ffffff;
}
</style>
