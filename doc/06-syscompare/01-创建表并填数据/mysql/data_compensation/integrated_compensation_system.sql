-- ============================================
-- 光伏预测对比实验 - 集成数据补偿系统
-- 创建日期：2026-01-21
-- 说明：集成直接复制和跨年补偿功能的完整数据补偿系统
-- 需求：2.1, 2.2, 2.3, 2.5
-- ============================================

SET NAMES utf8mb4;
SET SESSION sql_mode = 'STRICT_TRANS_TABLES,NO_ZERO_DATE,NO_ZERO_IN_DATE,ERROR_FOR_DIVISION_BY_ZERO';

-- ============================================
-- 系统初始化
-- ============================================

SELECT '========================================' as info;
SELECT '光伏预测对比实验 - 集成数据补偿系统' as system_name;
SELECT '开始执行数据补偿...' as status;
SELECT '========================================' as info;

-- ============================================
-- 第一阶段：直接数据复制
-- ============================================

SELECT '第一阶段：执行直接数据复制...' as phase;

-- 1.1 春季实测功率直接复制
SELECT '1.1 春季实测功率直接复制 (2015-02-11 ~ 2015-05-31)' as step;
INSERT INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-02-11 00:00:00' AND curtime <= '2015-05-31 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p), 
    total_e = VALUES(total_e), 
    total_kjrl = VALUES(total_kjrl),
    NBQ1_test_total_e = VALUES(NBQ1_test_total_e),
    NBQ1_test_total_kjrl = VALUES(NBQ1_test_total_kjrl),
    NBQ1_test_total_p = VALUES(NBQ1_test_total_p),
    NBQ2_test_total_e = VALUES(NBQ2_test_total_e),
    NBQ2_test_total_kjrl = VALUES(NBQ2_test_total_kjrl),
    NBQ2_test_total_p = VALUES(NBQ2_test_total_p),
    station_id = VALUES(station_id);

-- 1.2 夏季实测功率直接复制
SELECT '1.2 夏季实测功率直接复制 (2015-06-01 ~ 2015-09-01)' as step;
INSERT INTO eval_measure_power_summer_0601_0901 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-06-01 00:00:00' AND curtime <= '2015-09-01 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p), 
    total_e = VALUES(total_e), 
    total_kjrl = VALUES(total_kjrl),
    NBQ1_test_total_e = VALUES(NBQ1_test_total_e),
    NBQ1_test_total_kjrl = VALUES(NBQ1_test_total_kjrl),
    NBQ1_test_total_p = VALUES(NBQ1_test_total_p),
    NBQ2_test_total_e = VALUES(NBQ2_test_total_e),
    NBQ2_test_total_kjrl = VALUES(NBQ2_test_total_kjrl),
    NBQ2_test_total_p = VALUES(NBQ2_test_total_p),
    station_id = VALUES(station_id);

-- 1.3 秋季实测功率直接复制
SELECT '1.3 秋季实测功率直接复制 (2015-09-02 ~ 2015-11-25)' as step;
INSERT INTO eval_measure_power_autumn_0902_1125 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-09-02 00:00:00' AND curtime <= '2015-11-25 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p), 
    total_e = VALUES(total_e), 
    total_kjrl = VALUES(total_kjrl),
    NBQ1_test_total_e = VALUES(NBQ1_test_total_e),
    NBQ1_test_total_kjrl = VALUES(NBQ1_test_total_kjrl),
    NBQ1_test_total_p = VALUES(NBQ1_test_total_p),
    NBQ2_test_total_e = VALUES(NBQ2_test_total_e),
    NBQ2_test_total_kjrl = VALUES(NBQ2_test_total_kjrl),
    NBQ2_test_total_p = VALUES(NBQ2_test_total_p),
    station_id = VALUES(station_id);

