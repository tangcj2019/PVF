<template>
  <div class="user-management">
    <el-card>
      <template #header>
        <div class="card-header">
          <span>用户管理</span>
          <el-button type="primary" @click="showAddDialog">添加用户</el-button>
        </div>
      </template>
      
      <el-table :data="userList" border stripe style="width: 100%">
        <el-table-column prop="id" label="序号" width="80" />
        <el-table-column prop="username" label="用户名" width="120" />
        <el-table-column prop="realName" label="姓名" width="100" />
        <el-table-column prop="company" label="所属公司" width="180" />
        <el-table-column prop="role" label="角色" width="100">
          <template #default="scope">
            <el-tag v-if="scope.row.role === 'admin'" type="danger">管理员</el-tag>
            <el-tag v-else-if="scope.row.role === 'user'" type="primary">普通用户</el-tag>
            <el-tag v-else type="info">访客</el-tag>
          </template>
        </el-table-column>
        <el-table-column prop="gender" label="性别" width="80" />
        <el-table-column prop="phone" label="手机号" width="130" />
        <el-table-column prop="email" label="邮箱" width="180" />
        <el-table-column prop="status" label="状态" width="80">
          <template #default="scope">
            <el-tag :type="scope.row.status === 1 ? 'success' : 'danger'">
              {{ scope.row.status === 1 ? '启用' : '禁用' }}
            </el-tag>
          </template>
        </el-table-column>
        <el-table-column label="操作" width="280" fixed="right">
          <template #default="scope">
            <el-button size="small" @click="editUser(scope.row)">编辑</el-button>
            <el-button size="small" type="warning" @click="resetPassword(scope.row)">重置密码</el-button>
            <el-button size="small" :type="scope.row.status === 1 ? 'danger' : 'success'" 
                       @click="toggleStatus(scope.row)">
              {{ scope.row.status === 1 ? '禁用' : '启用' }}
            </el-button>
            <el-button size="small" type="danger" @click="deleteUser(scope.row)">删除</el-button>
          </template>
        </el-table-column>
      </el-table>
    </el-card>
    
    <!-- 添加/编辑对话框 -->
    <el-dialog v-model="dialogVisible" :title="dialogTitle" width="600px">
      <el-form :model="formData" label-width="100px">
        <el-form-item label="用户名">
          <el-input v-model="formData.username" :disabled="isEdit" placeholder="请输入用户名" />
        </el-form-item>
        <el-form-item label="密码" v-if="!isEdit">
          <el-input v-model="formData.password" type="password" placeholder="请输入密码" />
        </el-form-item>
        <el-form-item label="姓名">
          <el-input v-model="formData.realName" placeholder="请输入姓名" />
        </el-form-item>
        <el-form-item label="所属公司">
          <el-input v-model="formData.company" placeholder="请输入所属公司" />
        </el-form-item>
        <el-form-item label="角色">
          <el-select v-model="formData.role" style="width: 100%" placeholder="请选择角色">
            <el-option label="管理员" value="admin" />
            <el-option label="普通用户" value="user" />
            <el-option label="访客" value="guest" />
          </el-select>
        </el-form-item>
        <el-form-item label="性别">
          <el-radio-group v-model="formData.gender">
            <el-radio label="男">男</el-radio>
            <el-radio label="女">女</el-radio>
          </el-radio-group>
        </el-form-item>
        <el-form-item label="手机号">
          <el-input v-model="formData.phone" placeholder="请输入手机号" />
        </el-form-item>
        <el-form-item label="邮箱">
          <el-input v-model="formData.email" placeholder="请输入邮箱" />
        </el-form-item>
        <el-form-item label="到期时间">
          <el-date-picker
            v-model="formData.expireTime"
            type="datetime"
            placeholder="选择到期时间"
            style="width: 100%"
          />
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

const userList = ref([])
const dialogVisible = ref(false)
const dialogTitle = ref('添加用户')
const isEdit = ref(false)
const formData = ref({
  username: '',
  password: '',
  realName: '',
  company: '',
  role: 'user',
  gender: '男',
  phone: '',
  email: '',
  expireTime: null,
  status: 1
})

onMounted(() => {
  loadUserList()
})

const loadUserList = async () => {
  try {
    const res = await request.get('/api/user/list')
    if (res.success) {
      userList.value = res.data
    } else {
      ElMessage.error(res.message || '加载用户列表失败')
    }
  } catch (error) {
    ElMessage.error('加载用户列表失败')
  }
}

const showAddDialog = () => {
  isEdit.value = false
  dialogTitle.value = '添加用户'
  formData.value = {
    username: '',
    password: '',
    realName: '',
    company: '',
    role: 'user',
    gender: '男',
    phone: '',
    email: '',
    expireTime: null,
    status: 1
  }
  dialogVisible.value = true
}

const editUser = (row) => {
  isEdit.value = true
  dialogTitle.value = '编辑用户'
  formData.value = { ...row }
  dialogVisible.value = true
}

const submitForm = async () => {
  try {
    // Validate
    if (!formData.value.username) {
      ElMessage.warning('请输入用户名')
      return
    }
    if (!isEdit.value && !formData.value.password) {
      ElMessage.warning('请输入密码')
      return
    }
    
    const url = isEdit.value ? '/api/user/update' : '/api/user/add'
    const res = await request.post(url, formData.value)
    if (res.success) {
      ElMessage.success(res.message)
      dialogVisible.value = false
      loadUserList()
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    ElMessage.error('操作失败')
  }
}

const deleteUser = async (row) => {
  try {
    await ElMessageBox.confirm('确定要删除该用户吗？', '提示', {
      type: 'warning'
    })
    const res = await request.delete(`/api/user/delete/${row.id}`)
    if (res.success) {
      ElMessage.success(res.message)
      loadUserList()
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    // User cancelled
  }
}

const toggleStatus = async (row) => {
  try {
    const newStatus = row.status === 1 ? 0 : 1
    const action = newStatus === 1 ? '启用' : '禁用'
    await ElMessageBox.confirm(`确定要${action}该用户吗？`, '提示', {
      type: 'warning'
    })
    const res = await request.put(`/api/user/status/${row.id}`, { status: newStatus })
    if (res.success) {
      ElMessage.success(res.message)
      loadUserList()
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    // User cancelled
  }
}

const resetPassword = async (row) => {
  try {
    const { value } = await ElMessageBox.prompt('请输入新密码', '重置密码', {
      inputType: 'password',
      inputPlaceholder: '请输入新密码'
    })
    if (!value) {
      ElMessage.warning('密码不能为空')
      return
    }
    const res = await request.post('/api/user/reset-password', {
      id: row.id,
      newPassword: value
    })
    if (res.success) {
      ElMessage.success(res.message)
    } else {
      ElMessage.error(res.message)
    }
  } catch (error) {
    // User cancelled
  }
}
</script>

<style scoped>
.user-management {
  padding: 20px;
  background-color: #1a1a1a;
  min-height: 100vh;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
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

:deep(.el-dialog) {
  background-color: #2a2a2a;
}

:deep(.el-dialog__header) {
  border-bottom: 1px solid #3a3a3a;
}

:deep(.el-dialog__title) {
  color: #ffffff;
}

:deep(.el-form-item__label) {
  color: #ffffff;
}

:deep(.el-input__inner) {
  background-color: #333333;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-select .el-input__inner) {
  background-color: #333333;
  color: #ffffff;
}
</style>
