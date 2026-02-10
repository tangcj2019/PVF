<template>
  <div class="home">
    <el-row :gutter="20">
      <el-col :span="24">
        <el-card class="welcome-card">
          <template #header>
            <div class="card-header">
              <h2>欢迎使用光伏功率预测系统</h2>
            </div>
          </template>
          <div class="welcome-content">
            <el-row :gutter="20">
              <el-col :md="12">
                <div class="welcome-text">
                  <p>PVF-INT系统是一个专业的光伏功率预测平台，提供以下功能：</p>
                  <ul>
                    <li>超短期功率预测分析</li>
                    <li>实测功率数据监控</li>
                  </ul>
                  <p>请使用左侧导航菜单访问各功能模块。</p>
                </div>
              </el-col>
              <el-col :md="12">
                <div class="welcome-image">
                  <img src="../assets/solar-panel.png" alt="光伏面板" />
                </div>
              </el-col>
            </el-row>
          </div>
        </el-card>
      </el-col>
    </el-row>

    <el-row :gutter="20" class="stat-row">
      <el-col :sm="12" :md="6">
        <el-card class="stat-card">
          <div class="stat-value">98.5%</div>
          <div class="stat-label">预测准确率</div>
        </el-card>
      </el-col>
      <el-col :sm="12" :md="6">
        <el-card class="stat-card">
          <div class="stat-value">1.2 GW</div>
          <div class="stat-label">总装机容量</div>
        </el-card>
      </el-col>
      <el-col :sm="12" :md="6">
        <el-card class="stat-card">
          <div class="stat-value">24/7</div>
          <div class="stat-label">全天候监控</div>
        </el-card>
      </el-col>
      <el-col :sm="12" :md="6">
        <el-card class="stat-card">
          <div class="stat-value">15 min</div>
          <div class="stat-label">数据更新频率</div>
        </el-card>
      </el-col>
    </el-row>

    <el-row :gutter="20">
      <el-col :span="24">
        <el-card class="quick-access">
          <template #header>
            <div class="card-header">
              <h3>快速访问</h3>
            </div>
          </template>
          <div class="quick-links">
            <el-button type="primary" @click="$router.push('/power-prediction')">
              功率预测超短期
            </el-button>
            <el-button type="success" @click="$router.push('/measured-power')">
              实测功率
            </el-button>
            <el-button type="warning" v-if="isAdmin" @click="$router.push('/irradiance-params')">
              辐照度参数设置
            </el-button>
            <el-button type="danger" v-if="isAdmin" @click="$router.push('/power-params')">
              功率参数设置
            </el-button>
          </div>
        </el-card>
      </el-col>
    </el-row>
  </div>
</template>

<script setup>
import { computed } from 'vue'
import { useAuthStore } from '../store/auth'

const authStore = useAuthStore()
const isAdmin = computed(() => authStore.isAdmin)
</script>

<style scoped>
.home {
  padding: 20px;
}

.welcome-card {
  margin-bottom: 20px;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.welcome-content {
  display: flex;
  flex-direction: column;
}

.welcome-text {
  font-size: 16px;
  line-height: 1.6;
}

.welcome-text ul {
  margin: 15px 0;
  padding-left: 20px;
}

.welcome-text li {
  margin-bottom: 8px;
}

.welcome-image {
  display: flex;
  justify-content: center;
  align-items: center;
  height: 100%;
}

.welcome-image img {
  max-width: 100%;
  max-height: 250px;
  object-fit: contain;
}

.stat-row {
  margin-bottom: 20px;
}

.stat-card {
  text-align: center;
  padding: 20px;
  height: 100%;
}

.stat-value {
  font-size: 28px;
  font-weight: bold;
  color: #409EFF;
  margin-bottom: 10px;
}

.stat-label {
  font-size: 14px;
  color: #606266;
}

.quick-access {
  margin-bottom: 20px;
}

.quick-links {
  display: flex;
  flex-wrap: wrap;
  gap: 15px;
}

@media (max-width: 768px) {
  .welcome-content {
    flex-direction: column;
  }
  
  .welcome-image {
    margin-top: 20px;
  }
  
  .quick-links {
    flex-direction: column;
  }
  
  .quick-links .el-button {
    width: 100%;
    margin-bottom: 10px;
  }
}
</style>