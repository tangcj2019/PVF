<template>
  <div class="sim-result-mng">
    <el-card class="query-card">
      <template #header><span>📊 仿真平台结果与管理</span></template>
      <el-form :inline="true">
        <el-form-item label="场景名称">
          <el-input v-model="queryForm.sceneName" placeholder="请输入场景名称" />
        </el-form-item>
        <el-form-item label="时间范围">
          <el-date-picker v-model="queryForm.timeRange" type="datetimerange" />
        </el-form-item>
        <el-form-item>
          <el-button type="primary" @click="handleQuery">查询</el-button>
          <el-button @click="handleReset">重置</el-button>
        </el-form-item>
      </el-form>
    </el-card>

    <el-card class="result-card">
      <template #header><span>仿真结果列表</span></template>
      <el-table :data="resultList" border stripe max-height="400">
        <el-table-column prop="sceneName" label="场景名称" width="150" />
        <el-table-column prop="startTime" label="开始时间" width="180" />
        <el-table-column prop="endTime" label="结束时间" width="180" />
        <el-table-column prop="status" label="状态" width="100">
          <template #default="{ row }">
            <el-tag :type="row.status === '完成' ? 'success' : 'warning'">
              {{ row.status }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="accuracy" label="准确率" width="100" />
        <el-table-column label="操作" width="200">
          <template #default="{ row }">
            <el-button size="small" @click="handleView(row)">查看</el-button>
            <el-button size="small" type="danger" @click="handleDelete(row)">删除</el-button>
          </template>
        </el-table-column>
      </el-table>
    </el-card>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'

const queryForm = ref({ sceneName: '', timeRange: [] })
const resultList = ref([
  { sceneName: '场景1', startTime: '2026-02-07 00:00:00', endTime: '2026-02-07 23:59:59', status: '完成', accuracy: '95.2%' },
  { sceneName: '场景2', startTime: '2026-02-06 00:00:00', endTime: '2026-02-06 23:59:59', status: '完成', accuracy: '93.8%' }
])

const handleQuery = () => ElMessage.success('查询成功')
const handleReset = () => { queryForm.value = { sceneName: '', timeRange: [] } }
const handleView = (row) => ElMessage.info(`查看场景: ${row.sceneName}`)
const handleDelete = (row) => {
  ElMessageBox.confirm('确定删除该仿真结果吗?', '提示', { type: 'warning' })
    .then(() => {
      resultList.value = resultList.value.filter(item => item !== row)
      ElMessage.success('删除成功')
    })
    .catch(() => {})
}
</script>

<style scoped>
.sim-result-mng { padding: 20px; background-color: #0a0a0a; min-height: 100%; }
.query-card, .result-card { margin-bottom: 20px; }
:deep(.el-card) { background-color: #1a1a1a; border-color: #2a2a2a; }
:deep(.el-card__header) { background-color: #1a1a1a; border-bottom-color: #2a2a2a; color: #ffffff; }
:deep(.el-form-item__label) { color: #bfcbd9; }
:deep(.el-input__inner) { background-color: #2a2a2a; border-color: #3a3a3a; color: #ffffff; }
:deep(.el-button--primary) { background-color: #1a1a1a; border-color: #2a2a2a; }
:deep(.el-button) { background-color: #1a1a1a; border-color: #2a2a2a; color: #ffffff; }
:deep(.el-table) { background-color: #1a1a1a; color: #bfcbd9; }
:deep(.el-table th) { background-color: #2a2a2a; color: #ffffff; }
:deep(.el-table tr) { background-color: #1a1a1a; }
:deep(.el-table__body tr:hover > td) { background-color: #0a0a0a !important; }
</style>
