/*
 Navicat Premium Data Transfer

 Source Server         : 192.168.9.73
 Source Server Type    : MySQL
 Source Server Version : 80043
 Source Host           : 192.168.9.73:3306
 Source Schema         : pvfforecast

 Target Server Type    : MySQL
 Target Server Version : 80043
 File Encoding         : 65001

 Date: 02/11/2025 13:44:21
*/

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ----------------------------
-- Table structure for fit2_power
-- ----------------------------
DROP TABLE IF EXISTS `fit2_power`;
CREATE TABLE `fit2_power`  (
  `id` int NOT NULL AUTO_INCREMENT COMMENT '自增主键',
  `curtime` datetime NULL DEFAULT CURRENT_TIMESTAMP COMMENT '记录创建时间',
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '站点ID',
  `data_time` datetime NOT NULL COMMENT '数据时间（对应功率计算的时间点）',
  `airpressure_coef` double NULL DEFAULT NULL COMMENT '气压对功率的影响系数',
  `humidity_coef` double NULL DEFAULT NULL COMMENT '湿度对功率的影响系数',
  `radiation_coef` double NULL DEFAULT NULL COMMENT '辐射对功率的影响系数',
  `radiation_fz_coef` double NULL DEFAULT NULL COMMENT '辐射_fz对功率的影响系数',
  `scatter_coef` double NULL DEFAULT NULL COMMENT '散射对功率的影响系数',
  `temperature_coef` double NULL DEFAULT NULL COMMENT '温度对功率的影响系数',
  `winddirection_coef` double NULL DEFAULT NULL COMMENT '风向对功率的影响系数',
  `windspeed_coef` double NULL DEFAULT NULL COMMENT '风速对功率的影响系数',
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 2 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT = '预测气象与预测功率的影响系数表' ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;
