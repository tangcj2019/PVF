-- ============================================
-- 3. 插入事件类型数据
-- ============================================

-- 清空已有数据（保持数据一致性）
DELETE FROM event_types;

-- 一级分类（5大类）
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_WEATHER', NULL, '气象环境事件', 'WEATHER', '包含所有天气和环境相关事件', 'v1.0', TRUE),
('EVT_DEVICE', NULL, '设备故障事件', 'DEVICE', '包含所有设备和��件故障事件', 'v1.0', TRUE),
('EVT_GRID', NULL, '电网调度事件', 'GRID', '包含电网状态和调度指令事件', 'v1.0', TRUE),
('EVT_MAINTAIN', NULL, '运维管理事件', 'MAINTENANCE', '包含运维和管理相关事件', 'v1.0', TRUE),
('EVT_DATA', NULL, '数据质量事件', 'DATA', '包含数据和通信相关事件', 'v1.0', TRUE);

-- 二级分类 - 气象环境事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_WEATHER_IRRAD', 'EVT_WEATHER', '辐照类事件', 'WEATHER', '影响光照强度的事件', 'v1.0', TRUE),
('EVT_WEATHER_TEMP', 'EVT_WEATHER', '温度类事件', 'WEATHER', '影响温度的事件', 'v1.0', TRUE),
('EVT_WEATHER_PRECIP', 'EVT_WEATHER', '降水类事件', 'WEATHER', '雨雪冰雹等降水事件', 'v1.0', TRUE),
('EVT_WEATHER_WIND', 'EVT_WEATHER', '风况类事件', 'WEATHER', '风速风向相关事件', 'v1.0', TRUE);

-- 三级分类 - 辐照类事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_CLOUD_SINGLE', 'EVT_WEATHER_IRRAD', '单片云遮挡', 'WEATHER', '单片云经过造成的遮挡', 'v1.0', TRUE),
('EVT_CLOUD_MULTI', 'EVT_WEATHER_IRRAD', '多云间歇遮挡', 'WEATHER', '多云天气的间歇性遮挡', 'v1.0', TRUE),
('EVT_HAZE', 'EVT_WEATHER_IRRAD', '雾霾遮挡', 'WEATHER', '雾霾天气造成的透光率下降', 'v1.0', TRUE),
('EVT_SHADOW_FIXED', 'EVT_WEATHER_IRRAD', '固定阴影遮挡', 'WEATHER', '建筑物山体等固定阴影', 'v1.0', TRUE),
('EVT_SHADOW_MOVE', 'EVT_WEATHER_IRRAD', '移动阴影遮挡', 'WEATHER', '云影鸟群等移动阴影', 'v1.0', TRUE);

-- 三级分类 - 温度类事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_TEMP_HIGH', 'EVT_WEATHER_TEMP', '极端高温', 'WEATHER', '环境温度超过40度', 'v1.0', TRUE),
('EVT_TEMP_LOW', 'EVT_WEATHER_TEMP', '极端低温', 'WEATHER', '环境温度低于零下20度', 'v1.0', TRUE),
('EVT_TEMP_RAPID', 'EVT_WEATHER_TEMP', '温度骤变', 'WEATHER', '短时间内温度剧烈变化', 'v1.0', TRUE),
('EVT_HOTSPOT', 'EVT_WEATHER_TEMP', '热斑效应', 'WEATHER', '组件局部过热', 'v1.0', TRUE);

-- 三级分类 - 降水类事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_RAIN_LIGHT', 'EVT_WEATHER_PRECIP', '小雨', 'WEATHER', '降雨强度0.1-2.5mm/h', 'v1.0', TRUE),
('EVT_RAIN_MODERATE', 'EVT_WEATHER_PRECIP', '中雨', 'WEATHER', '降雨强度2.5-8mm/h', 'v1.0', TRUE),
('EVT_RAIN_HEAVY', 'EVT_WEATHER_PRECIP', '大雨暴雨', 'WEATHER', '降雨强度>8mm/h', 'v1.0', TRUE),
('EVT_SNOW', 'EVT_WEATHER_PRECIP', '降雪', 'WEATHER', '雪覆盖组件表面', 'v1.0', TRUE),
('EVT_HAIL', 'EVT_WEATHER_PRECIP', '冰雹', 'WEATHER', '冰雹可能损坏组件', 'v1.0', TRUE);

