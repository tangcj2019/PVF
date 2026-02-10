<template>
  <div class="simulation-execution">
    <el-card class="header-card">
      <h2>仿真平台系统对比执行流程</h2>
      <p>本页面实现2个系统输入表数据、处理原始数据、计算数据、评估数据的完整流程</p>
    </el-card>

    <!-- 步骤1: 创建数据表 -->
    <el-card class="step-card">
      <template #header>
        <div class="step-header">
          <span class="step-number">步骤1</span>
          <span class="step-title">创建30张数据表</span>
          <el-tag :type="step1Status.type">{{ step1Status.text }}</el-tag>
        </div>
      </template>
      <div class="step-content">
        <p>检查用于系统对比的30张数据表状态</p>
        
        <div class="action-buttons">
          <el-button type="primary" @click="handleCheckTables" :loading="step1Loading">
            <el-icon><Refresh /></el-icon> 检查表状态
          </el-button>
          <el-button @click="handleClearSelected" :disabled="selectedTables.length === 0">
            <el-icon><Delete /></el-icon> 清空选中表
          </el-button>
        </div>

        <!-- 表状态概览 -->
        <div v-if="tableStatusList.length > 0" class="overview-section">
          <el-row :gutter="20">
            <el-col :span="6">
              <el-card class="overview-card">
                <div class="stat-item">
                  <div class="stat-label">总表数</div>
                  <div class="stat-value">{{ tableStatusList.length }}</div>
                </div>
              </el-card>
            </el-col>
            <el-col :span="6">
              <el-card class="overview-card">
                <div class="stat-item">
                  <div class="stat-label">有数据表</div>
                  <div class="stat-value success">{{ tablesWithData }}</div>
                </div>
              </el-card>
            </el-col>
            <el-col :span="6">
              <el-card class="overview-card">
                <div class="stat-item">
                  <div class="stat-label">空表</div>
                  <div class="stat-value warning">{{ emptyTables }}</div>
                </div>
              </el-card>
            </el-col>
            <el-col :span="6">
              <el-card class="overview-card">
                <div class="stat-item">
                  <div class="stat-label">总记录数</div>
                  <div class="stat-value">{{ totalRecords }}</div>
                </div>
              </el-card>
            </el-col>
          </el-row>
        </div>

        <!-- 筛选器 -->
        <div v-if="tableStatusList.length > 0" class="filter-section">
          <el-radio-group v-model="filterCategory" size="small">
            <el-radio-button label="all">全部</el-radio-button>
            <el-radio-button label="input_12">input_12 (12张)</el-radio-button>
            <el-radio-button label="output_forecast_8">output_forecast_8 (8张)</el-radio-button>
            <el-radio-button label="output_evaluate_10">output_evaluate_10 (10张)</el-radio-button>
          </el-radio-group>
        </div>

        <!-- 表状态详情 -->
        <div v-if="tableStatusList.length > 0" class="table-status-section">
          <el-table 
            :data="filteredTableList" 
            border 
            stripe
            @selection-change="handleSelectionChange"
            max-height="600">
            <el-table-column type="selection" width="55" />
            <el-table-column prop="tableName" label="表名" width="350" fixed />
            <el-table-column prop="category" label="目录" width="150">
              <template #default="{ row }">
                <el-tag size="small">{{ row.category }}</el-tag>
              </template>
            </el-table-column>
            <el-table-column prop="dataType" label="数据类型" width="120" />
            <el-table-column prop="season" label="季节" width="80" />
            <el-table-column prop="expectedDateRange" label="应有日期范围" width="200" />
            <el-table-column prop="expectedDays" label="应有天数" width="100" align="right" />
            <el-table-column prop="expectedRecords" label="应有记录数" width="120" align="right" />
            <el-table-column prop="actualRecords" label="已有记录数" width="120" align="right">
              <template #default="{ row }">
                <span :class="{ 'text-success': row.actualRecords > 0, 'text-muted': row.actualRecords === 0 }">
                  {{ row.actualRecords }}
                </span>
              </template>
            </el-table-column>
            <el-table-column prop="missingRecords" label="缺失记录数" width="120" align="right">
              <template #default="{ row }">
                <span :class="{ 'text-warning': row.missingRecords > 0 }">
                  {{ row.missingRecords }}
                </span>
              </template>
            </el-table-column>
            <el-table-column prop="completeness" label="完整率" width="100" align="right">
              <template #default="{ row }">
                <el-tag 
                  :type="getCompletenessType(row.completeness)" 
                  size="small">
                  {{ row.completeness }}
                </el-tag>
              </template>
            </el-table-column>
            <el-table-column prop="actualDateRange" label="实际日期范围" width="350" />
            <el-table-column label="操作" width="120" fixed="right">
              <template #default="{ row }">
                <el-button 
                  link 
                  type="danger" 
                  size="small" 
                  @click="handleClearTable(row.tableName)"
                  :disabled="!row.hasData">
                  清空
                </el-button>
              </template>
            </el-table-column>
          </el-table>
        </div>
      </div>
    </el-card>

    <!-- 步骤2: 导入原始数据 -->
    <el-card class="step-card">
      <template #header>
        <div class="step-header">
          <span class="step-number">步骤2</span>
          <span class="step-title">导入原始数据</span>
          <el-tag :type="step2Status.type">{{ step2Status.text }}</el-tag>
        </div>
      </template>
      <div class="step-content">
        <p>从原始表导入数据到12张季节表（实测功率、实测气象、预测气象）</p>
        
        <el-form :model="importForm" label-width="120px">
          <el-form-item label="数据年份">
            <el-input-number v-model="importForm.year" :min="2014" :max="2025" />
          </el-form-item>
        </el-form>
        
        <el-button type="primary" @click="handleImportData" :loading="step2Loading">
          导入数据
        </el-button>
      </div>
    </el-card>

    <!-- 步骤3: 数据处理与修正 -->
    <el-card class="step-card">
      <template #header>
        <div class="step-header">
          <span class="step-number">步骤3</span>
          <span class="step-title">数据处理与修正</span>
          <el-tag :type="step3Status.type">{{ step3Status.text }}</el-tag>
        </div>
      </template>
      <div class="step-content">
        <p>执行数据处理流程，确保数据完整性和质量（可选择执行的子项）</p>
        
        <el-form :model="processForm" label-width="120px" style="margin-bottom: 20px;">
          <el-form-item label="数据年份">
            <el-input-number v-model="processForm.year" :min="2014" :max="2025" />
          </el-form-item>
          
          <el-form-item label="选择执行子项">
            <div class="step-selection">
              <div v-for="step in stepDefinitions" :key="step.number" class="step-item">
                <div class="step-checkbox-row">
                  <el-checkbox :label="step.number" v-model="processForm.selectedSteps">
                    {{ step.name }}
                  </el-checkbox>
                  <el-button 
                    link 
                    type="primary" 
                    size="small"
                    @click="toggleStepInfo(step.number)">
                    <el-icon><InfoFilled /></el-icon>
                  </el-button>
                </div>
                <el-collapse-transition>
                  <div v-show="expandedSteps.includes(step.number)" class="step-info">
                    <el-descriptions :column="1" border size="small">
                      <el-descriptions-item label="功能">{{ step.function }}</el-descriptions-item>
                      <el-descriptions-item label="实现">{{ step.implementation }}</el-descriptions-item>
                      <el-descriptions-item label="返回">{{ step.returns }}</el-descriptions-item>
                    </el-descriptions>
                  </div>
                </el-collapse-transition>
              </div>
            </div>
          </el-form-item>
        </el-form>
        
        <div class="action-buttons">
          <el-button type="primary" @click="handleProcessData" :loading="step3Loading">
            <el-icon><Tools /></el-icon> 开始数据处理
          </el-button>
          <el-button @click="selectAllSteps">全选</el-button>
          <el-button @click="clearAllSteps">清空</el-button>
        </div>
        
        <!-- 实时执行进度 -->
        <div v-if="processResults.length > 0" class="process-results">
          <h4 style="margin-top: 20px;">执行进度：</h4>
          
          <!-- 每个子项的执行结果 -->
          <div v-for="result in processResults" :key="result.step" class="step-result-item">
            <el-card class="result-card">
              <template #header>
                <div class="result-header">
                  <div class="result-title">
                    <el-icon v-if="result.status === 'success'" color="#67c23a" :size="20">
                      <CircleCheck />
                    </el-icon>
                    <el-icon v-else-if="result.status === 'error'" color="#f56c6c" :size="20">
                      <CircleClose />
                    </el-icon>
                    <el-icon v-else-if="result.status === 'processing'" color="#409EFF" :size="20">
                      <Loading />
                    </el-icon>
                    <span style="margin-left: 10px;">{{ result.name }}</span>
                  </div>
                  <el-tag :type="getResultTagType(result.status)" size="small">
                    {{ getResultStatusText(result.status) }}
                  </el-tag>
                </div>
              </template>
              
              <div class="result-content">
                <p class="result-message">{{ result.message }}</p>
                
                <!-- 子项1: 初始数据填充 -->
                <div v-if="result.step === '1' && result.totalFilled !== undefined">
                  <el-descriptions :column="2" border size="small">
                    <el-descriptions-item label="填充记录数">{{ result.totalFilled }}</el-descriptions-item>
                  </el-descriptions>
                </div>
                
                <!-- 子项2: 数据完整性分析 -->
                <div v-if="result.step === '2' && result.analysis">
                  <el-descriptions :column="2" border size="small" style="margin-bottom: 15px;">
                    <el-descriptions-item label="总体完整率">
                      <el-tag :type="getCompletenessType(result.overallCompleteness)" size="small">
                        {{ result.overallCompleteness }}
                      </el-tag>
                    </el-descriptions-item>
                  </el-descriptions>
                  
                  <el-table 
                    :data="result.analysis" 
                    border 
                    stripe 
                    size="small"
                    max-height="300">
                    <el-table-column prop="tableName" label="表名" width="350" show-overflow-tooltip />
                    <el-table-column prop="season" label="季节" width="80" />
                    <el-table-column prop="expectedRecords" label="应有记录" width="100" align="right" />
                    <el-table-column prop="actualRecords" label="已有记录" width="100" align="right" />
                    <el-table-column prop="missingRecords" label="缺失记录" width="100" align="right" />
                    <el-table-column prop="completeness" label="完整率" width="100" align="right">
                      <template #default="{ row }">
                        <el-tag :type="getCompletenessType(row.completeness)" size="small">
                          {{ row.completeness }}
                        </el-tag>
                      </template>
                    </el-table-column>
                  </el-table>
                </div>
                
                <!-- 子项3: 数据质量检查 -->
                <div v-if="result.step === '3' && result.checks">
                  <el-table 
                    :data="result.checks" 
                    border 
                    stripe 
                    size="small"
                    max-height="300">
                    <el-table-column prop="tableName" label="表名" width="350" show-overflow-tooltip />
                    <el-table-column prop="season" label="季节" width="80" />
                    <el-table-column prop="recordCount" label="记录数" width="120" align="right" />
                    <el-table-column prop="status" label="状态" width="100">
                      <template #default="{ row }">
                        <el-tag :type="row.status === '有数据' ? 'success' : 'info'" size="small">
                          {{ row.status }}
                        </el-tag>
                      </template>
                    </el-table-column>
                  </el-table>
                </div>
                
                <!-- 子项4: 数据缺口识别 -->
                <div v-if="result.step === '4' && result.gaps">
                  <el-descriptions :column="2" border size="small" style="margin-bottom: 15px;">
                    <el-descriptions-item label="发现缺口表数">{{ result.totalGaps }}</el-descriptions-item>
                  </el-descriptions>
                  
                  <el-table 
                    v-if="result.gaps.length > 0" 
                    :data="result.gaps" 
                    border 
                    stripe 
                    size="small"
                    max-height="300">
                    <el-table-column prop="tableName" label="表名" width="350" show-overflow-tooltip />
                    <el-table-column prop="season" label="季节" width="80" />
                    <el-table-column prop="missingRecords" label="缺失记录" width="120" align="right" />
                    <el-table-column prop="completeness" label="完整率" width="100" align="right">
                      <template #default="{ row }">
                        <el-tag :type="getCompletenessType(row.completeness)" size="small">
                          {{ row.completeness }}
                        </el-tag>
                      </template>
                    </el-table-column>
                  </el-table>
                  <p v-else style="color: #67c23a; margin-top: 10px;">✓ 所有表数据完整，无缺口</p>
                </div>
                
                <!-- 子项5: 迭代数据填充 -->
                <div v-if="result.step === '5' && result.filledRecords !== undefined">
                  <el-descriptions :column="2" border size="small">
                    <el-descriptions-item label="补充记录数">{{ result.filledRecords }}</el-descriptions-item>
                  </el-descriptions>
                </div>
                
                <!-- 子项6: 数据去重 -->
                <div v-if="result.step === '6' && result.beforeCount !== undefined">
                  <el-descriptions :column="3" border size="small">
                    <el-descriptions-item label="去重前记录数">{{ result.beforeCount }}</el-descriptions-item>
                    <el-descriptions-item label="去重后记录数">{{ result.afterCount }}</el-descriptions-item>
                    <el-descriptions-item label="删除重复数">{{ result.duplicatesRemoved }}</el-descriptions-item>
                  </el-descriptions>
                </div>
                
                <!-- 子项7: 最终验证 -->
                <div v-if="result.step === '7' && result.verdict">
                  <el-alert 
                    :title="result.verdict" 
                    :type="parseFloat(result.overallCompleteness) >= 95 ? 'success' : 'warning'"
                    :closable="false"
                    show-icon
                    style="margin-bottom: 15px;"
                  />
                  
                  <el-descriptions :column="2" border size="small">
                    <el-descriptions-item label="总体完整率">
                      <el-tag :type="getCompletenessType(result.overallCompleteness)" size="small">
                        {{ result.overallCompleteness }}
                      </el-tag>
                    </el-descriptions-item>
                    <el-descriptions-item label="达标表数">
                      {{ result.tablesComplete }} / {{ result.totalTables }}
                    </el-descriptions-item>
                    <el-descriptions-item label="总期望记录">{{ result.totalExpected }}</el-descriptions-item>
                    <el-descriptions-item label="总实际记录">{{ result.totalActual }}</el-descriptions-item>
                  </el-descriptions>
                </div>
              </div>
            </el-card>
          </div>
        </div>
      </div>
    </el-card>

    <!-- 步骤4: 系统计算 -->
    <el-card class="step-card">
      <template #header>
        <div class="step-header">
          <span class="step-number">步骤4</span>
          <span class="step-title">系统A和系统B计算预测功率</span>
          <el-tag :type="step4Status.type">{{ step4Status.text }}</el-tag>
        </div>
      </template>
      <div class="step-content">
        <p>查询系统A和系统B的预测功率表数据状态</p>
        
        <el-row :gutter="20">
          <el-col :span="12">
            <el-card class="system-card">
              <template #header>
                <div class="system-header">
                  <span>系统A预测功率</span>
                  <el-tag v-if="systemAData.length > 0" type="success" size="small">
                    {{ systemADataCount }} 条记录
                  </el-tag>
                </div>
              </template>
              <el-button type="primary" @click="handleCalculateSystemA" :loading="systemALoading">
                查询系统A数据状态
              </el-button>
              
              <div v-if="systemAData.length > 0" class="system-table">
                <el-table :data="systemAData" border stripe size="small" max-height="400">
                  <el-table-column prop="season" label="季节" width="80" />
                  <el-table-column prop="expectedRecords" label="应有记录" width="100" align="right" />
                  <el-table-column prop="actualRecords" label="已有记录" width="100" align="right">
                    <template #default="{ row }">
                      <span :class="{ 'text-success': row.actualRecords > 0 }">
                        {{ row.actualRecords }}
                      </span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="missingRecords" label="缺失记录" width="100" align="right">
                    <template #default="{ row }">
                      <span :class="{ 'text-warning': row.missingRecords > 0 }">
                        {{ row.missingRecords }}
                      </span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="completeness" label="完整率" width="100" align="right">
                    <template #default="{ row }">
                      <el-tag :type="getCompletenessType(row.completeness)" size="small">
                        {{ row.completeness }}
                      </el-tag>
                    </template>
                  </el-table-column>
                </el-table>
              </div>
            </el-card>
          </el-col>
          
          <el-col :span="12">
            <el-card class="system-card">
              <template #header>
                <div class="system-header">
                  <span>系统B预测功率</span>
                  <el-tag v-if="systemBData.length > 0" type="success" size="small">
                    {{ systemBDataCount }} 条记录
                  </el-tag>
                </div>
              </template>
              <el-button type="primary" @click="handleCalculateSystemB" :loading="systemBLoading">
                查询系统B数据状态
              </el-button>
              
              <div v-if="systemBData.length > 0" class="system-table">
                <el-table :data="systemBData" border stripe size="small" max-height="400">
                  <el-table-column prop="season" label="季节" width="80" />
                  <el-table-column prop="expectedRecords" label="应有记录" width="100" align="right" />
                  <el-table-column prop="actualRecords" label="已有记录" width="100" align="right">
                    <template #default="{ row }">
                      <span :class="{ 'text-success': row.actualRecords > 0 }">
                        {{ row.actualRecords }}
                      </span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="missingRecords" label="缺失记录" width="100" align="right">
                    <template #default="{ row }">
                      <span :class="{ 'text-warning': row.missingRecords > 0 }">
                        {{ row.missingRecords }}
                      </span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="completeness" label="完整率" width="100" align="right">
                    <template #default="{ row }">
                      <el-tag :type="getCompletenessType(row.completeness)" size="small">
                        {{ row.completeness }}
                      </el-tag>
                    </template>
                  </el-table-column>
                </el-table>
              </div>
            </el-card>
          </el-col>
        </el-row>
      </div>
    </el-card>

    <!-- 步骤5: 评估计算 -->
    <el-card class="step-card">
      <template #header>
        <div class="step-header">
          <span class="step-number">步骤5</span>
          <span class="step-title">评估预测功率</span>
          <el-tag :type="step5Status.type">{{ step5Status.text }}</el-tag>
        </div>
      </template>
      <div class="step-content">
        <p>查询系统A和系统B的评估表数据状态</p>
        
        <el-button type="primary" @click="handleEvaluate" :loading="step5Loading">
          查询评估数据状态
        </el-button>
        
        <div v-if="evaluationData.length > 0" class="evaluation-section">
          <el-row :gutter="20">
            <el-col :span="12">
              <el-card class="eval-card">
                <template #header>系统A评估表</template>
                <el-table :data="systemAEvalData" border stripe size="small" max-height="400">
                  <el-table-column prop="season" label="季节" width="100" />
                  <el-table-column prop="expectedRecords" label="应有记录" width="100" align="right" />
                  <el-table-column prop="actualRecords" label="已有记录" width="100" align="right">
                    <template #default="{ row }">
                      <span :class="{ 'text-success': row.actualRecords > 0 }">
                        {{ row.actualRecords }}
                      </span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="completeness" label="完整率" width="100" align="right">
                    <template #default="{ row }">
                      <el-tag :type="getCompletenessType(row.completeness)" size="small">
                        {{ row.completeness }}
                      </el-tag>
                    </template>
                  </el-table-column>
                </el-table>
              </el-card>
            </el-col>
            
            <el-col :span="12">
              <el-card class="eval-card">
                <template #header>系统B评估表</template>
                <el-table :data="systemBEvalData" border stripe size="small" max-height="400">
                  <el-table-column prop="season" label="季节" width="100" />
                  <el-table-column prop="expectedRecords" label="应有记录" width="100" align="right" />
                  <el-table-column prop="actualRecords" label="已有记录" width="100" align="right">
                    <template #default="{ row }">
                      <span :class="{ 'text-success': row.actualRecords > 0 }">
                        {{ row.actualRecords }}
                      </span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="completeness" label="完整率" width="100" align="right">
                    <template #default="{ row }">
                      <el-tag :type="getCompletenessType(row.completeness)" size="small">
                        {{ row.completeness }}
                      </el-tag>
                    </template>
                  </el-table-column>
                </el-table>
              </el-card>
            </el-col>
          </el-row>
        </div>
      </div>
    </el-card>
  </div>
