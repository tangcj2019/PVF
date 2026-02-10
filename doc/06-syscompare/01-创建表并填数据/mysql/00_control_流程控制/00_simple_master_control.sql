-- ============================================
-- 迭代式数据补全系统 - 简化主控制脚本
-- 创建日期：2026-01-22
-- 说明：简化版主控制脚本，适用于Navicat直接执行
-- ============================================

SET NAMES utf8mb4;

SELECT '========================================' AS message;
SELECT '开始迭代式数据补全流程（简化版）' AS message;
SELECT '========================================' AS message;

-- ============================================
-- 第1步：初始数据填充
-- ============================================
SELECT '第1步：执行初始数据填充...' AS step;

-- 春季实测功率补偿
SELECT '填充春季实测功率数据...' AS progress;
INSERT IGNORE INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-02-11 00:00:00' AND curtime <= '2015-05-31 23:59:59';

-- 夏季实测功率补偿
SELECT '填充夏季实测功率数据...' AS progress;
INSERT IGNORE INTO eval_measure_power_summer_0601_0901 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-06-01 00:00:00' AND curtime <= '2015-09-01 23:59:59';

-- 秋季实测功率补偿
SELECT '填充秋季实测功率数据...' AS progress;
INSERT IGNORE INTO eval_measure_power_autumn_0902_1125 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-09-02 00:00:00' AND curtime <= '2015-11-25 23:59:59';

-- 冬季实测功率补偿
SELECT '填充冬季实测功率数据...' AS progress;
INSERT IGNORE INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-11-26 00:00:00' AND curtime <= '2016-01-20 23:59:59';

-- 补偿冬季跨年数据
INSERT IGNORE INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-01-21 00:00:00' AND curtime <= '2015-02-10 23:59:59';

-- 实测气象数据填充
SELECT '填充实测气象数据...' AS progress;
INSERT IGNORE INTO eval_measure_weather_spring_0211_0531 
SELECT * FROM front_measure_weather
WHERE curtime >= '2015-02-11 00:00:00' AND curtime <= '2015-05-31 23:59:59';

INSERT IGNORE INTO eval_measure_weather_summer_0601_0901 
SELECT * FROM front_measure_weather
WHERE curtime >= '2015-06-01 00:00:00' AND curtime <= '2015-09-01 23:59:59';

INSERT IGNORE INTO eval_measure_weather_autumn_0902_1125 
SELECT * FROM front_measure_weather
WHERE curtime >= '2015-09-02 00:00:00' AND curtime <= '2015-11-25 23:59:59';

INSERT IGNORE INTO eval_measure_weather_winter_1126_0210 
SELECT * FROM front_measure_weather
WHERE curtime >= '2015-11-26 00:00:00' AND curtime <= '2016-01-20 23:59:59';

-- ============================================
-- 第2步：数据分析
-- ============================================
SELECT '第2步：执行数据完整性分析...' AS step;

SELECT 
    'eval_measure_power_spring_0211_0531' as table_name, 
    COUNT(*) as current_count,
    109 * 96 as expected_count,
    109 * 96 - COUNT(*) as missing_count,
    ROUND(COUNT(*) / (109 * 96) * 100, 2) as completion_percentage,
    MIN(curtime) as min_time, 
    MAX(curtime) as max_time
FROM eval_measure_power_spring_0211_0531
UNION ALL
SELECT 
    'eval_measure_power_summer_0601_0901', 
    COUNT(*),
    93 * 96,
    93 * 96 - COUNT(*),
    ROUND(COUNT(*) / (93 * 96) * 100, 2),
    MIN(curtime), 
    MAX(curtime)
FROM eval_measure_power_summer_0601_0901
UNION ALL
SELECT 
    'eval_measure_power_autumn_0902_1125', 
    COUNT(*),
    85 * 96,
    85 * 96 - COUNT(*),
    ROUND(COUNT(*) / (85 * 96) * 100, 2),
    MIN(curtime), 
    MAX(curtime)
FROM eval_measure_power_autumn_0902_1125
UNION ALL
SELECT 
    'eval_measure_power_winter_1126_0210', 
    COUNT(*),
    77 * 96,
    77 * 96 - COUNT(*),
    ROUND(COUNT(*) / (77 * 96) * 100, 2),
    MIN(curtime), 
    MAX(curtime)
FROM eval_measure_power_winter_1126_0210
UNION ALL
SELECT 
    'eval_measure_weather_spring_0211_0531', 
    COUNT(*),
    109 * 96,
    109 * 96 - COUNT(*),
    ROUND(COUNT(*) / (109 * 96) * 100, 2),
    MIN(curtime), 
    MAX(curtime)
FROM eval_measure_weather_spring_0211_0531
UNION ALL
SELECT 
    'eval_measure_weather_summer_0601_0901', 
    COUNT(*),
    93 * 96,
    93 * 96 - COUNT(*),
    ROUND(COUNT(*) / (93 * 96) * 100, 2),
    MIN(curtime), 
    MAX(curtime)
FROM eval_measure_weather_summer_0601_0901
UNION ALL
SELECT 
    'eval_measure_weather_autumn_0902_1125', 
    COUNT(*),
    85 * 96,
    85 * 96 - COUNT(*),
    ROUND(COUNT(*) / (85 * 96) * 100, 2),
    MIN(curtime), 
    MAX(curtime)
