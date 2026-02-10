-- ============================================
-- 极端天气数据表设计
-- 创建日期：2026-02-05
-- 说明：用于处理台风、积雪、强降雨、扬沙、高温、雷暴、雾霾、大气能见度等极端天气数据
-- ============================================

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ============================================
-- 极端天气实测数据表
-- ============================================

DROP TABLE IF EXISTS `extreme_weather_measure`;
CREATE TABLE `extreme_weather_measure` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL COMMENT '数据时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  
  -- 基础气象数据
  `temperature` decimal(10,2) NULL DEFAULT NULL COMMENT '温度(°C)',
  `humidity` decimal(10,2) NULL DEFAULT NULL COMMENT '湿度(%)',
  `windspeed` decimal(10,2) NULL DEFAULT NULL COMMENT '风速(m/s)',
  `winddirection` decimal(10,2) NULL DEFAULT NULL COMMENT '风向(度)',
  `airpressure` decimal(10,2) NULL DEFAULT NULL COMMENT '气压(hPa)',
  `rainfall` decimal(10,2) NULL DEFAULT NULL COMMENT '降雨量(mm)',
  `visibility` decimal(10,2) NULL DEFAULT NULL COMMENT '能见度(km)',
  `pm25` decimal(10,2) NULL DEFAULT NULL COMMENT 'PM2.5浓度(μg/m³)',
  `pm10` decimal(10,2) NULL DEFAULT NULL COMMENT 'PM10浓度(μg/m³)',
  `snow_depth` decimal(10,2) NULL DEFAULT NULL COMMENT '积雪深度(cm)',
  `lightning_count` int NULL DEFAULT NULL COMMENT '雷击次数',
  
  -- 极端天气判定标准和状态
  `is_typhoon` tinyint(1) NULL DEFAULT 0 COMMENT '是否台风(风速≥32.7m/s)',
  `is_heavy_snow` tinyint(1) NULL DEFAULT 0 COMMENT '是否积雪(积雪深度≥5cm)',
  `is_heavy_rain` tinyint(1) NULL DEFAULT 0 COMMENT '是否强降雨(降雨量≥50mm/h)',
  `is_sandstorm` tinyint(1) NULL DEFAULT 0 COMMENT '是否扬沙(能见度≤1km且PM10≥500)',
  `is_high_temp` tinyint(1) NULL DEFAULT 0 COMMENT '是否高温(温度≥35°C)',
  `is_thunderstorm` tinyint(1) NULL DEFAULT 0 COMMENT '是否雷暴(雷击次数≥1)',
  `is_haze` tinyint(1) NULL DEFAULT 0 COMMENT '是否雾霾(PM2.5≥150)',
  `is_low_visibility` tinyint(1) NULL DEFAULT 0 COMMENT '是否低能见度(能见度≤0.5km)',
  
  -- 极端天气等级
  `weather_level` varchar(50) NULL DEFAULT NULL COMMENT '天气等级(轻微/中等/严重/极端)',
  `weather_type` varchar(100) NULL DEFAULT NULL COMMENT '主要天气类型',
  `weather_description` text NULL DEFAULT NULL COMMENT '天气描述',
  
  -- 对光伏发电的影响评估
  `power_impact_level` varchar(50) NULL DEFAULT NULL COMMENT '对发电影响等级(无影响/轻微/中等/严重)',
  `estimated_power_loss` decimal(10,2) NULL DEFAULT NULL COMMENT '预估功率损失(%)',
  
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`),
  KEY `idx_station_id` (`station_id`),
  KEY `idx_weather_type` (`weather_type`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '极端天气实测数据表';

-- ============================================
-- 极端天气预测数据表
-- ============================================

DROP TABLE IF EXISTS `extreme_weather_forecast`;
CREATE TABLE `extreme_weather_forecast` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  
  -- 预测气象数据
  `temperature` decimal(10,2) NULL DEFAULT NULL COMMENT '预测温度(°C)',
  `humidity` decimal(10,2) NULL DEFAULT NULL COMMENT '预测湿度(%)',
  `windspeed` decimal(10,2) NULL DEFAULT NULL COMMENT '预测风速(m/s)',
  `winddirection` decimal(10,2) NULL DEFAULT NULL COMMENT '预测风向(度)',
  `airpressure` decimal(10,2) NULL DEFAULT NULL COMMENT '预测气压(hPa)',
  `rainfall` decimal(10,2) NULL DEFAULT NULL COMMENT '预测降雨量(mm)',
  `visibility` decimal(10,2) NULL DEFAULT NULL COMMENT '预测能见度(km)',
  `pm25` decimal(10,2) NULL DEFAULT NULL COMMENT '预测PM2.5浓度(μg/m³)',
  `pm10` decimal(10,2) NULL DEFAULT NULL COMMENT '预测PM10浓度(μg/m³)',
  `snow_depth` decimal(10,2) NULL DEFAULT NULL COMMENT '预测积雪深度(cm)',
  
  -- 极端天气预测概率
  `typhoon_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '台风概率(%)',
  `heavy_snow_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '积雪概率(%)',
  `heavy_rain_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '强降雨概率(%)',
  `sandstorm_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '扬沙概率(%)',
  `high_temp_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '高温概率(%)',
  `thunderstorm_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '雷暴概率(%)',
  `haze_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '雾霾概率(%)',
  `low_visibility_probability` decimal(5,2) NULL DEFAULT NULL COMMENT '低能见度概率(%)',
  
  -- 预测结果
  `predicted_weather_type` varchar(100) NULL DEFAULT NULL COMMENT '预测主要天气类型',
  `predicted_weather_level` varchar(50) NULL DEFAULT NULL COMMENT '预测天气等级',
  `predicted_power_impact` decimal(10,2) NULL DEFAULT NULL COMMENT '预测功率影响(%)',
  
  PRIMARY KEY (`id`),
  KEY `idx_forecast_time` (`forecast_time`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '极端天气预测数据表';

-- ============================================
-- 极端天气标准配置表
-- ============================================

DROP TABLE IF EXISTS `extreme_weather_standards`;
CREATE TABLE `extreme_weather_standards` (
  `id` int NOT NULL AUTO_INCREMENT,
  `weather_type` varchar(50) NOT NULL COMMENT '天气类型',
  `parameter_name` varchar(50) NOT NULL COMMENT '参数名称',
  `threshold_value` decimal(10,2) NOT NULL COMMENT '阈值',
  `comparison_operator` varchar(10) NOT NULL COMMENT '比较操作符(>=, <=, =)',
  `level` varchar(20) NOT NULL COMMENT '等级(轻微/中等/严重/极端)',
  `description` text NULL DEFAULT NULL COMMENT '描述',
  `is_active` tinyint(1) DEFAULT 1 COMMENT '是否启用',
  `created_time` datetime DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
  `updated_time` datetime DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_weather_param_level` (`weather_type`, `parameter_name`, `level`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '极端天气判定标准配置表';

-- 插入极端天气判定标准数据
INSERT INTO `extreme_weather_standards` (`weather_type`, `parameter_name`, `threshold_value`, `comparison_operator`, `level`, `description`) VALUES
-- 台风标准
('typhoon', 'windspeed', 17.2, '>=', '轻微', '热带风暴级别'),
('typhoon', 'windspeed', 24.5, '>=', '中等', '强热带风暴级别'),
('typhoon', 'windspeed', 32.7, '>=', '严重', '台风级别'),
('typhoon', 'windspeed', 41.5, '>=', '极端', '强台风级别'),

-- 积雪标准
('heavy_snow', 'snow_depth', 2.0, '>=', '轻微', '轻度积雪'),
('heavy_snow', 'snow_depth', 5.0, '>=', '中等', '中度积雪'),
('heavy_snow', 'snow_depth', 10.0, '>=', '严重', '重度积雪'),
('heavy_snow', 'snow_depth', 20.0, '>=', '极端', '极重积雪'),

-- 强降雨标准
('heavy_rain', 'rainfall', 20.0, '>=', '轻微', '大雨'),
('heavy_rain', 'rainfall', 50.0, '>=', '中等', '暴雨'),
('heavy_rain', 'rainfall', 100.0, '>=', '严重', '大暴雨'),
('heavy_rain', 'rainfall', 250.0, '>=', '极端', '特大暴雨'),

-- 扬沙标准
('sandstorm', 'visibility', 10.0, '<=', '轻微', '浮尘'),
('sandstorm', 'visibility', 1.0, '<=', '中等', '扬沙'),
('sandstorm', 'visibility', 0.5, '<=', '严重', '沙尘暴'),
('sandstorm', 'visibility', 0.05, '<=', '极端', '强沙尘暴'),

-- 高温标准
('high_temp', 'temperature', 35.0, '>=', '轻微', '高温'),
('high_temp', 'temperature', 37.0, '>=', '中等', '酷热'),
('high_temp', 'temperature', 40.0, '>=', '严重', '极热'),
('high_temp', 'temperature', 45.0, '>=', '极端', '极端高温'),

-- 雷暴标准
('thunderstorm', 'lightning_count', 1, '>=', '轻微', '轻微雷暴'),
('thunderstorm', 'lightning_count', 5, '>=', '中等', '中等雷暴'),
('thunderstorm', 'lightning_count', 20, '>=', '严重', '强雷暴'),
('thunderstorm', 'lightning_count', 50, '>=', '极端', '极强雷暴'),

-- 雾霾标准
('haze', 'pm25', 75.0, '>=', '轻微', '轻度污染'),
('haze', 'pm25', 115.0, '>=', '中等', '中度污染'),
('haze', 'pm25', 150.0, '>=', '严重', '重度污染'),
('haze', 'pm25', 250.0, '>=', '极端', '严重污染'),

-- 低能见度标准
('low_visibility', 'visibility', 10.0, '<=', '轻微', '轻雾'),
('low_visibility', 'visibility', 1.0, '<=', '中等', '雾'),
('low_visibility', 'visibility', 0.5, '<=', '严重', '浓雾'),
('low_visibility', 'visibility', 0.05, '<=', '极端', '强浓雾');

SET FOREIGN_KEY_CHECKS = 1;

SELECT '✓ 极端天气数据表创建完成' AS '执行状态';