</template>

<script setup>
import { ref, computed } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { Refresh, Delete, Tools, CircleCheck, CircleClose, Loading, InfoFilled } from '@element-plus/icons-vue'
import request from '@/utils/request'

// 步骤状态
const step1Status = ref({ type: 'info', text: '未开始' })
const step2Status = ref({ type: 'info', text: '未开始' })
const step3Status = ref({ type: 'info', text: '未开始' })
const step4Status = ref({ type: 'info', text: '未开始' })
const step5Status = ref({ type: 'info', text: '未开始' })

// 加载状态
const step1Loading = ref(false)
const step2Loading = ref(false)
const step3Loading = ref(false)
const systemALoading = ref(false)
const systemBLoading = ref(false)
const step5Loading = ref(false)

// 步骤1: 表状态数据
const tableStatusList = ref([])
const selectedTables = ref([])
const filterCategory = ref('all')

// 步骤4: 系统数据
const systemAData = ref([])
const systemBData = ref([])

// 步骤5: 评估数据
const evaluationData = ref([])

// 计算属性
const systemADataCount = computed(() => {
  return systemAData.value.reduce((sum, t) => sum + (t.actualRecords || 0), 0)
})

const systemBDataCount = computed(() => {
  return systemBData.value.reduce((sum, t) => sum + (t.actualRecords || 0), 0)
})

