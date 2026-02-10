import axios from 'axios'
import { ElMessage } from 'element-plus'
import { useAuthStore } from '@/store/auth'

// 创建axios实例
const service = axios.create({
  baseURL: import.meta.env.VITE_APP_BASE_API || 'http://localhost:8080',
  timeout: 10000
})

// 请求拦截器
service.interceptors.request.use(
  config => {
    const authStore = useAuthStore()
    if (authStore.token) {
      config.headers['Authorization'] = `Bearer ${authStore.token}`
    }
    return config
  },
  error => {
    return Promise.reject(error)
  }
)

// 响应拦截器
service.interceptors.response.use(
  response => {
    // 如果是blob类型的响应，直接返回data
    if (response.config.responseType === 'blob') {
      return response.data
    }
    
    const res = response.data

    console.log('request.js - 响应拦截器收到:', res)

    // 处理RestBean格式：{ status, success, message }
    // 如果success为false，表示业务失败
    if (res.success === false) {
      console.log('request.js - 业务失败:', res.status, res.message)
      // 只在非登录请求时显示错误（登录错误由login.vue处理）
      if (!response.config.url.includes('/login')) {
        ElMessage.error(res.message || '操作失败')
      }
      return Promise.reject(new Error(res.message || 'Error'))
    }

    // 返回整个RestBean对象
    return res
  },
  error => {
    console.log('request.js - 响应拦截器错误:', error)
    
    // 处理401未授权
    if (error.response && error.response.status === 401) {
      const authStore = useAuthStore()
      authStore.logout()
      // 只在非登录请求时显示错误
      if (!error.config.url.includes('/login')) {
        ElMessage.error('登录已过期，请重新登录')
      }
      // 可以在这里添加路由跳转到登录页
    } else {
      // 其他错误，只在非登录请求时显示
      if (!error.config || !error.config.url.includes('/login')) {
        const message = error.response?.data?.message ||
          error.message ||
          '请求失败'
        ElMessage.error(message)
      }
    }

    return Promise.reject(error)
  }
)

export default service
