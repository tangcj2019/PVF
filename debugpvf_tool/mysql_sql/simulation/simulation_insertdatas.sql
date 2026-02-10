-- ============================================
-- 光伏功率预测仿真系统 - 融合架构数据库
-- 文件2：初始化数据
-- ============================================

-- ============================================
-- 1. 电站示例数据
-- ============================================

INSERT INTO power_stations (station_id, station_name, capacity, location, latitude, longitude) VALUES
('STATION_001', '华北示范光伏电站', 100, '河北省张家口市', 40.8, 114.9),
('STATION_002', '西北沙漠光伏电站', 200, '甘肃省敦煌市', 40.1, 94.7),
('STATION_003', '华东渔光互补电站', 50, '江苏省盐城市', 33.4, 120.2);

-- ============================================
-- 2. 事件类型数据（5大类 + 二级 + 三级）
-- ============================================

-- 一级分类
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_WEATHER', NULL, '气象环境事件', 'WEATHER', 'weather_impact_model', '天气和环境相关事件'),
('EVT_DEVICE', NULL, '设备故障事件', 'DEVICE', 'device_impact_model', '设备和部件故障事件'),
('EVT_GRID', NULL, '电网调度事件', 'GRID', 'grid_impact_model', '电网状态和调度指令'),
('EVT_MAINTENANCE', NULL, '运维管理事件', 'MAINTENANCE', 'maintenance_impact_model', '运维和管理事件'),
('EVT_DATA', NULL, '数据质量事件', 'DATA', 'data_impact_model', '数据和通信事件');

-- 二级分类 - 气象环境
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_WEATHER_IRRAD', 'EVT_WEATHER', '辐照类事件', 'WEATHER', 'irradiance_model', '影响光照强度的事件'),
('EVT_WEATHER_TEMP', 'EVT_WEATHER', '温度类事件', 'WEATHER', 'temperature_model', '影响温度的事件'),
('EVT_WEATHER_PRECIP', 'EVT_WEATHER', '降水类事件', 'WEATHER', 'precipitation_model', '雨雪冰雹等降水事件'),
('EVT_WEATHER_WIND', 'EVT_WEATHER', '风况类事件', 'WEATHER', 'wind_model', '风速风向相关事件');

-- 三级分类 - 辐照类
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_CLOUD_SINGLE', 'EVT_WEATHER_IRRAD', '单片云遮挡', 'WEATHER', 'cloud_single_model', '单片云经过造成的遮挡'),
('EVT_CLOUD_MULTI', 'EVT_WEATHER_IRRAD', '多云间歇遮挡', 'WEATHER', 'cloud_multi_model', '多云天气的间歇性遮挡'),
('EVT_HAZE', 'EVT_WEATHER_IRRAD', '雾霾遮挡', 'WEATHER', 'haze_model', '雾霾天气造成的透光率下降'),
('EVT_SHADOW_FIXED', 'EVT_WEATHER_IRRAD', '固定阴影遮挡', 'WEATHER', 'shadow_fixed_model', '建筑物山体等固定阴影'),
('EVT_SHADOW_MOVE', 'EVT_WEATHER_IRRAD', '移动阴影遮挡', 'WEATHER', 'shadow_move_model', '云影鸟群等移动阴影');

-- 三级分类 - 温度类
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_TEMP_HIGH', 'EVT_WEATHER_TEMP', '极端高温', 'WEATHER', 'temp_high_model', '环境温度超过40度'),
('EVT_TEMP_LOW', 'EVT_WEATHER_TEMP', '极端低温', 'WEATHER', 'temp_low_model', '环境温度低于零下20度'),
('EVT_TEMP_RAPID', 'EVT_WEATHER_TEMP', '温度骤变', 'WEATHER', 'temp_rapid_model', '短时间内温度剧烈变化');

-- 三级分类 - 降水类
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_RAIN_LIGHT', 'EVT_WEATHER_PRECIP', '小雨', 'WEATHER', 'rain_light_model', '降雨强度0.1-2.5mm/h'),
('EVT_RAIN_MODERATE', 'EVT_WEATHER_PRECIP', '中雨', 'WEATHER', 'rain_moderate_model', '降雨强度2.5-8mm/h'),
('EVT_RAIN_HEAVY', 'EVT_WEATHER_PRECIP', '大雨暴雨', 'WEATHER', 'rain_heavy_model', '降雨强度>8mm/h'),
('EVT_SNOW', 'EVT_WEATHER_PRECIP', '降雪', 'WEATHER', 'snow_model', '雪覆盖组件表面');

-- 三级分类 - 风况类
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_WIND_STRONG', 'EVT_WEATHER_WIND', '强风', 'WEATHER', 'wind_strong_model', '风速10-20m/s'),
('EVT_DUST_STORM', 'EVT_WEATHER_WIND', '沙尘暴', 'WEATHER', 'dust_storm_model', '沙尘天气影响');

-- 二级分类 - 设备故障
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_DEVICE_PV', 'EVT_DEVICE', '光伏组件故障', 'DEVICE', 'pv_fault_model', '光伏组件相关故障'),
('EVT_DEVICE_INV', 'EVT_DEVICE', '逆变器故障', 'DEVICE', 'inverter_fault_model', '逆变器相关故障'),
('EVT_DEVICE_COMB', 'EVT_DEVICE', '汇流设备故障', 'DEVICE', 'combiner_fault_model', '汇流箱变压器等故障');