const systemAEvalData = computed(() => {
  return evaluationData.value.filter(t => t.dataType.includes('系统A'))
})

const systemBEvalData = computed(() => {
  return evaluationData.value.filter(t => t.dataType.includes('系统B'))
})

const tablesWithData = computed(() => {
  return tableStatusList.value.filter(t => t.hasData).length
})

const emptyTables = computed(() => {
  return tableStatusList.value.filter(t => !t.hasData).length
})

const totalRecords = computed(() => {
  return tableStatusList.value.reduce((sum, t) => sum + (t.actualRecords || 0), 0)
})

const filteredTableList = computed(() => {
  if (filterCategory.value === 'all') {
    return tableStatusList.value
  }
  return tableStatusList.value.filter(t => t.category === filterCategory.value)
})

// 获取完整率类型
const getCompletenessType = (completeness) => {
  const value = parseFloat(completeness)
  if (value >= 95) return 'success'
  if (value >= 80) return 'warning'
  return 'danger'
}

// 步骤1: 检查表状态
const handleCheckTables = async () => {
  step1Loading.value = true
  step1Status.value = { type: 'warning', text: '检查中...' }
  
  try {
    const response = await request.get('/api/simulation-execution/check-tables')
    
    if (response.success) {
      tableStatusList.value = response.data
      step1Status.value = { type: 'success', text: '已完成' }
      ElMessage.success(`检查完成：${tablesWithData.value}/${tableStatusList.value.length} 张表有数据`)
    } else {
      step1Status.value = { type: 'danger', text: '失败' }
      ElMessage.error(response.message || '检查失败')
    }
  } catch (error) {
    step1Status.value = { type: 'danger', text: '失败' }
    ElMessage.error('检查失败: ' + (error.message || '网络错误'))
  } finally {
    step1Loading.value = false
  }
}