-- 三级分类 - 风况类事件  
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_WIND_STRONG', 'EVT_WEATHER_WIND', '强风', 'WEATHER', '风速10-20m/s', 'v1.0', TRUE),
('EVT_WIND_TYPHOON', 'EVT_WEATHER_WIND', '台风', 'WEATHER', '风速>20m/s', 'v1.0', TRUE),
('EVT_DUST_STORM', 'EVT_WEATHER_WIND', '沙尘暴', 'WEATHER', '沙尘天气影响', 'v1.0', TRUE);

-- 二级分类 - 设备故障事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_DEVICE_PV', 'EVT_DEVICE', '光伏组件故障', 'DEVICE', '光伏组件相关故障', 'v1.0', TRUE),
('EVT_DEVICE_INV', 'EVT_DEVICE', '逆变器故障', 'DEVICE', '逆变器相关故障', 'v1.0', TRUE),
('EVT_DEVICE_COMB', 'EVT_DEVICE', '汇流设备故障', 'DEVICE', '汇流箱变压器等故障', 'v1.0', TRUE),
('EVT_DEVICE_TRACK', 'EVT_DEVICE', '跟踪系统故障', 'DEVICE', '跟踪支架相关故障', 'v1.0', TRUE);

-- 三级分类 - 光伏组件故障
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_PV_MISMATCH', 'EVT_DEVICE_PV', '组件失配', 'DEVICE', '组件参数不一致', 'v1.0', TRUE),
('EVT_PV_DIODE', 'EVT_DEVICE_PV', '二极管故障', 'DEVICE', '旁路二极管失效', 'v1.0', TRUE),
('EVT_PV_JBOX', 'EVT_DEVICE_PV', '接线盒故障', 'DEVICE', '接线盒烧毁进水等', 'v1.0', TRUE),
('EVT_PV_PID', 'EVT_DEVICE_PV', 'PID效应', 'DEVICE', '电势诱导衰减', 'v1.0', TRUE),
('EVT_PV_LID', 'EVT_DEVICE_PV', 'LID衰减', 'DEVICE', '光致衰减', 'v1.0', TRUE),
('EVT_PV_CRACK', 'EVT_DEVICE_PV', '隐裂破损', 'DEVICE', '组件物理损伤', 'v1.0', TRUE),
('EVT_PV_DUST', 'EVT_DEVICE_PV', '灰尘积累', 'DEVICE', '表面污染', 'v1.0', TRUE),
('EVT_PV_SOIL', 'EVT_DEVICE_PV', '局部污染', 'DEVICE', '鸟粪树叶等遮挡', 'v1.0', TRUE);

-- 三级分类 - 逆变器故障
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_INV_IGBT', 'EVT_DEVICE_INV', 'IGBT故障', 'DEVICE', '功率模块故障', 'v1.0', TRUE),
('EVT_INV_DC', 'EVT_DEVICE_INV', '直流侧故障', 'DEVICE', '直流输入异常', 'v1.0', TRUE),
('EVT_INV_AC', 'EVT_DEVICE_INV', '交流侧故障', 'DEVICE', '交流输出异常', 'v1.0', TRUE),
('EVT_INV_COMM', 'EVT_DEVICE_INV', '通信故障', 'DEVICE', '逆变器通信中断', 'v1.0', TRUE),
('EVT_INV_SENSOR', 'EVT_DEVICE_INV', '传感器故障', 'DEVICE', '温度电流传感器异常', 'v1.0', TRUE),
('EVT_INV_PROTECT', 'EVT_DEVICE_INV', '保护动作', 'DEVICE', '过温过流等保护', 'v1.0', TRUE);

