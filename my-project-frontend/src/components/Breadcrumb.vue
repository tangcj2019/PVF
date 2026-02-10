<template>
  <el-breadcrumb separator="/">
    <el-breadcrumb-item v-for="(item, index) in breadcrumbs" :key="index" :to="item.path">
      {{ item.meta.title || item.name }}
    </el-breadcrumb-item>
  </el-breadcrumb>
</template>

<script setup>
import { ref, watch } from 'vue'
import { useRoute } from 'vue-router'

const route = useRoute()
const breadcrumbs = ref([])

// 生成面包屑导航
const getBreadcrumbs = () => {
  const matched = route.matched.filter(item => item.meta && item.meta.title)
  
  // 如果没有匹配到路由，则返回首页
  if (!matched.length) {
    breadcrumbs.value = [
      {
        path: '/',
        name: 'Home',
        meta: { title: '全站主页' }
      }
    ]
    return
  }
  
  // 生成面包屑导航
  breadcrumbs.value = matched.map(item => {
    return {
      path: item.path,
      name: item.name,
      meta: item.meta
    }
  })
}

// 监听路由变化
watch(
  () => route.path,
  () => getBreadcrumbs(),
  { immediate: true }
)
</script>

<style scoped>
.el-breadcrumb {
  line-height: 60px;
}
</style>