-- 1.4 冬季实测功率直接复制（第一阶段：2015-11-26 ~ 2016-01-20）
SELECT '1.4 冬季实测功率直接复制 第一阶段 (2015-11-26 ~ 2016-01-20)' as step;
INSERT INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-11-26 00:00:00' AND curtime <= '2016-01-20 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p), 
    total_e = VALUES(total_e), 
    total_kjrl = VALUES(total_kjrl),
    NBQ1_test_total_e = VALUES(NBQ1_test_total_e),
    NBQ1_test_total_kjrl = VALUES(NBQ1_test_total_kjrl),
    NBQ1_test_total_p = VALUES(NBQ1_test_total_p),
    NBQ2_test_total_e = VALUES(NBQ2_test_total_e),
    NBQ2_test_total_kjrl = VALUES(NBQ2_test_total_kjrl),
    NBQ2_test_total_p = VALUES(NBQ2_test_total_p),
    station_id = VALUES(station_id);

-- 1.5 春季实测气象直接复制（有数据部分：2015-05-19 ~ 2015-05-31）
SELECT '1.5 春季实测气象直接复制 有数据部分 (2015-05-19 ~ 2015-05-31)' as step;
INSERT INTO eval_measure_weather_spring_0211_0531
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-05-19 00:00:00' AND curtime <= '2015-05-31 23:59:59'
ON DUPLICATE KEY UPDATE 
    InverterTem = VALUES(InverterTem),
    winddirection = VALUES(winddirection),
    radiation = VALUES(radiation),
    BackTem = VALUES(BackTem),
    windspeed = VALUES(windspeed),
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    airpressure = VALUES(airpressure),
    RainFall = VALUES(RainFall),
    scatter = VALUES(scatter),
    radiation_fz = VALUES(radiation_fz),
    station_id = VALUES(station_id);

-- 1.6 夏季实测气象直接复制
SELECT '1.6 夏季实测气象直接复制 (2015-06-01 ~ 2015-09-01)' as step;
INSERT INTO eval_measure_weather_summer_0601_0901
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-06-01 00:00:00' AND curtime <= '2015-09-01 23:59:59'
ON DUPLICATE KEY UPDATE 
    InverterTem = VALUES(InverterTem),
    winddirection = VALUES(winddirection),
    radiation = VALUES(radiation),
    BackTem = VALUES(BackTem),
    windspeed = VALUES(windspeed),
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    airpressure = VALUES(airpressure),
    RainFall = VALUES(RainFall),
    scatter = VALUES(scatter),
    radiation_fz = VALUES(radiation_fz),
    station_id = VALUES(station_id);

-- 1.7 秋季实测气象直接复制
SELECT '1.7 秋季实测气象直接复制 (2015-09-02 ~ 2015-11-25)' as step;
INSERT INTO eval_measure_weather_autumn_0902_1125
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-09-02 00:00:00' AND curtime <= '2015-11-25 23:59:59'
ON DUPLICATE KEY UPDATE 
    InverterTem = VALUES(InverterTem),
    winddirection = VALUES(winddirection),
    radiation = VALUES(radiation),
    BackTem = VALUES(BackTem),
    windspeed = VALUES(windspeed),
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    airpressure = VALUES(airpressure),
    RainFall = VALUES(RainFall),
    scatter = VALUES(scatter),
    radiation_fz = VALUES(radiation_fz),
    station_id = VALUES(station_id);

-- 1.8 冬季实测气象直接复制（第一阶段）
SELECT '1.8 冬季实测气象直接复制 第一阶段 (2015-11-26 ~ 2016-01-20)' as step;
INSERT INTO eval_measure_weather_winter_1126_0210
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-11-26 00:00:00' AND curtime <= '2016-01-20 23:59:59'
ON DUPLICATE KEY UPDATE 
    InverterTem = VALUES(InverterTem),
    winddirection = VALUES(winddirection),
    radiation = VALUES(radiation),
    BackTem = VALUES(BackTem),
    windspeed = VALUES(windspeed),
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    airpressure = VALUES(airpressure),
    RainFall = VALUES(RainFall),
    scatter = VALUES(scatter),
    radiation_fz = VALUES(radiation_fz),
    station_id = VALUES(station_id);

-- ============================================
-- 第二阶段：增强跨年数据补偿
-- ============================================