// 表格选择变化
const handleSelectionChange = (selection) => {
  selectedTables.value = selection
}

// 清空单个表
const handleClearTable = async (tableName) => {
  try {
    await ElMessageBox.confirm(
      `确定要清空表 ${tableName} 的所有数据吗？此操作不可恢复！`,
      '警告',
      {
        confirmButtonText: '确定',
        cancelButtonText: '取消',
        type: 'warning',
      }
    )
    
    const response = await request.post('/api/simulation-execution/clear-table', { tableName })
    
    if (response.success) {
      ElMessage.success('表数据已清空')
      // 重新检查状态
      handleCheckTables()
    } else {
      ElMessage.error(response.message || '清空失败')
    }
  } catch (error) {
    if (error !== 'cancel') {
      ElMessage.error('清空失败')
    }
  }
}

// 清空选中的表
const handleClearSelected = async () => {
  if (selectedTables.value.length === 0) {
    ElMessage.warning('请先选择要清空的表')
    return
  }
  
  try {
    await ElMessageBox.confirm(
      `确定要清空选中的 ${selectedTables.value.length} 张表的所有数据吗？此操作不可恢复！`,
      '警告',
      {
        confirmButtonText: '确定',
        cancelButtonText: '取消',
        type: 'warning',
      }
    )
    
    for (const table of selectedTables.value) {
      await request.post('/api/simulation-execution/clear-table', { tableName: table.tableName })
    }
    
    ElMessage.success(`已清空 ${selectedTables.value.length} 张表`)
    // 重新检查状态
    handleCheckTables()
  } catch (error) {
    if (error !== 'cancel') {
      ElMessage.error('清空失败')
    }
  }
}