-- 三级分类 - 汇流设备故障
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_COMB_FUSE', 'EVT_DEVICE_COMB', '熔断器熔断', 'DEVICE', '汇流箱熔断器故障', 'v1.0', TRUE),
('EVT_COMB_SPD', 'EVT_DEVICE_COMB', '防雷器失效', 'DEVICE', 'SPD劣化或损坏', 'v1.0', TRUE),
('EVT_COMB_CABLE', 'EVT_DEVICE_COMB', '电缆故障', 'DEVICE', '电缆老化破损', 'v1.0', TRUE),
('EVT_COMB_TRANS', 'EVT_DEVICE_COMB', '变压器故障', 'DEVICE', '升压变压器异常', 'v1.0', TRUE);

-- 三级分类 - 跟踪系统故障
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_TRACK_MECH', 'EVT_DEVICE_TRACK', '机械故障', 'DEVICE', '传动机构卡滞', 'v1.0', TRUE),
('EVT_TRACK_CTRL', 'EVT_DEVICE_TRACK', '控制故障', 'DEVICE', '跟踪控制异常', 'v1.0', TRUE),
('EVT_TRACK_WIND', 'EVT_DEVICE_TRACK', '大风保护', 'DEVICE', '大风收平保护', 'v1.0', TRUE);

-- 二级分类 - 电网调度事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_GRID_VOLTAGE', 'EVT_GRID', '电压事件', 'GRID', '电网电压异常', 'v1.0', TRUE),
('EVT_GRID_FREQ', 'EVT_GRID', '频率事件', 'GRID', '电网频率异常', 'v1.0', TRUE),
('EVT_GRID_DISPATCH', 'EVT_GRID', '调度指令', 'GRID', '电网调度控制指令', 'v1.0', TRUE);

-- 三级分类 - 电压事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_VOLT_SAG', 'EVT_GRID_VOLTAGE', '电压暂降', 'GRID', '电压跌落到90%以下', 'v1.0', TRUE),
('EVT_VOLT_SWELL', 'EVT_GRID_VOLTAGE', '电压暂升', 'GRID', '电压升高到110%以上', 'v1.0', TRUE),
('EVT_VOLT_FLICKER', 'EVT_GRID_VOLTAGE', '电压闪变', 'GRID', '电压波动', 'v1.0', TRUE);

-- 三级分类 - 频率事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_FREQ_DEV', 'EVT_GRID_FREQ', '频率偏差', 'GRID', '频率偏离50Hz', 'v1.0', TRUE),
('EVT_FREQ_JUMP', 'EVT_GRID_FREQ', '频率突变', 'GRID', '频率快速变化', 'v1.0', TRUE);

-- 三级分类 - 调度指令
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_DISP_AGC', 'EVT_GRID_DISPATCH', 'AGC调度', 'GRID', '有功功率控制', 'v1.0', TRUE),
('EVT_DISP_AVC', 'EVT_GRID_DISPATCH', 'AVC调度', 'GRID', '无功电压控制', 'v1.0', TRUE),
('EVT_DISP_LIMIT', 'EVT_GRID_DISPATCH', '限电指令', 'GRID', '弃光限电', 'v1.0', TRUE),
('EVT_DISP_CHECK', 'EVT_GRID_DISPATCH', '考核事件', 'GRID', '两个细则考核', 'v1.0', TRUE);

-- 二级分类 - 运维管理事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_MAINT_PLAN', 'EVT_MAINTAIN', '计划性维护', 'MAINTENANCE', '定期检修维护', 'v1.0', TRUE),
('EVT_MAINT_EMER', 'EVT_MAINTAIN', '应急处置', 'MAINTENANCE', '故障抢修', 'v1.0', TRUE);

-- 三级分类 - 计划性维护
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_PLAN_CLEAN', 'EVT_MAINT_PLAN', '组件清洗', 'MAINTENANCE', '定期清洗作业', 'v1.0', TRUE),
('EVT_PLAN_CHECK', 'EVT_MAINT_PLAN', '定期巡检', 'MAINTENANCE', '例行检查', 'v1.0', TRUE),
('EVT_PLAN_TEST', 'EVT_MAINT_PLAN', '性能测试', 'MAINTENANCE', 'IV曲线测试等', 'v1.0', TRUE);

-- 三级分类 - 应急处置
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_EMER_REPAIR', 'EVT_MAINT_EMER', '故障抢修', 'MAINTENANCE', '紧急故障处理', 'v1.0', TRUE),
('EVT_EMER_SAFETY', 'EVT_MAINT_EMER', '安全事件', 'MAINTENANCE', '火灾等安全事故', 'v1.0', TRUE);

