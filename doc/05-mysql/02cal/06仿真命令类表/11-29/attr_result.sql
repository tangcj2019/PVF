CREATE TABLE `attr_result` (
  `id` INT NOT NULL AUTO_INCREMENT,
  `curtime` DATETIME NOT NULL COMMENT '数据库表操作时间',
  `station_id` VARCHAR(50) NOT NULL COMMENT '站点名称',
  `scheme_type` VARCHAR(20) NOT NULL COMMENT '方案类型',
  `weather_error` DECIMAL(5,2) DEFAULT NULL COMMENT '气象层误差贡献(%)',
  `power_error` DECIMAL(5,2) DEFAULT NULL COMMENT '功率转换层误差贡献(%)',
  `dispatch_error` DECIMAL(5,2) DEFAULT NULL COMMENT '调度评估层误差贡献(%)',
  `total_error` DECIMAL(5,2) DEFAULT NULL COMMENT '总误差(%)',
  `optimization_suggestion` TEXT COMMENT '优化建议',
  PRIMARY KEY (`id`),
  INDEX `idx_station_scheme_time` (`station_id`, `scheme_type`, `curtime`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;