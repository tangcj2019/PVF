import { createRouter, createWebHistory } from 'vue-router'
import { useAuthStore } from '../store/auth'

// 路由配置
const routes = [
  {
    path: '/login',
    name: 'Login',
    component: () => import('../views/login.vue'),
    meta: { requiresAuth: false }
  },
  {
    path: '/',
    component: () => import('../views/Layout.vue'),
    meta: { requiresAuth: true },
    children: [
      {
        path: '',
        name: 'Home',
        component: () => import('../views/Home.vue'),
        meta: { title: '全站主页' }
      },
      {
        path: 'power-prediction',
        name: 'PowerPrediction',
        component: () => import('../views/PowerPrediction.vue'),
        meta: { title: '功率预测超短期', requiresUser: true }
      },
      {
        path: 'measured-power',
        name: 'MeasuredPower',
        component: () => import('../views/MeasuredPower.vue'),
        meta: { title: '实测功率', requiresUser: true }
      },
      {
        path: 'irradiance-params',
        name: 'IrradianceParams',
        component: () => import('../views/IrradianceParams.vue'),
        meta: { title: '辐照度计算参数设置', requiresAdmin: true }
      },
      {
        path: 'power-params',
        name: 'PowerParams',
        component: () => import('../views/PowerParams.vue'),
        meta: { title: '功率计算参数设置', requiresAdmin: true }
      },
      {
        path: 'evaluation-params',
        name: 'EvaluationParams',
        component: () => import('../views/EvaluationParams.vue'),
        meta: { title: '评估计算参数设置', requiresAdmin: true }
      },
      // 数据展示模块
      {
        path: 'data-display/ultra-short-power',
        name: 'UltraShortPower',
        component: () => import('../views/data-display/UltraShortPower.vue'),
        meta: { title: '超短期功率监测和预测', requiresUser: true }
      },
      {
        path: 'data-display/short-power',
        name: 'ShortPower',
        component: () => import('../views/data-display/ShortPower.vue'),
        meta: { title: '短期功率监测和预测', requiresUser: true }
      },
      {
        path: 'data-display/weather',
        name: 'Weather',
        component: () => import('../views/data-display/Weather.vue'),
        meta: { title: '天气监测和预测', requiresUser: true }
      },
      {
        path: 'data-display/climate',
        name: 'Climate',
        component: () => import('../views/data-display/Climate.vue'),
        meta: { title: '气候监测和预测', requiresUser: true }
      },
      {
        path: 'data-display/solar-asset',
        name: 'SolarAsset',
        component: () => import('../views/data-display/SolarAsset.vue'),
        meta: { title: '太阳能资产可用数据', requiresUser: true }
      },
      {
        path: 'data-display/extreme-weather',
        name: 'ExtremeWeather',
        component: () => import('../views/data-display/ExtremeWeather.vue'),
        meta: { title: '高影响天气动态展示', requiresUser: true }
      },
      // 曲线展示
      {
        path: 'curves/ultra-short-power-prediction',
        name: 'UltraShortPowerPrediction',
        component: () => import('../views/curves/UltraShortPowerPrediction.vue'),
        meta: { title: '功率预测超短期', requiresUser: true }
      },
      {
        path: 'curves/short-power-prediction',
        name: 'ShortPowerPrediction',
        component: () => import('../views/curves/ShortPowerPrediction.vue'),
        meta: { title: '功率预测短期', requiresUser: true }
      },
      {
        path: 'curves/theoretical-power',
        name: 'TheoreticalPower',
        component: () => import('../views/curves/TheoreticalPower.vue'),
        meta: { title: '功率理论值', requiresUser: true }
      },
      {
        path: 'curves/power-generation',
        name: 'PowerGeneration',
        component: () => import('../views/curves/PowerGeneration.vue'),
        meta: { title: '发电量', requiresUser: true }
      },
      {
        path: 'curves/meteorological-measurement',
        name: 'MeteorologicalMeasurement',
        component: () => import('../views/curves/MeteorologicalMeasurement.vue'),
        meta: { title: '气象实测', requiresUser: true }
      },
      {
        path: 'curves/power-prediction-evaluation',
        name: 'PowerPredictionEvaluation',
        component: () => import('../views/curves/PowerPredictionEvaluation.vue'),
        meta: { title: '功率预测评估', requiresUser: true }
      },
      {
        path: 'curves/meteorological-prediction-evaluation',
        name: 'MeteorologicalPredictionEvaluation',
        component: () => import('../views/curves/MeteorologicalPredictionEvaluation.vue'),
        meta: { title: '气象预测评估', requiresUser: true }
      },
      {
        path: 'curves/data-comparison',
        name: 'DataComparison',
        component: () => import('../views/curves/DataComparison.vue'),
        meta: { title: '数据对比', requiresUser: true }
      },
      {
        path: 'curves/data-statistics',
        name: 'DataStatistics',
        component: () => import('../views/curves/DataStatistics.vue'),
        meta: { title: '数据统计', requiresUser: true }
      },
      {
        path: 'curves/ultra-short-power-prediction-2',
        name: 'UltraShortPowerPrediction2',
        component: () => import('../views/curves/UltraShortPowerPrediction.vue'),
        meta: { title: '功率预测超短期', requiresUser: true }
      },
      {
        path: 'curves/index-calculation',
        name: 'IndexCalculation',
        component: () => import('../views/curves/IndexCalculation.vue'),
        meta: { title: '指标计算', requiresUser: true }
      },
      // 仿真对比曲线
      {
        path: 'curves/simulation-comparison',
        name: 'SimulationComparisonChart',
        component: () => import('../views/curves/SimulationComparisonChart.vue'),
        meta: { title: '仿真对比曲线', requiresUser: true }
      },
      // 场站管理
      {
        path: 'stations/list',
        name: 'StationList',
        component: () => import('../views/stations/StationList.vue'),
        meta: { title: '场站列表', requiresUser: true }
      },
      {
        path: 'stations/info',
        name: 'StationInfo',
        component: () => import('../views/stations/StationInfo.vue'),
        meta: { title: '场站信息', requiresUser: true }
      },
      {
        path: 'stations/device',
        name: 'DeviceInfo',
        component: () => import('../views/stations/DeviceInfo.vue'),
        meta: { title: '设备信息', requiresUser: true }
      },
      // 系统管理
      {
        path: 'system/user',
        name: 'UserManagement',
        component: () => import('../views/system/UserManagement.vue'),
        meta: { title: '用户管理', requiresAdmin: true }
      },
      {
        path: 'system/role',
        name: 'RoleManagement',
        component: () => import('../views/system/RoleManagement.vue'),
        meta: { title: '角色管理', requiresAdmin: true }
      },
      {
        path: 'system/permission',
        name: 'RolePermission',
        component: () => import('../views/system/RolePermission.vue'),
        meta: { title: '角色权限配置', requiresAdmin: true }
      },
      {
        path: 'system/station',
        name: 'StationManagement',
        component: () => import('../views/system/StationManagement.vue'),
        meta: { title: '场站管理', requiresUser: true }
      },
      {
        path: '/403',
        name: 'Forbidden',
        component: () => import('../views/403.vue'),
        meta: { title: '访问被拒绝' }
      },
      // 菜单管理 (两种路径都支持)
      {
        path: 'settings/menu',
        name: 'MenuSettings',
        component: () => import('../views/system/MenuManagement.vue'),
        meta: { title: '菜单管理' }
      },
      {
        path: 'system/menu',
        name: 'MenuManagement',
        component: () => import('../views/system/MenuManagement.vue'),
        meta: { title: '菜单管理' }
      },
      {
        path: 'system-settings/database',
        name: 'DatabaseManage',
        component: () => import('../views/system/DatabaseManage.vue'),
        meta: { title: '数据库管理' }
      },
      {
        path: 'system/logs',
        name: 'LogManagement',
        component: () => import('../views/system/LogManagement.vue'),
        meta: { title: '日志管理', requiresAdmin: true },
        redirect: '/system/logs/system',
        children: [
          {
            path: 'startup',
            name: 'StartupLog',
            component: () => import('../views/system/logs/StartupLog.vue'),
            meta: { title: '开机设置日志', requiresAdmin: true }
          },
          {
            path: 'operation',
            name: 'OperationLog',
            component: () => import('../views/system/logs/OperationLog.vue'),
            meta: { title: '运维日志收集', requiresAdmin: true }
          },
          {
            path: 'py-param',
            name: 'PyParamLog',
            component: () => import('../views/system/logs/PyParamLog.vue'),
            meta: { title: 'py传参文件', requiresAdmin: true }
          },
          {
            path: 'communication',
            name: 'CommunicationLog',
            component: () => import('../views/system/logs/CommunicationLog.vue'),
            meta: { title: '通讯平台日志', requiresAdmin: true }
          },
          {
            path: 'system',
            name: 'SystemLog',
            component: () => import('../views/system/logs/SystemLog.vue'),
            meta: { title: '系统日志', requiresAdmin: true }
          },
          {
            path: 'calculation',
            name: 'CalculationLog',
            component: () => import('../views/system/logs/CalculationLog.vue'),
            meta: { title: '计算日志', requiresAdmin: true }
          },
          {
            path: 'storage',
            name: 'StorageLog',
            component: () => import('../views/system/logs/StorageLog.vue'),
            meta: { title: '入库日志', requiresAdmin: true }
          },
          {
            path: 'report',
            name: 'ReportLog',
            component: () => import('../views/system/logs/ReportLog.vue'),
            meta: { title: '上报日志', requiresAdmin: true }
          }
        ]
      },
      // 预测数据源设置 (两种路径都支持)
      {
        path: 'settings/prediction-data-source',
        name: 'PredictionDataSourceSettings',
        component: () => import('../views/prediction/PredictionDataSource.vue'),
        meta: { title: '预测数据源设置', requiresAdmin: true }
      },
      {
        path: 'prediction/data-source',
        name: 'PredictionDataSource',
        component: () => import('../views/prediction/PredictionDataSource.vue'),
        meta: { title: '预测数据源设置', requiresAdmin: true }
      },
      // 场站设置
      {
        path: 'settings/station',
        name: 'StationSettings',
        component: () => import('../views/stations/StationInfo.vue'),
        meta: { title: '场站设置', requiresAdmin: true }
      },
      // 场站开机设置
      {
        path: 'station/startup',
        name: 'StationStartup',
        component: () => import('../views/station/StationStartup.vue'),
        meta: { title: '场站开机设置', requiresAdmin: true }
      },
      // 运维管理路由
      {
        path: 'operations/custom-report',
        name: 'CustomReport',
        component: () => import('../views/operations/CustomReport.vue'),
        meta: { title: '自定义报表', requiresAdmin: true }
      },
      {
        path: 'operations/task',
        name: 'TaskManagement',
        component: () => import('../views/operations/TaskManagement.vue'),
        meta: { title: '任务管理', requiresAdmin: true }
      },
      {
        path: 'operations/config',
        name: 'ConfigManagement',
        component: () => import('../views/operations/ConfigManagement.vue'),
        meta: { title: '配置管理', requiresAdmin: true }
      },
      {
        path: 'operations/algorithm',
        name: 'AlgorithmInfo',
        component: () => import('../views/operations/AlgorithmInfo.vue'),
        meta: { title: '算法信息', requiresAdmin: true }
      },
      // 新增系统管理路由
      {
        path: 'system/version',
        name: 'VersionManagement',
        component: () => import('../views/system/VersionManagement.vue'),
        meta: { title: '版本管理', requiresAdmin: true }
      },
      {
        path: 'system/application',
        name: 'SystemApplication',
        component: () => import('../views/system/SystemApplication.vue'),
        meta: { title: '系统应用', requiresAdmin: true }
      },
      // 报表管理
      {
        path: 'report/management',
        name: 'ReportManagement',
        component: () => import('../views/report/ReportManagement.vue'),
        meta: { title: '报表管理', requiresUser: true }
      },
      // 上报管理
      {
        path: 'upload/settings',
        name: 'UploadSettings',
        component: () => import('../views/upload/UploadSettings.vue'),
        meta: { title: '上报设置', requiresUser: true }
      },
      {
        path: 'upload/auto',
        name: 'AutoUpload',
        component: () => import('../views/upload/AutoUpload.vue'),
        meta: { title: '自动上报', requiresUser: true }
      },
      {
        path: 'upload/manual',
        name: 'ManualUpload',
        component: () => import('../views/upload/ManualUpload.vue'),
        meta: { title: '手动上报', requiresUser: true }
      },
      // 告警管理
      {
        path: 'alarm/management',
        name: 'AlarmManagement',
        component: () => import('../views/alarm/AlarmManagement.vue'),
        meta: { title: '告警管理', requiresUser: true }
      },
      // 运维管理
      {
        path: 'operations/config',
        name: 'ConfigManagement',
        component: () => import('../views/operations/ConfigManagement.vue'),
        meta: { title: '配置管理', requiresAdmin: true }
      },
      {
        path: 'operations/algorithm',
        name: 'AlgorithmInfo',
        component: () => import('../views/operations/AlgorithmInfo.vue'),
        meta: { title: '算法信息', requiresAdmin: true }
      },
      // 调试配置模块
      {
        path: '/debug/steps',
        name: 'DebugSteps',
        component: () => import('../views/debug/DebugSteps.vue'),
        meta: { title: '调试步骤界面', requiresUser: true }
      },
      {
        path: '/debug/ftp-download',
        name: 'FtpDownload',
        component: () => import('../views/debug/FtpDownload.vue'),
        meta: { title: 'FTP下载', requiresUser: true }
      },
      {
        path: '/debug/http-fetch',
        name: 'HttpFetch',
        component: () => import('../views/debug/HttpFetch.vue'),
        meta: { title: 'HTTP获取', requiresUser: true }
      },
      {
        path: '/debug/calc-paras-config',
        name: 'CalcParasConfig',
        component: () => import('../views/debug/CalcParasConfig.vue'),
        meta: { title: '计算参数配置', requiresUser: true }
      },
      {
        path: '/debug/config-file-manager',
        name: 'ConfigFileManager',
        component: () => import('../views/debug/ConfigFileManager.vue'),
        meta: { title: '配置文件管理', requiresUser: true }
      },
      {
        path: '/debug/calc-forecast-weather',
        name: 'CalcForecastWeather',
        component: () => import('../views/debug/CalcForecastWeather.vue'),
        meta: { title: '计算-预测气象', requiresUser: true }
      },
      {
        path: '/debug/calc-used-weather',
        name: 'CalcUsedWeather',
        component: () => import('../views/debug/CalcUsedWeather.vue'),
        meta: { title: '计算-可用气象', requiresUser: true }
      },
      {
        path: '/debug/calc-evaluate-weather',
        name: 'CalcEvaluateWeather',
        component: () => import('../views/debug/CalcEvaluateWeather.vue'),
        meta: { title: '计算-评估气象', requiresUser: true }
      },
      {
        path: '/debug/calc-evaluate-power',
        name: 'CalcEvaluatePower',
        component: () => import('../views/debug/CalcEvaluatePower.vue'),
        meta: { title: '计算-评估功率', requiresUser: true }
      },
      {
        path: '/debug/calc-evaluate-index',
        name: 'CalcEvaluateIndex',
        component: () => import('../views/debug/CalcEvaluateIndex.vue'),
        meta: { title: '计算-评估指标', requiresUser: true }
      },
      {
        path: '/debug/dispatch-upload',
        name: 'DispatchUpload',
        component: () => import('../views/debug/DispatchUpload.vue'),
        meta: { title: '调度上传配置', requiresUser: true }
      },
      // 仿真平台模块
      {
        path: '/simulation/config-exec',
        name: 'SimConfigAndExec',
        component: () => import('../views/simulation/SimConfigAndExec.vue'),
        meta: { title: '仿真平台配置与执行', requiresUser: true }
      },
      {
        path: '/simulation/result-mng',
        name: 'SimResultAndMng',
        component: () => import('../views/simulation/SimResultAndMng.vue'),
        meta: { title: '仿真平台结果与管理', requiresUser: true }
      },
      {
        path: '/simulation/attr-compare',
        name: 'SimAttrAndCompare',
        component: () => import('../views/simulation/SimAttrAndCompare.vue'),
        meta: { title: '仿真平台归因与对比', requiresUser: true }
      },
      {
        path: '/simulation/db-check',
        name: 'SimDbCheck',
        component: () => import('../views/simulation/SimDbCheck.vue'),
        meta: { title: '仿真平台数据库表检查', requiresUser: true }
      },
      {
        path: '/simulation/system-compare',
        name: 'SystemCompare',
        component: () => import('../views/simulation/SystemCompare.vue'),
        meta: { title: '系统对比分析', requiresUser: true }
      },
      {
        path: '/simulation/execution',
        name: 'SimulationExecution',
        component: () => import('../views/simulation/SimulationExecution.vue'),
        meta: { title: '系统对比执行流程', requiresUser: true }
      },
      {
        path: 'test-page',
        name: 'TestPage',
        component: () => import('../views/TestPage.vue'),
        meta: { title: '测试页面' }
      }
    ]
  },
  {
    path: '/:pathMatch(.*)*',
    redirect: '/'
  }
]