-- 二级分类 - 数据质量事件
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_DATA_MEASURE', 'EVT_DATA', '测量异常', 'DATA', '传感器测量异常', 'v1.0', TRUE),
('EVT_DATA_COMM', 'EVT_DATA', '通信异常', 'DATA', '数据通信问题', 'v1.0', TRUE);

-- 三级分类 - 测量异常
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_MEAS_DRIFT', 'EVT_DATA_MEASURE', '数据漂移', 'DATA', '传感器漂移', 'v1.0', TRUE),
('EVT_MEAS_JUMP', 'EVT_DATA_MEASURE', '数据跳变', 'DATA', '异常跳变', 'v1.0', TRUE),
('EVT_MEAS_LOSS', 'EVT_DATA_MEASURE', '数据缺失', 'DATA', '数据丢失', 'v1.0', TRUE);

-- 三级分类 - 通信异常
INSERT INTO event_types (type_id, parent_id, type_name, category, description, version, is_active) VALUES
('EVT_COMM_DELAY', 'EVT_DATA_COMM', '通信延迟', 'DATA', '数据传输延迟', 'v1.0', TRUE),
('EVT_COMM_LOSS', 'EVT_DATA_COMM', '通信中断', 'DATA', '通信完全中断', 'v1.0', TRUE),
('EVT_COMM_ERROR', 'EVT_DATA_COMM', '通信错误', 'DATA', '数据传输错误', 'v1.0', TRUE);

-- ============================================
-- 4. 插入事件参数模板数据
-- ============================================

-- 清空已有数据
DELETE FROM event_parameters;

-- 单片云遮挡参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P001', 'EVT_CLOUD_SINGLE', '云层类型', 'string', NULL, NULL, NULL, '积云', TRUE, 'in:积云,层云,卷云,雨云'),
('P002', 'EVT_CLOUD_SINGLE', '云层厚度', 'float', '米', 100, 5000, '1000', TRUE, 'range:100-5000'),
('P003', 'EVT_CLOUD_SINGLE', '云层高度', 'float', '米', 500, 10000, '2000', FALSE, 'range:500-10000'),
('P004', 'EVT_CLOUD_SINGLE', '遮挡速度', 'float', 'm/s', 1, 50, '10', TRUE, 'range:1-50'),
('P005', 'EVT_CLOUD_SINGLE', '透光率', 'float', '%', 0, 90, '50', TRUE, 'range:0-90'),
('P006', 'EVT_CLOUD_SINGLE', '影响面积', 'float', '%', 10, 100, '80', TRUE, 'range:10-100'),
('P007', 'EVT_CLOUD_SINGLE', '边缘效应', 'string', NULL, NULL, NULL, '渐变', FALSE, 'in:渐变,突变');

-- 多云间歇遮挡参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P008', 'EVT_CLOUD_MULTI', '云量等级', 'int', '级', 1, 8, '5', TRUE, 'range:1-8'),
('P009', 'EVT_CLOUD_MULTI', '间歇频率', 'float', '次/小时', 1, 60, '10', TRUE, 'range:1-60'),
('P010', 'EVT_CLOUD_MULTI', '单次持续时间', 'int', '秒', 10, 600, '60', TRUE, 'range:10-600'),
('P011', 'EVT_CLOUD_MULTI', '空间分布', 'string', NULL, NULL, NULL, '均匀', FALSE, 'in:均匀,聚集,带状');

-- 雾霾遮挡参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P012', 'EVT_HAZE', 'PM2.5浓度', 'float', 'μg/m³', 0, 500, '150', TRUE, 'range:0-500'),
('P013', 'EVT_HAZE', '能见度', 'float', '米', 50, 10000, '1000', TRUE, 'range:50-10000'),
('P014', 'EVT_HAZE', '气溶胶光学厚度', 'float', NULL, 0.1, 3.0, '0.5', FALSE, 'range:0.1-3.0');

