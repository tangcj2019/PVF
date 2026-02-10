<template>
  <div class="sim-attr-compare">
    <el-card class="config-card">
      <template #header><span>🔍 仿真平台归因与对比</span></template>
      <el-form label-width="120px">
        <el-row :gutter="20">
          <el-col :span="12">
            <el-form-item label="场景A">
              <el-select v-model="compareForm.sceneA" style="width: 100%">
                <el-option label="场景1" value="1" />
                <el-option label="场景2" value="2" />
              </el-select>
            </el-form-item>
          </el-col>
          <el-col :span="12">
            <el-form-item label="场景B">
              <el-select v-model="compareForm.sceneB" style="width: 100%">
                <el-option label="场景1" value="1" />
                <el-option label="场景2" value="2" />
              </el-select>
            </el-form-item>
          </el-col>
        </el-row>
        <el-form-item label="对比指标">
          <el-checkbox-group v-model="compareForm.metrics">
            <el-checkbox label="accuracy">准确率</el-checkbox>
            <el-checkbox label="rmse">RMSE</el-checkbox>
            <el-checkbox label="mae">MAE</el-checkbox>
            <el-checkbox label="qualified">合格率</el-checkbox>
          </el-checkbox-group>
        </el-form-item>
        <el-button type="primary" @click="handleCompare" style="width: 100%">开始对比</el-button>
      </el-form>
    </el-card>

    <el-card class="result-card">
      <template #header><span>对比结果</span></template>
      <el-table :data="compareResult" border stripe>
        <el-table-column prop="metric" label="指标" width="150" />
        <el-table-column prop="sceneA" label="场景A" width="150" />
        <el-table-column prop="sceneB" label="场景B" width="150" />
        <el-table-column prop="diff" label="差异" width="150" />
        <el-table-column prop="conclusion" label="结论" />
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { ElMessage } from 'element-plus'

const compareForm = ref({ sceneA: '1', sceneB: '2', metrics: ['accuracy', 'rmse'] })
const compareResult = ref([])

const handleCompare = () => {
  compareResult.value = [
    { metric: '准确率', sceneA: '95.2%', sceneB: '93.8%', diff: '+1.4%', conclusion: '场景A更优' },
    { metric: 'RMSE', sceneA: '2.35', sceneB: '2.68', diff: '-0.33', conclusion: '场景A更优' }
  ]
  ElMessage.success('对比完成')
}
</script>

<style scoped>
.sim-attr-compare { padding: 20px; background-color: #0a0a0a; min-height: 100%; }
.config-card, .result-card { margin-bottom: 20px; }
:deep(.el-card) { background-color: #1a1a1a; border-color: #2a2a2a; }
:deep(.el-card__header) { background-color: #1a1a1a; border-bottom-color: #2a2a2a; color: #ffffff; }
:deep(.el-form-item__label) { color: #bfcbd9; }
:deep(.el-input__inner) { background-color: #2a2a2a; border-color: #3a3a3a; color: #ffffff; }
:deep(.el-select .el-input__inner) { background-color: #0a0a0a; }
:deep(.el-checkbox__label) { color: #bfcbd9; }
:deep(.el-button--primary) { background-color: #1a1a1a; border-color: #2a2a2a; }
:deep(.el-table) { background-color: #1a1a1a; color: #bfcbd9; }
:deep(.el-table th) { background-color: #2a2a2a; color: #ffffff; }
:deep(.el-table tr) { background-color: #1a1a1a; }
</style>