-- 三级分类 - 组件故障
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_PV_MISMATCH', 'EVT_DEVICE_PV', '组件失配', 'DEVICE', 'mismatch_model', '组件参数不一致'),
('EVT_PV_DUST', 'EVT_DEVICE_PV', '灰尘积累', 'DEVICE', 'dust_model', '表面污染'),
('EVT_PV_HOTSPOT', 'EVT_DEVICE_PV', '热斑效应', 'DEVICE', 'hotspot_model', '组件局部过热');

-- 三级分类 - 逆变器故障
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_INV_IGBT', 'EVT_DEVICE_INV', 'IGBT故障', 'DEVICE', 'igbt_fault_model', '功率模块故障'),
('EVT_INV_PROTECT', 'EVT_DEVICE_INV', '保护动作', 'DEVICE', 'protect_model', '过温过流等保护');

-- 二级分类 - 电网调度
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_GRID_VOLTAGE', 'EVT_GRID', '电压事件', 'GRID', 'voltage_model', '电网电压异常'),
('EVT_GRID_DISPATCH', 'EVT_GRID', '调度指令', 'GRID', 'dispatch_model', '电网调度控制指令');

-- 三级分类 - 电压事件
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_VOLT_SAG', 'EVT_GRID_VOLTAGE', '电压暂降', 'GRID', 'volt_sag_model', '电压跌落到90%以下');

-- 三级分类 - 调度指令
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_DISP_AGC', 'EVT_GRID_DISPATCH', 'AGC调度', 'GRID', 'agc_model', '有功功率控制'),
('EVT_DISP_LIMIT', 'EVT_GRID_DISPATCH', '限电指令', 'GRID', 'limit_model', '弃光限电');

-- 二级分类 - 运维管理
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_MAINT_PLAN', 'EVT_MAINTAIN', '计划性维护', 'MAINTENANCE', 'planned_maint_model', '定期检修维护'),
('EVT_MAINT_EMER', 'EVT_MAINTAIN', '应急处置', 'MAINTENANCE', 'emergency_model', '故障抢修');

-- 三级分类 - 计划性维护
INSERT INTO event_types (type_id, parent_id, type_name, category, impact_model, description) VALUES
('EVT_PLAN_CLEAN', 'EVT_MAINT_PLAN', '组件清洗', 'MAINTENANCE', 'clean_model', '定期清洗作业');

-- ============================================
-- 3. 事件参数模板
-- ============================================

-- 单片云遮挡参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_001', 'EVT_CLOUD_SINGLE', 'cloud_type', '云层类型', 'string', NULL, NULL, NULL, '积云', '积云,层云,卷云,雨云', TRUE, 1, 'in:积云,层云,卷云,雨云'),
('EP_002', 'EVT_CLOUD_SINGLE', 'cloud_thickness', '云层厚度', 'float', '米', 100, 5000, '1000', NULL, TRUE, 2, 'range:100-5000'),
('EP_003', 'EVT_CLOUD_SINGLE', 'cloud_speed', '遮挡速度', 'float', 'm/s', 1, 50, '10', NULL, TRUE, 3, 'range:1-50'),
('EP_004', 'EVT_CLOUD_SINGLE', 'transmittance', '透光率', 'float', '%', 0, 90, '50', NULL, TRUE, 4, 'range:0-90'),
('EP_005', 'EVT_CLOUD_SINGLE', 'coverage_area', '影响面积', 'float', '%', 10, 100, '80', NULL, TRUE, 5, 'range:10-100'),
('EP_006', 'EVT_CLOUD_SINGLE', 'edge_effect', '边缘效应', 'string', NULL, NULL, NULL, '渐变', '渐变,突变', FALSE, 6, 'in:渐变,突变');

-- 多云间歇遮挡参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_010', 'EVT_CLOUD_MULTI', 'cloud_level', '云量等级', 'int', '级', 1, 8, '5', NULL, TRUE, 1, 'range:1-8'),
('EP_011', 'EVT_CLOUD_MULTI', 'freq_per_hour', '间歇频率', 'float', '次/小时', 1, 60, '10', NULL, TRUE, 2, 'range:1-60'),
('EP_012', 'EVT_CLOUD_MULTI', 'single_duration', '单次持续时间', 'int', '秒', 10, 600, '60', NULL, TRUE, 3, 'range:10-600'),
('EP_013', 'EVT_CLOUD_MULTI', 'distribution', '空间分布', 'string', NULL, NULL, NULL, '均匀', '均匀,聚集,带状', FALSE, 4, 'in:均匀,聚集,带状');

-- 雾霾参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_020', 'EVT_HAZE', 'pm25', 'PM2.5浓度', 'float', 'μg/m³', 0, 500, '150', NULL, TRUE, 1, 'range:0-500'),
('EP_021', 'EVT_HAZE', 'visibility', '能见度', 'float', '米', 50, 10000, '1000', NULL, TRUE, 2, 'range:50-10000'),
('EP_022', 'EVT_HAZE', 'aod', '气溶胶光学厚度', 'float', NULL, 0.1, 3.0, '0.5', NULL, FALSE, 3, 'range:0.1-3.0');

-- 极端高温参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_030', 'EVT_TEMP_HIGH', 'ambient_temp', '环境温度', 'float', '°C', 35, 50, '42', NULL, TRUE, 1, 'range:35-50'),
('EP_031', 'EVT_TEMP_HIGH', 'module_temp', '组件温度', 'float', '°C', 60, 85, '75', NULL, TRUE, 2, 'range:60-85'),
('EP_032', 'EVT_TEMP_HIGH', 'temp_rise_rate', '温升速率', 'float', '°C/min', 0.1, 5, '1.5', NULL, FALSE, 3, 'range:0.1-5');