-- 极端高温参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P015', 'EVT_TEMP_HIGH', '环境温度', 'float', '°C', 40, 50, '45', TRUE, 'range:40-50'),
('P016', 'EVT_TEMP_HIGH', '组件温度', 'float', '°C', 60, 85, '70', TRUE, 'range:60-85'),
('P017', 'EVT_TEMP_HIGH', '温升速率', 'float', '°C/min', 0.1, 5, '1', FALSE, 'range:0.1-5');

-- 小雨参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P018', 'EVT_RAIN_LIGHT', '降雨强度', 'float', 'mm/h', 0.1, 2.5, '1.5', TRUE, 'range:0.1-2.5'),
('P019', 'EVT_RAIN_LIGHT', '透光率降低', 'float', '%', 5, 15, '10', TRUE, 'range:5-15'),
('P020', 'EVT_RAIN_LIGHT', '清洗效应提升', 'float', '%', 1, 3, '2', FALSE, 'range:1-3');

-- 中雨参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P021', 'EVT_RAIN_MODERATE', '降雨强度', 'float', 'mm/h', 2.5, 8, '5', TRUE, 'range:2.5-8'),
('P022', 'EVT_RAIN_MODERATE', '透光率降低', 'float', '%', 15, 30, '20', TRUE, 'range:15-30'),
('P023', 'EVT_RAIN_MODERATE', '组件温度降低', 'float', '°C', 5, 10, '7', FALSE, 'range:5-10');

-- 强风参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P024', 'EVT_WIND_STRONG', '风速', 'float', 'm/s', 10, 20, '15', TRUE, 'range:10-20'),
('P025', 'EVT_WIND_STRONG', '组件振动幅度', 'float', 'mm', 1, 10, '3', FALSE, 'range:1-10'),
('P026', 'EVT_WIND_STRONG', '散热效果提升', 'float', '%', 5, 20, '10', FALSE, 'range:5-20');

-- 组件失配参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P027', 'EVT_PV_MISMATCH', '失配类型', 'string', NULL, NULL, NULL, '电流失配', TRUE, 'in:电流失配,电压失配'),
('P028', 'EVT_PV_MISMATCH', '失配度', 'float', '%', 5, 30, '10', TRUE, 'range:5-30'),
('P029', 'EVT_PV_MISMATCH', '影响组串数', 'int', '个', 1, 20, '1', TRUE, 'range:1-20');

-- 逆变器IGBT故障参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P030', 'EVT_INV_IGBT', '故障相', 'string', NULL, NULL, NULL, 'A', TRUE, 'in:A,B,C'),
('P031', 'EVT_INV_IGBT', '故障类型', 'string', NULL, NULL, NULL, '开路', TRUE, 'in:开路,短路'),
('P032', 'EVT_INV_IGBT', '降额运行', 'float', '%', 0, 66, '33', TRUE, 'range:0-66');

-- 电压暂降参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P033', 'EVT_VOLT_SAG', '跌落深度', 'float', '%', 10, 90, '30', TRUE, 'range:10-90'),
('P034', 'EVT_VOLT_SAG', '持续时间', 'float', '周期', 0.5, 30, '5', TRUE, 'range:0.5-30'),
('P035', 'EVT_VOLT_SAG', '触发LVRT', 'boolean', NULL, NULL, NULL, 'true', FALSE, 'boolean');

-- AGC调度参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P036', 'EVT_DISP_AGC', '目标功率', 'float', 'MW', 0, 100, '50', TRUE, 'range:0-100'),
('P037', 'EVT_DISP_AGC', '爬坡速率', 'float', 'MW/min', 0.1, 10, '2', TRUE, 'range:0.1-10'),
('P038', 'EVT_DISP_AGC', '响应延迟', 'int', '秒', 1, 60, '5', FALSE, 'range:1-60');

-- 限电指令参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P039', 'EVT_DISP_LIMIT', '限电比例', 'float', '%', 0, 100, '30', TRUE, 'range:0-100'),
('P040', 'EVT_DISP_LIMIT', '限电原因', 'string', NULL, NULL, NULL, '消纳', TRUE, 'in:消纳,检修,故障,调峰'),
('P041', 'EVT_DISP_LIMIT', '提前通知时间', 'int', '分钟', 0, 60, '15', FALSE, 'range:0-60');

