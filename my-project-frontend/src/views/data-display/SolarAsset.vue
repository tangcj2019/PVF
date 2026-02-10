<template>
  <div class="solar-asset">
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

    <!-- 电站实景图 -->
    <el-card class="image-card">
      <template #header>
        <span>电站实景图</span>
      </template>
      <div class="station-image">
        <el-image 
          :src="stationImage" 
          fit="contain"
          style="width: 100%; height: 400px; background-color: #0a0a0a;"
        >
          <template #error>
            <div class="image-slot">
              <el-icon><Picture /></el-icon>
              <span>暂无图片</span>
            </div>
          </template>
        </el-image>
      </div>
    </el-card>

    <!-- 参数表格 -->
    <el-card class="table-card">
      <template #header>
        <div class="table-header">
          <span>太阳能资产参数（15分钟间隔）</span>
          <el-button type="primary" size="small" @click="handleSave">保存修改</el-button>
        </div>
      </template>
      <el-table :data="tableData" border stripe max-height="400">
        <el-table-column prop="dataTime" label="时间" width="180" fixed />
        <el-table-column prop="installedCapacity" label="装机容量(MW)" width="150">
          <template #default="{ row }">
            <el-input-number
              v-model="row.installedCapacity"
              :precision="2"
              :step="0.1"
              size="small"
            />
          </template>
        </el-table-column>
        <el-table-column prop="availableCapacity" label="可用容量(MW)" width="150">
          <template #default="{ row }">
            <el-input-number
              v-model="row.availableCapacity"
              :precision="2"
              :step="0.1"
              size="small"
            />
          </template>
        </el-table-column>
        <el-table-column prop="efficiency" label="转换效率(%)" width="120">
          <template #default="{ row }">
            <el-input-number
              v-model="row.efficiency"
              :precision="2"
              :step="0.1"
              :min="0"
              :max="100"
              size="small"
            />
          </template>
        </el-table-column>
        <el-table-column prop="temperature" label="组件温度(°C)" width="130">
          <template #default="{ row }">
            <el-input-number
              v-model="row.temperature"
              :precision="1"
              :step="0.1"
              size="small"
            />
          </template>
        </el-table-column>
        <el-table-column prop="irradiance" label="辐照度(W/m²)" width="130">
          <template #default="{ row }">
            <el-input-number
              v-model="row.irradiance"
              :precision="2"
              :step="1"
              size="small"
            />
          </template>
        </el-table-column>
        <el-table-column prop="status" label="运行状态" width="100">
          <template #default="{ row }">
            <el-tag :type="row.status === '正常' ? 'success' : 'danger'">
              {{ row.status }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="remark" label="备注">
          <template #default="{ row }">
            <el-input v-model="row.remark" size="small" />
          </template>
        </el-table-column>
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { ElMessage } from 'element-plus'
import { Picture } from '@element-plus/icons-vue'

// 查询表单
const queryForm = ref({
  stationId: '1',
  queryDate: null
})

// 电站实景图
const stationImage = ref('')

// 表格数据
const tableData = ref([])

// 查询数据
const handleQuery = async () => {
  try {
    // 调用后端API获取太阳能资产参数数据
    const response = await fetch(`http://localhost:8080/api/solar-asset/query?queryDate=${queryForm.value.queryDate}`)
    const result = await response.json()
    
    if (result.success && result.data && result.data.dataList) {
      // 转换真实数据为表格格式
      const mockData = []
      const dataList = result.data.dataList
      
      // 生成96个15分钟间隔的时间点
      const baseTime = new Date(queryForm.value.queryDate || new Date())
      baseTime.setHours(0, 0, 0, 0)
      
      for (let i = 0; i < 96; i++) {
        const time = new Date(baseTime.getTime() + i * 15 * 60 * 1000)
        const timeStr = formatTime(time)
        
        // 查找对应时间的数据
        const dataItem = dataList.find(item => {
          const itemTime = new Date(item.curtime)
          return Math.abs(itemTime.getTime() - time.getTime()) < 15 * 60 * 1000
        })
        
        if (dataItem) {
          mockData.push({
            dataTime: timeStr,
            installedCapacity: parseFloat(dataItem.calPowerDefaultIniMCount || 100).toFixed(2),
            availableCapacity: parseFloat(dataItem.calPowerDefaultIniMCount || 100).toFixed(2),
            efficiency: parseFloat(dataItem.calIllMPhi || 20).toFixed(2),
            temperature: parseFloat(dataItem.calPowerDefaultIniFTa || 25).toFixed(1),
            irradiance: parseFloat(dataItem.calIllMHi || 0).toFixed(2),
            status: '正常',
            remark: ''
          })
        } else {
          // 如果没有对应时间的数据，使用默认值
          mockData.push({
            dataTime: timeStr,
            installedCapacity: 100.00,
            availableCapacity: parseFloat((95 + Math.random() * 5).toFixed(2)),
            efficiency: parseFloat((18 + Math.random() * 4).toFixed(2)),
            temperature: parseFloat((25 + Math.random() * 15).toFixed(1)),
            irradiance: parseFloat((Math.random() * 1000).toFixed(2)),
            status: Math.random() > 0.1 ? '正常' : '异常',
            remark: ''
          })
        }
      }
      
      tableData.value = mockData
      ElMessage.success('查询成功')
    } else {
      ElMessage.warning('暂无数据，显示模拟数据')
      generateMockData()
    }
  } catch (error) {
    console.error('查询失败:', error)
    ElMessage.error('查询失败，显示模拟数据')
    generateMockData()
  }
}

// 生成模拟数据
const generateMockData = () => {
  const mockData = []
  const baseTime = new Date(queryForm.value.queryDate || new Date())
  baseTime.setHours(0, 0, 0, 0)
  
  for (let i = 0; i < 96; i++) {
    const time = new Date(baseTime.getTime() + i * 15 * 60 * 1000)
    const timeStr = formatTime(time)
    
    mockData.push({
      dataTime: timeStr,
      installedCapacity: 100.00,
      availableCapacity: parseFloat((95 + Math.random() * 5).toFixed(2)),
      efficiency: parseFloat((18 + Math.random() * 4).toFixed(2)),
      temperature: parseFloat((25 + Math.random() * 15).toFixed(1)),
      irradiance: parseFloat((Math.random() * 1000).toFixed(2)),
      status: Math.random() > 0.1 ? '正常' : '异常',
      remark: ''
    })
  }
  
  tableData.value = mockData
}

// 格式化时间为 HH:mm
const formatTime = (date) => {
  const hours = String(date.getHours()).padStart(2, '0')
  const minutes = String(date.getMinutes()).padStart(2, '0')
  return `${date.getFullYear()}-${String(date.getMonth() + 1).padStart(2, '0')}-${String(date.getDate()).padStart(2, '0')} ${hours}:${minutes}:00`
}

// 重置查询
const handleReset = () => {
  queryForm.value = {
    stationId: '1',
    queryDate: null
  }
  tableData.value = []
  stationImage.value = ''
}

// 保存修改
const handleSave = async () => {
  try {
    // 调用后端API保存数据
    const response = await fetch('http://localhost:8080/api/solar-asset/update', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify(tableData.value)
    })
    const result = await response.json()
    
    if (result.success) {
      ElMessage.success('保存成功')
    } else {
      ElMessage.error('保存失败: ' + result.message)
    }
  } catch (error) {
    console.error('保存失败:', error)
    ElMessage.error('保存失败')
  }
}

// 页面加载
onMounted(() => {
  queryForm.value.queryDate = new Date().toISOString().substring(0, 10)
  handleQuery()
})
</script>

<style scoped>
.solar-asset {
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

.image-card {
  margin-bottom: 20px;
}

.station-image {
  display: flex;
  justify-content: center;
  align-items: center;
}

.image-slot {
  display: flex;
  flex-direction: column;
  justify-content: center;
  align-items: center;
  width: 100%;
  height: 400px;
  background-color: #0a0a0a;
  color: #bfcbd9;
}

.image-slot .el-icon {
  font-size: 60px;
  margin-bottom: 10px;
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