const router = createRouter({
  history: createWebHistory(),
  routes
})

// 路由守卫
router.beforeEach((to, from, next) => {
  const authStore = useAuthStore()
  const requiresAuth = to.matched.some(record => record.meta.requiresAuth)
  const requiresAdmin = to.matched.some(record => record.meta.requiresAdmin)
  
  console.log('路由守卫 - 目标路径:', to.path)
  console.log('路由守卫 - 需要管理员权限:', requiresAdmin)
  console.log('路由守卫 - 是否管理员:', authStore.isAdmin)
  console.log('路由守卫 - 用户信息:', authStore.user)
  
  // 检查token是否过期
  const isTokenValid = authStore.token ? authStore.checkTokenExpiration() : false
  
  // 如果需要登录但未登录，重定向到登录页面
  if (requiresAuth && !authStore.isLoggedIn) {
    console.log('路由守卫 - 未登录，重定向到登录页')
    next({ name: 'Login', query: { redirect: to.fullPath } })
    return
  }
  
  // 如果需要管理员权限但不是管理员，重定向到首页
  if (requiresAdmin && !authStore.isAdmin) {
    console.log('路由守卫 - 无管理员权限，重定向到首页')
    next({ name: 'Home' })
    return
  }
  
  // 如果已登录但访问登录页，重定向到首页
  if (to.name === 'Login' && authStore.isLoggedIn) {
    next({ name: 'Home' })
    return
  }
  
  console.log('路由守卫 - 允许访问')
  next()
})

export default router