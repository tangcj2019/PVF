<template>
  <div class="config-manager">
    <el-card>
      <template #header>
        <div class="header">
          <span>配置文件管理</span>
          <el-select v-model="selectedStation" placeholder="选择场站" style="width: 200px">
            <el-option label="ST001" value="ST001" />
            <el-option label="ST002" value="ST002" />
            <el-option label="ST003" value="ST003" />
          </el-select>
        </div>
      </template>
      
      <el-tabs v-model="activeTab">
        <!-- 气象功率配置 -->
        <el-tab-pane label="气象功率配置" name="fmeteorandpower">
          <el-form :model="config1" label-width="200px" size="small">
            <el-divider content-position="left">数据库配置</el-divider>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_dbhost"><el-input v-model="config1.m_dbhost" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_dbport"><el-input v-model="config1.m_dbport" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_dbuser"><el-input v-model="config1.m_dbuser" /></el-form-item></el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_dbpassword"><el-input v-model="config1.m_dbpassword" type="password" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_dbname"><el-input v-model="config1.m_dbname" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_freq"><el-input v-model="config1.m_freq" /></el-form-item></el-col>
            </el-row>
            
            <el-divider content-position="left">光照计算参数</el-divider>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_cal_ill_m_longitude"><el-input v-model="config1.m_cal_ill_m_longitude" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_cal_ill_m_φ"><el-input v-model="config1['m_cal_ill_m_φ']" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_cal_ill_m_pvmoduleβ"><el-input v-model="config1['m_cal_ill_m_pvmoduleβ']" /></el-form-item></el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_cal_ill_m_pvmoduleγ"><el-input v-model="config1['m_cal_ill_m_pvmoduleγ']" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_cal_ill_m_ai"><el-input v-model="config1.m_cal_ill_m_ai" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_cal_ill_m_bif"><el-input v-model="config1.m_cal_ill_m_bif" /></el-form-item></el-col>
            </el-row>
            
            <el-divider content-position="left">功率计算参数</el-divider>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_cal_power_m_count"><el-input v-model="config1.m_cal_power_DEFAULT_INI_m_count" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_cal_power_aging_loss"><el-input v-model="config1.m_cal_power_DEFAULT_AGING_LOSS" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_cal_power_dust_loss"><el-input v-model="config1.m_cal_power_DEFAULT_DUST_LOSS" /></el-form-item></el-col>
            </el-row>
            
            <el-row style="margin-top: 20px">
              <el-col :span="24" style="text-align: right">
                <el-button @click="saveConfig('fmeteorandpower')" type="primary">保存配置</el-button>
                <el-button @click="exportConfig('fmeteorandpower')">导出文件</el-button>
              </el-col>
            </el-row>
          </el-form>
        </el-tab-pane>
        
        <!-- FTP下载配置 -->
        <el-tab-pane label="FTP下载配置" name="ftpdownloadfiles">
          <el-form :model="config2" label-width="200px" size="small">
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_ftpserver"><el-input v-model="config2.m_ftpserver" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_ftpport"><el-input v-model="config2.m_ftpport" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_ftpuser"><el-input v-model="config2.m_ftpuser" /></el-form-item></el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_ftppassword"><el-input v-model="config2.m_ftppassword" type="password" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_filePrefix"><el-input v-model="config2.m_filePrefix" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_fileSuffix"><el-input v-model="config2.m_fileSuffix" /></el-form-item></el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="12"><el-form-item label="m_downloadDir"><el-input v-model="config2.m_downloadDir" /></el-form-item></el-col>
              <el-col :span="6"><el-form-item label="m_scanHour"><el-input v-model="config2.m_scanHour" /></el-form-item></el-col>
              <el-col :span="6"><el-form-item label="m_scanMinute"><el-input v-model="config2.m_scanMinute" /></el-form-item></el-col>
            </el-row>
            
            <el-row style="margin-top: 20px">
              <el-col :span="24" style="text-align: right">
                <el-button @click="saveConfig('ftpdownloadfiles')" type="primary">保存配置</el-button>
                <el-button @click="exportConfig('ftpdownloadfiles')">导出文件</el-button>
              </el-col>
            </el-row>
          </el-form>
        </el-tab-pane>
        
        <!-- HTTP配置 -->
        <el-tab-pane label="HTTP到SQL配置" name="https2sqltable">
          <el-form :model="config3" label-width="200px" size="small">
            <el-divider content-position="left">数据库配置</el-divider>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_dbhost"><el-input v-model="config3.m_dbhost" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_dbport"><el-input v-model="config3.m_dbport" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_dbuser"><el-input v-model="config3.m_dbuser" /></el-form-item></el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="8"><el-form-item label="m_dbpassword"><el-input v-model="config3.m_dbpassword" type="password" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_dbname"><el-input v-model="config3.m_dbname" /></el-form-item></el-col>
              <el-col :span="8"><el-form-item label="m_freq"><el-input v-model="config3.m_freq" /></el-form-item></el-col>
            </el-row>
            
            <el-divider content-position="left">URL配置</el-divider>
            <el-row :gutter="20">
              <el-col :span="24"><el-form-item label="m_url_nbqzts"><el-input v-model="config3.m_url_nbqzts" /></el-form-item></el-col>
            </el-row>
            <el-row :gutter="20">
              <el-col :span="24"><el-form-item label="m_url_weathers"><el-input v-model="config3.m_url_weathers" /></el-form-item></el-col>
            </el-row>
            
            <el-row style="margin-top: 20px">
              <el-col :span="24" style="text-align: right">
                <el-button @click="saveConfig('https2sqltable')" type="primary">保存配置</el-button>
                <el-button @click="exportConfig('https2sqltable')">导出文件</el-button>
              </el-col>
            </el-row>
          </el-form>
        </el-tab-pane>
      </el-tabs>
    </el-card>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