// 导入表单
const importForm = ref({
  year: 2015
})

// 数据验证结果
const dataValidationResult = ref(null)

// 步骤3: 数据处理
const processForm = ref({
  year: 2015,
  selectedSteps: [1, 2, 3, 4, 5, 6, 7] // 默认全选
})
const processResults = ref([])
const activeStep = ref(0)
const expandedSteps = ref([]) // 展开的子项说明

// 子项定义
const stepDefinitions = [
  {
    number: 1,
    name: '子项1: 初始数据填充',
    function: '从原始表（front_*）导入数据到季节表（eval_*）',
    implementation: '使用INSERT IGNORE语句，从front_measure_power、front_measure_weather、front_forecast_weather三个原始表中，按照年份和季节时间范围，将数据填充到对应的12张季节表中（4个季节×3种数据类型）',
    returns: '总填充记录数，包括实测功率、实测气象、预测气象三类数据的填充数量'
  },
  {
    number: 2,
    name: '子项2: 数据完整性分析',
    function: '统计每张表的完整率，评估数据质量',
    implementation: '遍历12张输入表，计算每张表的期望记录数（天数×96）和实际记录数，计算完整率百分比，并汇总总体完整率',
    returns: '12张表的详细分析（表名、季节、应有记录、已有记录、缺失记录、完整率）和总体完整率'
  },
  {
    number: 3,
    name: '子项3: 数据质量检查',
    function: '检查数据的基本质量状态',
    implementation: '统计12张输入表的记录数，标记每张表是否有数据，识别空表和有数据的表',
    returns: '质量检查结果列表，包括表名、季节、记录数、状态（有数据/无数据）'
  },
  {
    number: 4,
    name: '子项4: 数据缺口识别',
    function: '识别时间序列中的数据缺口',
    implementation: '对比每张表的期望记录数和实际记录数，找出存在缺口的表（完整率<100%），计算缺失记录数',
    returns: '缺口列表，包括有缺口的表名、季节、缺失记录数、完整率，以及总缺口表数'
  },
  {
    number: 5,
    name: '子项5: 迭代数据填充',
    function: '使用前一年或后一年数据补充缺口',
    implementation: '对于存在缺口的表，从前一年的同期数据中提取记录，使用DATE_ADD调整时间后插入到目标表，补充缺失的数据',
    returns: '补充的记录数，说明使用历史数据填充了多少条记录'
  },
  {
    number: 6,
    name: '子项6: 数据去重',
    function: '删除重复的时间点记录',
    implementation: '使用DELETE JOIN方法，对春季的3张表（实测功率、实测气象、预测气象）执行去重，保留id最小的记录，删除重复的时间点数据',
    returns: '去重前后的记录数、删除的重复记录数，分别统计功率、实测气象、预测气象三类数据'
  },
  {
    number: 7,
    name: '子项7: 最终验证',
    function: '验证数据处理结果是否达标',
    implementation: '统计12张表的总期望记录数和总实际记录数，计算总体完整率，统计完整率≥95%的达标表数，根据完整率给出最终评价（优秀/良好/需要改进）',
    returns: '总体完整率、达标表数/总表数、总期望记录数、总实际记录数、最终评价'
  }
]

