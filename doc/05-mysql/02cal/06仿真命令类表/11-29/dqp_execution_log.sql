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

 Date: 22/11/2025 10:33:56
*/

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ----------------------------
-- Table structure for dqp_execution_log
-- ----------------------------
DROP TABLE IF EXISTS `dqp_execution_log`;
CREATE TABLE `dqp_execution_log`  (
  `id` int NOT NULL,
  `log_id` bigint UNSIGNED NOT NULL,
  `task_id` bigint UNSIGNED NOT NULL COMMENT '关联的任务ID',
  `step_name` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '执行步骤名称，如\"数据加载\"、\"去重处理\"',
  `step_status` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL,
  `start_time` datetime(3) NULL DEFAULT NULL COMMENT '步骤开始时间',
  `end_time` datetime(3) NULL DEFAULT NULL COMMENT '步骤结束时间',
  `duration_ms` int NULL DEFAULT NULL COMMENT '步骤耗时(毫秒)',
  `message` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NULL DEFAULT NULL COMMENT '步骤输出信息或错误详情',
  `curtime` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '本记录创建时间',
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_unicode_ci COMMENT = '预处理执行日志表' ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;
