<template>
  <div class="menu-management">
    <el-card>
      <template #header>
        <div class="card-header">
          <span>菜单管理</span>
          <el-button type="primary" @click="handleAdd">新增菜单</el-button>
        </div>
      </template>

      <!-- 菜单表格 -->
      <el-table
        :data="menuList"
        style="width: 100%"
        row-key="id"
        border
        default-expand-all
        :tree-props="{ children: 'children', hasChildren: 'hasChildren' }"
      >
        <el-table-column prop="menuNameZh" label="菜单名称" width="200" />
        <el-table-column prop="menuName" label="英文标识" width="150" />
        <el-table-column prop="icon" label="图标" width="100">
          <template #default="{ row }">
            <el-icon v-if="row.icon"><component :is="row.icon" /></el-icon>
          </template>
        </el-table-column>
        <el-table-column prop="sortOrder" label="排序" width="80" />
        <el-table-column prop="menuPath" label="路由路径" width="200" />
        <el-table-column prop="componentPath" label="组件路径" width="250" />
        <el-table-column prop="menuType" label="类型" width="80">
          <template #default="{ row }">
            <el-tag v-if="row.menuType === 'M'" type="warning">目录</el-tag>
            <el-tag v-else-if="row.menuType === 'C'" type="success">菜单</el-tag>
            <el-tag v-else type="info">按钮</el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="visible" label="显示" width="80">
          <template #default="{ row }">
            <el-tag v-if="row.visible === 1" type="success">是</el-tag>
            <el-tag v-else type="danger">否</el-tag>
          </template>
        </el-table-column>
        <el-table-column label="操作" width="200" fixed="right">
          <template #default="{ row }">
            <el-button size="small" @click="handleEdit(row)">编辑</el-button>
            <el-button size="small" type="danger" @click="handleDelete(row)">删除</el-button>
          </template>
        </el-table-column>
      </el-table>
    </el-card>

    <!-- 新增/编辑对话框 -->
    <el-dialog
      v-model="dialogVisible"
      :title="dialogTitle"
      width="600px"
    >
      <el-form :model="menuForm" label-width="120px">
        <el-form-item label="父菜单">
          <el-select v-model="menuForm.parentId" placeholder="请选择父菜单">
            <el-option label="顶级菜单" :value="0" />
            <el-option
              v-for="menu in rootMenus"
              :key="menu.id"
              :label="menu.menuNameZh"
              :value="menu.id"
            />
          </el-select>
        </el-form-item>
        <el-form-item label="菜单名称(中文)">
          <el-input v-model="menuForm.menuNameZh" placeholder="请输入中文名称" />
        </el-form-item>
        <el-form-item label="菜单名称(英文)">
          <el-input v-model="menuForm.menuNameEn" placeholder="请输入英文名称" />
        </el-form-item>
        <el-form-item label="英文标识">
          <el-input v-model="menuForm.menuName" placeholder="请输入英文标识" />
        </el-form-item>
        <el-form-item label="路由路径">
          <el-input v-model="menuForm.menuPath" placeholder="请输入路由路径" />
        </el-form-item>
        <el-form-item label="组件路径">
          <el-input v-model="menuForm.componentPath" placeholder="请输入组件路径" />
        </el-form-item>
        <el-form-item label="图标">
          <el-input v-model="menuForm.icon" placeholder="请输入图标名称" />
        </el-form-item>
        <el-form-item label="排序">
          <el-input-number v-model="menuForm.sortOrder" :min="0" />
        </el-form-item>
        <el-form-item label="菜单类型">
          <el-radio-group v-model="menuForm.menuType">
            <el-radio label="M">目录</el-radio>
            <el-radio label="C">菜单</el-radio>
            <el-radio label="F">按钮</el-radio>
          </el-radio-group>
        </el-form-item>
        <el-form-item label="是否显示">
          <el-switch v-model="menuForm.visible" :active-value="1" :inactive-value="0" />
        </el-form-item>
        <el-form-item label="备注">
          <el-input v-model="menuForm.remark" type="textarea" />
        </el-form-item>
      </el-form>
      <template #footer>
        <el-button @click="dialogVisible = false">取消</el-button>
        <el-button type="primary" @click="handleSubmit">确定</el-button>
      </template>
    </el-dialog>
  </div>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import request from '@/utils/request'

// 菜单列表
const menuList = ref([])
const rootMenus = ref([])

// 对话框
const dialogVisible = ref(false)
const dialogTitle = ref('新增菜单')
const isEdit = ref(false)

