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

 Date: 22/11/2025 10:28:50
*/

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ----------------------------
-- Table structure for measure_kjrl
-- ----------------------------
DROP TABLE IF EXISTS `measure_kjrl`;
CREATE TABLE `measure_kjrl`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT CURRENT_TIMESTAMP,
  `NBQ1capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ2capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ3capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ5capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ7capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;