-- 降雨参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_040', 'EVT_RAIN_MODERATE', 'rainfall_intensity', '降雨强度', 'float', 'mm/h', 2.5, 8, '5', NULL, TRUE, 1, 'range:2.5-8'),
('EP_041', 'EVT_RAIN_MODERATE', 'transmittance_loss', '透光率降低', 'float', '%', 15, 30, '20', NULL, TRUE, 2, 'range:15-30'),
('EP_042', 'EVT_RAIN_MODERATE', 'temp_drop', '组件温度降低', 'float', '°C', 5, 15, '8', NULL, FALSE, 3, 'range:5-15');

-- 组件污染参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_050', 'EVT_PV_DUST', 'pollution_level', '污秽等级', 'int', '级', 1, 4, '3', NULL, TRUE, 1, 'range:1-4'),
('EP_051', 'EVT_PV_DUST', 'dust_density', '灰尘密度', 'float', 'g/m²', 0, 10, '5', NULL, TRUE, 2, 'range:0-10'),
('EP_052', 'EVT_PV_DUST', 'transmittance_loss', '透光率损失', 'float', '%', 5, 30, '18', NULL, TRUE, 3, 'range:5-30');

-- 逆变器故障参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_060', 'EVT_INV_IGBT', 'fault_phase', '故障相', 'string', NULL, NULL, NULL, 'A', 'A,B,C', TRUE, 1, 'in:A,B,C'),
('EP_061', 'EVT_INV_IGBT', 'fault_type', '故障类型', 'string', NULL, NULL, NULL, '开路', '开路,短路', TRUE, 2, 'in:开路,短路'),
('EP_062', 'EVT_INV_IGBT', 'derating_ratio', '降额运行', 'float', '%', 0, 66, '33', NULL, TRUE, 3, 'range:0-66');

-- 电压暂降参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_070', 'EVT_VOLT_SAG', 'sag_depth', '跌落深度', 'float', '%', 10, 90, '30', NULL, TRUE, 1, 'range:10-90'),
('EP_071', 'EVT_VOLT_SAG', 'duration_cycles', '持续周期数', 'float', '周期', 0.5, 30, '5', NULL, TRUE, 2, 'range:0.5-30'),
('EP_072', 'EVT_VOLT_SAG', 'trigger_lvrt', '触发LVRT', 'boolean', NULL, NULL, NULL, 'true', NULL, FALSE, 3, NULL);

-- AGC调度参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_080', 'EVT_DISP_AGC', 'target_power', '目标功率', 'float', 'MW', 0, 200, '50', NULL, TRUE, 1, 'range:0-200'),
('EP_081', 'EVT_DISP_AGC', 'ramp_rate', '爬坡速率', 'float', 'MW/min', 0.1, 10, '2', NULL, TRUE, 2, 'range:0.1-10'),
('EP_082', 'EVT_DISP_AGC', 'response_delay', '响应延迟', 'int', '秒', 1, 60, '5', NULL, FALSE, 3, 'range:1-60');

-- 限电指令参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_090', 'EVT_DISP_LIMIT', 'limit_ratio', '限电比例', 'float', '%', 0, 100, '30', NULL, TRUE, 1, 'range:0-100'),
('EP_091', 'EVT_DISP_LIMIT', 'limit_reason', '限电原因', 'string', NULL, NULL, NULL, '消纳', '消纳,检修,故障,调峰', TRUE, 2, 'in:消纳,检修,故障,调峰');

-- 组件清洗参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule) VALUES
('EP_100', 'EVT_PLAN_CLEAN', 'clean_method', '清洗方式', 'string', NULL, NULL, NULL, '机器人', '人工,机器人,喷淋', TRUE, 1, 'in:人工,机器人,喷淋'),
('EP_101', 'EVT_PLAN_CLEAN', 'clean_duration', '清洗耗时', 'float', '小时/MW', 0.5, 5, '2', NULL, TRUE, 2, 'range:0.5-5'),
('EP_102', 'EVT_PLAN_CLEAN', 'efficiency_gain', '效率提升', 'float', '%', 3, 20, '10', NULL, TRUE, 3, 'range:3-20');

-- ============================================
-- 4. 场景模板（用户入口）
-- ============================================

INSERT INTO scenario_templates (template_id, scenario_name, category, description, difficulty_level, typical_duration, use_case, sort_order) VALUES
('SCENE_01', '晴朗天气标准运行', 'WEATHER', '理想天气条件下的标准运行，用于建立基准性能', 1, 720, '新电站验收、模型校准、基准对比', 1),
('SCENE_02', '单片云遮挡场景', 'WEATHER', '单片云经过造成的短时遮挡，分析瞬态响应', 2, 60, '预测模型抗扰动测试、AGC响应评估', 2),
('SCENE_03', '多云间歇遮挡场景', 'WEATHER', '多云天气下的持续波动，评估长时稳定性', 3, 360, '预测精度评估、储能配置分析', 3),
('SCENE_04', '雾霾天气场景', 'WEATHER', '雾霾条件下透光率持续降低的影响', 2, 480, '华北地区冬季场景模拟', 4),
('SCENE_05', '高温运行场景', 'WEATHER', '极端高温导致组件效率下降', 3, 600, '夏季高温运行策略优化', 5),
('SCENE_06', '降雨天气场景', 'WEATHER', '降雨对发电和清洗效应的综合影响', 2, 240, '雨季发电预测、清洗策略评估', 6),
('SCENE_07', '组件污染场景', 'DEVICE', '灰尘积累及清洗前后对比分析', 2, 1440, '清洗周期优化、运维成本分析', 7),
('SCENE_08', '设备故障场景', 'DEVICE', '模拟各类设备故障的影响', 4, 240, '故障预警演练、应急响应评估', 8),
('SCENE_09', '电网调度场景', 'GRID', 'AGC/AVC调度和电压事件响应', 3, 180, '并网符合性测试、调度响应评估', 9),
('SCENE_10', '综合复杂场景', 'COMPLEX', '多因素叠加的极限测试场景', 5, 480, '系统极限测试、应急预案验证', 10);

