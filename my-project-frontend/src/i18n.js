import { createI18n } from 'vue-i18n'
import zhCN from './locales/zh-CN.json'
import enUS from './locales/en-US.json'
import elementZhCN from 'element-plus/dist/locale/zh-cn.mjs'
import elementEnUS from 'element-plus/dist/locale/en.mjs'

const messages = {
  'zh-CN': {
    ...zhCN,
    el: elementZhCN.el
  },
  'en-US': {
    ...enUS,
    el: elementEnUS.el
  }
}

// 从本地存储获取语言设置，没有则使用浏览器语言或默认中文
const savedLanguage = localStorage.getItem('language')
const browserLanguage = navigator.language.includes('zh') ? 'zh-CN' : 'en-US'
const defaultLanguage = savedLanguage || browserLanguage || 'zh-CN'

const i18n = createI18n({
  legacy: false,
  locale: defaultLanguage,
  fallbackLocale: 'en-US',
  messages
})

export default i18n