// 切换子项说明显示
const toggleStepInfo = (stepNumber) => {
  const index = expandedSteps.value.indexOf(stepNumber)
  if (index > -1) {
    expandedSteps.value.splice(index, 1)
  } else {
    expandedSteps.value.push(stepNumber)
  }
}

// 全选子项
const selectAllSteps = () => {
  processForm.value.selectedSteps = [1, 2, 3, 4, 5, 6, 7]
}

// 清空选择
const clearAllSteps = () => {
  processForm.value.selectedSteps = []
}

// 获取结果标签类型
const getResultTagType = (status) => {
  if (status === 'success') return 'success'
  if (status === 'error') return 'danger'
  if (status === 'processing') return 'warning'
  return 'info'
}

// 获取结果状态文本
const getResultStatusText = (status) => {
  if (status === 'success') return '成功'
  if (status === 'error') return '失败'
  if (status === 'processing') return '处理中...'
  return '等待'
}

// 获取步骤状态
const getStepStatus = (status) => {
  if (status === 'success') return 'success'
  if (status === 'error') return 'error'
  if (status === 'processing') return 'process'
  return 'wait'
}

// 步骤3: 数据处理（逐个执行选中的子项）
const handleProcessData = async () => {
  if (processForm.value.selectedSteps.length === 0) {
    ElMessage.warning('请至少选择一个子项')
    return
  }
  
  step3Loading.value = true
  step3Status.value = { type: 'warning', text: '处理中...' }
  processResults.value = []
  
  try {
    // 逐个执行选中的子项
    for (const stepNum of processForm.value.selectedSteps.sort((a, b) => a - b)) {
      // 添加处理中的状态
      const stepResult = {
        step: stepNum.toString(),
        name: getStepName(stepNum),
        status: 'processing',
        message: '正在执行...'
      }
      processResults.value.push(stepResult)
      
      try {
        // 调用后端API执行单个子项
        const response = await request.post('/api/simulation-execution/process-step', {
          year: processForm.value.year,
          stepNumber: stepNum
        })
        
        if (response.success) {
          // 更新为成功状态
          const index = processResults.value.findIndex(r => r.step === stepNum.toString())
          if (index !== -1) {
            processResults.value[index] = response.data
          }
          
          ElMessage.success(`${getStepName(stepNum)} 执行成功`)
        } else {
          // 更新为失败状态
          const index = processResults.value.findIndex(r => r.step === stepNum.toString())
          if (index !== -1) {
            processResults.value[index].status = 'error'
            processResults.value[index].message = response.message || '执行失败'
          }
          
          ElMessage.error(`${getStepName(stepNum)} 执行失败: ${response.message}`)
        }
      } catch (error) {
        // 更新为失败状态
        const index = processResults.value.findIndex(r => r.step === stepNum.toString())
        if (index !== -1) {
          processResults.value[index].status = 'error'
          processResults.value[index].message = error.message || '执行失败'
        }
        
        ElMessage.error(`${getStepName(stepNum)} 执行失败`)
      }
      
      // 等待一小段时间，让用户看到进度
      await new Promise(resolve => setTimeout(resolve, 300))
    }
    
    // 检查是否所有步骤都成功
    const allSuccess = processResults.value.every(r => r.status === 'success')
    if (allSuccess) {
      step3Status.value = { type: 'success', text: '已完成' }
      ElMessage.success('所有选中的子项执行完成')
    } else {
      step3Status.value = { type: 'warning', text: '部分完成' }
      ElMessage.warning('部分子项执行失败，请查看详情')
    }
  } catch (error) {
    step3Status.value = { type: 'danger', text: '失败' }
    ElMessage.error('处理失败: ' + (error.message || '网络错误'))
  } finally {
    step3Loading.value = false
  }
}

