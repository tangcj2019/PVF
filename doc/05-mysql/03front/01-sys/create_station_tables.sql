-- ============================================
-- 场站管理 - 数据库表创建
-- 创建日期：2026-02-09
-- 参考：NBT 32031-2025 附录A
-- ============================================

-- 1. 电站基础信息表
CREATE TABLE IF NOT EXISTS station_basic_info (
    station_id VARCHAR(50) PRIMARY KEY COMMENT '电站ID',
    station_name VARCHAR(200) NOT NULL COMMENT '电站名称',
    station_code VARCHAR(50) UNIQUE COMMENT '电站编码',
    region VARCHAR(100) COMMENT '所属区域',
    capacity FLOAT COMMENT '装机容量(MW)',
    grid_connection_date DATE COMMENT '并网时间',
    longitude FLOAT COMMENT '经度',
    latitude FLOAT COMMENT '纬度',
    altitude FLOAT COMMENT '海拔(m)',
    climate_type VARCHAR(50) COMMENT '气候类型',
    contact_person VARCHAR(100) COMMENT '联系人',
    contact_phone VARCHAR(20) COMMENT '联系电话',
    status TINYINT DEFAULT 1 COMMENT '状态：1-运行，0-停用',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='电站基础信息表';

-- 2. 电站设备信息表
CREATE TABLE IF NOT EXISTS station_equipment_info (
    id INT PRIMARY KEY AUTO_INCREMENT,
    station_id VARCHAR(50) NOT NULL COMMENT '电站ID',
    equipment_type VARCHAR(50) COMMENT '设备类型：组件/逆变器/汇流箱/变压器',
    equipment_name VARCHAR(200) COMMENT '设备名称',
    equipment_model VARCHAR(100) COMMENT '设备型号',
    manufacturer VARCHAR(200) COMMENT '制造商',
    quantity INT COMMENT '数量',
    rated_power FLOAT COMMENT '额定功率(kW)',
    install_date DATE COMMENT '安装日期',
    specifications JSON COMMENT '详细规格参数',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (station_id) REFERENCES station_basic_info(station_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='电站设备信息表';

-- 3. 电站运行参数表
CREATE TABLE IF NOT EXISTS station_operation_params (
    station_id VARCHAR(50) PRIMARY KEY COMMENT '电站ID',
    rated_power FLOAT COMMENT '额定功率(MW)',
    max_power FLOAT COMMENT '最大功率(MW)',
    power_factor FLOAT COMMENT '功率因数',
    voltage_level VARCHAR(50) COMMENT '电压等级',
    connection_type VARCHAR(50) COMMENT '接入方式',
    operation_mode VARCHAR(50) COMMENT '运行模式',
    dispatch_mode VARCHAR(50) COMMENT '调度模式',
    data_collection_frequency INT COMMENT '数据采集频率(秒)',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (station_id) REFERENCES station_basic_info(station_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='电站运行参数表';

-- 插入示例数据
INSERT INTO station_basic_info (station_id, station_name, station_code, region, capacity, longitude, latitude, altitude, climate_type, contact_person, contact_phone, status) VALUES
('ST001', '河北张家口电站', 'HEBZJK001', '华北区域', 50.0, 114.8869, 40.8111, 800, '温带大陆性气候', '张三', '13800138001', 1),
('ST002', '江苏盐城电站', 'JSYC001', '华东区域', 100.0, 120.1633, 33.3936, 5, '亚热带季风气候', '李四', '13800138002', 1),
('ST003', '甘肃敦煌电站', 'GSDH001', '西北区域', 200.0, 94.6619, 40.1423, 1100, '温带大陆性干旱气候', '王五', '13800138003', 1);

-- 验证
SELECT * FROM station_basic_info;