-- ============================================
-- 5. 场景参数配置
-- ============================================

-- 场景1：晴朗天气标准运行
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, is_required, display_order, group_name, help_text) VALUES
('SP_01_01', 'SCENE_01', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-06-15 06:00:00', TRUE, 1, '时间设置', '建议选择日出时刻'),
('SP_01_02', 'SCENE_01', 'end_time', '结束时间', 'datetime', NULL, NULL, NULL, '2024-06-15 18:00:00', TRUE, 2, '时间设置', '建议选择日落时刻'),
('SP_01_03', 'SCENE_01', 'time_step', '时间步长', 'int', '秒', 1, 3600, '60', TRUE, 3, '时间设置', '推荐60秒'),
('SP_01_04', 'SCENE_01', 'base_irradiance', '基准辐照度', 'float', 'W/m²', 800, 1200, '1000', TRUE, 4, '环境参数', 'STC条件为1000W/m²'),
('SP_01_05', 'SCENE_01', 'base_temperature', '基准温度', 'float', '°C', 15, 35, '25', TRUE, 5, '环境参数', 'STC条件为25°C');

-- 场景2：单片云遮挡
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name) VALUES
('SP_02_01', 'SCENE_02', 'trigger_time', '触发时间', 'datetime', NULL, NULL, NULL, '2024-03-15 12:00:00', NULL, TRUE, 1, '事件设置'),
('SP_02_02', 'SCENE_02', 'cloud_type', '云层类型', 'string', NULL, NULL, NULL, '积云', '积云,层云,卷云,雨云', TRUE, 2, '云参数'),
('SP_02_03', 'SCENE_02', 'cloud_thickness', '云层厚度', 'float', '米', 100, 5000, '1000', NULL, TRUE, 3, '云参数'),
('SP_02_04', 'SCENE_02', 'cloud_speed', '移动速度', 'float', 'm/s', 1, 50, '10', NULL, TRUE, 4, '云参数'),
('SP_02_05', 'SCENE_02', 'min_transmittance', '最低透光率', 'float', '%', 10, 80, '40', NULL, TRUE, 5, '影响参数'),
('SP_02_06', 'SCENE_02', 'coverage_area', '覆盖面积', 'float', '%', 10, 100, '80', NULL, TRUE, 6, '影响参数');

-- 场景3：多云间歇遮挡
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name) VALUES
('SP_03_01', 'SCENE_03', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-03-15 08:00:00', NULL, TRUE, 1, '时间设置'),
('SP_03_02', 'SCENE_03', 'duration', '持续时长', 'int', '分钟', 60, 720, '360', NULL, TRUE, 2, '时间设置'),
('SP_03_03', 'SCENE_03', 'cloud_level', '云量等级', 'int', '级', 1, 8, '5', NULL, TRUE, 3, '云参数'),
('SP_03_04', 'SCENE_03', 'interval_frequency', '间歇频率', 'float', '次/小时', 2, 30, '10', NULL, TRUE, 4, '云参数'),
('SP_03_05', 'SCENE_03', 'single_duration', '单次遮挡时长', 'int', '秒', 30, 300, '90', NULL, TRUE, 5, '云参数'),
('SP_03_06', 'SCENE_03', 'transmittance_range', '透光率范围', 'string', '%', NULL, NULL, '40-80', NULL, TRUE, 6, '影响参数');

-- 场景5：高温运行
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name) VALUES
('SP_05_01', 'SCENE_05', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-07-20 06:00:00', NULL, TRUE, 1, '时间设置'),
('SP_05_02', 'SCENE_05', 'duration', '持续时长', 'int', '分钟', 180, 720, '600', NULL, TRUE, 2, '时间设置'),
('SP_05_03', 'SCENE_05', 'peak_ambient_temp', '峰值环境温度', 'float', '°C', 38, 50, '42', NULL, TRUE, 3, '温度参数'),
('SP_05_04', 'SCENE_05', 'peak_module_temp', '峰值组件温度', 'float', '°C', 60, 85, '75', NULL, TRUE, 4, '温度参数'),
('SP_05_05', 'SCENE_05', 'temp_coefficient', '温度系数', 'float', '%/°C', -0.6, -0.3, '-0.45', NULL, TRUE, 5, '组件参数'),
('SP_05_06', 'SCENE_05', 'enable_hotspot', '启用热斑模拟', 'boolean', NULL, NULL, NULL, 'false', NULL, FALSE, 6, '高级选项');

-- 场景8：设备故障
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name) VALUES
('SP_08_01', 'SCENE_08', 'fault_time', '故障时间', 'datetime', NULL, NULL, NULL, '2024-01-10 10:00:00', NULL, TRUE, 1, '事件设置'),
('SP_08_02', 'SCENE_08', 'fault_type', '故障类型', 'string', NULL, NULL, NULL, '逆变器故障', '组件失配,逆变器故障,汇流箱故障', TRUE, 2, '故障参数'),
('SP_08_03', 'SCENE_08', 'fault_severity', '故障等级', 'string', NULL, NULL, NULL, '中等', '轻微,中等,严重', TRUE, 3, '故障参数'),
('SP_08_04', 'SCENE_08', 'affected_capacity', '影响容量', 'float', 'MW', 0.1, 50, '5', NULL, TRUE, 4, '故障参数'),
('SP_08_05', 'SCENE_08', 'fault_duration', '故障时长', 'int', '分钟', 10, 480, '120', NULL, TRUE, 5, '故障参数'),
('SP_08_06', 'SCENE_08', 'enable_repair', '启用抢修', 'boolean', NULL, NULL, NULL, 'true', NULL, FALSE, 6, '响应设置'),
('SP_08_07', 'SCENE_08', 'repair_delay', '抢修响应时间', 'int', '分钟', 10, 120, '30', NULL, FALSE, 7, '响应设置');

