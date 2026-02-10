<template>
  <div class="station-management">
    <el-row :gutter="20">
      <el-col :span="6">
        <el-card class="tree-card">
          <template #header>场站列表</template>
          <el-tree
            :data="stationTree"
            :props="{ label: 'label', children: 'children' }"
            @node-click="handleNodeClick"
            node-key="id"
          />
        </el-card>
      </el-col>
      
      <el-col :span="18">
        <el-card v-if="selectedStation">
          <template #header>
            <div class="card-header">
              <span>{{ selectedStation.stationName }}</span>
              <div>
                <el-button size="small" @click="showEditDialog">编辑</el-button>
                <el-button size="small" type="danger" @click="deleteStation">删除</el-button>
              </div>
            </div>
          </template>
          
          <el-descriptions :column="2" border>
            <el-descriptions-item label="电站ID">{{ selectedStation.stationId }}</el-descriptions-item>
            <el-descriptions-item label="电站编码">{{ selectedStation.stationCode }}</el-descriptions-item>
            <el-descriptions-item label="所属区域">{{ selectedStation.region }}</el-descriptions-item>
            <el-descriptions-item label="装机容量">{{ selectedStation.capacity }} MW</el-descriptions-item>
            <el-descriptions-item label="经度">{{ selectedStation.longitude }}</el-descriptions-item>
            <el-descriptions-item label="纬度">{{ selectedStation.latitude }}</el-descriptions-item>
            <el-descriptions-item label="海拔">{{ selectedStation.altitude }} m</el-descriptions-item>
            <el-descriptions-item label="气候类型">{{ selectedStation.climateType }}</el-descriptions-item>
            <el-descriptions-item label="联系人">{{ selectedStation.contactPerson }}</el-descriptions-item>
            <el-descriptions-item label="联系电话">{{ selectedStation.contactPhone }}</el-descriptions-item>
          </el-descriptions>
        </el-card>
        
        <el-card v-else>
          <el-empty description="请选择场站" />
        </el-card>
      </el-col>
    </el-row>
    
    <el-dialog v-model="dialogVisible" title="编辑场站" width="600px">
      <el-form :model="formData" label-width="120px">
        <el-form-item label="电站名称"><el-input v-model="formData.stationName" /></el-form-item>
        <el-form-item label="所属区域"><el-input v-model="formData.region" /></el-form-item>
        <el-form-item label="装机容量(MW)"><el-input-number v-model="formData.capacity" :min="0" /></el-form-item>
        <el-form-item label="经度"><el-input-number v-model="formData.longitude" :precision="4" /></el-form-item>
        <el-form-item label="纬度"><el-input-number v-model="formData.latitude" :precision="4" /></el-form-item>
        <el-form-item label="联系人"><el-input v-model="formData.contactPerson" /></el-form-item>
        <el-form-item label="联系电话"><el-input v-model="formData.contactPhone" /></el-form-item>
      </el-form>
      <template #footer>
        <el-button @click="dialogVisible = false">取消</el-button>
        <el-button type="primary" @click="submitForm">确定</el-button>
      </template>
    </el-dialog>
  </div>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import request from '@/utils/request'

const stationTree = ref([])
const selectedStation = ref(null)
const dialogVisible = ref(false)
const formData = ref({})

onMounted(() => {
  loadStationTree()
})

const loadStationTree = async () => {
  try {
    const res = await request.get('/api/station/tree')
    if (res.success) {
      stationTree.value = res.data
    }
  } catch (error) {
    ElMessage.error('加载场站列表失败')
  }
}

const handleNodeClick = (data) => {
  if (data.data) {
    selectedStation.value = data.data
  }
}

const showEditDialog = () => {
  formData.value = { ...selectedStation.value }
  dialogVisible.value = true
}

const submitForm = async () => {
  try {
    const res = await request.put('/api/station/update', formData.value)
    if (res.success) {
      ElMessage.success('更新成功')
      dialogVisible.value = false
      loadStationTree()
    }
  } catch (error) {
    ElMessage.error('更新失败')
  }
}

const deleteStation = async () => {
  try {
    await ElMessageBox.confirm('确定删除该场站吗？', '提示', { type: 'warning' })
    const res = await request.delete(`/api/station/delete/${selectedStation.value.stationId}`)
    if (res.success) {
      ElMessage.success('删除成功')
      selectedStation.value = null
      loadStationTree()
    }
  } catch (error) {}
}
</script>

<style scoped>
.station-management { padding: 20px; background-color: #1a1a1a; min-height: 100vh; }
.card-header { display: flex; justify-content: space-between; align-items: center; }
:deep(.el-card) { background-color: #2a2a2a; border-color: #3a3a3a; margin-bottom: 20px; }
:deep(.el-card__header) { background-color: #2a2a2a; border-bottom-color: #3a3a3a; color: #ffffff; }
:deep(.el-tree) { background-color: #2a2a2a; color: #ffffff; }
:deep(.el-tree-node__content:hover) { background-color: #333333; }
:deep(.el-descriptions) { background-color: #2a2a2a; }
:deep(.el-descriptions__label), :deep(.el-descriptions__content) { color: #ffffff; background-color: #2a2a2a; }
</style>
