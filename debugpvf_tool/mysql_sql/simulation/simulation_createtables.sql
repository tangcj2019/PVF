-- ============================================
-- 光伏功率预测仿真系统 - 融合架构数据库
-- 文件1：核心表结构定义
-- ============================================

-- 删除已存在的表（按依赖关系倒序）
DROP TABLE IF EXISTS simulation_reports;
DROP TABLE IF EXISTS event_logs;
DROP TABLE IF EXISTS event_instances;
DROP TABLE IF EXISTS simulation_runs;
DROP TABLE IF EXISTS scenario_event_mapping;
DROP TABLE IF EXISTS scenario_parameters;
DROP TABLE IF EXISTS scenario_templates;
DROP TABLE IF EXISTS event_parameters;
DROP TABLE IF EXISTS event_types;
DROP TABLE IF EXISTS power_stations;
DROP TABLE IF EXISTS power_data;
DROP TABLE IF EXISTS simulation_records;

-- ============================================
-- 1. 基础配置表
-- ============================================

-- 电站信息表
CREATE TABLE power_stations (
    station_id VARCHAR(50) PRIMARY KEY,
    station_name VARCHAR(200) NOT NULL,
    capacity FLOAT COMMENT '装机容量(MW)',
    location VARCHAR(200),
    latitude FLOAT,
    longitude FLOAT,
    timezone VARCHAR(50) DEFAULT 'Asia/Shanghai',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- ============================================
-- 2. 事件引擎层（底层机制）
-- ============================================

-- 事件类型表（三级分类，支持扩展）
CREATE TABLE event_types (
    type_id VARCHAR(50) PRIMARY KEY,
    parent_id VARCHAR(50),
    type_name VARCHAR(100) NOT NULL,
    category ENUM('WEATHER', 'DEVICE', 'GRID', 'MAINTENANCE', 'DATA') NOT NULL,
    impact_model VARCHAR(100) COMMENT '影响计算模型名称',
    description TEXT,
    version VARCHAR(20) DEFAULT 'v1.0',
    is_active BOOLEAN DEFAULT TRUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 事件参数模板表
CREATE TABLE event_parameters (
    param_id VARCHAR(50) PRIMARY KEY,
    type_id VARCHAR(50) NOT NULL,
    param_name VARCHAR(100) NOT NULL,
    param_label VARCHAR(100) NOT NULL COMMENT '显示名称',
    param_type ENUM('int', 'float', 'string', 'boolean', 'datetime', 'json') NOT NULL,
    unit VARCHAR(20),
    min_value FLOAT,
    max_value FLOAT,
    default_value VARCHAR(500),
    options TEXT COMMENT '枚举选项，逗号分隔',
    is_required BOOLEAN DEFAULT TRUE,
    display_order INT DEFAULT 0,
    validation_rule TEXT
);

-- ============================================
-- 3. 场景入口层（用户界面）
-- ============================================

-- 场景模板表
CREATE TABLE scenario_templates (
    template_id VARCHAR(50) PRIMARY KEY,
    scenario_name VARCHAR(200) NOT NULL,
    category ENUM('WEATHER', 'DEVICE', 'GRID', 'MAINTENANCE', 'COMPLEX') NOT NULL,
    description TEXT,
    difficulty_level INT DEFAULT 1 COMMENT '1-5难度等级',
    typical_duration INT COMMENT '典型持续时间(分钟)',
    use_case TEXT COMMENT '适用场景说明',
    thumbnail_url VARCHAR(500) COMMENT '场景缩略图',
    is_active BOOLEAN DEFAULT TRUE,
    sort_order INT DEFAULT 0,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 场景参数表（场景级别的参数配置）
CREATE TABLE scenario_parameters (
    param_id VARCHAR(50) PRIMARY KEY,
    template_id VARCHAR(50) NOT NULL,
    param_name VARCHAR(100) NOT NULL,
    param_label VARCHAR(100) NOT NULL,
    param_type ENUM('int', 'float', 'string', 'boolean', 'datetime') NOT NULL,
    unit VARCHAR(20),
    min_value FLOAT,
    max_value FLOAT,
    default_value VARCHAR(500),
    options TEXT,
    is_required BOOLEAN DEFAULT TRUE,
    display_order INT DEFAULT 0,
    group_name VARCHAR(50) COMMENT '参数分组',
    help_text TEXT COMMENT '帮助提示'
);

-- 场景-事件映射表（核心关联）
CREATE TABLE scenario_event_mapping (
    mapping_id VARCHAR(50) PRIMARY KEY,
    template_id VARCHAR(50) NOT NULL,
    type_id VARCHAR(50) NOT NULL,
    event_order INT DEFAULT 0 COMMENT '事件执行顺序',
    trigger_offset INT DEFAULT 0 COMMENT '相对触发偏移(秒)',
    param_mapping JSON COMMENT '场景参数到事件参数的映射规则',
    condition_rule TEXT COMMENT '条件触发规则',
    is_required BOOLEAN DEFAULT TRUE COMMENT '是否必须触发'
);

-- ============================================
-- 4. 仿真执行层
-- ============================================

-- 仿真运行记录表
CREATE TABLE simulation_runs (
    run_id VARCHAR(50) PRIMARY KEY,
    run_name VARCHAR(200),
    template_id VARCHAR(50) COMMENT '使用的场景模板',
    station_id VARCHAR(50) NOT NULL,
    start_time DATETIME NOT NULL,
    end_time DATETIME NOT NULL,
    time_step INT DEFAULT 60 COMMENT '时间步长(秒)',
    speed_factor INT DEFAULT 1 COMMENT '仿真加速倍数',
    scenario_params JSON COMMENT '场景参数配置',
    status ENUM('draft', 'ready', 'running', 'paused', 'completed', 'failed') DEFAULT 'draft',
    progress FLOAT DEFAULT 0 COMMENT '执行进度(0-100)',
    created_by VARCHAR(50),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    started_at TIMESTAMP NULL,
    completed_at TIMESTAMP NULL
);

-- 事件实例表（运行时生成）
CREATE TABLE event_instances (
    instance_id VARCHAR(50) PRIMARY KEY,
    run_id VARCHAR(50) NOT NULL,
    type_id VARCHAR(50) NOT NULL,
    event_name VARCHAR(200),
    trigger_time DATETIME NOT NULL,
    duration INT COMMENT '持续时长(秒)',
    priority INT DEFAULT 5 COMMENT '优先级1-10',
    parameters JSON NOT NULL COMMENT '实际参数值',
    impact_model_params JSON COMMENT '影响模型参数',
    status ENUM('pending', 'triggered', 'active', 'completed', 'cancelled') DEFAULT 'pending',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    
);
-- 事件执行日志表
DROP TABLE IF EXISTS `event_logs`;
CREATE TABLE `event_logs`  (
  `log_id` bigint NOT NULL AUTO_INCREMENT,
  `instance_id` varchar(50) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL,
  `log_time` timestamp NULL DEFAULT CURRENT_TIMESTAMP,
  `actual_trigger_time` datetime NULL DEFAULT NULL,
  `pre_event_power` varchar(50) NULL DEFAULT NULL COMMENT '事件前功率(MW)',
  `post_event_power` varchar(50) NULL DEFAULT NULL COMMENT '事件后功率(MW)',
  `power_impact` varchar(50) NULL DEFAULT NULL COMMENT '功率影响量(MW)',
  `energy_loss` varchar(50) NULL DEFAULT NULL COMMENT '电量损失(kWh)',
  `impact_metrics` json NULL COMMENT '其他影响指标',  
  `error_message` text CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL,
  PRIMARY KEY (`log_id`)
) ENGINE = InnoDB AUTO_INCREMENT = 1 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

-- 预测功率计算
DROP TABLE IF EXISTS `cal_paras`;
CREATE TABLE cal_paras (
    run_id VARCHAR(50) PRIMARY KEY,
    template_id VARCHAR(50),
    cal_ill_m_φ VARCHAR(50) COMMENT '地理纬度',
    cal_ill_m_pvmoduleβ VARCHAR(50) COMMENT '光伏组件倾角',
    cal_ill_m_pvmoduleγ VARCHAR(50) COMMENT '光伏组件方位角',
    cal_ill_m_h VARCHAR(50) COMMENT '太阳高度角',
    cal_ill_m_γ VARCHAR(50) COMMENT '太阳方位角',
    cal_ill_m_θz VARCHAR(50) COMMENT '天顶角',
    cal_ill_m_Θ VARCHAR(50) COMMENT '入射角',
    cal_ill_m_δ VARCHAR(50) COMMENT '太阳赤纬',
    cal_ill_m_ω VARCHAR(50) COMMENT '时角',
    cal_ill_m_dayyear VARCHAR(50) COMMENT '年积日',
    cal_ill_m_ai VARCHAR(50) COMMENT '大气透明度系数',
    cal_ill_m_bif VARCHAR(50) COMMENT '双面系数',
    cal_ill_m_Hi VARCHAR(50) COMMENT '水平面总辐照度',
    cal_ill_m_a VARCHAR(50) COMMENT '参数a',
    cal_ill_m_b VARCHAR(50) COMMENT '参数b',
    cal_ill_m_c VARCHAR(50) COMMENT '参数c',
    cal_ill_m_fn_1 VARCHAR(50) COMMENT '函数参数1',
    cal_ill_m_fn_2 VARCHAR(50) COMMENT '函数参数2',
    cal_ill_m_fn_3 VARCHAR(50) COMMENT '函数参数3',
    cal_ill_type VARCHAR(50) COMMENT '光照计算类型',
    
    -- 功率计算参数
    cal_power_DEFAULT_INI_m_count VARCHAR(50) COMMENT '默认初始模块数量',
    cal_power_DEFAULT_AGING_LOSS VARCHAR(50) COMMENT '默认老化损耗',
    cal_power_DEFAULT_MISMATCH_LOSS VARCHAR(50) COMMENT '默认失配损耗',
    cal_power_DEFAULT_DUST_LOSS VARCHAR(50) COMMENT '默认灰尘损耗',
    cal_power_DEFAULT_LINE_LOSS VARCHAR(50) COMMENT '默认线路损耗',
    cal_power_DEFAULT_STATION_LOSS VARCHAR(50) COMMENT '默认电站损耗',
    cal_power_DEFAULT_INI_f_n1 VARCHAR(50) COMMENT '默认初始参数n1',
    cal_power_DEFAULT_INI_f_n2 VARCHAR(50) COMMENT '默认初始参数n2',
    cal_power_DEFAULT_INI_f_n3 VARCHAR(50) COMMENT '默认初始参数n3',
    cal_power_DEFAULT_INI_f_A VARCHAR(50) COMMENT '默认初始参数A',
    cal_power_DEFAULT_INI_f_Ta VARCHAR(50) COMMENT '默认初始参数Ta',
    cal_power_DEFAULT_INI_f_Tw VARCHAR(50) COMMENT '默认初始参数Tw',    
    used_at timestamp NULL DEFAULT CURRENT_TIMESTAMP COMMENT '使用时间',
  id int NULL DEFAULT NULL,
  curtime datetime NULL DEFAULT NULL,
  PRIMARY KEY (`run_id`) USING BTREE
   
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci COMMENT '仿真计算参数表';




-- ============================================
-- 5. 仿真报告层
-- ============================================

-- 仿真报告表
CREATE TABLE simulation_reports (
    report_id VARCHAR(50) PRIMARY KEY,
    run_id VARCHAR(50) NOT NULL,
    report_name VARCHAR(200),
    
    -- 执行摘要指标
    baseline_energy FLOAT COMMENT '基准发电量(kWh)',
    actual_energy FLOAT COMMENT '实际发电量(kWh)',
    energy_loss FLOAT COMMENT '电量损失(kWh)',
    energy_loss_ratio FLOAT COMMENT '损失比例(%)',
    
    peak_power_baseline FLOAT COMMENT '基准峰值功率(MW)',
    peak_power_actual FLOAT COMMENT '实际峰值功率(MW)',
    
    -- 预测精度指标
    prediction_rmse FLOAT COMMENT '预测RMSE(MW)',
    prediction_mae FLOAT COMMENT '预测MAE(MW)',
    prediction_mape FLOAT COMMENT '预测MAPE(%)',
    prediction_r2 FLOAT COMMENT 'R²决定系数',
    
    -- 波动性指标
    power_fluctuation_rate FLOAT COMMENT '功率波动率(%)',
    ramp_rate_max FLOAT COMMENT '最大爬坡速率(MW/min)',
    
    -- 影响归因
    impact_attribution JSON COMMENT '影响因素归因分析',
    
    -- 时序数据（存储路径或压缩数据）
    power_curve_data LONGTEXT COMMENT '功率曲线JSON数据',
    event_timeline JSON COMMENT '事件时间线',
    
    -- 结论与建议
    conclusions TEXT,
    recommendations TEXT,
    risk_warnings TEXT,    
    generated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
   
);



-- 功率数据表（存储实时功率数据）
CREATE TABLE power_data (
    data_id VARCHAR(50) PRIMARY KEY,
    run_id VARCHAR(50) NOT NULL,
    timestamp DATETIME NOT NULL,
    theoretical_power FLOAT COMMENT '理论功率(MW)',
    actual_power FLOAT COMMENT '实际功率(MW)',
    predicted_power FLOAT COMMENT '预测功率(MW)',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 仿真记录表（保存用户配置）
CREATE TABLE IF NOT EXISTS simulation_records (
    record_id VARCHAR(50) PRIMARY KEY,
    run_id VARCHAR(50) NOT NULL,
    record_name VARCHAR(200),
    template_id VARCHAR(50),
    scenario_params JSON,
    saved_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    notes TEXT
);

-- ============================================
-- 6. 创建索引
-- ============================================

CREATE INDEX idx_event_types_category ON event_types(category);
CREATE INDEX idx_event_types_parent ON event_types(parent_id);
CREATE INDEX idx_scenario_templates_category ON scenario_templates(category);
CREATE INDEX idx_simulation_runs_status ON simulation_runs(status);
CREATE INDEX idx_simulation_runs_station ON simulation_runs(station_id);
CREATE INDEX idx_event_instances_run ON event_instances(run_id);
CREATE INDEX idx_event_instances_trigger ON event_instances(trigger_time);
CREATE INDEX idx_event_logs_instance ON event_logs(instance_id);
CREATE INDEX idx_event_logs_time ON event_logs(log_time);