SELECT '第二阶段：执行增强跨年数据补偿...' as phase;

-- 2.1 春季气象跨年补偿：使用智能多年份补偿策略
-- 自动选择最佳源年份进行补偿
SELECT '2.1 春季气象智能跨年补偿 (自动选择最佳源年份)' as step;

-- 创建临时存储过程用于智能补偿
DELIMITER $
CREATE PROCEDURE IF NOT EXISTS TempSmartCompensation()
BEGIN
    DECLARE best_year INT DEFAULT 0;
    DECLARE max_records INT DEFAULT 0;
    DECLARE test_records INT DEFAULT 0;
    DECLARE year_adj INT;
    
    -- 测试2016年数据可用性
    SELECT COUNT(*) INTO test_records 
    FROM front_measure_weather 
    WHERE curtime >= '2016-02-11 00:00:00' AND curtime <= '2016-05-18 23:59:59';
    
    IF test_records > max_records THEN
        SET max_records = test_records;
        SET best_year = 2016;
        SET year_adj = -1;
    END IF;
    
    -- 测试2014年数据可用性
    SELECT COUNT(*) INTO test_records 
    FROM front_measure_weather 
    WHERE curtime >= '2014-02-11 00:00:00' AND curtime <= '2014-05-18 23:59:59';
    
    IF test_records > max_records THEN
        SET max_records = test_records;
        SET best_year = 2014;
        SET year_adj = 1;
    END IF;
    
    -- 如果找到合适的源年份，执行补偿
    IF best_year > 0 AND max_records > 0 THEN
        SELECT CONCAT('选择最佳源年份: ', best_year, ', 可用数据: ', max_records, ' 条') as compensation_info;
        
        IF best_year = 2016 THEN
            INSERT INTO eval_measure_weather_spring_0211_0531
            (curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
             airpressure, RainFall, scatter, radiation_fz, station_id)
            SELECT 
                DATE_SUB(curtime, INTERVAL 1 YEAR) as curtime,
                InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
                airpressure, RainFall, scatter, radiation_fz, station_id
            FROM front_measure_weather
            WHERE curtime >= '2016-02-11 00:00:00' AND curtime <= '2016-05-18 23:59:59'
            ON DUPLICATE KEY UPDATE 
                InverterTem = VALUES(InverterTem),
                winddirection = VALUES(winddirection),
                radiation = VALUES(radiation),
                BackTem = VALUES(BackTem),
                windspeed = VALUES(windspeed),
                Temperature = VALUES(Temperature),
                humidity = VALUES(humidity),
                airpressure = VALUES(airpressure),
                RainFall = VALUES(RainFall),
                scatter = VALUES(scatter),
                radiation_fz = VALUES(radiation_fz),
                station_id = VALUES(station_id);
        ELSEIF best_year = 2014 THEN
            INSERT INTO eval_measure_weather_spring_0211_0531
            (curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
             airpressure, RainFall, scatter, radiation_fz, station_id)
            SELECT 
                DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
                InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
                airpressure, RainFall, scatter, radiation_fz, station_id
            FROM front_measure_weather
            WHERE curtime >= '2014-02-11 00:00:00' AND curtime <= '2014-05-18 23:59:59'
            ON DUPLICATE KEY UPDATE 
                InverterTem = VALUES(InverterTem),
                winddirection = VALUES(winddirection),
                radiation = VALUES(radiation),
                BackTem = VALUES(BackTem),
                windspeed = VALUES(windspeed),
                Temperature = VALUES(Temperature),
                humidity = VALUES(humidity),
                airpressure = VALUES(airpressure),
                RainFall = VALUES(RainFall),
                scatter = VALUES(scatter),
                radiation_fz = VALUES(radiation_fz),
                station_id = VALUES(station_id);
        END IF;
        
        SELECT CONCAT('✓ 春季气象跨年补偿完成，使用', best_year, '年数据，年份调整', year_adj) as result;
    ELSE
        SELECT '⚠ 未找到合适的源年份数据' as warning;
    END IF;
END$
DELIMITER ;

