// 引入createApp用于创建应用
import {createApp} from 'vue'
// 引入App根组件
import App from './App.vue'
// 引入路由器
import router from './router'
import 'element-plus/dist/index.css'
import axios from "axios";
axios.defaults.baseURL = 'http://localhost:8080/theme'


// 创建一个应用
const app = createApp(App)
// 使用路由器
app.use(router)
//提供全局的axios
app.provide('axios',axios)
// 挂载整个应用到app容器中
app.mount('#app')