-- 场景9：电网调度
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name) VALUES
('SP_09_01', 'SCENE_09', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-02-01 10:00:00', NULL, TRUE, 1, '时间设置'),
('SP_09_02', 'SCENE_09', 'event_type', '调度类型', 'string', NULL, NULL, NULL, 'AGC调度', 'AGC调度,电压暂降,限电指令', TRUE, 2, '调度参数'),
('SP_09_03', 'SCENE_09', 'target_power', 'AGC目标功率', 'float', 'MW', 0, 100, '50', NULL, FALSE, 3, 'AGC参数'),
('SP_09_04', 'SCENE_09', 'ramp_rate', '爬坡速率', 'float', 'MW/min', 0.5, 10, '3', NULL, FALSE, 4, 'AGC参数'),
('SP_09_05', 'SCENE_09', 'voltage_sag_depth', '电压跌落深度', 'float', '%', 10, 50, '30', NULL, FALSE, 5, '电压参数'),
('SP_09_06', 'SCENE_09', 'curtailment_ratio', '限电比例', 'float', '%', 0, 100, '50', NULL, FALSE, 6, '限电参数');

-- ============================================
-- 6. 场景-事件映射
-- ============================================

-- 场景2：单片云遮挡 -> EVT_CLOUD_SINGLE
INSERT INTO scenario_event_mapping (mapping_id, template_id, type_id, event_order, trigger_offset, param_mapping, is_required) VALUES
('MAP_02_01', 'SCENE_02', 'EVT_CLOUD_SINGLE', 1, 0, 
'{"cloud_type": "$.cloud_type", "cloud_thickness": "$.cloud_thickness", "cloud_speed": "$.cloud_speed", "transmittance": "$.min_transmittance", "coverage_area": "$.coverage_area"}', 
TRUE);

-- 场景3：多云间歇遮挡 -> EVT_CLOUD_MULTI
INSERT INTO scenario_event_mapping (mapping_id, template_id, type_id, event_order, trigger_offset, param_mapping, is_required) VALUES
('MAP_03_01', 'SCENE_03', 'EVT_CLOUD_MULTI', 1, 0,
'{"cloud_level": "$.cloud_level", "freq_per_hour": "$.interval_frequency", "single_duration": "$.single_duration"}',
TRUE);

-- 场景5：高温运行 -> EVT_TEMP_HIGH + (可选)EVT_PV_HOTSPOT
INSERT INTO scenario_event_mapping (mapping_id, template_id, type_id, event_order, trigger_offset, param_mapping, condition_rule, is_required) VALUES
('MAP_05_01', 'SCENE_05', 'EVT_TEMP_HIGH', 1, 0,
'{"ambient_temp": "$.peak_ambient_temp", "module_temp": "$.peak_module_temp"}',
NULL, TRUE),
('MAP_05_02', 'SCENE_05', 'EVT_PV_HOTSPOT', 2, 7200,
'{}',
'$.enable_hotspot == true', FALSE);

-- 场景8：设备故障 -> 根据fault_type映射
INSERT INTO scenario_event_mapping (mapping_id, template_id, type_id, event_order, trigger_offset, param_mapping, condition_rule, is_required) VALUES
('MAP_08_01', 'SCENE_08', 'EVT_PV_MISMATCH', 1, 0,
'{"affected_strings": "$.affected_capacity * 10"}',
'$.fault_type == "组件失配"', FALSE),
('MAP_08_02', 'SCENE_08', 'EVT_INV_IGBT', 1, 0,
'{"derating_ratio": "$.fault_severity == \"严重\" ? 66 : 33"}',
'$.fault_type == "逆变器故障"', FALSE);

-- 场景9：电网调度 -> 根据event_type映射
INSERT INTO scenario_event_mapping (mapping_id, template_id, type_id, event_order, trigger_offset, param_mapping, condition_rule, is_required) VALUES
('MAP_09_01', 'SCENE_09', 'EVT_DISP_AGC', 1, 0,
'{"target_power": "$.target_power", "ramp_rate": "$.ramp_rate"}',
'$.event_type == "AGC调度"', FALSE),
('MAP_09_02', 'SCENE_09', 'EVT_VOLT_SAG', 1, 0,
'{"sag_depth": "$.voltage_sag_depth"}',
'$.event_type == "电压暂降"', FALSE),
('MAP_09_03', 'SCENE_09', 'EVT_DISP_LIMIT', 1, 0,
'{"limit_ratio": "$.curtailment_ratio"}',
'$.event_type == "限电指令"', FALSE);

-- ============================================
-- 7. 示例仿真运行记录
-- ============================================

INSERT INTO simulation_runs (run_id, run_name, template_id, station_id, start_time, end_time, time_step, speed_factor, scenario_params, status, progress, created_by) VALUES
('RUN_001', '春季多云天气仿真-2024Q1', 'SCENE_03', 'STATION_001', 
'2024-03-15 06:00:00', '2024-03-15 18:00:00', 15, 10,
'{"cloud_level": 6, "interval_frequency": 15, "single_duration": 120, "transmittance_range": "40-80"}',
'completed', 100, 'admin'),

('RUN_002', '夏季高温性能测试', 'SCENE_05', 'STATION_001',
'2024-07-20 06:00:00', '2024-07-20 18:00:00', 60, 5,
'{"peak_ambient_temp": 42, "peak_module_temp": 75, "temp_coefficient": -0.45, "enable_hotspot": true}',
'completed', 100, 'user001'),

('RUN_003', '逆变器故障应急演练', 'SCENE_08', 'STATION_002',
'2024-01-10 08:00:00', '2024-01-10 16:00:00', 10, 1,
'{"fault_type": "逆变器故障", "fault_severity": "中等", "affected_capacity": 10, "fault_duration": 120, "enable_repair": true}',
'running', 45, 'user002');

-- ============================================
-- 8. 示例事件实例
-- ============================================

INSERT INTO event_instances (instance_id, run_id, type_id, event_name, trigger_time, duration, priority, parameters, status) VALUES
('INST_001', 'RUN_001', 'EVT_CLOUD_MULTI', '上午多云间歇遮挡', '2024-03-15 08:00:00', 21600, 7,
'{"cloud_level": 6, "freq_per_hour": 15, "single_duration": 120, "distribution": "均匀"}', 'completed'),

('INST_002', 'RUN_002', 'EVT_TEMP_HIGH', '全天高温影响', '2024-07-20 10:00:00', 28800, 8,
'{"ambient_temp": 42, "module_temp": 75, "temp_rise_rate": 1.5}', 'completed'),

('INST_003', 'RUN_002', 'EVT_PV_HOTSPOT', '午后热斑效应', '2024-07-20 13:00:00', 7200, 6,
'{"hotspot_location": "Array-A12", "temp_diff": 25}', 'completed'),

('INST_004', 'RUN_003', 'EVT_INV_IGBT', '2号逆变器IGBT故障', '2024-01-10 10:30:00', 7200, 9,
'{"fault_phase": "B", "fault_type": "开路", "derating_ratio": 33}', 'active');

-- ============================================
-- 9. 示例事件日志
-- ============================================

INSERT INTO event_logs (instance_id, log_time, actual_trigger_time, pre_event_power, post_event_power, power_impact, energy_loss, impact_metrics, status) VALUES
('INST_001', '2024-03-15 08:00:15', '2024-03-15 08:00:00', 45.2, 38.5, -6.7, 42500,
'{"avg_transmittance": 65, "fluctuation_rate": 18.7, "prediction_mape": 12.3}', 'success'),

('INST_002', '2024-07-20 10:00:05', '2024-07-20 10:00:00', 82.5, 70.1, -12.4, 89600,
'{"peak_module_temp": 78, "efficiency_loss": 15.1, "derating_periods": 3}', 'success'),

('INST_003', '2024-07-20 13:00:08', '2024-07-20 13:00:00', 85.0, 82.3, -2.7, 5400,
'{"hotspot_count": 2, "risk_level": "中", "affected_strings": 3}', 'success'),

('INST_004', '2024-01-10 10:30:02', '2024-01-10 10:30:00', 65.0, 43.5, -21.5, NULL,
'{"inverter_id": "INV-002", "fault_detection_time": 15, "alarm_triggered": true}', 'success');

-- ============================================
-- 10. 示例仿真报告
-- ============================================

INSERT INTO simulation_reports (
    report_id, run_id, report_name,
    baseline_energy, actual_energy, energy_loss, energy_loss_ratio,
    peak_power_baseline, peak_power_actual,
    prediction_rmse, prediction_mae, prediction_mape, prediction_r2,
    power_fluctuation_rate, ramp_rate_max,
    impact_attribution, conclusions, recommendations
) VALUES
('RPT_001', 'RUN_001', '春季多云天气仿真报告',
480000, 425600, 54400, 11.3,
85.2, 72.3,
5.8, 4.2, 9.2, 0.78,
18.7, 8.5,
'{"云遮挡": {"loss_kwh": 42500, "ratio": 78.2}, "温度效应": {"loss_kwh": 8200, "ratio": 15.1}, "设备损耗": {"loss_kwh": 3700, "ratio": 6.8}}',
'1. 多云天气下日发电量损失11.3%\n2. 功率波动率增加至18.7%\n3. 预测MAPE从基准3.5%上升至9.2%',
'1. 建议引入卫星云图提高短期预测精度\n2. 储能配置比例建议提升至10%\n3. 优化AGC响应策略');






-- ============================================
-- 场景参数配置 - 补充完整所有场景的参数
-- ============================================

-- 场景1：晴朗天气标准运行
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, is_required, display_order, group_name, help_text) VALUES
('SP_01_01', 'SCENE_01', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-06-15 06:00:00', TRUE, 1, '时间设置', '建议选择日出时刻'),
('SP_01_02', 'SCENE_01', 'end_time', '结束时间', 'datetime', NULL, NULL, NULL, '2024-06-15 18:00:00', TRUE, 2, '时间设置', '建议选择日落时刻'),
('SP_01_03', 'SCENE_01', 'time_step', '时间步长', 'int', '秒', 1, 3600, '60', TRUE, 3, '时间设置', '推荐60秒'),
('SP_01_04', 'SCENE_01', 'base_irradiance', '基准辐照度', 'float', 'W/m²', 800, 1200, '1000', TRUE, 4, '环境参数', 'STC条件为1000W/m²'),
('SP_01_05', 'SCENE_01', 'base_temperature', '基准温度', 'float', '°C', 15, 35, '25', TRUE, 5, '环境参数', 'STC条件为25°C');

-- 场景2：单片云遮挡场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name, help_text) VALUES
('SP_02_01', 'SCENE_02', 'trigger_time', '触发时间', 'datetime', NULL, NULL, NULL, '2024-03-15 12:00:00', NULL, TRUE, 1, '事件设置', '云遮挡开始时间'),
('SP_02_02', 'SCENE_02', 'cloud_type', '云层类型', 'string', NULL, NULL, NULL, '积云', '积云,层云,卷云,雨云', TRUE, 2, '云参数', '选择云层类型'),
('SP_02_03', 'SCENE_02', 'cloud_thickness', '云层厚度', 'float', '米', 100, 5000, '1000', NULL, TRUE, 3, '云参数', '云层垂直厚度'),
('SP_02_04', 'SCENE_02', 'cloud_speed', '移动速度', 'float', 'm/s', 1, 50, '10', NULL, TRUE, 4, '云参数', '云层水平移动速度'),
('SP_02_05', 'SCENE_02', 'min_transmittance', '最低透光率', 'float', '%', 10, 80, '40', NULL, TRUE, 5, '影响参数', '云遮挡时最低透光率'),
('SP_02_06', 'SCENE_02', 'coverage_area', '覆盖面积', 'float', '%', 10, 100, '80', NULL, TRUE, 6, '影响参数', '云层覆盖电站面积比例');

