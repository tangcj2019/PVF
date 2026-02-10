
<template>
  <div class="app-container">
    <el-container class="layout-container">
      <!-- 侧边栏 -->
      <el-aside :width="sidebarWidth + 'px'" class="aside">
        <div class="logo">
          <h1>PVF-INT</h1>
          <p>光伏功率预测系统</p>
        </div>
        
        <el-menu
          :default-active="activeMenu"
          class="el-menu-vertical"
          background-color="#1a1a1a"
          text-color="#bfcbd9"
          active-text-color="#409EFF"
          :collapse="isCollapse"
          router
          :unique-opened="false"
        >
          <!-- 动态菜单 -->
          <template v-for="menu in dynamicMenus" :key="menu.id">
            <!-- 一级菜单（有子菜单） -->
            <el-sub-menu v-if="menu.children && menu.children.length > 0" :index="menu.menuPath || String(menu.id)">
              <template #title>
                <el-icon><component :is="getIcon(menu.icon)" /></el-icon>
                <span>{{ menu.menuNameZh }}</span>
              </template>
              <!-- 二级菜单 -->
              <el-menu-item 
                v-for="child in menu.children" 
                :key="child.id" 
                :index="child.menuPath && child.menuPath.startsWith('/') ? child.menuPath : '/' + child.menuPath"
              >
                <el-icon><component :is="getIcon(child.icon)" /></el-icon>
                <span>{{ child.menuNameZh }}</span>
              </el-menu-item>
            </el-sub-menu>
            
            <!-- 一级菜单（无子菜单） -->
            <el-menu-item v-else :index="menu.menuPath && menu.menuPath.startsWith('/') ? menu.menuPath : '/' + menu.menuPath">
              <el-icon><component :is="getIcon(menu.icon)" /></el-icon>
              <template #title>{{ menu.menuNameZh }}</template>
            </el-menu-item>
          </template>
        </el-menu>
      </el-aside>
      
      <!-- 拖动分隔条 -->
      <div 
        class="resize-handle"
        @mousedown="startResize"
      ></div>
      
      <!-- 主要内容区域 -->
      <el-container>
        <!-- 头部 -->
        <el-header class="header">
          <div class="header-left">
            <el-icon class="collapse-btn" @click="toggleSidebar">
              <Fold v-if="!isCollapse" />
              <Expand v-else />
            </el-icon>
            <breadcrumb />
          </div>
          
          <div class="header-right">
            <el-dropdown trigger="click" @command="handleCommand">
              <div class="avatar-container">
                <el-avatar :size="32" icon="el-icon-user" />
                <span class="username">{{ authStore.user.username }}</span>
                <el-icon><CaretBottom /></el-icon>
              </div>
              
              <template #dropdown>
                <el-dropdown-menu>
                  <el-dropdown-item command="logout">退出登录</el-dropdown-item>
                </el-dropdown-menu>
              </template>
            </el-dropdown>
          </div>
        </el-header>
        
        <!-- 内容 -->
        <el-main class="main">
          <router-view v-slot="{ Component }">
            <transition name="fade-transform" mode="out-in">
              <component :is="Component" />
            </transition>
          </router-view>
        </el-main>
      </el-container>
    </el-container>
  </div>
</template>

<script setup>
import { ref, computed, onMounted } from 'vue'
import { useRoute, useRouter } from 'vue-router'
import { useAuthStore } from '../store/auth'
import { 
  HomeFilled, 
  DataLine, 
  Setting, 
  Sunny, 
  Lightning, 
  DataAnalysis,
  Fold,
  Expand,
  CaretBottom,
  Monitor,
  TrendCharts,
  OfficeBuilding,
  Menu,
  Document,
  Connection,
  Switch,
  Upload,
  Timer,
  Edit,
  Bell,
  InfoFilled,
  Operation,
  Tools,
  List,
  Calendar,
  Download,
  Aim,
  Collection,
  Coin,
  RefreshRight,
  Odometer,
  Cloudy
} from '@element-plus/icons-vue'
import Breadcrumb from '../components/Breadcrumb.vue'
import request from '@/utils/request'
import { ElMessage } from 'element-plus'

const route = useRoute()
const router = useRouter()
const authStore = useAuthStore()

// 侧边栏折叠状态
const isCollapse = ref(false)

// 侧边栏宽度
const sidebarWidth = ref(220)
const isResizing = ref(false)

// 开始拖动
const startResize = (e) => {
  isResizing.value = true
  document.addEventListener('mousemove', handleResize)
  document.addEventListener('mouseup', stopResize)
  e.preventDefault()
}

// 拖动中
const handleResize = (e) => {
  if (!isResizing.value) return
  const newWidth = e.clientX
  if (newWidth >= 180 && newWidth <= 400) {
    sidebarWidth.value = newWidth
  }
}

// 停止拖动
const stopResize = () => {
  isResizing.value = false
  document.removeEventListener('mousemove', handleResize)
  document.removeEventListener('mouseup', stopResize)
}

// 动态菜单数据
const dynamicMenus = ref([])

