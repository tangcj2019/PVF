<template>
  <div class="power-params">
    <el-card class="main-card">
      <template #header>
        <div class="card-header">
          <h2>功率计算参数设置</h2>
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
          label-width="200px"
          label-position="left"
        >
          <!-- 光伏组件参数 -->
          <div class="params-section">
            <h3>光伏组件参数</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="组件额定功率 (W)" prop="ratedPower">
                  <el-input-number
                    v-model="paramsModel.ratedPower"
                    :precision="1"
                    :step="0.1"
                    :min="0"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="组件数量" prop="moduleCount">
                  <el-input-number
                    v-model="paramsModel.moduleCount"
                    :precision="0"
                    :step="1"
                    :min="1"
                  />
                </el-form-item>
              </el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="组件效率 (%)" prop="moduleEfficiency">
                  <el-input-number
                    v-model="paramsModel.moduleEfficiency"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="温度系数 (%/°C)" prop="temperatureCoefficient">
                  <el-input-number
                    v-model="paramsModel.temperatureCoefficient"
                    :precision="3"
                    :step="0.001"
                    :min="-1"
                    :max="0"
                  />
                </el-form-item>
              </el-col>
            </el-row>
          </div>

          <!-- 系统损耗参数 -->
          <div class="params-section">
            <h3>系统损耗参数</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="逆变器效率 (%)" prop="inverterEfficiency">
                  <el-input-number
                    v-model="paramsModel.inverterEfficiency"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="线损率 (%)" prop="wireLoss">
                  <el-input-number
                    v-model="paramsModel.wireLoss"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="灰尘损失 (%)" prop="soilingLoss">
                  <el-input-number
                    v-model="paramsModel.soilingLoss"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="衰减率 (%/年)" prop="degradationRate">
                  <el-input-number
                    v-model="paramsModel.degradationRate"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
            </el-row>
          </div>

          <!-- 预测模型参数 -->
          <div class="params-section">
            <h3>预测模型参数</h3>
            <el-form-item label="预测模型" prop="predictionModel">
              <el-select v-model="paramsModel.predictionModel" style="width: 100%">
                <el-option label="物理模型" value="physical" />
                <el-option label="统计模型" value="statistical" />
                <el-option label="混合模型" value="hybrid" />
              </el-select>
            </el-form-item>
            <el-form-item 
              v-if="paramsModel.predictionModel === 'statistical' || paramsModel.predictionModel === 'hybrid'"
              label="训练数据时长 (天)" 
              prop="trainingDays"
            >
              <el-input-number
                v-model="paramsModel.trainingDays"
                :precision="0"
                :step="1"
                :min="1"
                :max="365"
              />
            </el-form-item>
            <el-form-item label="更新频率 (分钟)" prop="updateInterval">
              <el-select v-model="paramsModel.updateInterval" style="width: 100%">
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
                <li>组件额定功率：单个光伏组件在标准测试条件下的最大输出功率</li>
                <li>温度系数：功率输出随温度变化的系数，通常为负值</li>
                <li>逆变器效率：逆变器将直流转换为交流的效率</li>
                <li>线损率：系统中的电缆损耗率</li>
                <li>灰尘损失：由于组件表面灰尘积累导致的效率损失</li>
                <li>衰减率：组件每年的性能衰减率</li>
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
  // 光伏组件参数
  ratedPower: 400.0,
  moduleCount: 1000,
  moduleEfficiency: 20.0,
  temperatureCoefficient: -0.380,
  
  // 系统损耗参数
  inverterEfficiency: 98.0,
  wireLoss: 2.0,
  soilingLoss: 3.0,
  degradationRate: 0.7,
  
  // 预测模型参数
  predictionModel: 'hybrid',
  trainingDays: 30,
  updateInterval: '15'
})

// 参数验证规则
const paramsRules = {
  ratedPower: [
    { required: true, message: '请输入组件额定功率', trigger: 'blur' },
    { type: 'number', message: '组件额定功率必须为数字', trigger: 'blur' }
  ],
  moduleCount: [
    { required: true, message: '请输入组件数量', trigger: 'blur' },
    { type: 'number', message: '组件数量必须为整数', trigger: 'blur' }
  ],
  moduleEfficiency: [
    { required: true, message: '请输入组件效率', trigger: 'blur' },
    { type: 'number', message: '组件效率必须为数字', trigger: 'blur' }
  ],
  temperatureCoefficient: [
    { required: true, message: '请输入温度系数', trigger: 'blur' },
    { type: 'number', message: '温度系数必须为数字', trigger: 'blur' }
  ],
  inverterEfficiency: [
    { required: true, message: '请输入逆变器效率', trigger: 'blur' },
    { type: 'number', message: '逆变器效率必须为数字', trigger: 'blur' }
  ],
  wireLoss: [
    { required: true, message: '请输入线损率', trigger: 'blur' },
    { type: 'number', message: '线损率必须为数字', trigger: 'blur' }
  ],
  soilingLoss: [
    { required: true, message: '请输入灰尘损失', trigger: 'blur' },
    { type: 'number', message: '灰尘损失必须为数字', trigger: 'blur' }
  ],
  degradationRate: [
    { required: true, message: '请输入衰减率', trigger: 'blur' },
    { type: 'number', message: '衰减率必须为数字', trigger: 'blur' }
  ],
  predictionModel: [
    { required: true, message: '请选择预测模型', trigger: 'change' }
  ],
  trainingDays: [
    { required: true, message: '请输入训练数据时长', trigger: 'blur' },
    { type: 'number', message: '训练数据时长必须为整数', trigger: 'blur' }
  ],
  updateInterval: [
    { required: true, message: '请选择更新频率', trigger: 'change' }
  ]
}

// 保存参数
const saveParams = async () => {
  if (!paramsForm.value) return
  
  try {
    await paramsForm.value.validate()
    
    loading.value = true
    // 这里应该是实际的API调用
    // await api.savePowerParams(paramsModel)
    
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
.power-params {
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