-- 场景3：多云间歇遮挡场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name, help_text) VALUES
('SP_03_01', 'SCENE_03', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-03-15 08:00:00', NULL, TRUE, 1, '时间设置', '多云天气开始时间'),
('SP_03_02', 'SCENE_03', 'duration', '持续时长', 'int', '分钟', 60, 720, '360', NULL, TRUE, 2, '时间设置', '多云天气总持续时间'),
('SP_03_03', 'SCENE_03', 'cloud_level', '云量等级', 'int', '级', 1, 8, '5', NULL, TRUE, 3, '云参数', '1-8级云量，8级为全阴天'),
('SP_03_04', 'SCENE_03', 'interval_frequency', '间歇频率', 'float', '次/小时', 2, 30, '10', NULL, TRUE, 4, '云参数', '每小时云遮挡次数'),
('SP_03_05', 'SCENE_03', 'single_duration', '单次遮挡时长', 'int', '秒', 30, 300, '90', NULL, TRUE, 5, '云参数', '单次云遮挡持续时间'),
('SP_03_06', 'SCENE_03', 'transmittance_range', '透光率范围', 'string', '%', NULL, NULL, '40-80', NULL, TRUE, 6, '影响参数', '透光率变化范围');

-- 场景4：雾霾天气场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, is_required, display_order, group_name, help_text) VALUES
('SP_04_01', 'SCENE_04', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-01-15 08:00:00', TRUE, 1, '时间设置', '雾霾开始时间'),
('SP_04_02', 'SCENE_04', 'duration', '持续时长', 'int', '小时', 4, 24, '12', TRUE, 2, '时间设置', '雾霾持续时间'),
('SP_04_03', 'SCENE_04', 'pm25_level', 'PM2.5浓度', 'float', 'μg/m³', 75, 500, '150', TRUE, 3, '雾霾参数', '细颗粒物浓度'),
('SP_04_04', 'SCENE_04', 'visibility', '能见度', 'float', '米', 50, 5000, '1000', TRUE, 4, '雾霾参数', '大气能见度距离'),
('SP_04_05', 'SCENE_04', 'aod', '气溶胶厚度', 'float', NULL, 0.1, 3.0, '0.5', FALSE, 5, '雾霾参数', '气溶胶光学厚度');

-- 场景5：高温运行场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name, help_text) VALUES
('SP_05_01', 'SCENE_05', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-07-20 06:00:00', NULL, TRUE, 1, '时间设置', '高温天气开始时间'),
('SP_05_02', 'SCENE_05', 'duration', '持续时长', 'int', '分钟', 180, 720, '600', NULL, TRUE, 2, '时间设置', '高温持续时间'),
('SP_05_03', 'SCENE_05', 'peak_ambient_temp', '峰值环境温度', 'float', '°C', 38, 50, '42', NULL, TRUE, 3, '温度参数', '最高环境温度'),
('SP_05_04', 'SCENE_05', 'peak_module_temp', '峰值组件温度', 'float', '°C', 60, 85, '75', NULL, TRUE, 4, '温度参数', '最高组件表面温度'),
('SP_05_05', 'SCENE_05', 'temp_coefficient', '温度系数', 'float', '%/°C', -0.6, -0.3, '-0.45', NULL, TRUE, 5, '组件参数', '功率温度系数'),
('SP_05_06', 'SCENE_05', 'enable_hotspot', '启用热斑模拟', 'boolean', NULL, NULL, NULL, 'false', NULL, FALSE, 6, '高级选项', '是否模拟热斑效应');

-- 场景6：降雨天气场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, is_required, display_order, group_name, help_text) VALUES
('SP_06_01', 'SCENE_06', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-04-15 10:00:00', TRUE, 1, '时间设置', '降雨开始时间'),
('SP_06_02', 'SCENE_06', 'duration', '持续时长', 'int', '分钟', 30, 240, '120', TRUE, 2, '时间设置', '降雨持续时间'),
('SP_06_03', 'SCENE_06', 'rain_intensity', '降雨强度', 'float', 'mm/h', 0.1, 50, '5', TRUE, 3, '降雨参数', '降雨强度等级'),
('SP_06_04', 'SCENE_06', 'rain_type', '降雨类型', 'string', NULL, NULL, NULL, '中雨', '小雨,中雨,大雨,暴雨', TRUE, 4, '降雨参数', '选择降雨类型'),
('SP_06_05', 'SCENE_06', 'cleaning_effect', '清洗效果', 'float', '%', 0, 20, '5', TRUE, 5, '影响参数', '雨水清洗提升的效率');

-- 场景7：组件污染场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, is_required, display_order, group_name, help_text) VALUES
('SP_07_01', 'SCENE_07', 'pollution_level', '污染等级', 'int', '级', 1, 4, '3', TRUE, 1, '污染参数', '1-4级污染程度'),
('SP_07_02', 'SCENE_07', 'dust_density', '灰尘密度', 'float', 'g/m²', 0, 10, '5', TRUE, 2, '污染参数', '表面灰尘积累密度'),
('SP_07_03', 'SCENE_07', 'transmittance_loss', '透光率损失', 'float', '%', 5, 30, '18', TRUE, 3, '影响参数', '污染导致的透光率下降'),
('SP_07_04', 'SCENE_07', 'cleaning_time', '清洗时间', 'datetime', NULL, NULL, NULL, '2024-01-15 14:00:00', TRUE, 4, '清洗设置', '计划清洗时间'),
('SP_07_05', 'SCENE_07', 'cleaning_method', '清洗方式', 'string', NULL, NULL, NULL, '人工', '人工,机器人,喷淋', TRUE, 5, '清洗设置', '选择清洗方式');

