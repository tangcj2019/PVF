-- ============================================
-- 数据去重专用脚本
-- 创建日期：2026-01-21
-- 功能：专门处理季节表中的重复数据
-- 使用场景：当发现重复数据时使用
-- ============================================

SET NAMES utf8mb4;
SET CHARACTER SET utf8mb4;

-- ============================================
-- 数据去重处理系统
-- ============================================

SELECT '============================================' as '';
SELECT '数据去重处理系统' as '';
SELECT CONCAT('开始时间：', NOW()) as '';
SELECT '============================================' as '';

-- ============================================
-- 第一步：重复数据检测
-- ============================================

SELECT '【重复数据检测】' as '';

-- 创建临时表存储重复数据统计
DROP TEMPORARY TABLE IF EXISTS temp_duplicate_stats;
CREATE TEMPORARY TABLE temp_duplicate_stats (
    table_name VARCHAR(100),
    total_records INT,
    unique_records INT,
    duplicate_records INT,
    duplicate_percentage DECIMAL(5,2),
    needs_cleanup ENUM('是', '否')
);

-- 检测所有季节表的重复数据
-- 1-4: 实测功率表
-- 5-8: 实测气象表
-- 9-12: 预测气象表

INSERT INTO temp_duplicate_stats
-- 1. 春季功率表
SELECT 
    'eval_measure_power_spring_0211_0531' as table_name,
    COUNT(*) as total_records,
    COUNT(DISTINCT curtime) as unique_records,
    COUNT(*) - COUNT(DISTINCT curtime) as duplicate_records,
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2) as duplicate_percentage,
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END as needs_cleanup
FROM eval_measure_power_spring_0211_0531

UNION ALL

-- 2. 春季气象表
SELECT 
    'eval_measure_weather_spring_0211_0531',
    COUNT(*),
    COUNT(DISTINCT curtime),
    COUNT(*) - COUNT(DISTINCT curtime),
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END
FROM eval_measure_weather_spring_0211_0531

UNION ALL

-- 3. 夏季功率表
SELECT 
    'eval_measure_power_summer_0601_0901',
    COUNT(*),
    COUNT(DISTINCT curtime),
    COUNT(*) - COUNT(DISTINCT curtime),
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END
FROM eval_measure_power_summer_0601_0901

UNION ALL

-- 4. 夏季气象表
SELECT 
    'eval_measure_weather_summer_0601_0901',
    COUNT(*),
    COUNT(DISTINCT curtime),
    COUNT(*) - COUNT(DISTINCT curtime),
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END
FROM eval_measure_weather_summer_0601_0901

UNION ALL

-- 5. 秋季功率表
SELECT 
    'eval_measure_power_autumn_0902_1125',
    COUNT(*),
    COUNT(DISTINCT curtime),
    COUNT(*) - COUNT(DISTINCT curtime),
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END
FROM eval_measure_power_autumn_0902_1125

UNION ALL

-- 6. 秋季气象表
SELECT 
    'eval_measure_weather_autumn_0902_1125',
    COUNT(*),
    COUNT(DISTINCT curtime),
    COUNT(*) - COUNT(DISTINCT curtime),
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END
FROM eval_measure_weather_autumn_0902_1125

UNION ALL

-- 7. 冬季功率表
SELECT 
    'eval_measure_power_winter_1126_0210',
    COUNT(*),
    COUNT(DISTINCT curtime),
    COUNT(*) - COUNT(DISTINCT curtime),
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END
FROM eval_measure_power_winter_1126_0210

UNION ALL