-- 组件清洗参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P042', 'EVT_PLAN_CLEAN', '清洗方式', 'string', NULL, NULL, NULL, '机器人', TRUE, 'in:人工,机器人,喷淋'),
('P043', 'EVT_PLAN_CLEAN', '清洗耗时', 'float', '小时/MW', 0.5, 5, '2', TRUE, 'range:0.5-5'),
('P044', 'EVT_PLAN_CLEAN', '效率提升', 'float', '%', 3, 15, '8', TRUE, 'range:3-15');

-- 数据缺失参数
INSERT INTO event_parameters (param_id, type_id, param_name, param_type, unit, min_value, max_value, default_value, is_required, validation_rule) VALUES
('P045', 'EVT_MEAS_LOSS', '缺失率', 'float', '%', 0, 100, '10', TRUE, 'range:0-100'),
('P046', 'EVT_MEAS_LOSS', '缺失时长', 'int', '分钟', 1, 1440, '60', TRUE, 'range:1-1440'),
('P047', 'EVT_MEAS_LOSS', '补全方法', 'string', NULL, NULL, NULL, '线性插值', FALSE, 'in:线性插值,样条插值,历史均值,不处理');

-- ============================================
-- 5. 插入示例仿真方案数据
-- ============================================

-- 清空已有数据
DELETE FROM simulation_scenarios;

INSERT INTO simulation_scenarios (scenario_id, scenario_name, station_id, start_time, end_time, time_step, speed_factor, status, created_by) VALUES
('SCN_20240115_001', '春季多云天气影响分析', 'STATION_001', '2024-03-15 06:00:00', '2024-03-15 18:00:00', 15, 10, 'completed', 'admin'),
('SCN_20240115_002', '夏季高温性能评估', 'STATION_001', '2024-06-15 05:00:00', '2024-06-15 19:00:00', 5, 20, 'completed', 'admin'),
('SCN_20240115_003', '雨季清洗效应研究', 'STATION_002', '2024-07-20 06:00:00', '2024-07-20 18:00:00', 15, 5, 'running', 'user001'),
('SCN_20240115_004', '设备故障连锁反应', 'STATION_003', '2024-01-10 08:00:00', '2024-01-10 16:00:00', 10, 1, 'ready', 'user002'),
('SCN_20240115_005', '电网调度响应测试', 'STATION_001', '2024-02-01 09:00:00', '2024-02-01 15:00:00', 1, 100, 'draft', 'admin');

-- ============================================
-- 6. 插入事件实例数据
-- ============================================

-- 清空已有数据
DELETE FROM event_instances;

-- 场景1：春季多云天气影响分析 - 事件实例
INSERT INTO event_instances (instance_id, scenario_id, type_id, event_name, trigger_time, duration, priority, parameters, status) VALUES
('INST_001', 'SCN_20240115_001', 'EVT_CLOUD_MULTI', '上午多云间歇遮挡', '2024-03-15 09:00:00', 7200, 8, '{"云量等级": 6, "间歇频率": 15, "单次持续时间": 120, "空间分布": "聚集"}', 'completed'),
('INST_002', 'SCN_20240115_001', 'EVT_CLOUD_SINGLE', '中午单片云经过', '2024-03-15 12:30:00', 600, 7, '{"云层类型": "积云", "云层厚度": 1500, "遮挡速度": 8, "透光率": 40, "影响面积": 60}', 'completed'),
('INST_003', 'SCN_20240115_001', 'EVT_TEMP_RAPID', '午后温度骤变', '2024-03-15 14:00:00', 1800, 5, '{"变化幅度": 8, "变化时长": 30}', 'completed');

-- 场景2：夏季高温性能评估 - 事件实例
INSERT INTO event_instances (instance_id, scenario_id, type_id, event_name, trigger_time, duration, priority, parameters, status) VALUES
('INST_004', 'SCN_20240115_002', 'EVT_TEMP_HIGH', '全天高温影响', '2024-06-15 10:00:00', 25200, 9, '{"环境温度": 42, "组件温度": 75, "温升速率": 2}', 'completed'),
('INST_005', 'SCN_20240115_002', 'EVT_HOTSPOT', '热斑效应', '2024-06-15 13:00:00', 3600, 8, '{"热斑位置": "A12-B05", "温差": 25, "影响范围": "组串"}', 'completed'),
('INST_006', 'SCN_20240115_002', 'EVT_INV_PROTECT', '逆变器过温保护', '2024-06-15 14:30:00', 1800, 7, '{"保护类型": "过温", "降额比例": 30}', 'completed');