-- 场景8：设备故障场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name, help_text) VALUES
('SP_08_01', 'SCENE_08', 'fault_time', '故障时间', 'datetime', NULL, NULL, NULL, '2024-01-10 10:00:00', NULL, TRUE, 1, '事件设置', '故障发生时间'),
('SP_08_02', 'SCENE_08', 'fault_type', '故障类型', 'string', NULL, NULL, NULL, '逆变器故障', '组件失配,逆变器故障,汇流箱故障', TRUE, 2, '故障参数', '选择故障设备类型'),
('SP_08_03', 'SCENE_08', 'fault_severity', '故障等级', 'string', NULL, NULL, NULL, '中等', '轻微,中等,严重', TRUE, 3, '故障参数', '故障严重程度'),
('SP_08_04', 'SCENE_08', 'affected_capacity', '影响容量', 'float', 'MW', 0.1, 50, '5', NULL, TRUE, 4, '故障参数', '故障影响的发电容量'),
('SP_08_05', 'SCENE_08', 'fault_duration', '故障时长', 'int', '分钟', 10, 480, '120', NULL, TRUE, 5, '故障参数', '故障持续时间'),
('SP_08_06', 'SCENE_08', 'enable_repair', '启用抢修', 'boolean', NULL, NULL, NULL, 'true', NULL, FALSE, 6, '响应设置', '是否进行故障修复'),
('SP_08_07', 'SCENE_08', 'repair_delay', '抢修响应时间', 'int', '分钟', 10, 120, '30', NULL, FALSE, 7, '响应设置', '从故障到开始修复的时间');