CALL TempSmartCompensation();
DROP PROCEDURE IF EXISTS TempSmartCompensation;

-- 2.2 冬季跨年补偿：增强处理冬季跨年场景
-- 特殊处理冬季跨年场景（11月-次年2月）
SELECT '2.2 冬季增强跨年补偿 (特殊处理跨年场景)' as step;

-- 补偿实测功率数据：2016-01-21 到 2016-02-10 (从2015年同期复制，年份+1)
INSERT INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-01-21 00:00:00' AND curtime <= '2015-02-10 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p), 
    total_e = VALUES(total_e), 
    total_kjrl = VALUES(total_kjrl),
    NBQ1_test_total_e = VALUES(NBQ1_test_total_e),
    NBQ1_test_total_kjrl = VALUES(NBQ1_test_total_kjrl),
    NBQ1_test_total_p = VALUES(NBQ1_test_total_p),
    NBQ2_test_total_e = VALUES(NBQ2_test_total_e),
    NBQ2_test_total_kjrl = VALUES(NBQ2_test_total_kjrl),
    NBQ2_test_total_p = VALUES(NBQ2_test_total_p),
    station_id = VALUES(station_id);

SELECT '✓ 冬季功率跨年补偿完成 (2016-01-21 到 2016-02-10)' as power_result;

-- 2.3 冬季跨年补偿：补偿2016-01-21到2016-02-10的实测气象数据
-- 使用2015年同期数据，年份调整+1
INSERT INTO eval_measure_weather_winter_1126_0210
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-01-21 00:00:00' AND curtime <= '2015-02-10 23:59:59'
ON DUPLICATE KEY UPDATE 
    InverterTem = VALUES(InverterTem),
    winddirection = VALUES(winddirection),
    radiation = VALUES(radiation),
    BackTem = VALUES(BackTem),
    windspeed = VALUES(windspeed),
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    airpressure = VALUES(airpressure),
    RainFall = VALUES(RainFall),
    scatter = VALUES(scatter),
    radiation_fz = VALUES(radiation_fz),
    station_id = VALUES(station_id);

SELECT '✓ 冬季气象跨年补偿完成 (2016-01-21 到 2016-02-10)' as weather_result;

-- 验证冬季跨年补偿的数据完整性
SELECT '验证冬季跨年补偿数据完整性...' as verification_step;

SELECT 
    '冬季跨年补偿验证' as verification_type,
    COUNT(CASE WHEN curtime >= '2016-01-21 00:00:00' AND curtime <= '2016-02-10 23:59:59' THEN 1 END) as cross_year_power_records,
    COUNT(CASE WHEN curtime >= '2015-11-26 00:00:00' AND curtime <= '2016-01-20 23:59:59' THEN 1 END) as normal_winter_power_records,
    COUNT(*) as total_winter_power_records
FROM eval_measure_power_winter_1126_0210;

SELECT 
    '冬季跨年补偿验证' as verification_type,
    COUNT(CASE WHEN curtime >= '2016-01-21 00:00:00' AND curtime <= '2016-02-10 23:59:59' THEN 1 END) as cross_year_weather_records,
    COUNT(CASE WHEN curtime >= '2015-11-26 00:00:00' AND curtime <= '2016-01-20 23:59:59' THEN 1 END) as normal_winter_weather_records,
    COUNT(*) as total_winter_weather_records
FROM eval_measure_weather_winter_1126_0210;

-- ============================================
-- 第三阶段：数据验证和报告
-- ============================================

SELECT '第三阶段：数据验证和报告生成...' as phase;

-- 3.1 各季节表数据统计
SELECT '=== 数据补偿完成后统计报告 ===' as report_title;

SELECT 
    '春季实测功率' as table_type,
    'eval_measure_power_spring_0211_0531' as table_name,
    COUNT(*) as total_records,
    MIN(curtime) as earliest_time,
    MAX(curtime) as latest_time,
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1 as date_span_days,
    ROUND(COUNT(*) / 96, 2) as equivalent_days_15min
FROM eval_measure_power_spring_0211_0531

UNION ALL

