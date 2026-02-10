<template>
  <div class="app-container">
    <el-container>
      <el-header>
        <div class="header-content">
          <h1>{{ $t('app.title') }}</h1>
          <div class="header-actions">
            <LocaleSwitch />
          </div>
        </div>
      </el-header>
      <el-main>
        <router-view />
      </el-main>
    </el-container>
  </div>
</template>

<script setup>
import LocaleSwitch from '@/components/LocaleSwitch.vue'
</script>

<style scoped>
.app-container {
  height: 100vh;
  width: 100vw;
}

.el-header {
  background-color: #409EFF;
  color: white;
  display: flex;
  align-items: center;
  padding: 0 20px;
}

.header-content {
  width: 100%;
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.el-main {
  padding: 20px;
}
</style>