-- 场景3：雨季清洗效应研究 - 事件实例
INSERT INTO event_instances (instance_id, scenario_id, type_id, event_name, trigger_time, duration, priority, parameters, status) VALUES
('INST_007', 'SCN_20240115_003', 'EVT_PV_DUST', '清洗前灰尘积累', '2024-07-20 06:00:00', 0, 6, '{"污秽等级": 3, "透光率损失": 25}', 'triggered'),
('INST_008', 'SCN_20240115_003', 'EVT_RAIN_LIGHT', '上午小雨', '2024-07-20 09:00:00', 3600, 7, '{"降雨强度": 1.8, "透光率降低": 12, "清洗效应提升": 2}', 'pending'),
('INST_009', 'SCN_20240115_003', 'EVT_RAIN_MODERATE', '午后中雨', '2024-07-20 14:00:00', 5400, 8, '{"降雨强度": 5.5, "透光率降低": 25, "组件温度降低": 8}', 'pending');

-- 场景4：设备故障连锁反应 - 事件实例
INSERT INTO event_instances (instance_id, scenario_id, type_id, event_name, trigger_time, duration, priority, parameters, status) VALUES
('INST_010', 'SCN_20240115_004', 'EVT_PV_MISMATCH', '组件失配故障', '2024-01-10 09:00:00', 0, 7, '{"失配类型": "电流失配", "失配度": 15, "影响组串数": 3}', 'pending'),
('INST_011', 'SCN_20240115_004', 'EVT_INV_IGBT', '逆变器IGBT故障', '2024-01-10 10:30:00', 0, 9, '{"故障相": "B", "故障类型": "开路", "降额运行": 33}', 'pending'),
('INST_012', 'SCN_20240115_004', 'EVT_EMER_REPAIR', '紧急抢修', '2024-01-10 11:00:00', 7200, 10, '{"响应时间": 30, "修复时长": 120, "备件更换": true}', 'pending');

-- 场景5：电网调度响应测试 - 事件实例
INSERT INTO event_instances (instance_id, scenario_id, type_id, event_name, trigger_time, duration, priority, parameters, status) VALUES
('INST_013', 'SCN_20240115_005', 'EVT_DISP_AGC', 'AGC功率调节', '2024-02-01 10:00:00', 3600, 8, '{"目标功率": 35, "爬坡速率": 3, "响应延迟": 5}', 'pending'),
('INST_014', 'SCN_20240115_005', 'EVT_VOLT_SAG', '电压暂降事件', '2024-02-01 11:30:00', 5, 9, '{"跌落深度": 40, "持续时间": 10, "触发LVRT": true}', 'pending'),
('INST_015', 'SCN_20240115_005', 'EVT_DISP_LIMIT', '午间限电', '2024-02-01 12:00:00', 7200, 7, '{"限电比例": 50, "限电原因": "调峰", "提前通知时间": 30}', 'pending');

-- ============================================
-- 7. 插入事件执行日志数据（示例）
-- ============================================

-- 清空已有数据
DELETE FROM event_logs;

INSERT INTO event_logs (instance_id, execution_time, actual_trigger_time, impact_metrics, status, error_message) VALUES
('INST_001', '2024-03-15 09:00:15', '2024-03-15 09:00:00', '{"功率损失": 350, "影响时长": 7200, "平均透光率": 65}', 'completed', NULL),
('INST_002', '2024-03-15 12:30:08', '2024-03-15 12:30:00', '{"功率损失": 200, "影响时长": 600, "最低透光率": 40}', 'completed', NULL),
('INST_003', '2024-03-15 14:00:12', '2024-03-15 14:00:00', '{"温度变化": 8, "功率波动": 150, "效率变化": -3}', 'completed', NULL),
('INST_004', '2024-06-15 10:00:05', '2024-06-15 10:00:00', '{"平均温降额": 15, "累计能量损失": 120, "最高组件温度": 75}', 'completed', NULL),
('INST_005', '2024-06-15 13:00:10', '2024-06-15 13:00:00', '{"热斑数量": 2, "功率损失": 50, "风险等级": "中"}', 'completed', NULL),
('INST_006', '2024-06-15 14:30:03', '2024-06-15 14:30:00', '{"降额功率": 300, "保护次数": 1, "恢复时间": 30}', 'completed', NULL),
('INST_007', '2024-07-20 06:00:02', '2024-07-20 06:00:00', '{"初始透光率": 75, "清洗需求": "高", "预期提升": 25}', 'triggered', NULL);

