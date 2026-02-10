import request from '@/utils/request'

// 仿真对比曲线API接口
export const simulationComparisonApi = {
  // 查询对比数据
  queryComparisonData(params) {
    return request({
      url: '/api/simulation/comparison/query',
      method: 'post',
      data: params
    })
  },

  // 查询气象数据
  queryWeatherData(params) {
    return request({
      url: '/api/simulation/weather/query',
      method: 'get',
      params
    })
  },

  // 查询功率数据
  queryPowerData(params) {
    return request({
      url: '/api/simulation/power/query',
      method: 'get',
      params
    })
  },

  // 查询极端天气数据
  queryExtremeWeatherData(params) {
    return request({
      url: '/api/simulation/extreme-weather/query',
      method: 'get',
      params
    })
  },

  // 查询储能数据
  queryStorageData(params) {
    return request({
      url: '/api/simulation/storage/query',
      method: 'get',
      params
    })
  },

  // 计算评估指标
  calculateEvaluationMetrics(params) {
    return request({
      url: '/api/simulation/evaluation/calculate',
      method: 'post',
      data: params
    })
  },

  // 获取表配置
  getTableConfig() {
    return request({
      url: '/api/simulation/config/tables',
      method: 'get'
    })
  },

  // 获取电站列表
  getStationList() {
    return request({
      url: '/api/simulation/stations',
      method: 'get'
    })
  },

  // 获取储能系统列表
  getStorageSystemList() {
    return request({
      url: '/api/simulation/storage/systems',
      method: 'get'
    })
  },

  // 导出对比结果
  exportComparisonResults(params) {
    return request({
      url: '/api/simulation/comparison/export',
      method: 'post',
      data: params,
      responseType: 'blob'
    })
  }
}

// 数据处理工具函数
export const dataUtils = {
  // 时间序列数据格式化
  formatTimeSeriesData(data, timeField = 'time', valueField = 'value') {
    if (!Array.isArray(data)) return []
    
    return data.map(item => ({
      time: item[timeField],
      value: parseFloat(item[valueField]) || 0,
      ...item
    }))
  },

  // 统计指标计算
  calculateStatistics(actualData, predictedData) {
    if (!Array.isArray(actualData) || !Array.isArray(predictedData)) {
      return { rmse: 0, mae: 0, correlation: 0, accuracy: 0, qualification: 0 }
    }

    const n = Math.min(actualData.length, predictedData.length)
    if (n === 0) return { rmse: 0, mae: 0, correlation: 0, accuracy: 0, qualification: 0 }

    // 计算RMSE (均方根误差)
    let sumSquaredError = 0
    let sumAbsoluteError = 0
    
    for (let i = 0; i < n; i++) {
      const actual = parseFloat(actualData[i]) || 0
      const predicted = parseFloat(predictedData[i]) || 0
      const error = actual - predicted
      
      sumSquaredError += error * error
      sumAbsoluteError += Math.abs(error)
    }
    
    const rmse = Math.sqrt(sumSquaredError / n)
    const mae = sumAbsoluteError / n

    // 计算相关系数
    const actualMean = actualData.reduce((sum, val) => sum + (parseFloat(val) || 0), 0) / n
    const predictedMean = predictedData.reduce((sum, val) => sum + (parseFloat(val) || 0), 0) / n
    
    let numerator = 0
    let actualSumSquares = 0
    let predictedSumSquares = 0
    
    for (let i = 0; i < n; i++) {
      const actual = parseFloat(actualData[i]) || 0
      const predicted = parseFloat(predictedData[i]) || 0
      
      const actualDiff = actual - actualMean
      const predictedDiff = predicted - predictedMean
      
      numerator += actualDiff * predictedDiff
      actualSumSquares += actualDiff * actualDiff
      predictedSumSquares += predictedDiff * predictedDiff
    }
    
    const correlation = numerator / Math.sqrt(actualSumSquares * predictedSumSquares) || 0

    // 计算准确率和合格率 (假设误差在10%以内为准确，20%以内为合格)
    let accurateCount = 0
    let qualifiedCount = 0
    
    for (let i = 0; i < n; i++) {
      const actual = parseFloat(actualData[i]) || 0
      const predicted = parseFloat(predictedData[i]) || 0
      
      if (actual !== 0) {
        const errorRate = Math.abs((actual - predicted) / actual)
        if (errorRate <= 0.1) accurateCount++
        if (errorRate <= 0.2) qualifiedCount++
      }
    }
    
    const accuracy = (accurateCount / n) * 100
    const qualification = (qualifiedCount / n) * 100

    return {
      rmse: rmse.toFixed(2),
      mae: mae.toFixed(2),
      correlation: correlation.toFixed(3),
      accuracy: accuracy.toFixed(1),
      qualification: qualification.toFixed(1)
    }
  },

  // 数据插值处理
  interpolateData(data, valueField = 'value') {
    if (!Array.isArray(data) || data.length < 2) return data

    const result = [...data]
    
    for (let i = 1; i < result.length - 1; i++) {
      const current = parseFloat(result[i][valueField])
      
      if (isNaN(current) || current === null) {
        const prev = parseFloat(result[i - 1][valueField]) || 0
        const next = parseFloat(result[i + 1][valueField]) || 0
        result[i][valueField] = (prev + next) / 2
      }
    }
    
    return result
  },

  // 数据平滑处理
  smoothData(data, valueField = 'value', windowSize = 3) {
    if (!Array.isArray(data) || data.length < windowSize) return data

    const result = [...data]
    const halfWindow = Math.floor(windowSize / 2)
    
    for (let i = halfWindow; i < result.length - halfWindow; i++) {
      let sum = 0
      let count = 0
      
      for (let j = i - halfWindow; j <= i + halfWindow; j++) {
        const value = parseFloat(result[j][valueField])
        if (!isNaN(value)) {
          sum += value
          count++
        }
      }
      
      if (count > 0) {
        result[i][valueField] = sum / count
      }
    }
    
    return result
  },

  // 生成模拟数据 (用于开发测试)
  generateMockData(startTime, endTime, dataType = 'power') {
    const start = new Date(startTime)
    const end = new Date(endTime)
    const data = []
    
    const interval = 15 * 60 * 1000 // 15分钟间隔
    let current = new Date(start)
    
    while (current <= end) {
      const timeStr = current.toISOString().slice(0, 19).replace('T', ' ')
      
      let actualValue, predictedValue
      
      switch (dataType) {
        case 'power':
          actualValue = Math.random() * 1000 + 500
          predictedValue = actualValue * (0.9 + Math.random() * 0.2)
          break
        case 'temperature':
          actualValue = Math.random() * 20 + 10
          predictedValue = actualValue + (Math.random() - 0.5) * 4
          break
        case 'humidity':
          actualValue = Math.random() * 40 + 30
          predictedValue = actualValue + (Math.random() - 0.5) * 10
          break
        default:
          actualValue = Math.random() * 100
          predictedValue = actualValue * (0.8 + Math.random() * 0.4)
      }
      
      data.push({
        time: timeStr,
        actual: parseFloat(actualValue.toFixed(2)),
        predicted: parseFloat(predictedValue.toFixed(2))
      })
      
      current = new Date(current.getTime() + interval)
    }
    
    return data
  }
}

export default simulationComparisonApi