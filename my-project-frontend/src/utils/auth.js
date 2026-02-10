/**
 * 认证相关工具函数
 */

// 从localStorage获取token
export function getToken() {
  return localStorage.getItem('token')
}

// 设置token到localStorage
export function setToken(token) {
  localStorage.setItem('token', token)
}

// 从localStorage移除token
export function removeToken() {
  localStorage.removeItem('token')
}

// 获取用户信息
export function getUserInfo() {
  const userInfo = localStorage.getItem('userInfo')
  return userInfo ? JSON.parse(userInfo) : null
}

// 设置用户信息
export function setUserInfo(userInfo) {
  localStorage.setItem('userInfo', JSON.stringify(userInfo))
}

// 移除用户信息
export function removeUserInfo() {
  localStorage.removeItem('userInfo')
}

// 获取用户角色
export function getUserRole() {
  const userInfo = getUserInfo()
  return userInfo ? userInfo.role : null
}

// 检查是否是管理员
export function isAdmin() {
  return getUserRole() === 'admin'
}

// 检查是否是普通用户
export function isUser() {
  const role = getUserRole()
  return role === 'user' || role === 'admin'
}

// 检查是否是访客
export function isGuest() {
  return getUserRole() === 'guest'
}

// 检查是否有权限访问
export function hasPermission(requiredRole) {
  const role = getUserRole()
  
  if (!role) return false
  
  // Admin has all permissions
  if (role === 'admin') return true
  
  // Check specific role
  if (requiredRole === 'admin') return false
  if (requiredRole === 'user') return role === 'user' || role === 'admin'
  if (requiredRole === 'guest') return true
  
  return true
}