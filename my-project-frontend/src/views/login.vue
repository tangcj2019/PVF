<template>
  <div class="login-container">
    <el-form
      ref="loginForm"
      :model="loginForm"
      :rules="loginRules"
      class="login-form"
      auto-complete="on"
      label-position="left"
    >
      <h3 class="title">系统登录</h3>
      <el-form-item prop="username">
        <el-input
          v-model="loginForm.username"
          placeholder="用户名"
          prefix-icon="el-icon-user"
        />
      </el-form-item>
      <el-form-item prop="password">
        <el-input
          v-model="loginForm.password"
          type="password"
          placeholder="密码"
          prefix-icon="el-icon-lock"
          @keyup.enter.native="handleLogin"
        />
      </el-form-item>
      <el-form-item>
        <el-button
          :loading="loading"
          type="primary"
          style="width:100%;"
          @click.native.prevent="handleLogin"
        >
          登录
        </el-button>
      </el-form-item>
    </el-form>
  </div>
</template>

<script lang="ts">
import { useAuthStore } from '@/store/auth'
import axios from '@/utils/request'
import { ElMessage } from 'element-plus'

export default {
  name: 'Login',
  data() {
    return {
      loginForm: {
        username: '',
        password: ''
      },
      loginRules: {
        username: [
          { required: true, message: '请输入用户名', trigger: 'blur' }
        ],
        password: [
          { required: true, message: '请输入密码', trigger: 'blur' }
        ]
      },
      loading: false
    }
  },
  methods: {
    async handleLogin() {
      try {
        // 1. 表单验证
        const valid = await this.$refs.loginForm.validate()
        if (!valid) {
          console.log('表单验证失败')
          return
        }

        console.log('=== 开始登录 ===')
        console.log('用户名:', this.loginForm.username)
        console.log('密码:', this.loginForm.password)

        this.loading = true

        // 2. 使用POST请求到新的路径（避免Spring Security拦截）
        const response = await axios.post('/api/user/login', {
          username: this.loginForm.username,
          password: this.loginForm.password
        })

        console.log('=== 后端响应 ===')
        console.log('完整响应:', response)
        console.log('success:', response.success)

        // 3. 检查响应
        if (response.success) {
          const authStore = useAuthStore()
          
          // 4. 从响应中提取token和用户信息
          const token = response.token
          const user = response.user
          
          if (!token) {
            console.error('后端未返回token')
            ElMessage.error('登录失败：未获取到token')
            return
          }

          console.log('提取到的token:', token)
          console.log('用户信息:', user)

          // 5. 保存token和用户信息
          authStore.setToken(token)
          authStore.setUser(user)

          console.log('用户信息已保存')
          console.log('Token已保存到store')

          // 6. 跳转到首页
          ElMessage.success('登录成功')
          console.log('准备跳转到首页')
          this.$router.push('/')
        } else {
          console.error('登录失败:', response.message)
          ElMessage.error(response.message || '登录失败')
        }
      }
      catch (error)
      {
        console.error('=== 登录错误 ===')
        console.error('错误对象:', error)
        console.error('错误响应:', error.response)
        console.error('错误消息:', error.message)
        
        // request.js的拦截器已经显示了错误消息
        // 这里只在特殊情况下显示
        if (!error.response) {
          ElMessage.error('用户名密码错误')
        }
      } finally {
        this.loading = false
        console.log('=== 登录流程结束 ===')
      }
    }
  }
}
</script>

<style scoped>
.login-container {
  min-height: 100%;
  width: 100%;
  background-color: #2d3a4b;
  overflow: hidden;
  display: flex;
  justify-content: center;
  align-items: center;
}
.login-form {
  width: 520px;
  padding: 35px;
  background: #fff;
  border-radius: 6px;
}
.title {
  font-size: 26px;
  color: #707070;
  margin: 0 auto 40px;
  text-align: center;
  font-weight: bold;
}
</style>
