<template>
  <div class="about">
    <h1>关于页面</h1>
    <div class="card">
      <p>这是一个关于页面，用于展示项目信息。</p>
      <p>本项目是一个基于Vue 3的前端应用框架，集成了现代前端开发所需的各种工具和库。</p>
    </div>
    <div class="actions">
      <router-link to="/" class="btn">返回首页</router-link>
    </div>
  </div>
</template>

<script setup>
// 组件逻辑可以在这里编写
</script>

<style scoped>
.about {
  padding: 20px;
  max-width: 800px;
  margin: 0 auto;
}

h1 {
  color: var(--secondary-color);
  margin-bottom: 20px;
}

.actions {
  margin-top: 20px;
}
</style>