// 表单数据
const menuForm = ref({
  id: null,
  parentId: 0,
  menuName: '',
  menuNameZh: '',
  menuNameEn: '',
  menuPath: '',
  componentPath: '',
  icon: '',
  sortOrder: 0,
  menuType: 'C',
  visible: 1,
  status: 1,
  remark: ''
})

// 加载菜单列表
const loadMenuList = async () => {
  try {
    const response = await request.get('/api/menu/list')
    console.log('菜单管理页面 - 接口响应:', response)
    if (response.success) {
      const allMenus = response.data
      // 构建树形结构
      menuList.value = buildTree(allMenus, 0)
      // 提取一级菜单用于父菜单选择
      rootMenus.value = allMenus.filter(menu => menu.parentId === 0)
    } else {
      ElMessage.error(response.message || '加载菜单失败')
    }
  } catch (error) {
    console.error('加载菜单失败:', error)
    ElMessage.error('加载菜单失败')
  }
}

// 构建树形结构
const buildTree = (menus, parentId) => {
  const tree = []
  for (const menu of menus) {
    if (menu.parentId === parentId) {
      const children = buildTree(menus, menu.id)
      if (children.length > 0) {
        menu.children = children
      }
      tree.push(menu)
    }
  }
  return tree
}

// 新增菜单
const handleAdd = () => {
  dialogTitle.value = '新增菜单'
  isEdit.value = false
  menuForm.value = {
    id: null,
    parentId: 0,
    menuName: '',
    menuNameZh: '',
    menuNameEn: '',
    menuPath: '',
    componentPath: '',
    icon: '',
    sortOrder: 0,
    menuType: 'C',
    visible: 1,
    status: 1,
    remark: ''
  }
  dialogVisible.value = true
}

// 编辑菜单
const handleEdit = (row) => {
  dialogTitle.value = '编辑菜单'
  isEdit.value = true
  menuForm.value = { ...row }
  dialogVisible.value = true
}

// 删除菜单
const handleDelete = async (row) => {
  try {
    await ElMessageBox.confirm('确定要删除该菜单吗？', '提示', {
      confirmButtonText: '确定',
      cancelButtonText: '取消',
      type: 'warning'
    })
    
    const response = await request.delete(`/api/menu/delete/${row.id}`)
    if (response.success) {
      ElMessage.success('删除成功')
      loadMenuList()
    } else {
      ElMessage.error(response.data || '删除失败')
    }
  } catch (error) {
    if (error !== 'cancel') {
      console.error('删除菜单失败:', error)
      ElMessage.error('删除失败')
    }
  }
}

// 提交表单
const handleSubmit = async () => {
  try {
    const url = isEdit.value ? '/api/menu/update' : '/api/menu/create'
    const method = isEdit.value ? 'put' : 'post'
    
    const response = await request[method](url, menuForm.value)
    if (response.success) {
      ElMessage.success(isEdit.value ? '更新成功' : '创建成功')
      dialogVisible.value = false
      loadMenuList()
    } else {
      ElMessage.error(response.data || '操作失败')
    }
  } catch (error) {
    console.error('提交失败:', error)
    ElMessage.error('操作失败')
  }
}

// 页面加载时获取菜单列表
onMounted(() => {
  loadMenuList()
})
</script>

<style scoped>
.menu-management { padding: 20px; background-color: #0a1929; min-height: 100%; }
.card-header { display: flex; justify-content: space-between; align-items: center; }
:deep(.el-card) { background-color: #0a1929; border-color: #1e3a5f; }
:deep(.el-card__header) { background-color: #0a1929; border-bottom-color: #1e3a5f; color: #ffffff; }
:deep(.el-table) { background-color: #0a1929; color: #ffffff; }
:deep(.el-table th) { background-color: #1e3a5f; color: #ffffff; border-color: #1e3a5f; }
:deep(.el-table td) { border-color: #1e3a5f; color: #ffffff; }
:deep(.el-table tr) { background-color: #0a1929; }
:deep(.el-table--border) { border-color: #1e3a5f; }
:deep(.el-button--primary) { background-color: #1976d2; border-color: #1976d2; color: #ffffff; }
:deep(.el-button--primary:hover) { background-color: #1565c0; border-color: #1565c0; }
:deep(.el-button--small) { background-color: #1976d2; border-color: #1976d2; color: #ffffff; }
:deep(.el-button--small:hover) { background-color: #1565c0; }
:deep(.el-button--danger) { background-color: #d32f2f; border-color: #d32f2f; }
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
:deep(.el-input-number .el-input__wrapper) { background-color: #1e3a5f; }
</style>