-- 场景9：电网调度场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name, help_text) VALUES
('SP_09_01', 'SCENE_09', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-02-01 10:00:00', NULL, TRUE, 1, '时间设置', '调度开始时间'),
('SP_09_02', 'SCENE_09', 'event_type', '调度类型', 'string', NULL, NULL, NULL, 'AGC调度', 'AGC调度,电压暂降,限电指令', TRUE, 2, '调度参数', '选择调度事件类型'),
('SP_09_03', 'SCENE_09', 'target_power', 'AGC目标功率', 'float', 'MW', 0, 100, '50', NULL, FALSE, 3, 'AGC参数', 'AGC调度目标功率值'),
('SP_09_04', 'SCENE_09', 'ramp_rate', '爬坡速率', 'float', 'MW/min', 0.5, 10, '3', NULL, FALSE, 4, 'AGC参数', '功率调整速率'),
('SP_09_05', 'SCENE_09', 'voltage_sag_depth', '电压跌落深度', 'float', '%', 10, 50, '30', NULL, FALSE, 5, '电压参数', '电压暂降的深度'),
('SP_09_06', 'SCENE_09', 'curtailment_ratio', '限电比例', 'float', '%', 0, 100, '50', NULL, FALSE, 6, '限电参数', '限电指令的功率限制比例');

-- 场景10：综合复杂场景
INSERT INTO scenario_parameters (param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name, help_text) VALUES
('SP_10_01', 'SCENE_10', 'start_time', '开始时间', 'datetime', NULL, NULL, NULL, '2024-05-15 08:00:00', NULL, TRUE, 1, '基础设置', '仿真开始时间'),
('SP_10_02', 'SCENE_10', 'duration', '持续时长', 'int', '小时', 2, 12, '8', NULL, TRUE, 2, '基础设置', '仿真总时长'),
('SP_10_03', 'SCENE_10', 'weather_events', '天气事件', 'string', NULL, NULL, NULL, '多云+阵雨', '晴朗,多云,降雨,高温,雾霾', TRUE, 3, '事件组合', '选择天气事件组合'),
('SP_10_04', 'SCENE_10', 'equipment_faults', '设备故障', 'string', NULL, NULL, NULL, '逆变器故障', '无故障,组件失配,逆变器故障,汇流箱故障', TRUE, 4, '事件组合', '选择设备故障类型'),
('SP_10_05', 'SCENE_10', 'grid_events', '电网事件', 'string', NULL, NULL, NULL, 'AGC调度', '无事件,AGC调度,电压暂降,限电指令', TRUE, 5, '事件组合', '选择电网事件类型'),
('SP_10_06', 'SCENE_10', 'event_overlap', '事件重叠', 'boolean', NULL, NULL, NULL, 'true', NULL, FALSE, 6, '高级设置', '是否允许事件时间重叠');