<template>
  <el-select
    v-model="currentLanguage"
    size="small"
    style="width: 120px"
    @change="handleLanguageChange"
  >
    <el-option
      v-for="lang in languages"
      :key="lang.value"
      :label="lang.label"
      :value="lang.value"
    />
  </el-select>
</template>

<script setup>
import { ref, watch } from 'vue'
import { useI18n } from 'vue-i18n'
import { ElMessage } from 'element-plus'

const { locale } = useI18n()

const languages = ref([
  { value: 'zh-CN', label: '中文' },
  { value: 'en-US', label: 'English' }
])

const currentLanguage = ref(locale.value)

const handleLanguageChange = (val) => {
  locale.value = val
  localStorage.setItem('language', val)
  ElMessage.success(val === 'zh-CN' ? '语言切换成功' : 'Language changed')
}

// 监听语言变化同步Element Plus
watch(locale, (newVal) => {
  currentLanguage.value = newVal
})
</script>

<style scoped>
.el-select {
  margin-left: 20px;
}
</style>