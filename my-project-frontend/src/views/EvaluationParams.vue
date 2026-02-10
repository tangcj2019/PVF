<template>
  <div class="evaluation-params">
    <el-card class="main-card">
      <template #header>
        <div class="card-header">
          <h2>评估计算参数设置</h2>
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
          label-width="220px"
          label-position="left"
        >
          <!-- 评估指标参数 -->
          <div class="params-section">
            <h3>评估指标参数</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="RMSE阈值 (kW)" prop="rmseThreshold">
                  <el-input-number
                    v-model="paramsModel.rmseThreshold"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="MAE阈值 (kW)" prop="maeThreshold">
                  <el-input-number
                    v-model="paramsModel.maeThreshold"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                  />
                </el-form-item>
              </el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="相对误差阈值 (%)" prop="relativeErrorThreshold">
                  <el-input-number
                    v-model="paramsModel.relativeErrorThreshold"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="R²最小值" prop="r2MinValue">
                  <el-input-number
                    v-model="paramsModel.r2MinValue"
                    :precision="3"
                    :step="0.001"
                    :min="0"
                    :max="1"
                  />
                </el-form-item>
              </el-col>
            </el-row>
          </div>

          <!-- 评估时间窗口 -->
          <div class="params-section">
            <h3>评估时间窗口</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="超短期评估窗口 (小时)" prop="ultraShortTermWindow">
                  <el-input-number
                    v-model="paramsModel.ultraShortTermWindow"
                    :precision="0"
                    :step="1"
                    :min="1"
                    :max="24"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="短期评估窗口 (天)" prop="shortTermWindow">
                  <el-input-number
                    v-model="paramsModel.shortTermWindow"
                    :precision="0"
                    :step="1"
                    :min="1"
                    :max="7"
                  />
                </el-form-item>
              </el-col>
            </el-row>
            <el-form-item label="评估数据最小样本量" prop="minSampleSize">
              <el-input-number
                v-model="paramsModel.minSampleSize"
                :precision="0"
                :step="1"
                :min="10"
              />
            </el-form-item>
          </div>

          <!-- 报警阈值 -->
          <div class="params-section">
            <h3>报警阈值</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="连续误差报警阈值 (%)" prop="continuousErrorThreshold">
                  <el-input-number
                    v-model="paramsModel.continuousErrorThreshold"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="连续误差次数" prop="continuousErrorCount">
                  <el-input-number
                    v-model="paramsModel.continuousErrorCount"
                    :precision="0"
                    :step="1"
                    :min="1"
                  />
                </el-form-item>
              </el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="12">
                <el-form-item label="突变报警阈值 (%)" prop="suddenChangeThreshold">
                  <el-input-number
                    v-model="paramsModel.suddenChangeThreshold"
                    :precision="2"
                    :step="0.01"
                    :min="0"
                    :max="100"
                  />
                </el-form-item>
              </el-col>
              <el-col :span="12">
                <el-form-item label="零值报警时长 (分钟)" prop="zeroValueDuration">
                  <el-input-number
                    v-model="paramsModel.zeroValueDuration"
                    :precision="0"
                    :step="1"
                    :min="0"
                  />
                </el-form-item>
              </el-col>
            </el-row>
          </div>

          <!-- 报表设置 -->
          <div class="params-section">
            <h3>报表设置</h3>
            <el-form-item label="报表生成频率" prop="reportFrequency">
              <el-select v-model="paramsModel.reportFrequency" style="width: 100%">
                <el-option label="每日" value="daily" />
                <el-option label="每周" value="weekly" />
                <el-option label="每月" value="monthly" />
              </el-select>
            </el-form-item>
            <el-form-item label="报表接收邮箱" prop="reportEmail">
              <el-input v-model="paramsModel.reportEmail" placeholder="请输入邮箱地址，多个邮箱用分号分隔" />
            </el-form-item>
            <el-form-item label="包含指标" prop="reportMetrics">
              <el-checkbox-group v-model="paramsModel.reportMetrics">
                <el-checkbox label="rmse">RMSE</el-checkbox>
                <el-checkbox label="mae">MAE</el-checkbox>
                <el-checkbox label="mape">MAPE</el-checkbox>
                <el-checkbox label="r2">R²</el-checkbox>
                <el-checkbox label="bias">偏差</el-checkbox>
                <el-checkbox label="correlation">相关系数</el-checkbox>
              </el-checkbox-group>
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
                <li>RMSE：均方根误差，衡量预测值与实际值之间的平均误差大小</li>
                <li>MAE：平均绝对误差，衡量预测值与实际值之间的平均绝对误差</li>
                <li>相对误差：预测值与实际值之间的相对误差百分比</li>
                <li>R²：决定系数，衡量模型解释数据变异性的能力</li>
                <li>连续误差报警：当连续多次预测误差超过阈值时触发报警</li>
                <li>突变报警：当预测值或实际值突然变化超过阈值时触发报警</li>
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
  // 评估指标参数
  rmseThreshold: 50.00,
  maeThreshold: 40.00,
  relativeErrorThreshold: 5.00,
  r2MinValue: 0.900,
  
  // 评估时间窗口
  ultraShortTermWindow: 4,
  shortTermWindow: 3,
  minSampleSize: 30,
  
  // 报警阈值
  continuousErrorThreshold: 10.00,
  continuousErrorCount: 3,
  suddenChangeThreshold: 20.00,
  zeroValueDuration: 30,
  
  // 报表设置
  reportFrequency: 'daily',
  reportEmail: 'admin@example.com',
  reportMetrics: ['rmse', 'mae', 'mape', 'r2']
})