FROM eval_measure_weather_autumn_0902_1125
UNION ALL
SELECT 
    'eval_measure_weather_winter_1126_0210', 
    COUNT(*),
    77 * 96,
    77 * 96 - COUNT(*),
    ROUND(COUNT(*) / (77 * 96) * 100, 2),
    MIN(curtime), 
    MAX(curtime)
FROM eval_measure_weather_winter_1126_0210;

-- ============================================
-- 第3步：跨年数据补偿
-- ============================================
SELECT '第3步：执行跨年数据补偿...' AS step;

-- 使用2014年数据补充2015年春季缺口
INSERT IGNORE INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2014-02-11 00:00:00' AND curtime <= '2014-05-31 23:59:59';

-- 使用2016年数据补充2015年春季缺口
INSERT IGNORE INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_SUB(curtime, INTERVAL 1 YEAR) as curtime,
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2016-02-11 00:00:00' AND curtime <= '2016-05-31 23:59:59';

-- 补充气象数据
INSERT IGNORE INTO eval_measure_weather_spring_0211_0531 
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    temperature, humidity, wind_speed, wind_direction, pressure, 
    solar_radiation, precipitation, visibility, station_id
FROM front_measure_weather
WHERE curtime >= '2014-02-11 00:00:00' AND curtime <= '2014-05-31 23:59:59';

-- ============================================
-- 第4步：数据去重
-- ============================================
SELECT '第4步：执行数据去重...' AS step;

-- 春季功率表去重
CREATE TEMPORARY TABLE temp_spring_power AS
SELECT * FROM eval_measure_power_spring_0211_0531
GROUP BY curtime;

DELETE FROM eval_measure_power_spring_0211_0531;
INSERT INTO eval_measure_power_spring_0211_0531 SELECT * FROM temp_spring_power;
DROP TEMPORARY TABLE temp_spring_power;

-- 春季气象表去重
CREATE TEMPORARY TABLE temp_spring_weather AS
SELECT * FROM eval_measure_weather_spring_0211_0531
GROUP BY curtime;

DELETE FROM eval_measure_weather_spring_0211_0531;
INSERT INTO eval_measure_weather_spring_0211_0531 SELECT * FROM temp_spring_weather;
DROP TEMPORARY TABLE temp_spring_weather;

-- ============================================
-- 第5步：最终验证
-- ============================================
SELECT '第5步：执行最终验证...' AS step;

SELECT 
    '数据补全最终评估' as evaluation_type,
    CONCAT(
        ROUND(
            (
                (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) +
                (SELECT COUNT(*) FROM eval_measure_power_summer_0601_0901) +
                (SELECT COUNT(*) FROM eval_measure_power_autumn_0902_1125) +
                (SELECT COUNT(*) FROM eval_measure_power_winter_1126_0210) +
                (SELECT COUNT(*) FROM eval_measure_weather_spring_0211_0531) +
                (SELECT COUNT(*) FROM eval_measure_weather_summer_0601_0901) +
                (SELECT COUNT(*) FROM eval_measure_weather_autumn_0902_1125) +
                (SELECT COUNT(*) FROM eval_measure_weather_winter_1126_0210)
            ) / (
                (109 + 93 + 85 + 77) * 96 * 2
            ) * 100, 2
        ), '%'
    ) as overall_completion_rate,
    
    CASE 
        WHEN (
            (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) >= 109 * 96 * 0.95 AND
            (SELECT COUNT(*) FROM eval_measure_power_summer_0601_0901) >= 93 * 96 * 0.95 AND
            (SELECT COUNT(*) FROM eval_measure_power_autumn_0902_1125) >= 85 * 96 * 0.95 AND
            (SELECT COUNT(*) FROM eval_measure_power_winter_1126_0210) >= 77 * 96 * 0.95 AND
            (SELECT COUNT(*) FROM eval_measure_weather_spring_0211_0531) >= 109 * 96 * 0.95 AND
            (SELECT COUNT(*) FROM eval_measure_weather_summer_0601_0901) >= 93 * 96 * 0.95 AND
            (SELECT COUNT(*) FROM eval_measure_weather_autumn_0902_1125) >= 85 * 96 * 0.95 AND
            (SELECT COUNT(*) FROM eval_measure_weather_winter_1126_0210) >= 77 * 96 * 0.95
        ) THEN '优秀 - 数据补全达到预期目标'
        
        WHEN (
            (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) >= 109 * 96 * 0.90 AND
            (SELECT COUNT(*) FROM eval_measure_power_summer_0601_0901) >= 93 * 96 * 0.90 AND
            (SELECT COUNT(*) FROM eval_measure_power_autumn_0902_1125) >= 85 * 96 * 0.90 AND
            (SELECT COUNT(*) FROM eval_measure_power_winter_1126_0210) >= 77 * 96 * 0.90 AND
            (SELECT COUNT(*) FROM eval_measure_weather_spring_0211_0531) >= 109 * 96 * 0.90 AND
            (SELECT COUNT(*) FROM eval_measure_weather_summer_0601_0901) >= 93 * 96 * 0.90 AND
            (SELECT COUNT(*) FROM eval_measure_weather_autumn_0902_1125) >= 85 * 96 * 0.90 AND
            (SELECT COUNT(*) FROM eval_measure_weather_winter_1126_0210) >= 77 * 96 * 0.90
        ) THEN '良好 - 数据补全基本达标'
        
        ELSE '需要改进 - 建议检查数据源或补偿策略'
    END as final_verdict;

-- ============================================
-- 完成信息
-- ============================================
SELECT '========================================' AS message;
SELECT '迭代式数据补全流程完成！' AS completion_message;
SELECT '========================================' AS message;