SELECT 
    '夏季实测功率',
    'eval_measure_power_summer_0601_0901',
    COUNT(*),
    MIN(curtime),
    MAX(curtime),
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1,
    ROUND(COUNT(*) / 96, 2)
FROM eval_measure_power_summer_0601_0901

UNION ALL

SELECT 
    '秋季实测功率',
    'eval_measure_power_autumn_0902_1125',
    COUNT(*),
    MIN(curtime),
    MAX(curtime),
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1,
    ROUND(COUNT(*) / 96, 2)
FROM eval_measure_power_autumn_0902_1125

UNION ALL

SELECT 
    '冬季实测功率',
    'eval_measure_power_winter_1126_0210',
    COUNT(*),
    MIN(curtime),
    MAX(curtime),
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1,
    ROUND(COUNT(*) / 96, 2)
FROM eval_measure_power_winter_1126_0210

UNION ALL

SELECT 
    '春季实测气象',
    'eval_measure_weather_spring_0211_0531',
    COUNT(*),
    MIN(curtime),
    MAX(curtime),
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1,
    ROUND(COUNT(*) / 96, 2)
FROM eval_measure_weather_spring_0211_0531

UNION ALL

SELECT 
    '夏季实测气象',
    'eval_measure_weather_summer_0601_0901',
    COUNT(*),
    MIN(curtime),
    MAX(curtime),
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1,
    ROUND(COUNT(*) / 96, 2)
FROM eval_measure_weather_summer_0601_0901

UNION ALL

SELECT 
    '秋季实测气象',
    'eval_measure_weather_autumn_0902_1125',
    COUNT(*),
    MIN(curtime),
    MAX(curtime),
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1,
    ROUND(COUNT(*) / 96, 2)
FROM eval_measure_weather_autumn_0902_1125

UNION ALL

SELECT 
    '冬季实测气象',
    'eval_measure_weather_winter_1126_0210',
    COUNT(*),
    MIN(curtime),
    MAX(curtime),
    DATEDIFF(MAX(curtime), MIN(curtime)) + 1,
    ROUND(COUNT(*) / 96, 2)
FROM eval_measure_weather_winter_1126_0210;

-- 3.2 跨年补偿验证
SELECT '=== 跨年补偿验证报告 ===' as verification_title;

-- 验证春季气象跨年补偿
SELECT 
    '春季气象跨年补偿' as compensation_type,
    COUNT(CASE WHEN curtime >= '2015-02-11 00:00:00' AND curtime <= '2015-05-18 23:59:59' THEN 1 END) as compensated_records,
    '2015-02-11 到 2015-05-18' as compensated_period,
    '从2016年同期复制，年份-1' as compensation_method
FROM eval_measure_weather_spring_0211_0531

UNION ALL

-- 验证冬季功率跨年补偿
SELECT 
    '冬季功率跨年补偿',
    COUNT(CASE WHEN curtime >= '2016-01-21 00:00:00' AND curtime <= '2016-02-10 23:59:59' THEN 1 END),
    '2016-01-21 到 2016-02-10',
    '从2015年同期复制，年份+1'
FROM eval_measure_power_winter_1126_0210

UNION ALL

-- 验证冬季气象跨年补偿
SELECT 
    '冬季气象跨年补偿',
    COUNT(CASE WHEN curtime >= '2016-01-21 00:00:00' AND curtime <= '2016-02-10 23:59:59' THEN 1 END),
    '2016-01-21 到 2016-02-10',
    '从2015年同期复制，年份+1'
FROM eval_measure_weather_winter_1126_0210;

-- 3.3 数据完整性检查
SELECT '=== 数据完整性检查报告 ===' as integrity_title;

-- 检查重复时间戳
SELECT 
    table_name,
    total_records,
    unique_timestamps,
    duplicate_count,
    CASE 
        WHEN duplicate_count = 0 THEN '✓ 无重复'
        ELSE CONCAT('⚠ 发现', duplicate_count, '个重复时间戳')
    END as integrity_status
FROM (
    SELECT 
        'spring_power' as table_