-- ============================================
-- 8. 插入自定义事件扩展数据（示例）
-- ============================================

-- 清空已有数据
DELETE FROM custom_events;

INSERT INTO custom_events (custom_id, base_type_id, custom_name, custom_params, calculation_script, created_by) VALUES
('CUST_001', 'EVT_CLOUD_SINGLE', '台风云系影响', 
'{"云层厚度": 3000, "移动速度": 30, "旋转特征": true, "降雨概率": 80}',
'def calculate_impact(params, state):\n    base_impact = params["云层厚度"] / 100\n    speed_factor = params["移动速度"] / 10\n    rain_factor = params["降雨概率"] / 100\n    return base_impact * speed_factor * rain_factor',
'user001'),

('CUST_002', 'EVT_PV_DUST', '鸟粪定点遮挡',
'{"遮挡面积": 100, "位置分布": "随机", "清理难度": "高", "热斑风险": 70}',
'def calculate_impact(params, state):\n    area_impact = params["遮挡面积"] / 1000\n    risk_factor = params["热斑风险"] / 100\n    return {"功率损失": area_impact * 100, "热斑风险": risk_factor}',
'user002'),

('CUST_003', 'EVT_DISP_AGC', '虚拟电厂聚合调度',
'{"聚合容量": 500, "响应精度": 95, "调节深度": 80, "补偿单价": 0.5}',
'def calculate_impact(params, state):\n    capacity = params["聚合容量"]\n    accuracy = params["响应精度"] / 100\n    depth = params["调节深度"] / 100\n    return {"可调容量": capacity * accuracy * depth}',
'admin');

-- ============================================
-- 9. 创建常用查询视图
-- ============================================

-- 创建事件类型树形结构视图
CREATE OR REPLACE VIEW v_event_type_tree AS
SELECT 
    t1.type_id,
    t1.type_name,
    t1.category,
    t2.type_name as parent_name,
    CASE 
        WHEN t1.parent_id IS NULL THEN '一级'
        WHEN EXISTS (SELECT 1 FROM event_types t3 WHERE t3.parent_id = t1.type_id) THEN '二级'
        ELSE '三级'
    END as level
FROM event_types t1
LEFT JOIN event_types t2 ON t1.parent_id = t2.type_id
WHERE t1.is_active = TRUE;

-- 创建事件实例详情视图
CREATE OR REPLACE VIEW v_event_instance_detail AS
SELECT 
    ei.instance_id,
    ei.event_name,
    ei.trigger_time,
    ei.duration,
    ei.priority,
    ei.status as instance_status,
    et.type_name,
    et.category,
    ss.scenario_name,
    ss.station_id,
    ss.status as scenario_status
FROM event_instances ei
JOIN event_types et ON ei.type_id = et.type_id
JOIN simulation_scenarios ss ON ei.scenario_id = ss.scenario_id;

-- ============================================
-- 10. 测试查询语句
-- ============================================

-- 查看事件类型层级结构
SELECT * FROM v_event_type_tree ORDER BY category, level, type_id;

-- 查看某个场景的所有事件
SELECT * FROM v_event_instance_detail WHERE scenario_name LIKE '%多云%' ORDER BY trigger_time;

-- 统计各类事件数量
SELECT category, COUNT(*) as event_count 
FROM event_types 
WHERE parent_id IS NOT NULL 
GROUP BY category;

-- 查看高优先级事件
SELECT * FROM event_instances WHERE priority >= 8 ORDER BY priority DESC, trigger_time;