<template>
  <div class="station-management">
    <el-row :gutter="20">
      <el-col :span="6">
        <el-card class="tree-card">
          <template #header>
            <div class="card-header">
              <span>场站列表</span>
              <el-button size="small" @click="showAddDialog">新增</el-button>
            </div>
          </template>
          <el-tree
            :data="stationTree"
            :props="{ label: 'label', children: 'children' }"
            @node-click="handleNodeClick"
            node-key="id"
            highlight-current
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
            <el-descriptions-item label="并网时间">{{ selectedStation.gridConnectionDate }}</el-descriptions-item>
            <el-descriptions-item label="经度">{{ selectedStation.longitude }}</el-descriptions-item>
            <el-descriptions-item label="纬度">{{ selectedStation.latitude }}</el-descriptions-item>
            <el-descriptions-item label="海拔">{{ selectedStation.altitude }} m</el-descriptions-item>
            <el-descriptions-item label="气候类型">{{ selectedStation.climateType }}</el-descriptions-item>
            <el-descriptions-item label="联系人">{{ selectedStation.contactPerson }}</el-descriptions-item>
            <el-descriptions-item label="联系电话">{{ selectedStation.contactPhone }}</el-descriptions-item>
            <el-descriptions-item label="状态">
              <el-tag :type="selectedStation.status === 1 ? 'success' : 'danger'">
                {{ selectedStation.status === 1 ? '运行' : '停用' }}
              </el-tag>
            </el-descriptions-item>
          </el-descriptions>
        </el-card>
        
        <el-card v-else>
          <el-empty description="请选择场站查看详情" />
        </el-card>
      </el-col>
    </el-row>
    
    <el-dialog v-model="dialogVisible" :title="isEdit ? '编辑场站' : '新增场站'" width="700px">
      <el-form :model="formData" label-width="120px" :rules="rules" ref="formRef">
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="电站ID" prop="stationId">
              <el-input v-model="formData.stationId" :disabled="isEdit" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="电站名称" prop="stationName">
              <el-input v-model="formData.stationName" />
            </el-form-item>
          </el-col>
        </el-row>
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="电站编码" prop="stationCode">
              <el-input v-model="formData.stationCode" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="所属区域" prop="region">
              <el-input v-model="formData.region" />
            </el-form-item>
          </el-col>
        </el-row>
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="装机容量(MW)" prop="capacity">
              <el-input-number v-model="formData.capacity" :min="0" :precision="2" style="width: 100%" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="并网时间">
              <el-date-picker v-model="formData.gridConnectionDate" type="date" style="width: 100%" />
            </el-form-item>
          </el-col>
        </el-row>
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="经度">
              <el-input-number v-model="formData.longitude" :precision="4" style="width: 100%" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="纬度">
              <el-input-number v-model="formData.latitude" :precision="4" style="width: 100%" />
            </el-form-item>
          </el-col>
        </el-row>
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="海拔(m)">
              <el-input-number v-model="formData.altitude" :precision="1" style="width: 100%" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="气候类型">
              <el-input v-model="formData.climateType" />
            </el-form-item>
          </el-col>
        </el-row>
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="联系人">
              <el-input v-model="formData.contactPerson" />
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="联系电话">
              <el-input v-model="formData.contactPhone" />
            </el-form-item>
          </el-col>
        </el-row>
        <el-form-item label="状态">
          <el-radio-group v-model="formData.status">
            <el-radio :label="1">运行</el-radio>
            <el-radio :label="0">停用</el-radio>
          </el-radio-group>
        </el-form-item>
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
const isEdit = ref(false)
const formRef = ref(null)
const formData = ref({
  stationId: '',
  stationName: '',
  stationCode: '',
  region: '',
  capacity: 0,
  gridConnectionDate: '',
  longitude: 0,
  latitude: 0,
  altitude: 0,
  climateType: '',
  contactPerson: '',
  contactPhone: '',
  status: 1
})

const rules = {
  stationId: [{ required: true, message: '请输入电站ID', trigger: 'blur' }],
  stationName: [{ required: true, message: '请输入电站名称', trigger: 'blur' }],
  stationCode: [{ required: true, message: '请输入电站编码', trigger: 'blur' }],
  region: [{ required: true, message: '请输入所属区域', trigger: 'blur' }],
  capacity: [{ required: true, message: '请输入装机容量', trigger: 'blur' }]
}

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