// 参数验证规则
const paramsRules = {
  rmseThreshold: [
    { required: true, message: '请输入RMSE阈值', trigger: 'blur' },
    { type: 'number', message: 'RMSE阈值必须为数字', trigger: 'blur' }
  ],
  maeThreshold: [
    { required: true, message: '请输入MAE阈值', trigger: 'blur' },
    { type: 'number', message: 'MAE阈值必须为数字', trigger: 'blur' }
  ],
  relativeErrorThreshold: [
    { required: true, message: '请输入相对误差阈值', trigger: 'blur' },
    { type: 'number', message: '相对误差阈值必须为数字', trigger: 'blur' }
  ],
  r2MinValue: [
    { required: true, message: '请输入R²最小值', trigger: 'blur' },
    { type: 'number', message: 'R²最小值必须为数字', trigger: 'blur' }
  ],
  ultraShortTermWindow: [
    { required: true, message: '请输入超短期评估窗口', trigger: 'blur' },
    { type: 'number', message: '超短期评估窗口必须为整数', trigger: 'blur' }
  ],
  shortTermWindow: [
    { required: true, message: '请输入短期评估窗口', trigger: 'blur' },
    { type: 'number', message: '短期评估窗口必须为整数', trigger: 'blur' }
  ],
  minSampleSize: [
    { required: true, message: '请输入最小样本量', trigger: 'blur' },
    { type: 'number', message: '最小样本量必须为整数', trigger: 'blur' }
  ],
  continuousErrorThreshold: [
    { required: true, message: '请输入连续误差报警阈值', trigger: 'blur' },
    { type: 'number', message: '连续误差报警阈值必须为数字', trigger: 'blur' }
  ],
  continuousErrorCount: [
    { required: true, message: '请输入连续误差次数', trigger: 'blur' },
    { type: 'number', message: '连续误差次数必须为整数', trigger: 'blur' }
  ],
  suddenChangeThreshold: [
    { required: true, message: '请输入突变报警阈值', trigger: 'blur' },
    { type: 'number', message: '突变报警阈值必须为数字', trigger: 'blur' }
  ],
  zeroValueDuration: [
    { required: true, message: '请输入零值报警时长', trigger: 'blur' },
    { type: 'number', message: '零值报警时长必须为整数', trigger: 'blur' }
  ],
  reportFrequency: [
    { required: true, message: '请选择报表生成频率', trigger: 'change' }
  ],
  reportEmail: [
    { required: true, message: '请输入报表接收邮箱', trigger: 'blur' },
    { 
      pattern: /^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}(;[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})*$/,
      message: '请输入有效的邮箱地址，多个邮箱用分号分隔',
      trigger: 'blur'
    }
  ],
  reportMetrics: [
    { required: true, message: '请至少选择一个指标', trigger: 'change' },
    { 
      validator: (rule, value, callback) => {
        if (value.length === 0) {
          callback(new Error('请至少选择一个指标'))
        } else {
          callback()
        }
      },
      trigger: 'change'
    }
  ]
}

// 保存参数
const saveParams = async () => {
  if (!paramsForm.value) return
  
  try {
    await paramsForm.value.validate()
    
    loading.value = true
    // 这里应该是实际的API调用
    // await api.saveEvaluationParams(paramsModel)
    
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
.evaluation-params {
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