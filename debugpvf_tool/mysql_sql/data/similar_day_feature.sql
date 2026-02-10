/*
 Navicat Premium Data Transfer

 Source Server         : 192.168.9.73
 Source Server Type    : MySQL
 Source Server Version : 80044
 Source Host           : 192.168.9.73:3306
 Source Schema         : pvfforecast

 Target Server Type    : MySQL
 Target Server Version : 80044
 File Encoding         : 65001

 Date: 13/01/2026 07:57:40
*/

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ----------------------------
-- Table structure for similar_day_feature
-- ----------------------------
DROP TABLE IF EXISTS `similar_day_feature`;
CREATE TABLE `similar_day_feature`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `target_date` date NOT NULL COMMENT '目标日期（待补/已有）',
  `station_id` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '电站ID',
  `day_of_year` int NULL DEFAULT NULL COMMENT '年内第几天(1-366)',
  `day_of_week` tinyint NULL DEFAULT NULL COMMENT '星期几(1-7)',
  `date_type` tinyint NULL DEFAULT NULL COMMENT '日期类型：1工作日,2周末,3节假日',
  `season` tinyint NULL DEFAULT NULL COMMENT '季节：1春,2夏,3秋,4冬',
  `month` tinyint NULL DEFAULT NULL COMMENT '月份(1-12)',
  `avg_radiation` decimal(10, 2) NULL DEFAULT NULL COMMENT '日均辐照度(W/m²)',
  `max_radiation` decimal(10, 2) NULL DEFAULT NULL COMMENT '日最大辐照度',
  `avg_temperature` decimal(6, 2) NULL DEFAULT NULL COMMENT '日均温度(℃)',
  `temp_range` decimal(6, 2) NULL DEFAULT NULL COMMENT '日温差',
  `weather_type` tinyint NULL DEFAULT NULL COMMENT '天气类型：1晴,2多云,3阴,4雨,5雪',
  `cloud_cover_avg` decimal(5, 2) NULL DEFAULT NULL COMMENT '平均云量(%)',
  `daily_energy` decimal(12, 2) NULL DEFAULT NULL COMMENT '日发电量(kWh)',
  `peak_power` decimal(10, 2) NULL DEFAULT NULL COMMENT '峰值功率(kW)',
  `capacity_factor` decimal(5, 4) NULL DEFAULT NULL COMMENT '容量因子',
  `feature_vector` json NULL COMMENT '归一化特征向量，用于相似度计算',
  `create_time` datetime NULL DEFAULT CURRENT_TIMESTAMP,
  `update_time` datetime NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`) USING BTREE,
  UNIQUE INDEX `uk_date_station`(`target_date`, `station_id`) USING BTREE,
  INDEX `idx_season`(`season`) USING BTREE,
  INDEX `idx_weather`(`weather_type`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '相似日特征库' ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;
