-- ============================================
-- 光伏预测对比实验 - 主执行脚本
-- 创建日期：2026-01-16
-- 说明：包含所有30张表的创建语句和数据验证
-- 使用方法：在Navicat中打开此文件，直接运行即可
-- ============================================

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ############################################
-- 第一部分：input_12 目录 - 输入数据表（12张）
-- ############################################

SELECT '========================================' AS '';
SELECT '第一部分：创建input_12输入数据表（12张）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 1.1 实测功率表（4张）
-- ============================================

-- 1. eval_measure_power_spring_0211_0531 - 春季实测功率
DROP TABLE IF EXISTS `eval_measure_power_spring_0211_0531`;
CREATE TABLE `eval_measure_power_spring_0211_0531` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `total_p` varchar(255) NULL DEFAULT NULL,
  `total_e` varchar(255) NULL DEFAULT NULL,
  `total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_p` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_p` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_CurrentTime_Power`(`curtime`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '春季实测功率表 2015-02-11~2015-05-31';

-- 2. eval_measure_power_summer_0601_0901 - 夏季实测功率
DROP TABLE IF EXISTS `eval_measure_power_summer_0601_0901`;
CREATE TABLE `eval_measure_power_summer_0601_0901` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `total_p` varchar(255) NULL DEFAULT NULL,
  `total_e` varchar(255) NULL DEFAULT NULL,
  `total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_p` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_p` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_CurrentTime_Power`(`curtime`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '夏季实测功率表 2015-06-01~2015-09-01';

-- 3. eval_measure_power_autumn_0902_1125 - 秋季实测功率
DROP TABLE IF EXISTS `eval_measure_power_autumn_0902_1125`;
CREATE TABLE `eval_measure_power_autumn_0902_1125` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `total_p` varchar(255) NULL DEFAULT NULL,
  `total_e` varchar(255) NULL DEFAULT NULL,
  `total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_p` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_p` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_CurrentTime_Power`(`curtime`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '秋季实测功率表 2015-09-02~2015-11-25';

-- 4. eval_measure_power_winter_1126_0210 - 冬季实测功率
DROP TABLE IF EXISTS `eval_measure_power_winter_1126_0210`;
CREATE TABLE `eval_measure_power_winter_1126_0210` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `total_p` varchar(255) NULL DEFAULT NULL,
  `total_e` varchar(255) NULL DEFAULT NULL,
  `total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ1_test_total_p` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_e` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_kjrl` varchar(255) NULL DEFAULT NULL,
  `NBQ2_test_total_p` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_CurrentTime_Power`(`curtime`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '冬季实测功率表 2015-11-26~2016-02-10';

SELECT '✓ 实测功率表（4张）创建完成' AS '执行状态';

-- ============================================
-- 1.2 实测气象表（4张）
-- ============================================

-- 5. eval_measure_weather_spring_0211_0531 - 春季实测气象
DROP TABLE IF EXISTS `eval_measure_weather_spring_0211_0531`;
CREATE TABLE `eval_measure_weather_spring_0211_0531` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `InverterTem` varchar(255) NULL DEFAULT NULL,
  `winddirection` varchar(255) NULL DEFAULT NULL,
  `radiation` varchar(255) NULL DEFAULT NULL,
  `BackTem` varchar(255) NULL DEFAULT NULL,
  `windspeed` varchar(255) NULL DEFAULT NULL,
  `Temperature` varchar(255) NULL DEFAULT NULL,
  `humidity` varchar(255) NULL DEFAULT NULL,
  `airpressure` varchar(255) NULL DEFAULT NULL,
  `RainFall` varchar(255) NULL DEFAULT NULL,
  `scatter` varchar(255) NULL DEFAULT NULL,
  `radiation_fz` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '春季实测气象表 2015-02-11~2015-05-31';

-- 6. eval_measure_weather_summer_0601_0901 - 夏季实测气象
DROP TABLE IF EXISTS `eval_measure_weather_summer_0601_0901`;
CREATE TABLE `eval_measure_weather_summer_0601_0901` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `InverterTem` varchar(255) NULL DEFAULT NULL,
  `winddirection` varchar(255) NULL DEFAULT NULL,
  `radiation` varchar(255) NULL DEFAULT NULL,
  `BackTem` varchar(255) NULL DEFAULT NULL,
  `windspeed` varchar(255) NULL DEFAULT NULL,
  `Temperature` varchar(255) NULL DEFAULT NULL,
  `humidity` varchar(255) NULL DEFAULT NULL,
  `airpressure` varchar(255) NULL DEFAULT NULL,
  `RainFall` varchar(255) NULL DEFAULT NULL,
  `scatter` varchar(255) NULL DEFAULT NULL,
  `radiation_fz` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '夏季实测气象表 2015-06-01~2015-09-01';

-- 7. eval_measure_weather_autumn_0902_1125 - 秋季实测气象
DROP TABLE IF EXISTS `eval_measure_weather_autumn_0902_1125`;
CREATE TABLE `eval_measure_weather_autumn_0902_1125` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `InverterTem` varchar(255) NULL DEFAULT NULL,
  `winddirection` varchar(255) NULL DEFAULT NULL,
  `radiation` varchar(255) NULL DEFAULT NULL,
  `BackTem` varchar(255) NULL DEFAULT NULL,
  `windspeed` varchar(255) NULL DEFAULT NULL,
  `Temperature` varchar(255) NULL DEFAULT NULL,
  `humidity` varchar(255) NULL DEFAULT NULL,
  `airpressure` varchar(255) NULL DEFAULT NULL,
  `RainFall` varchar(255) NULL DEFAULT NULL,
  `scatter` varchar(255) NULL DEFAULT NULL,
  `radiation_fz` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '秋季实测气象表 2015-09-02~2015-11-25';

-- 8. eval_measure_weather_winter_1126_0210 - 冬季实测气象
DROP TABLE IF EXISTS `eval_measure_weather_winter_1126_0210`;
CREATE TABLE `eval_measure_weather_winter_1126_0210` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `InverterTem` varchar(255) NULL DEFAULT NULL,
  `winddirection` varchar(255) NULL DEFAULT NULL,
  `radiation` varchar(255) NULL DEFAULT NULL,
  `BackTem` varchar(255) NULL DEFAULT NULL,
  `windspeed` varchar(255) NULL DEFAULT NULL,
  `Temperature` varchar(255) NULL DEFAULT NULL,
  `humidity` varchar(255) NULL DEFAULT NULL,
  `airpressure` varchar(255) NULL DEFAULT NULL,
  `RainFall` varchar(255) NULL DEFAULT NULL,
  `scatter` varchar(255) NULL DEFAULT NULL,
  `radiation_fz` varchar(255) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  KEY `idx_curtime` (`curtime`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '冬季实测气象表 2015-11-26~2016-02-10';

SELECT '✓ 实测气象表（4张）创建完成' AS '执行状态';

-- ============================================
-- 1.3 预测气象表（4张）
-- ============================================

-- 9. eval_forecast_weather_spring_0211_0531 - 春季预测气象
DROP TABLE IF EXISTS `eval_forecast_weather_spring_0211_0531`;
CREATE TABLE `eval_forecast_weather_spring_0211_0531` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `temperature` varchar(200) NULL DEFAULT NULL,
  `inverter_tem` varchar(200) NULL DEFAULT NULL,
  `airpressure` varchar(200) NULL DEFAULT NULL,
  `humidity` varchar(200) NULL DEFAULT NULL,
  `winddirection` varchar(200) NULL DEFAULT NULL,
  `windspeed` varchar(200) NULL DEFAULT NULL,
  `rainfall` varchar(200) NULL DEFAULT NULL,
  `cloudcover` varchar(200) NULL DEFAULT NULL,
  `radiation` varchar(200) NULL DEFAULT NULL,
  `radiation_coe1` varchar(200) NULL DEFAULT NULL,
  `weather_coe1` varchar(200) NULL DEFAULT NULL,
  `model_coe1` varchar(200) NULL DEFAULT NULL,
  `inuse_capacity` varchar(200) NULL DEFAULT NULL,
  `scatter` varchar(200) NULL DEFAULT NULL,
  `normalright` varchar(200) NULL DEFAULT NULL,
  `radiation_fz` varchar(200) NULL DEFAULT NULL,
  `station_id` varchar(200) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_forecast_data`(`forecast_time`, `data_time`) USING BTREE,
  KEY `idx_data_time` (`data_time`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '春季预测气象表 2015-02-11~2015-05-31';

-- 10. eval_forecast_weather_summer_0601_0901 - 夏季预测气象
DROP TABLE IF EXISTS `eval_forecast_weather_summer_0601_0901`;
CREATE TABLE `eval_forecast_weather_summer_0601_0901` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `temperature` varchar(200) NULL DEFAULT NULL,
  `inverter_tem` varchar(200) NULL DEFAULT NULL,
  `airpressure` varchar(200) NULL DEFAULT NULL,
  `humidity` varchar(200) NULL DEFAULT NULL,
  `winddirection` varchar(200) NULL DEFAULT NULL,
  `windspeed` varchar(200) NULL DEFAULT NULL,
  `rainfall` varchar(200) NULL DEFAULT NULL,
  `cloudcover` varchar(200) NULL DEFAULT NULL,
  `radiation` varchar(200) NULL DEFAULT NULL,
  `radiation_coe1` varchar(200) NULL DEFAULT NULL,
  `weather_coe1` varchar(200) NULL DEFAULT NULL,
  `model_coe1` varchar(200) NULL DEFAULT NULL,
  `inuse_capacity` varchar(200) NULL DEFAULT NULL,
  `scatter` varchar(200) NULL DEFAULT NULL,
  `normalright` varchar(200) NULL DEFAULT NULL,
  `radiation_fz` varchar(200) NULL DEFAULT NULL,
  `station_id` varchar(200) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_forecast_data`(`forecast_time`, `data_time`) USING BTREE,
  KEY `idx_data_time` (`data_time`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '夏季预测气象表 2015-06-01~2015-09-01';

-- 11. eval_forecast_weather_autumn_0902_1125 - 秋季预测气象
DROP TABLE IF EXISTS `eval_forecast_weather_autumn_0902_1125`;
CREATE TABLE `eval_forecast_weather_autumn_0902_1125` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `temperature` varchar(200) NULL DEFAULT NULL,
  `inverter_tem` varchar(200) NULL DEFAULT NULL,
  `airpressure` varchar(200) NULL DEFAULT NULL,
  `humidity` varchar(200) NULL DEFAULT NULL,
  `winddirection` varchar(200) NULL DEFAULT NULL,
  `windspeed` varchar(200) NULL DEFAULT NULL,
  `rainfall` varchar(200) NULL DEFAULT NULL,
  `cloudcover` varchar(200) NULL DEFAULT NULL,
  `radiation` varchar(200) NULL DEFAULT NULL,
  `radiation_coe1` varchar(200) NULL DEFAULT NULL,
  `weather_coe1` varchar(200) NULL DEFAULT NULL,
  `model_coe1` varchar(200) NULL DEFAULT NULL,
  `inuse_capacity` varchar(200) NULL DEFAULT NULL,
  `scatter` varchar(200) NULL DEFAULT NULL,
  `normalright` varchar(200) NULL DEFAULT NULL,
  `radiation_fz` varchar(200) NULL DEFAULT NULL,
  `station_id` varchar(200) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_forecast_data`(`forecast_time`, `data_time`) USING BTREE,
  KEY `idx_data_time` (`data_time`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '秋季预测气象表 2015-09-02~2015-11-25';

-- 12. eval_forecast_weather_winter_1126_0210 - 冬季预测气象
DROP TABLE IF EXISTS `eval_forecast_weather_winter_1126_0210`;
CREATE TABLE `eval_forecast_weather_winter_1126_0210` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `temperature` varchar(200) NULL DEFAULT NULL,
  `inverter_tem` varchar(200) NULL DEFAULT NULL,
  `airpressure` varchar(200) NULL DEFAULT NULL,
  `humidity` varchar(200) NULL DEFAULT NULL,
  `winddirection` varchar(200) NULL DEFAULT NULL,
  `windspeed` varchar(200) NULL DEFAULT NULL,
  `rainfall` varchar(200) NULL DEFAULT NULL,
  `cloudcover` varchar(200) NULL DEFAULT NULL,
  `radiation` varchar(200) NULL DEFAULT NULL,
  `radiation_coe1` varchar(200) NULL DEFAULT NULL,
  `weather_coe1` varchar(200) NULL DEFAULT NULL,
  `model_coe1` varchar(200) NULL DEFAULT NULL,
  `inuse_capacity` varchar(200) NULL DEFAULT NULL,
  `scatter` varchar(200) NULL DEFAULT NULL,
  `normalright` varchar(200) NULL DEFAULT NULL,
  `radiation_fz` varchar(200) NULL DEFAULT NULL,
  `station_id` varchar(200) NULL DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE INDEX `IX_forecast_data`(`forecast_time`, `data_time`) USING BTREE,
  KEY `idx_data_time` (`data_time`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '冬季预测气象表 2015-11-26~2016-02-10';

SELECT '✓ 预测气象表（4张）创建完成' AS '执行状态';
SELECT '✓ input_12 目录表全部创建完成（共12张）' AS '执行状态';

-- ############################################
-- 第二部分：output_forecast_power_8 目录 - 预测功率表（8张）
-- ############################################

SELECT '========================================' AS '';
SELECT '第二部分：创建output_forecast_power_8预测功率表（8张）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 2.1 系统A预测功率表（4张）
-- ============================================

-- 13. eval_sysA_forecast_power_spring_0211_0531 - 系统A春季预测功率
DROP TABLE IF EXISTS `eval_sysA_forecast_power_spring_0211_0531`;
CREATE TABLE `eval_sysA_forecast_power_spring_0211_0531` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A春季预测功率表 2015-02-11~2015-05-31';

-- 14. eval_sysA_forecast_power_summer_0601_0901 - 系统A夏季预测功率
DROP TABLE IF EXISTS `eval_sysA_forecast_power_summer_0601_0901`;
CREATE TABLE `eval_sysA_forecast_power_summer_0601_0901` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A夏季预测功率表 2015-06-01~2015-09-01';

-- 15. eval_sysA_forecast_power_autumn_0902_1125 - 系统A秋季预测功率
DROP TABLE IF EXISTS `eval_sysA_forecast_power_autumn_0902_1125`;
CREATE TABLE `eval_sysA_forecast_power_autumn_0902_1125` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A秋季预测功率表 2015-09-02~2015-11-25';

-- 16. eval_sysA_forecast_power_winter_1126_0210 - 系统A冬季预测功率
DROP TABLE IF EXISTS `eval_sysA_forecast_power_winter_1126_0210`;
CREATE TABLE `eval_sysA_forecast_power_winter_1126_0210` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A冬季预测功率表 2015-11-26~2016-02-10';

SELECT '✓ 系统A预测功率表（4张）创建完成' AS '执行状态';

-- ============================================
-- 2.2 系统B预测功率表（4张）
-- ============================================

-- 17. eval_sysB_forecast_power_spring_0211_0531 - 系统B春季预测功率
DROP TABLE IF EXISTS `eval_sysB_forecast_power_spring_0211_0531`;
CREATE TABLE `eval_sysB_forecast_power_spring_0211_0531` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B春季预测功率表 2015-02-11~2015-05-31';

-- 18. eval_sysB_forecast_power_summer_0601_0901 - 系统B夏季预测功率
DROP TABLE IF EXISTS `eval_sysB_forecast_power_summer_0601_0901`;
CREATE TABLE `eval_sysB_forecast_power_summer_0601_0901` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B夏季预测功率表 2015-06-01~2015-09-01';

-- 19. eval_sysB_forecast_power_autumn_0902_1125 - 系统B秋季预测功率
DROP TABLE IF EXISTS `eval_sysB_forecast_power_autumn_0902_1125`;
CREATE TABLE `eval_sysB_forecast_power_autumn_0902_1125` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B秋季预测功率表 2015-09-02~2015-11-25';

-- 20. eval_sysB_forecast_power_winter_1126_0210 - 系统B冬季预测功率
DROP TABLE IF EXISTS `eval_sysB_forecast_power_winter_1126_0210`;
CREATE TABLE `eval_sysB_forecast_power_winter_1126_0210` (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL COMMENT '预测发布时间',
  `data_time` datetime NULL DEFAULT NULL COMMENT '预测目标时间',
  `valuename` varchar(255) NULL DEFAULT NULL COMMENT '值名称',
  `powervalue` varchar(255) NULL DEFAULT NULL COMMENT '预测功率值',
  `powervalue_lowerlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率下限',
  `powervalue_upperlimit` varchar(255) NULL DEFAULT NULL COMMENT '功率上限',
  `station_id` varchar(255) NULL DEFAULT NULL COMMENT '电站ID',
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  PRIMARY KEY (`id`),
  KEY `idx_data_time` (`data_time`),
  KEY `idx_station_id` (`station_id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B冬季预测功率表 2015-11-26~2016-02-10';

SELECT '✓ 系统B预测功率表（4张）创建完成' AS '执行状态';
SELECT '✓ output_forecast_power_8 目录表全部创建完成（共8张）' AS '执行状态';

-- ############################################
-- 第三部分：output_evaluate_10 目录 - 评估结果表（10张）
-- ############################################

SELECT '========================================' AS '';
SELECT '第三部分：创建output_evaluate_10评估结果表（10张）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 3.1 系统A评估表（5张）
-- ============================================

-- 21. eval_sysA_evaluate_power_spring_0211_0531 - 系统A春季评估
DROP TABLE IF EXISTS `eval_sysA_evaluate_power_spring_0211_0531`;
CREATE TABLE `eval_sysA_evaluate_power_spring_0211_0531` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A春季功率评估表';

-- 22. eval_sysA_evaluate_power_summer_0601_0901 - 系统A夏季评估
DROP TABLE IF EXISTS `eval_sysA_evaluate_power_summer_0601_0901`;
CREATE TABLE `eval_sysA_evaluate_power_summer_0601_0901` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A夏季功率评估表';

-- 23. eval_sysA_evaluate_power_autumn_0902_1125 - 系统A秋季评估
DROP TABLE IF EXISTS `eval_sysA_evaluate_power_autumn_0902_1125`;
CREATE TABLE `eval_sysA_evaluate_power_autumn_0902_1125` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A秋季功率评估表';

-- 24. eval_sysA_evaluate_power_winter_1126_0210 - 系统A冬季评估
DROP TABLE IF EXISTS `eval_sysA_evaluate_power_winter_1126_0210`;
CREATE TABLE `eval_sysA_evaluate_power_winter_1126_0210` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A冬季功率评估表';

-- 25. eval_sysA_evaluate_power_yearly - 系统A全年评估
DROP TABLE IF EXISTS `eval_sysA_evaluate_power_yearly`;
CREATE TABLE `eval_sysA_evaluate_power_yearly` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `season` varchar(50) NULL DEFAULT NULL COMMENT '季节标识',
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysA' COMMENT '系统标识：eval_sysA=系统A',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统A全年功率评估表';

SELECT '✓ 系统A评估表（5张）创建完成' AS '执行状态';

-- ============================================
-- 3.2 系统B评估表（5张）
-- ============================================

-- 26. eval_sysB_evaluate_power_spring_0211_0531 - 系统B春季评估
DROP TABLE IF EXISTS `eval_sysB_evaluate_power_spring_0211_0531`;
CREATE TABLE `eval_sysB_evaluate_power_spring_0211_0531` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B春季功率评估表';

-- 27. eval_sysB_evaluate_power_summer_0601_0901 - 系统B夏季评估
DROP TABLE IF EXISTS `eval_sysB_evaluate_power_summer_0601_0901`;
CREATE TABLE `eval_sysB_evaluate_power_summer_0601_0901` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B夏季功率评估表';

-- 28. eval_sysB_evaluate_power_autumn_0902_1125 - 系统B秋季评估
DROP TABLE IF EXISTS `eval_sysB_evaluate_power_autumn_0902_1125`;
CREATE TABLE `eval_sysB_evaluate_power_autumn_0902_1125` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B秋季功率评估表';

-- 29. eval_sysB_evaluate_power_winter_1126_0210 - 系统B冬季评估
DROP TABLE IF EXISTS `eval_sysB_evaluate_power_winter_1126_0210`;
CREATE TABLE `eval_sysB_evaluate_power_winter_1126_0210` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B冬季功率评估表';

-- 30. eval_sysB_evaluate_power_yearly - 系统B全年评估
DROP TABLE IF EXISTS `eval_sysB_evaluate_power_yearly`;
CREATE TABLE `eval_sysB_evaluate_power_yearly` (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `start_datetime` varchar(250) NULL DEFAULT NULL,
  `end_datetime` varchar(255) NULL DEFAULT NULL,
  `season` varchar(50) NULL DEFAULT NULL COMMENT '季节标识',
  `completeness_rate` varchar(250) NULL DEFAULT NULL,
  `rmse_capacitybased` varchar(250) NULL DEFAULT NULL,
  `rmse_powerbased` varchar(250) NULL DEFAULT NULL,
  `mae` varchar(250) NULL DEFAULT NULL,
  `correlation_coefficient` varchar(250) NULL DEFAULT NULL,
  `accuracy_capacitybased` varchar(250) NULL DEFAULT NULL,
  `accuracy_powerbased` varchar(250) NULL DEFAULT NULL,
  `qualification_rate` varchar(250) NULL DEFAULT NULL,
  `noonpeak_accuracy` varchar(250) NULL DEFAULT NULL,
  `percentile95deviation_rate` varchar(250) NULL DEFAULT NULL,
  `annualenergy_accuracy` varchar(250) NULL DEFAULT NULL,
  `reliability` varchar(250) NULL DEFAULT NULL,
  `average_bandwidth` varchar(250) NULL DEFAULT NULL,
  `quantile_loss` varchar(250) NULL DEFAULT NULL,
  `station_id` varchar(255) NULL DEFAULT NULL,
  `system_id` varchar(50) NULL DEFAULT 'eval_sysB' COMMENT '系统标识：eval_sysB=系统B',
  `p_90cl` varchar(255) NULL DEFAULT NULL,
  `p_95cl` varchar(255) NULL DEFAULT NULL,
  `p_80cl` varchar(255) NULL DEFAULT NULL,
  `p_85cl` varchar(255) NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '系统B全年功率评估表';

SELECT '✓ 系统B评估表（5张）创建完成' AS '执行状态';
SELECT '✓ output_evaluate_10 目录表全部创建完成（共10张）' AS '执行状态';

SET FOREIGN_KEY_CHECKS = 1;

-- ############################################
-- 第四部分：数据验证
-- ############################################

SELECT '========================================' AS '';
SELECT '第四部分：数据验证' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 4.1 表数量验证
-- ============================================

SELECT '【检查1】各目录表数量统计' AS '检查项';

SELECT 'input_12' AS 目录, 
       (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
        AND (table_name LIKE 'eval_measure_power_%' OR table_name LIKE 'eval_measure_weather_%' 
             OR table_name LIKE 'eval_forecast_weather_%')) AS 实际数量,
       12 AS 期望数量,
       CASE WHEN (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
        AND (table_name LIKE 'eval_measure_power_%' OR table_name LIKE 'eval_measure_weather_%' 
             OR table_name LIKE 'eval_forecast_weather_%')) = 12 THEN '✓ 通过' ELSE '✗ 不通过' END AS 结果
UNION ALL
SELECT 'output_forecast_power_8',
       (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE()
         AND (table_name LIKE 'eval_sysA_forecast_power_%' OR table_name LIKE 'eval_sysB_forecast_power_%')),
       8,
       CASE WHEN (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE()
         AND (table_name LIKE 'eval_sysA_forecast_power_%' OR table_name LIKE 'eval_sysB_forecast_power_%')) = 8 THEN '✓ 通过' ELSE '✗ 不通过' END
UNION ALL
SELECT 'output_evaluate_10',
       (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE()
         AND (table_name LIKE 'eval_sysA_evaluate_power_%' OR table_name LIKE 'eval_sysB_evaluate_power_%')),
       10,
       CASE WHEN (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE()
         AND (table_name LIKE 'eval_sysA_evaluate_power_%' OR table_name LIKE 'eval_sysB_evaluate_power_%')) = 10 THEN '✓ 通过' ELSE '✗ 不通过' END;

-- ============================================
-- 4.2 input_12 表清单
-- ============================================

SELECT '【检查2】input_12 表清单（应有12张）' AS '检查项';

SELECT table_name AS 表名, table_comment AS 说明
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND (table_name LIKE 'eval_measure_power_%' 
     OR table_name LIKE 'eval_measure_weather_%' 
     OR table_name LIKE 'eval_forecast_weather_%')
ORDER BY table_name;

-- ============================================
-- 4.3 output_forecast_power_8 表清单
-- ============================================

SELECT '【检查3】output_forecast_power_8 表清单（应有8张）' AS '检查项';

SELECT table_name AS 表名, table_comment AS 说明
FROM information_schema.tables
WHERE table_schema = DATABASE()
AND (table_name LIKE 'eval_sysA_forecast_power_%' OR table_name LIKE 'eval_sysB_forecast_power_%')
ORDER BY table_name;

-- ============================================
-- 4.4 output_evaluate_10 表清单
-- ============================================

SELECT '【检查4】output_evaluate_10 表清单（应有10张）' AS '检查项';

SELECT table_name AS 表名, table_comment AS 说明
FROM information_schema.tables
WHERE table_schema = DATABASE()
AND (table_name LIKE 'eval_sysA_evaluate_power_%' OR table_name LIKE 'eval_sysB_evaluate_power_%')
ORDER BY table_name;

-- ============================================
-- 4.5 system_id字段检查
-- ============================================

SELECT '【检查5】system_id字段检查（预测功率表和评估表）' AS '检查项';

SELECT t.table_name AS 表名,
       CASE WHEN c.column_name IS NOT NULL THEN '✓ 有' ELSE '✗ 无' END AS system_id字段
FROM information_schema.tables t
LEFT JOIN information_schema.columns c
    ON t.table_name = c.table_name AND c.table_schema = t.table_schema AND c.column_name = 'system_id'
WHERE t.table_schema = DATABASE()
AND (t.table_name LIKE 'eval_sysA_forecast_power_%' OR t.table_name LIKE 'eval_sysB_forecast_power_%'
      OR t.table_name LIKE 'eval_sysA_evaluate_power_%' OR t.table_name LIKE 'eval_sysB_evaluate_power_%')
ORDER BY t.table_name;

-- ============================================
-- 4.6 各表记录数统计（建表后为空，仅确认表存在）
-- ============================================

SELECT '【检查6】各表记录数统计' AS '检查项';

SELECT 'eval_measure_power_spring_0211_0531' AS 表名, COUNT(*) AS 记录数 FROM eval_measure_power_spring_0211_0531
UNION ALL SELECT 'eval_measure_power_summer_0601_0901', COUNT(*) FROM eval_measure_power_summer_0601_0901
UNION ALL SELECT 'eval_measure_power_autumn_0902_1125', COUNT(*) FROM eval_measure_power_autumn_0902_1125
UNION ALL SELECT 'eval_measure_power_winter_1126_0210', COUNT(*) FROM eval_measure_power_winter_1126_0210
UNION ALL SELECT 'eval_measure_weather_spring_0211_0531', COUNT(*) FROM eval_measure_weather_spring_0211_0531
UNION ALL SELECT 'eval_measure_weather_summer_0601_0901', COUNT(*) FROM eval_measure_weather_summer_0601_0901
UNION ALL SELECT 'eval_measure_weather_autumn_0902_1125', COUNT(*) FROM eval_measure_weather_autumn_0902_1125
UNION ALL SELECT 'eval_measure_weather_winter_1126_0210', COUNT(*) FROM eval_measure_weather_winter_1126_0210
UNION ALL SELECT 'eval_forecast_weather_spring_0211_0531', COUNT(*) FROM eval_forecast_weather_spring_0211_0531
UNION ALL SELECT 'eval_forecast_weather_summer_0601_0901', COUNT(*) FROM eval_forecast_weather_summer_0601_0901
UNION ALL SELECT 'eval_forecast_weather_autumn_0902_1125', COUNT(*) FROM eval_forecast_weather_autumn_0902_1125
UNION ALL SELECT 'eval_forecast_weather_winter_1126_0210', COUNT(*) FROM eval_forecast_weather_winter_1126_0210
UNION ALL SELECT 'eval_sysA_forecast_power_spring_0211_0531', COUNT(*) FROM eval_sysA_forecast_power_spring_0211_0531
UNION ALL SELECT 'eval_sysA_forecast_power_summer_0601_0901', COUNT(*) FROM eval_sysA_forecast_power_summer_0601_0901
UNION ALL SELECT 'eval_sysA_forecast_power_autumn_0902_1125', COUNT(*) FROM eval_sysA_forecast_power_autumn_0902_1125
UNION ALL SELECT 'eval_sysA_forecast_power_winter_1126_0210', COUNT(*) FROM eval_sysA_forecast_power_winter_1126_0210
UNION ALL SELECT 'eval_sysB_forecast_power_spring_0211_0531', COUNT(*) FROM eval_sysB_forecast_power_spring_0211_0531
UNION ALL SELECT 'eval_sysB_forecast_power_summer_0601_0901', COUNT(*) FROM eval_sysB_forecast_power_summer_0601_0901
UNION ALL SELECT 'eval_sysB_forecast_power_autumn_0902_1125', COUNT(*) FROM eval_sysB_forecast_power_autumn_0902_1125
UNION ALL SELECT 'eval_sysB_forecast_power_winter_1126_0210', COUNT(*) FROM eval_sysB_forecast_power_winter_1126_0210
UNION ALL SELECT 'eval_sysA_evaluate_power_spring_0211_0531', COUNT(*) FROM eval_sysA_evaluate_power_spring_0211_0531
UNION ALL SELECT 'eval_sysA_evaluate_power_summer_0601_0901', COUNT(*) FROM eval_sysA_evaluate_power_summer_0601_0901
UNION ALL SELECT 'eval_sysA_evaluate_power_autumn_0902_1125', COUNT(*) FROM eval_sysA_evaluate_power_autumn_0902_1125
UNION ALL SELECT 'eval_sysA_evaluate_power_winter_1126_0210', COUNT(*) FROM eval_sysA_evaluate_power_winter_1126_0210
UNION ALL SELECT 'eval_sysA_evaluate_power_yearly', COUNT(*) FROM eval_sysA_evaluate_power_yearly
UNION ALL SELECT 'eval_sysB_evaluate_power_spring_0211_0531', COUNT(*) FROM eval_sysB_evaluate_power_spring_0211_0531
UNION ALL SELECT 'eval_sysB_evaluate_power_summer_0601_0901', COUNT(*) FROM eval_sysB_evaluate_power_summer_0601_0901
UNION ALL SELECT 'eval_sysB_evaluate_power_autumn_0902_1125', COUNT(*) FROM eval_sysB_evaluate_power_autumn_0902_1125
UNION ALL SELECT 'eval_sysB_evaluate_power_winter_1126_0210', COUNT(*) FROM eval_sysB_evaluate_power_winter_1126_0210
UNION ALL SELECT 'eval_sysB_evaluate_power_yearly', COUNT(*) FROM eval_sysB_evaluate_power_yearly;

-- ============================================
-- 完成
-- ============================================

SELECT '========================================' AS '';
SELECT '✓✓✓ 所有30张表创建完成！' AS '执行状态';
SELECT '========================================' AS '';

SELECT '表统计汇总：' AS '说明';
SELECT CONCAT('  input_12目录：12张（实测功率4张+实测气象4张+预测气象4张）') AS '明细'
UNION ALL SELECT '  output_forecast_power_8目录：8张（系统A预测功率4张+系统B预测功率4张）'
UNION ALL SELECT '  output_evaluate_10目录：10张（系统A评估5张+系统B评估5张）'
UNION ALL SELECT '  总计：30张表';

SELECT '下一步操作：' AS '说明';
SELECT '  1. 执行 data_compensation 目录下的数据补偿脚本导入数据' AS '步骤'
UNION ALL SELECT '  2. 执行数据验证脚本检查数据完整性'
UNION ALL SELECT '  3. 运行预测系统生成预测数据'
UNION ALL SELECT '  4. 执行评估对比';

