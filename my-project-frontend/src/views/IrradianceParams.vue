<template>
  <div class="irradiance-params">
    <el-card class="main-card">
      <template #header>
        <div class="card-header">
          <h2>辐照度计算参数设置</h2>
          <div class="header-actions">
            <el-button type="primary" @click="saveParams">
              <el-icon><Check /></el-icon>
              保存设置
            </el-button>
            <el-button @click="resetParams">
              <el-icon><RefreshLeft /></el-icon>
              重置
            </el-button>
          </div>
        </div>
      </template>

      <div v-loading="loading" class="params-content">
        <el-form
          ref="paramsForm"
          :model="paramsModel"
          :rules="paramsRules"
          label-width="180px"
          label-position="left"
        >
          <!-- 地理位置参数 -->
          <div class="params-section">
            <h3>地理位置参数</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="纬度 (°)" prop="latitude">
                  <el-input-number
                    v-model="paramsModel.latitude"
                    :precision="6"
                    :step="0.000001"
                    :min="-90"
                    :max="90"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="经度 (°)" prop="longitude">
                  <el-input-number
                    v-model="paramsModel.longitude"
                    :precision="6"
                    :step="0.000001"
                    :min="-180"
                    :max="180"
                  />
                </el-form-item>
              </el-col>
            </el-row>
            <el-form-item label="海拔高度 (m)" prop="altitude">
              <el-input-number
                v-model="paramsModel.altitude"
                :precision="2"
                :step="0.1"
                :min="0"
                :max="9000"
              />
            </el-form-item>
          </div>

          <!-- 光伏组件参数 -->
          <div class="params-section">
            <h3>光伏组件参数</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="倾斜角 (°)" prop="tiltAngle">
                  <el-input-number
                    v-model="paramsModel.tiltAngle"
                    :precision="2"
                    :step="0.1"
                    :min="0"
                    :max="90"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="方位角 (°)" prop="azimuthAngle">
                  <el-input-number
                    v-model="paramsModel.azimuthAngle"
                    :precision="2"
                    :step="0.1"
                    :min="-180"
                    :max="180"
                  />
                </el-form-item>
              </el-col>
            </el-row>
            <el-form-item label="地面反照率" prop="albedo">
              <el-input-number
                v-model="paramsModel.albedo"
                :precision="3"
                :step="0.001"
                :min="0"
                :max="1"
              />
            </el-form-item>
          </div>

          <!-- 大气参数 -->
          <div class="params-section">
            <h3>大气参数</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="大气透明度" prop="atmosphericTransmittance">
                  <el-input-number
                    v-model="paramsModel.atmosphericTransmittance"
                    :precision="3"
                    :step="0.001"
                    :min="0"
                    :max="1"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="大气散射系数" prop="scatteringCoefficient">
                  <el-input-number
                    v-model="paramsModel.scatteringCoefficient"
                    :precision="3"
                    :step="0.001"
                    :min="0"
                    :max="1"
                  />
                </el-form-item>
              </el-col>
            </el-row>
          </div>

          <!-- 计算模型参数 -->
          <div class="params-section">
            <h3>计算模型参数</h3>
            <el-form-item label="计算模型" prop="calculationModel">
              <el-select v-model="paramsModel.calculationModel" style="width: 100%">
                <el-option label="ASHRAE Clear Sky Model" value="ashrae" />
                <el-option label="Bird Clear Sky Model" value="bird" />
                <el-option label="Ineichen-Perez Model" value="ineichen" />
              </el-select>
            </el-form-item>
            <el-form-item label="时间间隔 (分钟)" prop="timeInterval">
              <el-select v-model="paramsModel.timeInterval" style="width: 100%">
                <el-option label="5分钟" value="5" />
                <el-option label="10分钟" value="10" />
                <el-option label="15分钟" value="15" />
                <el-option label="30分钟" value="30" />
                <el-option label="60分钟" value="60" />
              </el-select>
            </el-form-item>
          </div>
        </el-form>

        <!-- 参数说明 -->
        <div class="params-description">
          <el-alert
            title="参数说明"
            type="info"
            :closable="false"
            show-icon
          >
            <template #default>
              <ul>
                <li>纬度和经度：使用十进制度表示，北纬和东经为正，南纬和西经为负</li>
                <li>倾斜角：光伏组件与水平面的夹角，0°表示水平，90°表示垂直</li>
                <li>方位角：光伏组件的朝向，正南为0°，向东为负，向西为正</li>
                <li>地面反照率：地面对太阳辐射的反射比例，范围0-1</li>
                <li>大气透明度：大气对太阳辐射的透过率，范围0-1</li>
                <li>大气散射系数：大气对太阳辐射的散射程度，范围0-1</li>
              </ul>
            </template>
          </el-alert>
        </div>
      </div>
    </el-card>
  </div>
