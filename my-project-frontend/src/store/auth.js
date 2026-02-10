import { defineStore } from 'pinia'
import { ref, computed } from 'vue'
import axios from '@/utils/request'

export const useAuthStore = defineStore('auth', () => {
  // 状态
  const token = ref(localStorage.getItem('token') || '')
  const user = ref(JSON.parse(localStorage.getItem('user') || '{}'))

  // 计算属性
  const isLoggedIn = computed(() => !!token.value)
  const isAdmin = computed(() => user.value.role === 'admin')

  // 设置token
  function setToken(newToken) {
    token.value = newToken
    localStorage.setItem('token', newToken)
  }

  // 设置用户信息
  function setUser(userData) {
    user.value = userData
    localStorage.setItem('user', JSON.stringify(userData))
  }

  // 登录方法
  async function login(username, password) {
    try {
      const response = await axios.post('/api/auth/login', {
        username,
        password
      })

      if (response.data.status === 200) {
        const userData = {
          username,
          role: 'user' // 根据实际API响应调整
        }

        setToken(response.data.data.token)
        setUser(userData)

        return { success: true, user: userData }
      } else {
        return {
          success: false,
          message: response.data.message || 'auth.js 登录失败'
        }
      }
    } catch (error) {
      const message = error.response?.data?.message ||
        (error.response?.status === 401 ? 'auth.js用户名或密码错误' : 'auth.js网络错误')
      return { success: false, message }
    }
  }

  // 登出方法
  function logout() {
    token.value = ''
    user.value = {}
    localStorage.removeItem('token')
    localStorage.removeItem('user')
  }

  // 检查token有效性
  function checkTokenExpiration() {
    // 实际项目中应该解析JWT检查过期时间
    return !!token.value
  }

  return {
    token,
    user,
    isLoggedIn,
    isAdmin,
    login,
    logout,
    checkTokenExpiration,
    setToken,
    setUser
  }
})
