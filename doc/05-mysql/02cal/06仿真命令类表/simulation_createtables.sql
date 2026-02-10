-- ============================================
-- 1. 删除已存在的表（按依赖关系倒序）
-- ============================================
DROP TABLE IF EXISTS event_logs;
DROP TABLE IF EXISTS event_instances;
DROP TABLE IF EXISTS custom_events;
DROP TABLE IF EXISTS event_parameters;
DROP TABLE IF EXISTS simulation_scenarios;
DROP TABLE IF EXISTS event_types;

-- ============================================
-- 2. 创建表结构
-- ============================================

-- 1. 事件类型表（可扩展）
CREATE TABLE event_types (
    type_id VARCHAR(50) PRIMARY KEY,
    parent_id VARCHAR(50),
    type_name VARCHAR(100),
    category VARCHAR(50),
    description TEXT,
    version VARCHAR(20),
    is_active BOOLEAN DEFAULT TRUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (parent_id) REFERENCES event_types(type_id)
);

-- 2. 事件参数模板表
CREATE TABLE event_parameters (
    param_id VARCHAR(50) PRIMARY KEY,
    type_id VARCHAR(50),
    param_name VARCHAR(100),
    param_type VARCHAR(50),
    unit VARCHAR(20),
    min_value FLOAT,
    max_value FLOAT,
    default_value VARCHAR(500),
    is_required BOOLEAN,
    validation_rule TEXT,
    FOREIGN KEY (type_id) REFERENCES event_types(type_id)
);

-- 3. 仿真方案表
CREATE TABLE simulation_scenarios (
    scenario_id VARCHAR(50) PRIMARY KEY,
    scenario_name VARCHAR(200),
    station_id VARCHAR(50),
    start_time TIMESTAMP,
    end_time TIMESTAMP,
    time_step INT,
    speed_factor INT,
    status VARCHAR(20),
    created_by VARCHAR(50),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 4. 事件实例表
CREATE TABLE event_instances (
    instance_id VARCHAR(50) PRIMARY KEY,
    scenario_id VARCHAR(50),
    type_id VARCHAR(50),
    event_name VARCHAR(200),
    trigger_time TIMESTAMP,
    duration INT,
    priority INT,
    parameters JSON,
    status VARCHAR(20),
    FOREIGN KEY (scenario_id) REFERENCES simulation_scenarios(scenario_id),
    FOREIGN KEY (type_id) REFERENCES event_types(type_id)
);

-- 5. 事件执行日志表
CREATE TABLE event_logs (
    log_id BIGINT AUTO_INCREMENT PRIMARY KEY,
    instance_id VARCHAR(50),
    execution_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    actual_trigger_time TIMESTAMP,
    impact_metrics JSON,
    status VARCHAR(20),
    error_message TEXT,
    FOREIGN KEY (instance_id) REFERENCES event_instances(instance_id)
);

-- 6. 自定义事件扩展表
CREATE TABLE custom_events (
    custom_id VARCHAR(50) PRIMARY KEY,
    base_type_id VARCHAR(50),
    custom_name VARCHAR(100),
    custom_params JSON,
    calculation_script TEXT,
    created_by VARCHAR(50),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (base_type_id) REFERENCES event_types(type_id)
);