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

 Date: 22/11/2025 10:34:21
*/

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ----------------------------
-- Table structure for dqp_task_config
-- ----------------------------
DROP TABLE IF EXISTS `dqp_task_config`;
CREATE TABLE `dqp_task_config`  (
  `id` int NOT NULL,
  `task_id` bigint UNSIGNED NOT NULL COMMENT '任务唯一ID',
  `task_name` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务名称，便于识别',
  `station_id` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '待处理的站点ID',
  `table_name` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '待处理的表名',
  `start_time` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '数据处理的起始时间',
  `end_time` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '数据处理的结束时间',
  `config_json` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务配置详情',
  `status` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '待执行' COMMENT '任务状态',
  `created_by` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '任务创建者',
  `curtime` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '本记录创建时间',
  `updated_at` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '更新时间',
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_unicode_ci COMMENT = '预处理任务配置表' ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;