</template>

<script setup>
import { ref, reactive } from 'vue'
import { Check, RefreshLeft } from '@element-plus/icons-vue'
import { ElMessage, ElMessageBox } from 'element-plus'

// 加载状态
const loading = ref(false)

// 表单引用
const paramsForm = ref(null)

// 参数模型
const paramsModel = reactive({
  // 地理位置参数
  latitude: 39.904202,
  longitude: 116.407394,
  altitude: 43.5,
  
  // 光伏组件参数
  tiltAngle: 30.0,
  azimuthAngle: 0.0,
  albedo: 0.2,
  
  // 大气参数
  atmosphericTransmittance: 0.7,
  scatteringCoefficient: 0.2,
  
  // 计算模型参数
  calculationModel: 'bird',
  timeInterval: '15'
})

// 参数验证规则
const paramsRules = {
  latitude: [
    { required: true, message: '请输入纬度', trigger: 'blur' },
    { type: 'number', message: '纬度必须为数字', trigger: 'blur' }
  ],
  longitude: [
    { required: true, message: '请输入经度', trigger: 'blur' },
    { type: 'number', message: '经度必须为数字', trigger: 'blur' }
  ],
  altitude: [
    { required: true, message: '请输入海拔高度', trigger: 'blur' },
    { type: 'number', message: '海拔高度必须为数字', trigger: 'blur' }
  ],
  tiltAngle: [
    { required: true, message: '请输入倾斜角', trigger: 'blur' },
    { type: 'number', message: '倾斜角必须为数字', trigger: 'blur' }
  ],
  azimuthAngle: [
    { required: true, message: '请输入方位角', trigger: 'blur' },
    { type: 'number', message: '方位角必须为数字', trigger: 'blur' }
  ],
  albedo: [
    { required: true, message: '请输入地面反照率', trigger: 'blur' },
    { type: 'number', message: '地面反照率必须为数字', trigger: 'blur' }
  ],
  atmosphericTransmittance: [
    { required: true, message: '请输入大气透明度', trigger: 'blur' },
    { type: 'number', message: '大气透明度必须为数字', trigger: 'blur' }
  ],
  scatteringCoefficient: [
    { required: true, message: '请输入大气散射系数', trigger: 'blur' },
    { type: 'number', message: '大气散射系数必须为数字', trigger: 'blur' }
  ],
  calculationModel: [
    { required: true, message: '请选择计算模型', trigger: 'change' }
  ],
  timeInterval: [
    { required: true, message: '请选择时间间隔', trigger: 'change' }
  ]
}

// 保存参数
const saveParams = async () => {
  if (!paramsForm.value) return
  
  try {
    await paramsForm.value.validate()
    
    loading.value = true
    // 这里应该是实际的API调用
    // await api.saveIrradianceParams(paramsModel)
    
    // 模拟API调用
    await new Promise(resolve => setTimeout(resolve, 1000))
    
    ElMessage.success('参数保存成功')
  } catch (error) {
    console.error('参数保存失败:', error)
    ElMessage.error('参数验证失败，请检查输入')
  } finally {
    loading.value = false
  }
}

// 重置参数
const resetParams = () => {
  ElMessageBox.confirm(
    '确定要重置所有参数到默认值吗？',
    '重置确认',
    {
      confirmButtonText: '确定',
      cancelButtonText: '取消',
      type: 'warning'
    }
  )
    .then(() => {
      if (paramsForm.value) {
        paramsForm.value.resetFields()
        ElMessage.success('参数已重置')
      }
    })
    .catch(() => {
      // 用户取消重置
    })
}
</script>

<style scoped>
.irradiance-params {
  padding: 20px;
}

.main-card {
  margin-bottom: 20px;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.header-actions {
  display: flex;
  gap: 10px;
}

.params-content {
  min-height: 500px;
}

.params-section {
  margin-bottom: 30px;
  padding: 20px;
  background-color: #f8f9fa;
  border-radius: 4px;
}

.params-section h3 {
  margin: 0 0 20px 0;
  padding-bottom: 10px;
  border-bottom: 1px solid #dcdfe6;
  color: #303133;
}

.params-description {
  margin-top: 30px;
}

.params-description ul {
  margin: 10px 0 0 20px;
  padding: 0;
}

.params-description li {
  margin-bottom: 5px;
  color: #606266;
}

:deep(.el-form-item__label) {
  font-weight: 500;
}

:deep(.el-input-number) {
  width: 100%;
}
</style>