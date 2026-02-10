/*
 Navicat Premium Data Transfer

 Source Server         : 192.168.9.73
 Source Server Type    : MySQL
 Source Server Version : 80042
 Source Host           : 192.168.9.73:3306
 Source Schema         : pvfforecast

 Target Server Type    : MySQL
 Target Server Version : 80042
 File Encoding         : 65001

 Date: 30/06/2025 12:48:33
*/

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ----------------------------
-- Table structure for evaluateweather
-- ----------------------------
DROP TABLE IF EXISTS `evaluate_weather_month`;
CREATE TABLE `evaluate_weather_month`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `rmse` decimal(18, 2) NULL DEFAULT NULL,
  `mae` decimal(18, 2) NULL DEFAULT NULL,
  `correlation` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 3 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;
