<template>
  <div class="role-permission">
    <el-card>
      <template #header>
        <div class="card-header">
          <span>角色权限配置</span>
        </div>
      </template>
      
      <el-row :gutter="20">
        <el-col :span="6">
          <div class="role-list">
            <h3>角色列表</h3>
            <el-menu :default-active="selectedRole" @select="handleRoleSelect">
              <el-menu-item index="admin">
                <el-icon><User /></el-icon>
                <span>管理员 (admin)</span>
              </el-menu-item>
              <el-menu-item index="user">
                <el-icon><User /></el-icon>
                <span>普通用户 (user)</span>
              </el-menu-item>
              <el-menu-item index="guest">
                <el-icon><User /></el-icon>
                <span>访客 (guest)</span>
              </el-menu-item>
            </el-menu>
          </div>
        </el-col>
        
        <el-col :span="18">
          <div class="permission-config">
            <h3>{{ roleNames[selectedRole] }} - 权限配置</h3>
            <el-alert
              v-if="selectedRole === 'admin'"
              title="管理员拥有所有权限，无需配置"
              type="info"
              :closable="false"
              style="margin-bottom: 20px"
            />
            
            <el-table v-else :data="menuList" border stripe style="width: 100%">
              <el-table-column prop="menuName" label="菜单名称" width="200" />
              <el-table-column prop="menuPath" label="菜单路径" width="200" />
              <el-table-column label="查看" width="100" align="center">
                <template #default="scope">
                  <el-checkbox v-model="scope.row.canView" />
                </template>
              </el-table-column>
              <el-table-column label="添加" width="100" align="center">
                <template #default="scope">
                  <el-checkbox v-model="scope.row.canAdd" :disabled="!scope.row.canView" />
                </template>
              </el-table-column>
              <el-table-column label="编辑" width="100" align="center">
                <template #default="scope">
                  <el-checkbox v-model="scope.row.canEdit" :disabled="!scope.row.canView" />
                </template>
              </el-table-column>
              <el-table-column label="删除" width="100" align="center">
                <template #default="scope">
                  <el-checkbox v-model="scope.row.canDelete" :disabled="!scope.row.canView" />
                </template>
              </el-table-column>
            </el-table>
            
            <div class="button-group" v-if="selectedRole !== 'admin'">
              <el-button type="primary" @click="savePermissions">保存配置</el-button>
              <el-button @click="loadPermissions">重置</el-button>
            </div>
          </div>
        </el-col>
      </el-row>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { ElMessage } from 'element-plus'
import { User } from '@element-plus/icons-vue'
import request from '@/utils/request'

const selectedRole = ref('admin')
const menuList = ref([])
const roleNames = {
  admin: '管理员',
  user: '普通用户',
  guest: '访客'
}

onMounted(() => {
  loadMenuList()
  loadPermissions()
})

const loadMenuList = async () => {
  try {
    const res = await request.get('/api/menu/list')
    if (res.success) {
      menuList.value = res.data.map(menu => ({
        menuId: menu.id,
        menuName: menu.menuName,
        menuPath: menu.menuPath,
        canView: false,
        canAdd: false,
        canEdit: false,
        canDelete: false
      }))
    }
  } catch (error) {
    ElMessage.error('加载菜单列表失败')
  }
}

const handleRoleSelect = (role) => {
  selectedRole.value = role
  loadPermissions()
}

const loadPermissions = async () => {
  if (selectedRole.value === 'admin') {
    return
  }
  
  try {
    const res = await request.get(`/api/permission/role/${selectedRole.value}`)
    if (res.success) {
      const permissions = res.data
      
      // Reset all permissions
      menuList.value.forEach(menu => {
        menu.canView = false
        menu.canAdd = false
        menu.canEdit = false
        menu.canDelete = false
      })
      
      // Apply loaded permissions
      permissions.forEach(perm => {
        const menu = menuList.value.find(m => m.menuId === perm.menuId)
        if (menu) {
          menu.canView = perm.canView === 1
          menu.canAdd = perm.canAdd === 1
          menu.canEdit = perm.canEdit === 1
          menu.canDelete = perm.canDelete === 1
        }
      })
    }
  } catch (error) {
    ElMessage.error('加载权限配置失败')
  }
}

const savePermissions = async () => {
  try {
    const permissions = menuList.value
      .filter(menu => menu.canView)
      .map(menu => ({
        menuId: menu.menuId,
        permission: menu.menuPath,
        canView: menu.canView ? 1 : 0,
        canAdd: menu.canAdd ? 1 : 0,
        canEdit: menu.canEdit ? 1 : 0,
        canDelete: menu.canDelete ? 1 : 0
      }))
    
    const res = await request.post('/api/permission/batch-update', {
      role: selectedRole.value,
      permissions: permissions
    })
    
    if (res.success) {
      ElMessage.success('权限配置保存成功')
    } else {
      ElMessage.error(res.message || '保存失败')
    }
  } catch (error) {
    ElMessage.error('保存权限配置失败')
  }
}
</script>

<style scoped>
.role-permission {
  padding: 20px;
  background-color: #1a1a1a;
  min-height: 100vh;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.role-list h3,
.permission-config h3 {
  color: #ffffff;
  margin-bottom: 20px;
}

.button-group {
  margin-top: 20px;
  text-align: right;
}

:deep(.el-card) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
}

:deep(.el-card__header) {
  background-color: #2a2a2a;
  border-bottom-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-menu) {
  background-color: #2a2a2a;
  border-right-color: #3a3a3a;
}

:deep(.el-menu-item) {
  color: #ffffff;
}

:deep(.el-menu-item:hover) {
  background-color: #333333;
}

:deep(.el-menu-item.is-active) {
  background-color: #409eff;
  color: #ffffff;
}

:deep(.el-table) {
  background-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-table th) {
  background-color: #333333;
  color: #ffffff;
}

:deep(.el-table tr) {
  background-color: #2a2a2a;
}

:deep(.el-table--striped .el-table__body tr.el-table__row--striped td) {
  background-color: #252525;
}

:deep(.el-table td),
:deep(.el-table th.is-leaf) {
  border-bottom-color: #3a3a3a;
}

:deep(.el-table--border .el-table__cell) {
  border-right-color: #3a3a3a;
}
</style>
