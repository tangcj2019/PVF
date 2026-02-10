-- ========================================
-- 完整数据库初始化脚本
-- 数据库名: pvfforecast
-- 字符集: utf8mb4
-- ========================================

-- 创建数据库
CREATE DATABASE IF NOT EXISTS pvfforecast CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE pvfforecast;

-- ========================================
-- 1. 系统管理表 (sys_前缀)
-- ========================================

-- 用户表
CREATE TABLE IF NOT EXISTS sys_user (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) NOT NULL UNIQUE COMMENT '用户名',
    password VARCHAR(255) NOT NULL COMMENT '密码(BCrypt加密)',
    real_name VARCHAR(100) COMMENT '真实姓名',
    company VARCHAR(100) COMMENT '公司',
    role VARCHAR(20) NOT NULL DEFAULT 'user' COMMENT '角色: admin/user/guest',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='系统用户表';

-- 角色权限表
CREATE TABLE IF NOT EXISTS sys_role_permission (
    id INT AUTO_INCREMENT PRIMARY KEY,
    role VARCHAR(20) NOT NULL COMMENT '角色名称',
    permission VARCHAR(100) NOT NULL COMMENT '权限标识',
    description VARCHAR(255) COMMENT '权限描述',
    UNIQUE KEY uk_role_permission (role, permission)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='角色权限表';

-- 菜单表
CREATE TABLE IF NOT EXISTS sys_menu (
    id INT AUTO_INCREMENT PRIMARY KEY,
    parent_id INT DEFAULT 0 COMMENT '父菜单ID，0表示顶级菜单',
    menu_name VARCHAR(100) NOT NULL COMMENT '菜单名称',
    menu_path VARCHAR(255) COMMENT '菜单路径',
    icon VARCHAR(100) COMMENT '菜单图标',
    sort_order INT DEFAULT 0 COMMENT '排序',
    menu_type VARCHAR(20) DEFAULT 'menu' COMMENT '菜单类型: menu/button',
    permission VARCHAR(100) COMMENT '权限标识',
    visible TINYINT(1) DEFAULT 1 COMMENT '是否可见: 1是 0否',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='系统菜单表';

-- ========================================
-- 2. 场站管理表 (station_前缀)
-- ========================================

CREATE TABLE IF NOT EXISTS station_basic_info (
    station_id VARCHAR(50) PRIMARY KEY COMMENT '场站ID',
    station_name VARCHAR(100) NOT NULL COMMENT '场站名称',
    region VARCHAR(100) COMMENT '所属区域',
    capacity DECIMAL(10,2) COMMENT '装机容量(MW)',
    longitude DECIMAL(10,6) COMMENT '经度',
    latitude DECIMAL(10,6) COMMENT '纬度',
    address VARCHAR(255) COMMENT '地址',
    contact_person VARCHAR(50) COMMENT '联系人',
    contact_phone VARCHAR(20) COMMENT '联系电话',
    status VARCHAR(20) DEFAULT 'active' COMMENT '状态',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='场站基本信息表';

-- ========================================
-- 3. 配置文件表 (config_前缀)
-- ========================================

CREATE TABLE IF NOT EXISTS config_fmeteorandpower (
    id INT AUTO_INCREMENT PRIMARY KEY,
    station_id VARCHAR(50) NOT NULL COMMENT '场站ID',
    curtime DATETIME NOT NULL COMMENT '配置时间(15分钟整数倍)',
    config_data TEXT NOT NULL COMMENT '配置数据JSON',
    UNIQUE KEY uk_station_time (station_id, curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='气象功率配置表';

CREATE TABLE IF NOT EXISTS config_ftpdownloadfiles (
    id INT AUTO_INCREMENT PRIMARY KEY,
    station_id VARCHAR(50) NOT NULL COMMENT '场站ID',
    curtime DATETIME NOT NULL COMMENT '配置时间(15分钟整数倍)',
    config_data TEXT NOT NULL COMMENT '配置数据JSON',
    UNIQUE KEY uk_station_time (station_id, curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='FTP下载配置表';

CREATE TABLE IF NOT EXISTS config_https2sqltable (
    id INT AUTO_INCREMENT PRIMARY KEY,
    station_id VARCHAR(50) NOT NULL COMMENT '场站ID',
    curtime DATETIME NOT NULL COMMENT '配置时间(15分钟整数倍)',
    config_data TEXT NOT NULL COMMENT '配置数据JSON',
    UNIQUE KEY uk_station_time (station_id, curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='HTTP到SQL配置表';

-- ========================================
-- 4. 前端数据表 (front_前缀)
-- ========================================

-- 计算参数表
CREATE TABLE IF NOT EXISTS front_cal_paras (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL COMMENT '当前时间',
    station_id VARCHAR(50) COMMENT '场站ID',
    para_name VARCHAR(100) COMMENT '参数名称',
    para_value VARCHAR(255) COMMENT '参数值',
    description VARCHAR(255) COMMENT '描述'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='计算参数表';

-- 实测天气数据表
CREATE TABLE IF NOT EXISTS front_measure_weather (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL COMMENT '时间',
    station_id VARCHAR(50) COMMENT '场站ID',
    temperature DECIMAL(5,2) COMMENT '温度(℃)',
    humidity DECIMAL(5,2) COMMENT '湿度(%)',
    wind_speed DECIMAL(5,2) COMMENT '风速(m/s)',
    wind_direction DECIMAL(5,2) COMMENT '风向(度)',
    pressure DECIMAL(7,2) COMMENT '气压(hPa)',
    radiation DECIMAL(7,2) COMMENT '辐射(W/m²)',
    INDEX idx_time (curtime),
    INDEX idx_station (station_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='实测天气数据表';

-- 实测功率数据表
CREATE TABLE IF NOT EXISTS front_measure_power (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL COMMENT '时间',
    station_id VARCHAR(50) COMMENT '场站ID',
    active_power DECIMAL(10,2) COMMENT '有功功率(kW)',
    reactive_power DECIMAL(10,2) COMMENT '无功功率(kVar)',
    INDEX idx_time (curtime),
    INDEX idx_station (station_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='实测功率数据表';

-- 预测天气数据表
CREATE TABLE IF NOT EXISTS front_forecast_weather (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL COMMENT '预测时间',
    station_id VARCHAR(50) COMMENT '场站ID',
    temperature DECIMAL(5,2) COMMENT '温度(℃)',
    humidity DECIMAL(5,2) COMMENT '湿度(%)',
    wind_speed DECIMAL(5,2) COMMENT '风速(m/s)',
    wind_direction DECIMAL(5,2) COMMENT '风向(度)',
    pressure DECIMAL(7,2) COMMENT '气压(hPa)',
    radiation DECIMAL(7,2) COMMENT '辐射(W/m²)',
    INDEX idx_time (forecast_time),
    INDEX idx_station (station_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='预测天气数据表';

-- 超短期功率预测表
CREATE TABLE IF NOT EXISTS front_forecast_ultrashortpower (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL COMMENT '预测时间',
    station_id VARCHAR(50) COMMENT '场站ID',
    power DECIMAL(10,2) COMMENT '预测功率(kW)',
    INDEX idx_time (forecast_time),
    INDEX idx_station (station_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='超短期功率预测表';

-- 极端天气预测表
CREATE TABLE IF NOT EXISTS extreme_weather_forecast (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL COMMENT '预测时间',
    station_id VARCHAR(50) COMMENT '场站ID',
    weather_type VARCHAR(50) COMMENT '天气类型',
    severity INT COMMENT '严重程度',
    description TEXT COMMENT '描述',
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='极端天气预测表';

-- 极端天气实测表
CREATE TABLE IF NOT EXISTS extreme_weather_measure (
    id INT AUTO_INCREMENT PRIMARY KEY,
    measure_time DATETIME NOT NULL COMMENT '实测时间',
    station_id VARCHAR(50) COMMENT '场站ID',
    weather_type VARCHAR(50) COMMENT '天气类型',
    severity INT COMMENT '严重程度',
    description TEXT COMMENT '描述',
    INDEX idx_time (measure_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='极端天气实测表';

-- ========================================
-- 5. 评估数据表 (eval_前缀) - 按季节分表
-- ========================================

-- 春季实测功率评估表 (2月11日-5月31日)
CREATE TABLE IF NOT EXISTS eval_measure_power_spring_0211_0531 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 夏季实测功率评估表 (6月1日-9月1日)
CREATE TABLE IF NOT EXISTS eval_measure_power_summer_0601_0901 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 秋季实测功率评估表 (9月2日-11月25日)
CREATE TABLE IF NOT EXISTS eval_measure_power_autumn_0902_1125 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 冬季实测功率评估表 (11月26日-2月10日)
CREATE TABLE IF NOT EXISTS eval_measure_power_winter_1126_0210 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 春季实测天气评估表
CREATE TABLE IF NOT EXISTS eval_measure_weather_spring_0211_0531 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 夏季实测天气评估表
CREATE TABLE IF NOT EXISTS eval_measure_weather_summer_0601_0901 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 秋季实测天气评估表
CREATE TABLE IF NOT EXISTS eval_measure_weather_autumn_0902_1125 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 冬季实测天气评估表
CREATE TABLE IF NOT EXISTS eval_measure_weather_winter_1126_0210 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    curtime DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (curtime)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 春季预测天气评估表
CREATE TABLE IF NOT EXISTS eval_forecast_weather_spring_0211_0531 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 夏季预测天气评估表
CREATE TABLE IF NOT EXISTS eval_forecast_weather_summer_0601_0901 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 秋季预测天气评估表
CREATE TABLE IF NOT EXISTS eval_forecast_weather_autumn_0902_1125 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 冬季预测天气评估表
CREATE TABLE IF NOT EXISTS eval_forecast_weather_winter_1126_0210 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    radiation DECIMAL(7,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 系统A预测功率评估表(春夏秋冬)
CREATE TABLE IF NOT EXISTS eval_sysA_forecast_power_spring_0211_0531 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS eval_sysA_forecast_power_summer_0601_0901 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS eval_sysA_forecast_power_autumn_0902_1125 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS eval_sysA_forecast_power_winter_1126_0210 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 系统B预测功率评估表(春夏秋冬)
CREATE TABLE IF NOT EXISTS eval_sysB_forecast_power_spring_0211_0531 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS eval_sysB_forecast_power_summer_0601_0901 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS eval_sysB_forecast_power_autumn_0902_1125 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS eval_sysB_forecast_power_winter_1126_0210 (
    id INT AUTO_INCREMENT PRIMARY KEY,
    forecast_time DATETIME NOT NULL,
    station_id VARCHAR(50),
    power DECIMAL(10,2),
    INDEX idx_time (forecast_time)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ========================================
-- 6. 仿真平台表
-- ========================================

-- 仿真运行记录表
CREATE TABLE IF NOT EXISTS simulation_run (
    run_id VARCHAR(50) PRIMARY KEY,
    run_name VARCHAR(100),
    scenario_id VARCHAR(50),
    start_time DATETIME,
    end_time DATETIME,
    status VARCHAR(20) DEFAULT 'pending',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='仿真运行记录表';

-- 场景模板表
CREATE TABLE IF NOT EXISTS scenario_template (
    template_id VARCHAR(50) PRIMARY KEY,
    scenario_name VARCHAR(100),
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='场景模板表';

-- 场景参数表
CREATE TABLE IF NOT EXISTS scenario_parameter (
    param_id VARCHAR(50) PRIMARY KEY,
    template_id VARCHAR(50),
    param_name VARCHAR(100),
    param_value VARCHAR(255),
    FOREIGN KEY (template_id) REFERENCES scenario_template(template_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='场景参数表';

-- 事件类型表(三级分类)
CREATE TABLE IF NOT EXISTS event_type (
    type_id VARCHAR(50) PRIMARY KEY,
    parent_id VARCHAR(50),
    type_name VARCHAR(100),
    level INT COMMENT '层级: 1/2/3',
    description TEXT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='事件类型表';

-- 事件参数表
CREATE TABLE IF NOT EXISTS event_parameter (
    param_id VARCHAR(50) PRIMARY KEY,
    type_id VARCHAR(50),
    param_name VARCHAR(100),
    param_type VARCHAR(50),
    default_value VARCHAR(255),
    FOREIGN KEY (type_id) REFERENCES event_type(type_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='事件参数表';

-- 事件实例表
CREATE TABLE IF NOT EXISTS event_instance (
    instance_id VARCHAR(50) PRIMARY KEY,
    run_id VARCHAR(50),
    type_id VARCHAR(50),
    event_time DATETIME,
    parameters TEXT COMMENT 'JSON格式参数',
    FOREIGN KEY (run_id) REFERENCES simulation_run(run_id),
    FOREIGN KEY (type_id) REFERENCES event_type(type_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='事件实例表';

-- ========================================
-- 7. 初始化数据
-- ========================================

-- 插入默认管理员用户 (密码: admin123)
INSERT INTO sys_user (username, password, real_name, company, role) VALUES
('admin', '$2a$10$N.zmdr9k7uOCQb376NoUnuTJ8iAt6Z5EHsM8lE9lBOsl7iAt6Z5EH', 'sysadmin', 'sys', 'admin')
ON DUPLICATE KEY UPDATE username=username;

-- 插入默认角色权限
INSERT INTO sys_role_permission (role, permission, description) VALUES
('admin', 'ALL', '所有权限'),
('user', 'READ', '读取权限'),
('user', 'WRITE', '写入权限'),
('guest', 'READ', '只读权限')
ON DUPLICATE KEY UPDATE role=role;

-- 插入默认菜单
INSERT INTO sys_menu (id, parent_id, menu_name, menu_path, icon, sort_order) VALUES
(1, 0, '数据展示', NULL, 'DataLine', 1),
(2, 0, '调试平台', NULL, 'Tools', 2),
(3, 0, '仿真平台', NULL, 'Monitor', 3),
(4, 0, '系统设置', NULL, 'Setting', 4),
(11, 1, '超短期功率', '/data-display/ultra-short-power', NULL, 1),
(12, 1, '极端天气', '/data-display/extreme-weather', NULL, 2),
(21, 2, '调试步骤', '/debug/debug-steps', NULL, 1),
(22, 2, 'FTP下载', '/debug/ftp-download', NULL, 2),
(23, 2, 'HTTP获取', '/debug/http-fetch', NULL, 3),
(24, 2, '计算参数配置', '/debug/calc-paras-config', NULL, 4),
(31, 3, '系统对比', '/simulation/system-compare', NULL, 1),
(41, 4, '用户管理', '/system/user-management', NULL, 1),
(42, 4, '角色权限', '/system/role-permission', NULL, 2),
(43, 4, '菜单管理', '/system/menu-management', NULL, 3),
(44, 4, '场站设置', '/system/station-info', NULL, 4)
ON DUPLICATE KEY UPDATE id=id;

-- ========================================
-- 完成
-- ========================================
-- 数据库初始化完成！
-- 默认管理员账号: admin / admin123