import request from '@/utils/request'

const activeTab = ref('fmeteorandpower')
const selectedStation = ref('ST001')

const config1 = ref({
  m_dbhost: '192.168.9.73',
  m_dbport: '3306',
  m_dbuser: 'root',
  m_dbpassword: 'INT@4001093999',
  m_dbname: 'pvfforecast',
  m_freq: '60',
  m_cal_ill_m_longitude: '117.32',
  'm_cal_ill_m_φ': '33.29',
  'm_cal_ill_m_pvmoduleβ': '25',
  'm_cal_ill_m_pvmoduleγ': '0',
  m_cal_ill_m_ai: '0.4237',
  m_cal_ill_m_bif: '0.5055',
  m_cal_power_DEFAULT_INI_m_count: '10000',
  m_cal_power_DEFAULT_AGING_LOSS: '0.05',
  m_cal_power_DEFAULT_DUST_LOSS: '0.03'
})

const config2 = ref({
  m_ftpserver: '192.168.9.58',
  m_ftpport: '21',
  m_ftpuser: 'int',
  m_ftppassword: 'int',
  m_filePrefix: 'INTDYTH-sun-',
  m_fileSuffix: '20.txt',
  m_downloadDir: '/work/int/QScadaL1.10.2.1/download/',
  m_scanHour: '20',
  m_scanMinute: '0'
})

const config3 = ref({
  m_dbhost: '192.168.9.73',
  m_dbport: '3306',
  m_dbuser: 'root',
  m_dbpassword: 'INT@4001093999',
  m_dbname: 'pvfforecast',
  m_freq: '60',
  m_url_nbqzts: 'http://192.168.9.162:8081/middle_ground/ied-variable-list/queryAllVariableData?siteld=18&deviceType=NBQ',
  m_url_weathers: 'http://192.168.9.162:8081/middle_ground/ied-variable-list/queryAllVariableData?siteId=18&deviceType=QXZ'
})

const saveConfig = async (configType) => {
  if (!selectedStation.value) {
    ElMessage.warning('请选择场站')
    return
  }
  
  try {
    let configData = {}
    if (configType === 'fmeteorandpower') configData = config1.value
    else if (configType === 'ftpdownloadfiles') configData = config2.value
    else if (configType === 'https2sqltable') configData = config3.value
    
    const res = await request.post('/api/config/save', {
      stationId: selectedStation.value,
      configType: configType,
      configData: configData
    })
    
    if (res.success) {
      ElMessage.success('保存成功')
    } else {
      ElMessage.error(res.message || '保存失败')
    }
  } catch (error) {
    ElMessage.error('保存失败')
  }
}

const exportConfig = (configType) => {
  if (!selectedStation.value) {
    ElMessage.warning('请选择场站')
    return
  }
  window.open(`/api/config/export/${configType}?stationId=${selectedStation.value}`, '_blank')
  ElMessage.success('导出成功')
}
</script>

<style scoped>
.config-manager { padding: 20px; background-color: #0a1929; min-height: 100vh; }
.header { display: flex; justify-content: space-between; align-items: center; }
:deep(.el-card) { background-color: #0a1929; border-color: #1e3a5f; }
:deep(.el-card__header) { background-color: #0a1929; border-bottom-color: #1e3a5f; color: #ffffff; }
:deep(.el-tabs__item) { color: #999; }
:deep(.el-tabs__item.is-active) { color: #1976d2; }
:deep(.el-tabs__nav-wrap::after) { background-color: #1e3a5f; }
:deep(.el-tabs__active-bar) { background-color: #1976d2; }
:deep(.el-form-item__label) { color: #ffffff; }
:deep(.el-input__wrapper) { background-color: #1e3a5f; box-shadow: 0 0 0 1px #1e3a5f inset; }
:deep(.el-input__inner) { background-color: #1e3a5f; color: #ffffff; }
:deep(.el-divider__text) { background-color: #0a1929; color: #1976d2; }
:deep(.el-button--primary) { background-color: #1976d2; border-color: #1976d2; }
</style>