// 获取子项名称
const getStepName = (stepNum) => {
  const names = {
    1: '子项1: 初始数据填充',
    2: '子项2: 数据完整性分析',
    3: '子项3: 数据质量检查',
    4: '子项4: 数据缺口识别',
    5: '子项5: 迭代数据填充',
    6: '子项6: 数据去重',
    7: '子项7: 最终验证'
  }
  return names[stepNum] || `子项${stepNum}`
}

// 步骤2: 导入数据
const handleImportData = async () => {
  step2Loading.value = true
  step2Status.value = { type: 'warning', text: '导入中...' }
  
  try {
    const response = await request.post('/api/simulation-execution/import-data', {
      year: importForm.value.year
    })
    
    if (response.success) {
      step2Status.value = { type: 'success', text: '已完成' }
      ElMessage.success('数据导入完成')
    } else {
      step2Status.value = { type: 'danger', text: '失败' }
      ElMessage.error(response.message || '导入失败')
    }
  } catch (error) {
    step2Status.value = { type: 'danger', text: '失败' }
    ElMessage.error('导入失败: ' + (error.message || '网络错误'))
  } finally {
    step2Loading.value = false
  }
}

// 步骤1: 创建数据表
const handleCreateTables = async () => {
  step1Loading.value = true
  step1Status.value = { type: 'warning', text: '创建中...' }
  
  try {
    const response = await request.post('/api/simulation/create-tables')
    
    if (response.success) {
      step1Status.value = { type: 'success', text: '已完成' }
      ElMessage.success('数据表创建成功')
    } else {
      step1Status.value = { type: 'danger', text: '失败' }
      ElMessage.error(response.message || '创建失败')
    }
  } catch (error) {
    step1Status.value = { type: 'danger', text: '失败' }
    ElMessage.error('创建失败: ' + (error.message || '网络错误'))
  } finally {
    step1Loading.value = false
  }
}

// 步骤4: 系统A计算
const handleCalculateSystemA = async () => {
  systemALoading.value = true
  step4Status.value = { type: 'warning', text: '查询中...' }
  
  try {
    const response = await request.post('/api/simulation-execution/calculate-system-a')
    
    if (response.success) {
      systemAData.value = response.data
      ElMessage.success(`系统A查询完成：${systemADataCount.value} 条记录`)
      
      // 检查系统B是否也完成
      if (systemBData.value.length > 0) {
        step4Status.value = { type: 'success', text: '已完成' }
      }
    } else {
      ElMessage.error(response.message || '查询失败')
    }
  } catch (error) {
    ElMessage.error('查询失败')
  } finally {
    systemALoading.value = false
  }
}

// 步骤4: 系统B计算
const handleCalculateSystemB = async () => {
  systemBLoading.value = true
  step4Status.value = { type: 'warning', text: '查询中...' }
  
  try {
    const response = await request.post('/api/simulation-execution/calculate-system-b')
    
    if (response.success) {
      systemBData.value = response.data
      ElMessage.success(`系统B查询完成：${systemBDataCount.value} 条记录`)
      
      // 检查系统A是否也完成
      if (systemAData.value.length > 0) {
        step4Status.value = { type: 'success', text: '已完成' }
      }
    } else {
      ElMessage.error(response.message || '查询失败')
    }
  } catch (error) {
    ElMessage.error('查询失败')
  } finally {
    systemBLoading.value = false
  }
}

// 步骤5: 评估
const handleEvaluate = async () => {
  step5Loading.value = true
  step5Status.value = { type: 'warning', text: '查询中...' }
  
  try {
    const response = await request.post('/api/simulation-execution/evaluate')
    
    if (response.success) {
      evaluationData.value = response.data
      step5Status.value = { type: 'success', text: '已完成' }
      ElMessage.success('评估数据查询完成')
    } else {
      step5Status.value = { type: 'danger', text: '失败' }
      ElMessage.error(response.message || '查询失败')
    }
  } catch (error) {
    step5Status.value = { type: 'danger', text: '失败' }
    ElMessage.error('查询失败')
  } finally {
    step5Loading.value = false
  }
}
</script>

