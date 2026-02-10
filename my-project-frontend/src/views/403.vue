<template>
  <div class="forbidden-page">
    <div class="content">
      <div class="error-code">403</div>
      <div class="error-title">访问被拒绝</div>
      <div class="error-message">抱歉，您没有权限访问此页面</div>
      <div class="error-description">
        请联系管理员获取相应权限，或返回首页继续浏览
      </div>
      <div class="button-group">
        <el-button type="primary" @click="goBack">返回上一页</el-button>
        <el-button @click="goHome">返回首页</el-button>
      </div>
    </div>
  </div>
</template>

<script setup>
import { useRouter } from 'vue-router'

const router = useRouter()

const goBack = () => {
  router.go(-1)
}

const goHome = () => {
  router.push('/')
}
</script>

<style scoped>
.forbidden-page {
  display: flex;
  justify-content: center;
  align-items: center;
  min-height: 100vh;
  background: linear-gradient(135deg, #1a1a1a 0%, #2a2a2a 100%);
}

.content {
  text-align: center;
  padding: 40px;
}

.error-code {
  font-size: 120px;
  font-weight: bold;
  color: #409eff;
  line-height: 1;
  margin-bottom: 20px;
  text-shadow: 0 0 20px rgba(64, 158, 255, 0.5);
}

.error-title {
  font-size: 32px;
  color: #ffffff;
  margin-bottom: 15px;
  font-weight: 500;
}

.error-message {
  font-size: 18px;
  color: #cccccc;
  margin-bottom: 10px;
}

.error-description {
  font-size: 14px;
  color: #999999;
  margin-bottom: 40px;
  line-height: 1.6;
}

.button-group {
  display: flex;
  gap: 15px;
  justify-content: center;
}
</style>
