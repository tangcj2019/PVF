-- ============================================
-- 储能系统数据表设计
-- 创建日期：2026-02-05
-- 说明：用于储能系统容量预测、可靠容量折算、定量分析、顶峰贡献等数据管理
-- ============================================

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ============================================
-- 储能系统基础信息表
-- ============================================

DROP TABLE IF EXISTS `energy_storage_info`;
CREATE TABLE `energy_storage_info` (
  `id` int NOT NULL AUTO_INCREMENT,
  `station_id` varchar(255) NOT NULL COMMENT '电站ID',
  `storage_id` varchar(255) NOT NULL COMMENT '储能系统ID',
  `storage_name` varchar(255) NULL DEFAULT NULL COMMENT '储能系统名称',
  `storage_type` varchar(50) NULL DEFAULT NULL COMMENT '储能类型(锂电池/钠电池/液流电池/压缩空气等)',
  `rated_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '额定容量(MWh)',
  `rated_power` decimal(12,2) NULL DEFAULT NULL COMMENT '额定功率(MW)',
  `max_charge_power` decimal(12,2) NULL DEFAULT NULL COMMENT '最大充电功率(MW)',
  `max_discharge_power` decimal(12,2) NULL DEFAULT NULL COMMENT '最大放电功率(MW)',
  `efficiency` decimal(5,2) NULL DEFAULT NULL COMMENT '系统效率(%)',
  `cycle_life` int NULL DEFAULT NULL COMMENT '循环寿命(次)',
  `installation_date` date NULL DEFAULT NULL COMMENT '安装日期',
  `manufacturer` varchar(255) NULL DEFAULT NULL COMMENT '制造商',
  `warranty_years` int NULL DEFAULT NULL COMMENT '质保年限',
  `status` varchar(20) DEFAULT 'active' COMMENT '状态(active/inactive/maintenance)',
  `created_time` datetime DEFAULT CURRENT_TIMESTAMP,
  `updated_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_storage_id` (`storage_id`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '储能系统基础信息表';

-- ============================================
-- 储能系统实测数据表
-- ============================================

DROP TABLE IF EXISTS `energy_storage_measure`;
CREATE TABLE `energy_storage_measure` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL COMMENT '数据时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `storage_id` varchar(255) NULL DEFAULT NULL COMMENT '储能系统ID',
  
  -- 基础运行数据
  `soc` decimal(5,2) NULL DEFAULT NULL COMMENT '荷电状态SOC(%)',
  `soh` decimal(5,2) NULL DEFAULT NULL COMMENT '健康状态SOH(%)',
  `voltage` decimal(10,2) NULL DEFAULT NULL COMMENT '电压(V)',
  `current` decimal(10,2) NULL DEFAULT NULL COMMENT '电流(A)',
  `active_power` decimal(12,2) NULL DEFAULT NULL COMMENT '有功功率(MW，正值放电，负值充电)',
  `reactive_power` decimal(12,2) NULL DEFAULT NULL COMMENT '无功功率(MVar)',
  `frequency` decimal(6,2) NULL DEFAULT NULL COMMENT '频率(Hz)',
  
  -- 温度数据
  `battery_temp_avg` decimal(6,2) NULL DEFAULT NULL COMMENT '电池平均温度(°C)',
  `battery_temp_max` decimal(6,2) NULL DEFAULT NULL COMMENT '电池最高温度(°C)',
  `battery_temp_min` decimal(6,2) NULL DEFAULT NULL COMMENT '电池最低温度(°C)',
  `ambient_temp` decimal(6,2) NULL DEFAULT NULL COMMENT '环境温度(°C)',
  
  -- 能量数据
  `charge_energy` decimal(12,2) NULL DEFAULT NULL COMMENT '累计充电量(MWh)',
  `discharge_energy` decimal(12,2) NULL DEFAULT NULL COMMENT '累计放电量(MWh)',
  `net_energy` decimal(12,2) NULL DEFAULT NULL COMMENT '净能量(MWh)',
  `available_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '可用容量(MWh)',
  `usable_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '可用容量(MWh)',
  
  -- 运行状态
  `operation_mode` varchar(20) NULL DEFAULT NULL COMMENT '运行模式(charge/discharge/standby/maintenance)',
  `charge_cycles` int NULL DEFAULT NULL COMMENT '充放电循环次数',
  `efficiency_realtime` decimal(5,2) NULL DEFAULT NULL COMMENT '实时效率(%)',
  
  -- 告警信息
  `alarm_level` varchar(20) NULL DEFAULT NULL COMMENT '告警等级(normal/warning/alarm/fault)',
  `alarm_code` varchar(50) NULL DEFAULT NULL COMMENT '告警代码',
  `alarm_description` text NULL DEFAULT NULL COMMENT '告警描述',
  
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`),
  KEY `idx_station_id` (`station_id`),
  KEY `idx_storage_id` (`storage_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '储能系统实测数据表';

-- ============================================
-- 储能容量预测表
-- ============================================

DROP TABLE IF EXISTS `energy_storage_capacity_forecast`;
CREATE TABLE `energy_storage_capacity_forecast` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `storage_id` varchar(255) NULL DEFAULT NULL COMMENT '储能系统ID',
  
  -- 容量预测
  `predicted_soc` decimal(5,2) NULL DEFAULT NULL COMMENT '预测SOC(%)',
  `predicted_available_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '预测可用容量(MWh)',
  `predicted_charge_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '预测可充电容量(MWh)',
  `predicted_discharge_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '预测可放电容量(MWh)',
  
  -- 功率预测
  `predicted_charge_power` decimal(12,2) NULL DEFAULT NULL COMMENT '预测充电功率(MW)',
  `predicted_discharge_power` decimal(12,2) NULL DEFAULT NULL COMMENT '预测放电功率(MW)',
  `predicted_max_charge_power` decimal(12,2) NULL DEFAULT NULL COMMENT '预测最大充电功率(MW)',
  `predicted_max_discharge_power` decimal(12,2) NULL DEFAULT NULL COMMENT '预测最大放电功率(MW)',
  
  -- 效率预测
  `predicted_efficiency` decimal(5,2) NULL DEFAULT NULL COMMENT '预测效率(%)',
  `predicted_round_trip_efficiency` decimal(5,2) NULL DEFAULT NULL COMMENT '预测往返效率(%)',
  
  -- 预测置信度
  `confidence_level` decimal(5,2) NULL DEFAULT NULL COMMENT '预测置信度(%)',
  `prediction_model` varchar(50) NULL DEFAULT NULL COMMENT '预测模型',
  
  PRIMARY KEY (`id`),
  KEY `idx_forecast_time` (`forecast_time`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`),
  KEY `idx_storage_id` (`storage_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '储能容量预测表';

-- ============================================
-- 储能可靠容量折算表
-- ============================================

DROP TABLE IF EXISTS `energy_storage_reliable_capacity`;
CREATE TABLE `energy_storage_reliable_capacity` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL COMMENT '计算时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `storage_id` varchar(255) NULL DEFAULT NULL COMMENT '储能系统ID',
  `calculation_period` varchar(20) NULL DEFAULT NULL COMMENT '计算周期(daily/monthly/yearly)',
  
  -- 可靠容量计算
  `nominal_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '额定容量(MWh)',
  `effective_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '有效容量(MWh)',
  `reliable_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '可靠容量(MWh)',
  `capacity_credit` decimal(5,2) NULL DEFAULT NULL COMMENT '容量可信度(%)',
  `availability_factor` decimal(5,2) NULL DEFAULT NULL COMMENT '可用系数(%)',
  
  -- 折算系数
  `degradation_factor` decimal(5,2) NULL DEFAULT NULL COMMENT '衰减系数(%)',
  `temperature_derating` decimal(5,2) NULL DEFAULT NULL COMMENT '温度折减系数(%)',
  `aging_factor` decimal(5,2) NULL DEFAULT NULL COMMENT '老化系数(%)',
  `maintenance_factor` decimal(5,2) NULL DEFAULT NULL COMMENT '维护系数(%)',
  
  -- 统计数据
  `total_cycles` int NULL DEFAULT NULL COMMENT '总循环次数',
  `average_depth_of_discharge` decimal(5,2) NULL DEFAULT NULL COMMENT '平均放电深度(%)',
  `capacity_fade_rate` decimal(8,4) NULL DEFAULT NULL COMMENT '容量衰减率(%/年)',
  
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`),
  KEY `idx_station_id` (`station_id`),
  KEY `idx_storage_id` (`storage_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '储能可靠容量折算表';

-- ============================================
-- 储能顶峰贡献分析表
-- ============================================

DROP TABLE IF EXISTS `energy_storage_peak_contribution`;
CREATE TABLE `energy_storage_peak_contribution` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL COMMENT '分析时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `storage_id` varchar(255) NULL DEFAULT NULL COMMENT '储能系统ID',
  `peak_period` varchar(50) NULL DEFAULT NULL COMMENT '峰值时段',
  
  -- 顶峰贡献数据
  `peak_demand` decimal(12,2) NULL DEFAULT NULL COMMENT '系统峰值需求(MW)',
  `storage_contribution` decimal(12,2) NULL DEFAULT NULL COMMENT '储能贡献功率(MW)',
  `contribution_ratio` decimal(5,2) NULL DEFAULT NULL COMMENT '贡献比例(%)',
  `peak_shaving_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '削峰容量(MW)',
  `valley_filling_capacity` decimal(12,2) NULL DEFAULT NULL COMMENT '填谷容量(MW)',
  
  -- 经济效益
  `peak_shaving_benefit` decimal(12,2) NULL DEFAULT NULL COMMENT '削峰收益(元)',
  `valley_filling_benefit` decimal(12,2) NULL DEFAULT NULL COMMENT '填谷收益(元)',
  `frequency_regulation_benefit` decimal(12,2) NULL DEFAULT NULL COMMENT '调频收益(元)',
  `total_benefit` decimal(12,2) NULL DEFAULT NULL COMMENT '总收益(元)',
  
  -- 性能指标
  `response_time` decimal(6,2) NULL DEFAULT NULL COMMENT '响应时间(秒)',
  `ramp_rate` decimal(10,2) NULL DEFAULT NULL COMMENT '爬坡速率(MW/min)',
  `duration` decimal(8,2) NULL DEFAULT NULL COMMENT '持续时间(小时)',
  
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`),
  KEY `idx_station_id` (`station_id`),
  KEY `idx_storage_id` (`storage_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '储能顶峰贡献分析表';

-- ============================================
-- 储能定量分析表
-- ============================================

DROP TABLE IF EXISTS `energy_storage_quantitative_analysis`;
CREATE TABLE `energy_storage_quantitative_analysis` (
  `id` int NOT NULL AUTO_INCREMENT,
  `analysis_time` datetime NULL DEFAULT NULL COMMENT '分析时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `storage_id` varchar(255) NULL DEFAULT NULL COMMENT '储能系统ID',
  `analysis_period` varchar(20) NULL DEFAULT NULL COMMENT '分析周期(hourly/daily/monthly/yearly)',
  
  -- 能量分析
  `total_charge_energy` decimal(12,2) NULL DEFAULT NULL COMMENT '总充电量(MWh)',
  `total_discharge_energy` decimal(12,2) NULL DEFAULT NULL COMMENT '总放电量(MWh)',
  `net_energy_throughput` decimal(12,2) NULL DEFAULT NULL COMMENT '净能量吞吐量(MWh)',
  `energy_efficiency` decimal(5,2) NULL DEFAULT NULL COMMENT '能量效率(%)',
  `round_trip_efficiency` decimal(5,2) NULL DEFAULT NULL COMMENT '往返效率(%)',
  
  -- 功率分析
  `max_charge_power_achieved` decimal(12,2) NULL DEFAULT NULL COMMENT '实际最大充电功率(MW)',
  `max_discharge_power_achieved` decimal(12,2) NULL DEFAULT NULL COMMENT '实际最大放电功率(MW)',
  `average_power` decimal(12,2) NULL DEFAULT NULL COMMENT '平均功率(MW)',
  `power_utilization_rate` decimal(5,2) NULL DEFAULT NULL COMMENT '功率利用率(%)',
  
  -- 容量分析
  `capacity_utilization_rate` decimal(5,2) NULL DEFAULT NULL COMMENT '容量利用率(%)',
  `average_soc` decimal(5,2) NULL DEFAULT NULL COMMENT '平均SOC(%)',
  `soc_range` decimal(5,2) NULL DEFAULT NULL COMMENT 'SOC变化范围(%)',
  `equivalent_full_cycles` decimal(8,2) NULL DEFAULT NULL COMMENT '等效满充放循环次数',
  
  -- 可靠性分析
  `availability` decimal(5,2) NULL DEFAULT NULL COMMENT '可用率(%)',
  `reliability` decimal(5,2) NULL DEFAULT NULL COMMENT '可靠性(%)',
  `mtbf` decimal(10,2) NULL DEFAULT NULL COMMENT '平均故障间隔时间(小时)',
  `mttr` decimal(8,2) NULL DEFAULT NULL COMMENT '平均修复时间(小时)',
  
  -- 经济性分析
  `operating_cost` decimal(12,2) NULL DEFAULT NULL COMMENT '运行成本(元)',
  `maintenance_cost` decimal(12,2) NULL DEFAULT NULL COMMENT '维护成本(元)',
  `revenue` decimal(12,2) NULL DEFAULT NULL COMMENT '收入(元)',
  `profit` decimal(12,2) NULL DEFAULT NULL COMMENT '利润(元)',
  `roi` decimal(5,2) NULL DEFAULT NULL COMMENT '投资回报率(%)',
  
  PRIMARY KEY (`id`),
  KEY `idx_analysis_time` (`analysis_time`),
  KEY `idx_station_id` (`station_id`),
  KEY `idx_storage_id` (`storage_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '储能定量分析表';

-- ============================================
-- 储能评估指标表
-- ============================================

DROP TABLE IF EXISTS `energy_storage_evaluation`;
CREATE TABLE `energy_storage_evaluation` (
  `id` int NOT NULL AUTO_INCREMENT,
  `evaluation_time` datetime NULL DEFAULT NULL COMMENT '评估时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `storage_id` varchar(255) NULL DEFAULT NULL COMMENT '储能系统ID',
  `evaluation_period` varchar(20) NULL DEFAULT NULL COMMENT '评估周期',
  
  -- 技术指标评估
  `capacity_retention_rate` decimal(5,2) NULL DEFAULT NULL COMMENT '容量保持率(%)',
  `energy_efficiency_score` decimal(5,2) NULL DEFAULT NULL COMMENT '能效评分',
  `response_performance_score` decimal(5,2) NULL DEFAULT NULL COMMENT '响应性能评分',
  `reliability_score` decimal(5,2) NULL DEFAULT NULL COMMENT '可靠性评分',
  
  -- 经济指标评估
  `cost_effectiveness_score` decimal(5,2) NULL DEFAULT NULL COMMENT '成本效益评分',
  `revenue_performance_score` decimal(5,2) NULL DEFAULT NULL COMMENT '收益表现评分',
  `payback_period` decimal(8,2) NULL DEFAULT NULL COMMENT '投资回收期(年)',
  `npv` decimal(15,2) NULL DEFAULT NULL COMMENT '净现值(元)',
  
  -- 环境指标评估
  `carbon_reduction` decimal(12,2) NULL DEFAULT NULL COMMENT '碳减排量(吨CO2)',
  `environmental_benefit_score` decimal(5,2) NULL DEFAULT NULL COMMENT '环境效益评分',
  
  -- 综合评估
  `overall_score` decimal(5,2) NULL DEFAULT NULL COMMENT '综合评分',
  `performance_grade` varchar(10) NULL DEFAULT NULL COMMENT '性能等级(A+/A/B+/B/C)',
  `recommendations` text NULL DEFAULT NULL COMMENT '改进建议',
  
  PRIMARY KEY (`id`),
  KEY `idx_evaluation_time` (`evaluation_time`),
  KEY `idx_station_id` (`station_id`),
  KEY `idx_storage_id` (`storage_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '储能评估指标表';

SET FOREIGN_KEY_CHECKS = 1;

SELECT '✓ 储能系统数据表创建完成' AS '执行状态';