<style scoped>
.simulation-execution {
  padding: 20px;
  background-color: #0a0a0a;
  min-height: 100%;
}

.header-card {
  margin-bottom: 20px;
  text-align: center;
}

.header-card h2 {
  color: #ffffff;
  margin-bottom: 10px;
}

.header-card p {
  color: #bfcbd9;
}

.step-card {
  margin-bottom: 20px;
}

.step-header {
  display: flex;
  align-items: center;
  gap: 15px;
}

.step-number {
  display: inline-block;
  width: 32px;
  height: 32px;
  line-height: 32px;
  text-align: center;
  background-color: #409EFF;
  color: #ffffff;
  border-radius: 50%;
  font-weight: bold;
}

.step-title {
  font-size: 16px;
  font-weight: bold;
  color: #ffffff;
  flex: 1;
}

.step-content {
  padding: 20px 0;
}

.step-content p {
  color: #bfcbd9;
  margin-bottom: 15px;
}

.action-buttons {
  margin-bottom: 20px;
}

.action-buttons .el-button {
  margin-right: 10px;
}

.overview-section {
  margin: 20px 0;
}

.overview-card {
  text-align: center;
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

.stat-item {
  padding: 10px 0;
}

.stat-label {
  font-size: 14px;
  color: #bfcbd9;
  margin-bottom: 8px;
}

.stat-value {
  font-size: 28px;
  font-weight: bold;
  color: #ffffff;
}

.stat-value.success {
  color: #67c23a;
}

.stat-value.warning {
  color: #e6a23c;
}

.filter-section {
  margin: 20px 0;
}

.table-status-section {
  margin-top: 20px;
}

.text-success {
  color: #67c23a;
}

.text-warning {
  color: #e6a23c;
}

.text-muted {
  color: #909399;
}

.system-card {
  text-align: center;
}

.system-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.system-table {
  margin-top: 20px;
}

.evaluation-section {
  margin-top: 20px;
}

.eval-card {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
}

.progress-info {
  margin-top: 20px;
}

.progress-info p {
  margin-top: 10px;
  color: #bfcbd9;
}

.validation-result,
.evaluation-results {
  margin-top: 20px;
}

.validation-result h4,
.evaluation-results h4 {
  color: #ffffff;
  margin-bottom: 15px;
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

:deep(.el-checkbox__label) {
  color: #bfcbd9;
}

:deep(.el-button--primary) {
  background-color: #409EFF;
  border-color: #409EFF;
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

:deep(.el-tag) {
  background-color: transparent;
  border: 1px solid;
}

:deep(.el-tag--success) {
  color: #67c23a;
  border-color: #67c23a;
}

:deep(.el-tag--warning) {
  color: #e6a23c;
  border-color: #e6a23c;
}

:deep(.el-tag--danger) {
  color: #f56c6c;
  border-color: #f56c6c;
}

:deep(.el-tag--info) {
  color: #909399;
  border-color: #909399;
}

:deep(.el-tag--primary) {
  color: #409EFF;
  border-color: #409EFF;
}

:deep(.el-progress__text) {
  color: #bfcbd9;
}

/* 步骤3: 数据处理样式 */
.process-results {
  margin-top: 20px;
}

.step-result-item {
  margin-bottom: 15px;
}

.result-card {
  background-color: #1a1a1a;
}

.result-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.result-title {
  display: flex;
  align-items: center;
  font-size: 16px;
  font-weight: 500;
}

.result-content {
  color: #bfcbd9;
}

.result-message {
  margin-bottom: 15px;
  font-size: 14px;
  color: #909399;
}

.detailed-results {
  margin-top: 20px;
}

.final-verdict {
  margin-top: 15px;
}

.verdict-stats {
  margin-top: 15px;
  padding: 15px;
  background-color: #0a0a0a;
  border-radius: 4px;
}

.verdict-stats p {
  margin: 8px 0;
  color: #bfcbd9;
}

.verdict-stats strong {
  color: #ffffff;
  font-size: 16px;
}

:deep(.el-steps) {
  margin-top: 20px;
}

:deep(.el-step__title) {
  color: #bfcbd9;
}

:deep(.el-step__description) {
  color: #909399;
}

:deep(.el-checkbox-group) {
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.step-selection {
  width: 100%;
}

.step-item {
  margin-bottom: 15px;
  padding: 10px;
  background-color: #1a1a1a;
  border-radius: 4px;
  border: 1px solid #2a2a2a;
}

.step-checkbox-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.step-info {
  margin-top: 10px;
  padding: 10px;
  background-color: #0a0a0a;
  border-radius: 4px;
  border-left: 3px solid #409EFF;
}

.step-info :deep(.el-descriptions__label) {
  width: 80px;
  font-weight: 500;
  color: #909399;
}

.step-info :deep(.el-descriptions__content) {
  color: #bfcbd9;
  line-height: 1.6;
}

:deep(.el-descriptions) {
  margin-top: 10px;
}

:deep(.el-descriptions) {
  margin-top: 10px;
}

:deep(.el-descriptions__label) {
  color: #909399;
}

:deep(.el-descriptions__content) {
  color: #bfcbd9;
}
</style>