// 图标映射
const iconMap = {
  'HomeFilled': HomeFilled,
  'DataLine': DataLine,
  'TrendCharts': TrendCharts,
  'Setting': Setting,
  'Sunny': Sunny,
  'Lightning': Lightning,
  'Cloudy': Cloudy,
  'OfficeBuilding': OfficeBuilding,
  'Menu': Menu,
  'Document': Document,
  'Connection': Connection,
  'Switch': Switch,
  'Upload': Upload,
  'Timer': Timer,
  'Edit': Edit,
  'Bell': Bell,
  'InfoFilled': InfoFilled,
  'Operation': Operation,
  'Tools': Tools,
  'List': List,
  'DataAnalysis': DataAnalysis,
  'Coin': Coin,
  'Monitor': Monitor,
  'Collection': Collection,
  'Download': Download,
  'Aim': Aim,
  'Calendar': Calendar,
  'RefreshRight': RefreshRight,
  'Odometer': Odometer
}

// 获取图标组件
const getIcon = (iconName) => {
  return iconMap[iconName] || Document
}

// 当前激活的菜单
const activeMenu = computed(() => route.path)

// 加载动态菜单
const loadDynamicMenus = async () => {
  try {
    const response = await request.get('/api/menu/tree')
    console.log('菜单接口响应:', response)
    if (response.success) {
      dynamicMenus.value = response.data
      console.log('动态菜单加载成功:', dynamicMenus.value)
    } else {
      console.error('菜单接口返回失败:', response.message)
      ElMessage.warning('动态菜单加载失败')
    }
  } catch (error) {
    console.error('加载动态菜单失败:', error)
    ElMessage.warning('动态菜单加载失败')
  }
}

// 切换侧边栏折叠状态
const toggleSidebar = () => {
  isCollapse.value = !isCollapse.value
}

// 处理菜单点击
const handleMenuClick = (menu) => {
  console.log('菜单点击:', menu)
  if (menu.menuPath) {
    console.log('跳转到:', menu.menuPath)
    router.push(menu.menuPath).catch(err => {
      console.error('路由跳转失败:', err)
    })
  }
}

// 处理下拉菜单命令
const handleCommand = (command) => {
  if (command === 'logout') {
    authStore.logout()
    router.push('/login')
  }
}

// 页面加载时获取动态菜单
onMounted(() => {
  loadDynamicMenus()
})
</script>

<style scoped>
.app-container {
  height: 100vh;
  background-color: #0a0a0a;
}

.layout-container {
  height: 100%;
}

.aside {
  background-color: #1a1a1a;
  transition: none;
  position: relative;
}

/* 拖动分隔条 */
.resize-handle {
  width: 4px;
  background-color: #2c2c2c;
  cursor: col-resize;
  position: relative;
  z-index: 10;
  transition: background-color 0.2s;
}

.resize-handle:hover {
  background-color: #409EFF;
}

.resize-handle:active {
  background-color: #66b1ff;
}

.layout-container {
  height: 100vh;
  overflow-x: hidden;
}

.logo {
  height: 60px;
  padding: 10px;
  text-align: center;
  color: #fff;
  background-color: #0a0a0a;
}

.logo h1 {
  font-size: 18px;
  margin: 0;
  color: #fff;
}

.logo p {
  font-size: 12px;
  margin: 5px 0 0;
  color: #bfcbd9;
}

.el-menu-vertical {
  border-right: none;
}

.header {
  background-color: #1a1a1a;
  border-bottom: 1px solid #2a2a2a;
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 0 15px;
}

.header-left {
  display: flex;
  align-items: center;
}

.collapse-btn {
  font-size: 20px;
  cursor: pointer;
  margin-right: 15px;
  color: #bfcbd9;
}

.header-right {
  display: flex;
  align-items: center;
}

.avatar-container {
  display: flex;
  align-items: center;
  cursor: pointer;
  color: #bfcbd9;
}

.username {
  margin: 0 5px;
}

.main {
  background-color: #0a0a0a;
  padding: 20px;
}

/* 路由过渡动画 */
.fade-transform-enter-active,
.fade-transform-leave-active {
  transition: all 0.3s;
}

.fade-transform-enter-from {
  opacity: 0;
  transform: translateX(-30px);
}

.fade-transform-leave-to {
  opacity: 0;
  transform: translateX(30px);
}

/* 全局按钮样式 */
:deep(.el-button--primary) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-button--primary:hover) {
  background-color: #3a3a3a;
  border-color: #4a4a4a;
}

:deep(.el-card) {
  background-color: #1a1a1a;
  border-color: #2a2a2a;
  color: #bfcbd9;
}

:deep(.el-card__header) {
  background-color: #1a1a1a;
  border-bottom-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-table) {
  background-color: #1a1a1a;
  color: #bfcbd9;
}

:deep(.el-table th) {
  background-color: #2a2a2a;
  color: #ffffff;
}

:deep(.el-table tr) {
  background-color: #1a1a1a;
}

:deep(.el-table--striped .el-table__body tr.el-table__row--striped td) {
  background-color: #151515;
}

:deep(.el-dialog) {
  background-color: #1a1a1a;
  border: 1px solid #2a2a2a;
}

:deep(.el-dialog__header) {
  background-color: #1a1a1a;
  border-bottom: 1px solid #2a2a2a;
}

:deep(.el-dialog__title) {
  color: #ffffff;
}

:deep(.el-form-item__label) {
  color: #bfcbd9;
}

:deep(.el-input__inner) {
  background-color: #2a2a2a;
  border-color: #3a3a3a;
  color: #ffffff;
}

:deep(.el-select .el-input__inner) {
  background-color: #2a2a2a;
  color: #ffffff;
}
</style>