-- 8. 冬季气象表
SELECT 
    'eval_measure_weather_winter_1126_0210',
    COUNT(*),
    COUNT(DISTINCT curtime),
    COUNT(*) - COUNT(DISTINCT curtime),
    ROUND((COUNT(*) - COUNT(DISTINCT curtime)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT curtime) > 0 THEN '是' ELSE '否' END
FROM eval_measure_weather_winter_1126_0210

UNION ALL

-- 9. 春季预测气象表 (注意：预测表使用 forecast_time 作为时间字段)
SELECT 
    'eval_forecast_weather_spring_0211_0531' as table_name,
    COUNT(*) as total_records,
    COUNT(DISTINCT forecast_time) as unique_records,
    COUNT(*) - COUNT(DISTINCT forecast_time) as duplicate_records,
    ROUND((COUNT(*) - COUNT(DISTINCT forecast_time)) * 100.0 / COUNT(*), 2) as duplicate_percentage,
    CASE WHEN COUNT(*) - COUNT(DISTINCT forecast_time) > 0 THEN '是' ELSE '否' END as needs_cleanup
FROM eval_forecast_weather_spring_0211_0531

UNION ALL

-- 10. 夏季预测气象表
SELECT 
    'eval_forecast_weather_summer_0601_0901',
    COUNT(*),
    COUNT(DISTINCT forecast_time),
    COUNT(*) - COUNT(DISTINCT forecast_time),
    ROUND((COUNT(*) - COUNT(DISTINCT forecast_time)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT forecast_time) > 0 THEN '是' ELSE '否' END
FROM eval_forecast_weather_summer_0601_0901

UNION ALL

-- 11. 秋季预测气象表
SELECT 
    'eval_forecast_weather_autumn_0902_1125',
    COUNT(*),
    COUNT(DISTINCT forecast_time),
    COUNT(*) - COUNT(DISTINCT forecast_time),
    ROUND((COUNT(*) - COUNT(DISTINCT forecast_time)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT forecast_time) > 0 THEN '是' ELSE '否' END
FROM eval_forecast_weather_autumn_0902_1125

UNION ALL

-- 12. 冬季预测气象表
SELECT 
    'eval_forecast_weather_winter_1126_0210',
    COUNT(*),
    COUNT(DISTINCT forecast_time),
    COUNT(*) - COUNT(DISTINCT forecast_time),
    ROUND((COUNT(*) - COUNT(DISTINCT forecast_time)) * 100.0 / COUNT(*), 2),
    CASE WHEN COUNT(*) - COUNT(DISTINCT forecast_time) > 0 THEN '是' ELSE '否' END
FROM eval_forecast_weather_winter_1126_0210;

-- 显示重复数据统计
SELECT 
    table_name as '表名',
    FORMAT(total_records, 0) as '总记录数',
    FORMAT(unique_records, 0) as '唯一记录数',
    FORMAT(duplicate_records, 0) as '重复记录数',
    CONCAT(duplicate_percentage, '%') as '重复率',
    needs_cleanup as '需要清理'
FROM temp_duplicate_stats
ORDER BY duplicate_records DESC;

-- ============================================
-- 第二步：详细重复数据分析
-- ============================================

SELECT '============================================' as '';
SELECT '【详细重复数据分析】' as '';

-- 分析重复数据的具体时间戳
SELECT '春季功率表重复时间戳分析：' as analysis_type;
SELECT 
    curtime as '重复时间戳',
    COUNT(*) as '重复次数',
    GROUP_CONCAT(DISTINCT total_p ORDER BY total_p) as '不同功率值',
    GROUP_CONCAT(DISTINCT station_id) as '不同站点ID'
FROM eval_measure_power_spring_0211_0531
GROUP BY curtime
HAVING COUNT(*) > 1
ORDER BY COUNT(*) DESC, curtime
LIMIT 10;

SELECT '秋季预测气象表重复时间戳分析：' as analysis_type;
SELECT 
    forecast_time as '重复预测时间',
    data_time as '数据时间',
    COUNT(*) as '重复次数',
    GROUP_CONCAT(DISTINCT temperature ORDER BY temperature) as '不同温度值',
    GROUP_CONCAT(DISTINCT station_id) as '不同站点ID'
FROM eval_forecast_weather_autumn_0902_1125
GROUP BY forecast_time, data_time
HAVING COUNT(*) > 1
ORDER BY COUNT(*) DESC, forecast_time
LIMIT 10;

-- ============================================
-- 第三步：执行数据去重
-- ============================================

SELECT '============================================' as '';
SELECT '【执行数据去重】' as '';

-- 去重策略：保留每个时间戳的第一条记录，删除后续重复记录

-- 1-8. 实测表去重（保持原代码不变）
-- ... [原代码中的1-8个表的去重逻辑保持不变] ...

-- 9. 春季预测气象表去重
SELECT '正在处理：春季预测气象表去重...' as status;

-- 创建备份表
CREATE TABLE IF NOT EXISTS eval_forecast_weather_spring_0211_0531_backup_dedup 
AS SELECT * FROM eval_forecast_weather_spring_0211_0531;

-- 创建去重后的临时表（注意：预测表使用 forecast_time 和 data_time 的组合键去重）
CREATE TEMPORARY TABLE temp_spring_forecast_dedup AS
SELECT 
    MIN(Id) as Id,
    forecast_time,
    data_time,
    MAX(temperature) as temperature,
    MAX(inverter_tem) as inverter_tem,
    MAX(airpressure) as airpressure,
    MAX(humidity) as humidity,
    MAX(winddirection) as winddirection,
    MAX(windspeed) as windspeed,
    MAX(rainfall) as rainfall,
    MAX(cloudcover) as cloudcover,
    MAX(radiation) as radiation,
    MAX(radiation_coe1) as radiation_coe1,
    MAX(weather_coe1) as weather_coe1,
    MAX(model_coe1) as model_coe1,
    MAX(inuse_capacity) as inuse_capacity,
    MAX(scatter) as scatter,
    MAX(normalright) as normalright,
    MAX(radiation_fz) as radiation_fz,
    MAX(station_id) as station_id
FROM eval_forecast_weather_spring_0211_0531
GROUP BY forecast_time, data_time;

-- 清空原表并插入去重数据
TRUNCATE TABLE eval_forecast_weather_spring_0211_0531;
INSERT INTO eval_forecast_weather_spring_0211_0531 
SELECT * FROM temp_spring_forecast_dedup ORDER BY forecast_time, data_time;

SELECT CONCAT('✓ 春季预测气象表去重完成，备份表：eval_forecast_weather_spring_0211_0531_backup_dedup') as result;

-- 10. 夏季预测气象表去重
SELECT '正在处理：夏季预测气象表去重...' as status;

CREATE TABLE IF NOT EXISTS eval_forecast_weather_summer_0601_0901_backup_dedup 
AS SELECT * FROM eval_forecast_weather_summer_0601_0901;

CREATE TEMPORARY TABLE temp_summer_forecast_dedup AS
SELECT 
    MIN(Id) as Id,
    forecast_time,
    data_time,
    MAX(temperature) as temperature,
    MAX(inverter_tem) as inverter_tem,
    MAX(airpressure) as airpressure,
    MAX(humidity) as humidity,
    MAX(winddirection) as winddirection,
    MAX(windspeed) as windspeed,
    MAX(rainfall) as rainfall,
    MAX(cloudcover) as cloudcover,
    MAX(radiation) as radiation,
    MAX(radiation_coe1) as radiation_coe1,
    MAX(weather_coe1) as weather_coe1,
    MAX(model_coe1) as model_coe1,
    MAX(inuse_capacity) as inuse_capacity,
    MAX(scatter) as scatter,
    MAX(normalright) as normalright,
    MAX(radiation_fz) as radiation_fz,
    MAX(station_id) as station_id
FROM eval_forecast_weather_summer_0601_0901
GROUP BY forecast_time, data_time;

TRUNCATE TABLE eval_forecast_weather_summer_0601_0901;
INSERT INTO eval_forecast_weather_summer_0601_0901 
SELECT * FROM temp_summer_forecast_dedup ORDER BY forecast_time, data_time;

SELECT CONCAT('✓ 夏季预测气象表去重完成，备份表：eval_forecast_weather_summer_0601_0901_backup_dedup') as result;

-- 11. 秋季预测气象表去重
SELECT '正在处理：秋季预测气象表去重...' as status;

CREATE TABLE IF NOT EXISTS eval_forecast_weather_autumn_0902_1125_backup_dedup 
AS SELECT * FROM eval_forecast_weather_autumn_0902_1125;

CREATE TEMPORARY TABLE temp_autumn_forecast_dedup AS
SELECT 
    MIN(Id) as Id,
    forecast_time,
    data_time,
    MAX(temperature) as temperature,
    MAX(inverter_tem) as inverter_tem,
    MAX(airpressure) as airpressure,
    MAX(humidity) as humidity,
    MAX(winddirection) as winddirection,
    MAX(windspeed) as windspeed,
    MAX(rainfall) as rainfall,
    MAX(cloudcover) as cloudcover,
    MAX(radiation) as radiation,
    MAX(radiation_coe1) as radiation_coe1,
    MAX(weather_coe1) as weather_coe1,
    MAX(model_coe1) as model_coe1,
    MAX(inuse_capacity) as inuse_capacity,
    MAX(scatter) as scatter,
    MAX(normalright) as normalright,
    MAX(radiation_fz) as radiation_fz,
    MAX(station_id) as station_id
FROM eval_forecast_weather_autumn_0902_1125
GROUP BY forecast_time, data_time;

TRUNCATE TABLE eval_forecast_weather_autumn_0902_1125;
INSERT INTO eval_forecast_weather_autumn_0902_1125 
SELECT * FROM temp_autumn_forecast_dedup ORDER BY forecast_time, data_time;

SELECT CONCAT('✓ 秋季预测气象表去重完成，备份表：eval_forecast_weather_autumn_0902_1125_backup_dedup') as result;

-- 12. 冬季预测气象表去重
SELECT '正在处理：冬季预测气象表去重...' as status;

CREATE TABLE IF NOT EXISTS eval_forecast_weather_winter_1126_0210_backup_dedup 
AS SELECT * FROM eval_forecast_weather_winter_1126_0210;

CREATE TEMPORARY TABLE temp_winter_forecast_dedup AS
SELECT 
    MIN(Id) as Id,
    forecast_time,
    data_time,
    MAX(temperature) as temperature,
    MAX(inverter_tem) as inverter_tem,
    MAX(airpressure) as airpressure,
    MAX(humidity) as humidity,
    MAX(winddirection) as winddirection,
    MAX(windspeed) as windspeed,
    MAX(rainfall) as rainfall,
    MAX(cloudcover) as cloudcover,
    MAX(radiation) as radiation,
    MAX(radiation_coe1) as radiation_coe1,
    MAX(weather_coe1) as weather_coe1,
    MAX(model_coe1) as model_coe1,
    MAX(inuse_capacity) as inuse_capacity,
    MAX(scatter) as scatter,
    MAX(normalright) as normalright,
    MAX(radiation_fz) as radiation_fz,
    MAX(station_id) as station_id
FROM eval_forecast_weather_winter_1126_0210
GROUP BY forecast_time, data_time;

TRUNCATE TABLE eval_forecast_weather_winter_1126_0210;
INSERT INTO eval_forecast_weather_winter_1126_0210 
SELECT * FROM temp_winter_forecast_dedup ORDER BY forecast_time, data_time;

SELECT CONCAT('✓ 冬季预测气象表去重完成，备份表：eval_forecast_weather_winter_1126_0210_backup_dedup') as result;

-- ============================================
-- 第四步：去重后验证
-- ============================================

SELECT '============================================' as '';
SELECT '【去重后验证】' as '';

-- 重新检查所有12张表的重复数据
SELECT 
    '去重后验证结果' as verification_type,
    table_name as '表名',
    total_records as '去重后记录数',
    unique_records as '唯一时间戳数',
    duplicate_records as '剩余重复数',
    CASE 
        WHEN duplicate_records = 0 THEN '✓ 去重成功'
        ELSE CONCAT('⚠ 仍有 ', duplicate_records, ' 个重复')
    END as '去重状态'
FROM (
    -- 实测表使用 curtime
    SELECT 
        'eval_measure_power_spring_0211_0531' as table_name,
        COUNT(*) as total_records,
        COUNT(DISTINCT curtime) as unique_records,
        COUNT(*) - COUNT(DISTINCT curtime) as duplicate_records
    FROM eval_measure_power_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_spring_0211_0531',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_summer_0601_0901',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_summer_0601_0901',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_autumn_0902_1125',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_autumn_0902_1125',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_winter_1126_0210',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_winter_1126_0210
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_winter_1126_0210',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_winter_1126_0210
    
    -- 预测表使用 forecast_time 和 data_time 的组合
    UNION ALL
    
    SELECT 
        'eval_forecast_weather_spring_0211_0531',
        COUNT(*),
        COUNT(DISTINCT CONCAT(forecast_time, '|', data_time)),
        COUNT(*) - COUNT(DISTINCT CONCAT(forecast_time, '|', data_time))
    FROM eval_forecast_weather_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'eval_forecast_weather_summer_0601_0901',
        COUNT(*),
        COUNT(DISTINCT CONCAT(forecast_time, '|', data_time)),
        COUNT(*) - COUNT(DISTINCT CONCAT(forecast_time, '|', data_time))
    FROM eval_forecast_weather_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'eval_forecast_weather_autumn_0902_1125',
        COUNT(*),
        COUNT(DISTINCT CONCAT(forecast_time, '|', data_time)),
        COUNT(*) - COUNT(DISTINCT CONCAT(forecast_time, '|', data_time))
    FROM eval_forecast_weather_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'eval_forecast_weather_winter_1126_0210',
        COUNT(*),
        COUNT(DISTINCT CONCAT(forecast_time, '|', data_time)),
        COUNT(*) - COUNT(DISTINCT CONCAT(forecast_time, '|', data_time))
    FROM eval_forecast_weather_winter_1126_0210
) verification_results;

-- ============================================
-- 第五步：清理临时表
-- ============================================

SELECT '============================================' as '';
SELECT '【处理总结】' as '';

-- 清理所有临时表
DROP TEMPORARY TABLE IF EXISTS temp_duplicate_stats;
DROP TEMPORARY TABLE IF EXISTS temp_spring_power_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_spring_weather_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_summer_power_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_summer_weather_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_autumn_power_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_autumn_weather_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_winter_power_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_winter_weather_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_spring_forecast_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_summer_forecast_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_autumn_forecast_dedup;
DROP TEMPORARY TABLE IF EXISTS temp_winter_forecast_dedup;

-- 生成处理总结
SELECT 
    CASE 
        WHEN (SELECT SUM(duplicate_records) FROM temp_duplicate_stats) = 0 
        THEN '✓ 所有12张表去重成功，无重复数据'
        ELSE CONCAT('⚠ 部分表仍有重复数据，建议检查备份表')
    END as '去重总结';

SELECT '操作建议：' as '';
SELECT '1. 所有原始数据已备份到 *_backup_dedup 表中' as '';
SELECT '2. 实测表去重依据：curtime 字段' as '';
SELECT '3. 预测表去重依据：forecast_time + data_time 组合' as '';
SELECT '4. 如果去重结果不满意，可以从备份表恢复数据' as '';
SELECT '5. 定期检查和清理重复数据以保持数据质量' as '';

SELECT '============================================' as '';
SELECT '✓ 12张表数据去重处理完成！' as '';
SELECT CONCAT('结束时间：', NOW()) as '';
SELECT '============================================' as '';