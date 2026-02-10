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

 Date: 22/11/2025 10:31:09
*/

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ----------------------------
-- Table structure for attr_input_measure_weather
-- ----------------------------
DROP TABLE IF EXISTS `attr_input_measure_weather`;
CREATE TABLE `attr_input_measure_weather`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;