const showAddDialog = () => {
  isEdit.value = false
  formData.value = {
    stationId: '',
    stationName: '',
    stationCode: '',
    region: '',
    capacity: 0,
    gridConnectionDate: '',
    longitude: 0,
    latitude: 0,
    altitude: 0,
    climateType: '',
    contactPerson: '',
    contactPhone: '',
    status: 1
  }
  dialogVisible.value = true
}

const showEditDialog = () => {
  isEdit.value = true
  formData.value = { ...selectedStation.value }
  dialogVisible.value = true
}

const submitForm = async () => {
  if (!formRef.value) return
  
  await formRef.value.validate(async (valid) => {
    if (valid) {
      try {
        const url = isEdit.value ? '/api/station/update' : '/api/station/add'
        const method = isEdit.value ? 'put' : 'post'
        const res = await request[method](url, formData.value)
        
        if (res.success) {
          ElMessage.success(isEdit.value ? '更新成功' : '添加成功')
          dialogVisible.value = false
          loadStationTree()
          if (isEdit.value) {
            selectedStation.value = { ...formData.value }
          }
        }
      } catch (error) {
        ElMessage.error(isEdit.value ? '更新失败' : '添加失败')
      }
    }
  })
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
  } catch (error) {
    if (error !== 'cancel') {
      ElMessage.error('删除失败')
    }
  }
}
</script>

<style scoped>
.station-management { padding: 20px; background-color: #0a1929; min-height: 100vh; }
.card-header { display: flex; justify-content: space-between; align-items: center; }
:deep(.el-card) { background-color: #0a1929; border-color: #1e3a5f; margin-bottom: 20px; }
:deep(.el-card__header) { background-color: #0a1929; border-bottom-color: #1e3a5f; color: #ffffff; }
:deep(.el-tree) { background-color: #0a1929; color: #ffffff; }
:deep(.el-tree-node__content:hover) { background-color: #1e3a5f; }
:deep(.el-tree-node.is-current > .el-tree-node__content) { background-color: #1976d2; }
:deep(.el-descriptions) { background-color: #0a1929; }
:deep(.el-descriptions__label), :deep(.el-descriptions__content) { color: #ffffff; background-color: #0a1929; border-color: #1e3a5f; }
:deep(.el-empty) { background-color: transparent; }
:deep(.el-empty__description) { color: #999; }
:deep(.el-button) { background-color: #1976d2; border-color: #1976d2; color: #ffffff; }
:deep(.el-button:hover) { background-color: #1565c0; border-color: #1565c0; }
:deep(.el-button--danger) { background-color: #d32f2f; border-color: #d32f2f; }
:deep(.el-button--danger:hover) { background-color: #c62828; border-color: #c62828; }
:deep(.el-dialog) { background-color: #0a1929; border: 1px solid #1e3a5f; }
:deep(.el-dialog__header) { background-color: #0a1929; border-bottom: 1px solid #1e3a5f; }
:deep(.el-dialog__title) { color: #ffffff; }
:deep(.el-dialog__body) { background-color: #0a1929; }
:deep(.el-form-item__label) { color: #ffffff; }
:deep(.el-input__wrapper) { background-color: #1e3a5f; box-shadow: 0 0 0 1px #1e3a5f inset; }
:deep(.el-input__inner) { background-color: #1e3a5f; border-color: #1e3a5f; color: #ffffff; }
:deep(.el-select .el-input__wrapper) { background-color: #1e3a5f; }
:deep(.el-textarea__inner) { background-color: #1e3a5f; border-color: #1e3a5f; color: #ffffff; }
:deep(.el-radio__label) { color: #ffffff; }
:deep(.el-input-number) { background-color: #1e3a5f; }
:deep(.el-input-number .el-input__wrapper) { background-color: #1e3a5f; }
:deep(.el-date-editor) { background-color: #1e3a5f; }
:deep(.el-date-editor .el-input__wrapper) { background-color: #1e3a5f; }
</style>