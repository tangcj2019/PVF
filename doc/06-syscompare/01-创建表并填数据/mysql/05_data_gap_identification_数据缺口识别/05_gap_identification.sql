-- ============================================
-- 迭代式数据补全系统 - 数据缺口识别
-- 创建日期：2026-01-22
-- 说明：精确识别数据缺口，为下一轮补偿提供指导
-- ============================================

SET NAMES utf8mb4;

SELECT '开始数据缺口识别...' AS message;

-- ============================================
-- 1. 创建时间序列基准表（临时表）
-- ============================================
SELECT '创建时间序列基准...' AS progress;

-- 创建春季时间序列基准
DROP TEMPORARY TABLE IF EXISTS temp_spring_timeline;
CREATE TEMPORARY TABLE temp_spring_timeline AS
SELECT 
    DATE_ADD('2015-02-11 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) as expected_time
FROM 
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) a,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) b,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) c,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) d
WHERE DATE_ADD('2015-02-11 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) <= '2015-05-31 23:45:00';

-- ============================================
-- 2. 识别春季数据缺口
-- ============================================
SELECT '===== 春季数据缺口分析 =====' AS section;

-- 2.1 春季功率数据缺口
SELECT 
    '春季功率数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_spring_timeline t
LEFT JOIN eval_measure_power_spring_0211_0531 p ON t.expected_time = p.curtime
WHERE p.curtime IS NULL
HAVING COUNT(*) > 0;

-- 2.2 春季气象数据缺口
SELECT 
    '春季气象数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_spring_timeline t
LEFT JOIN eval_measure_weather_spring_0211_0531 w ON t.expected_time = w.curtime
WHERE w.curtime IS NULL
HAVING COUNT(*) > 0;

-- ============================================
-- 3. 创建夏季时间序列并识别缺口
-- ============================================
DROP TEMPORARY TABLE IF EXISTS temp_summer_timeline;
CREATE TEMPORARY TABLE temp_summer_timeline AS
SELECT 
    DATE_ADD('2015-06-01 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) as expected_time
FROM 
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) a,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) b,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) c,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) d
WHERE DATE_ADD('2015-06-01 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) <= '2015-09-01 23:45:00';

SELECT '===== 夏季数据缺口分析 =====' AS section;

-- 3.1 夏季功率数据缺口
SELECT 
    '夏季功率数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_summer_timeline t
LEFT JOIN eval_measure_power_summer_0601_0901 p ON t.expected_time = p.curtime
WHERE p.curtime IS NULL
HAVING COUNT(*) > 0;

-- 3.2 夏季气象数据缺口
SELECT 
    '夏季气象数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_summer_timeline t
LEFT JOIN eval_measure_weather_summer_0601_0901 w ON t.expected_time = w.curtime
WHERE w.curtime IS NULL
HAVING COUNT(*) > 0;

-- ============================================
-- 4. 创建秋季时间序列并识别缺口
-- ============================================
DROP TEMPORARY TABLE IF EXISTS temp_autumn_timeline;
CREATE TEMPORARY TABLE temp_autumn_timeline AS
SELECT 
    DATE_ADD('2015-09-02 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) as expected_time
FROM 
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) a,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) b,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) c,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) d
WHERE DATE_ADD('2015-09-02 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) <= '2015-11-25 23:45:00';

SELECT '===== 秋季数据缺口分析 =====' AS section;

-- 4.1 秋季功率数据缺口
SELECT 
    '秋季功率数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_autumn_timeline t
LEFT JOIN eval_measure_power_autumn_0902_1125 p ON t.expected_time = p.curtime
WHERE p.curtime IS NULL
HAVING COUNT(*) > 0;

-- 4.2 秋季气象数据缺口
SELECT 
    '秋季气象数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_autumn_timeline t
LEFT JOIN eval_measure_weather_autumn_0902_1125 w ON t.expected_time = w.curtime
WHERE w.curtime IS NULL
HAVING COUNT(*) > 0;

-- ============================================
-- 5. 创建冬季时间序列并识别缺口
-- ============================================
DROP TEMPORARY TABLE IF EXISTS temp_winter_timeline;
CREATE TEMPORARY TABLE temp_winter_timeline AS
SELECT 
    DATE_ADD('2015-11-26 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) as expected_time
FROM 
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) a,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) b,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) c,
    (SELECT 0 i UNION SELECT 1 UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7 UNION SELECT 8 UNION SELECT 9) d
WHERE DATE_ADD('2015-11-26 00:00:00', INTERVAL (a.i + b.i*10 + c.i*100 + d.i*1000) * 15 MINUTE) <= '2016-02-10 23:45:00';

SELECT '===== 冬季数据缺口分析 =====' AS section;

-- 5.1 冬季功率数据缺口
SELECT 
    '冬季功率数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_winter_timeline t
LEFT JOIN eval_measure_power_winter_1126_0210 p ON t.expected_time = p.curtime
WHERE p.curtime IS NULL
HAVING COUNT(*) > 0;

-- 5.2 冬季气象数据缺口
SELECT 
    '冬季气象数据缺口' as gap_type,
    COUNT(*) as missing_count,
    MIN(expected_time) as gap_start,
    MAX(expected_time) as gap_end
FROM temp_winter_timeline t
LEFT JOIN eval_measure_weather_winter_1126_0210 w ON t.expected_time = w.curtime
WHERE w.curtime IS NULL
HAVING COUNT(*) > 0;

-- ============================================
-- 6. 缺口优先级分析
-- ============================================
SELECT '===== 缺口优先级分析 =====' AS section;

SELECT 
    gap_analysis.season,
    gap_analysis.data_type,
    gap_analysis.missing_count,
    gap_analysis.total_expected,
    ROUND(gap_analysis.missing_count / gap_analysis.total_expected * 100, 2) as missing_percentage,
    CASE 
        WHEN gap_analysis.missing_count / gap_analysis.total_expected > 0.5 THEN '高优先级'
        WHEN gap_analysis.missing_count / gap_analysis.total_expected > 0.2 THEN '中优先级'
        WHEN gap_analysis.missing_count / gap_analysis.total_expected > 0.05 THEN '低优先级'
        ELSE '可忽略'
    END as priority_level
FROM (
    SELECT 
        '春季' as season,
        '功率数据' as data_type,
        109 * 96 - (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) as missing_count,
        109 * 96 as total_expected
    
    UNION ALL
    
    SELECT 
        '春季',
        '气象数据',
        109 * 96 - (SELECT COUNT(*) FROM eval_measure_weather_spring_0211_0531),
        109 * 96
    
    UNION ALL
    
    SELECT 
        '夏季',
        '功率数据',
        93 * 96 - (SELECT COUNT(*) FROM eval_measure_power_summer_0601_0901),
        93 * 96
    
    UNION ALL
    
    SELECT 
        '夏季',
        '气象数据',
        93 * 96 - (SELECT COUNT(*) FROM eval_measure_weather_summer_0601_0901),
        93 * 96
    
    UNION ALL
    
    SELECT 
        '秋季',
        '功率数据',
        85 * 96 - (SELECT COUNT(*) FROM eval_measure_power_autumn_0902_1125),
        85 * 96
    
    UNION ALL
    
    SELECT 
        '秋季',
        '气象数据',
        85 * 96 - (SELECT COUNT(*) FROM eval_measure_weather_autumn_0902_1125),
        85 * 96
    
    UNION ALL
    
    SELECT 
        '冬季',
        '功率数据',
        77 * 96 - (SELECT COUNT(*) FROM eval_measure_power_winter_1126_0210),
        77 * 96
    
    UNION ALL
    
    SELECT 
        '冬季',
        '气象数据',
        77 * 96 - (SELECT COUNT(*) FROM eval_measure_weather_winter_1126_0210),
        77 * 96
) as gap_analysis
WHERE gap_analysis.missing_count > 0
ORDER BY gap_analysis.missing_count DESC;

-- ============================================
-- 7. 补偿建议
-- ============================================
SELECT '===== 补偿策略建议 =====' AS section;

SELECT 
    '补偿策略建议' as recommendation_type,
    CASE 
        WHEN (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) < 109 * 96 * 0.8 THEN 
            '春季功率数据严重不足，建议优先使用2014年和2016年同期数据补偿'
        WHEN (SELECT COUNT(*) FROM eval_measure_power_summer_0601_0901) < 93 * 96 * 0.8 THEN 
            '夏季功率数据不足，建议使用2014年同期数据补偿'
        WHEN (SELECT COUNT(*) FROM eval_measure_power_autumn_0902_1125) < 85 * 96 * 0.8 THEN 
            '秋季功率数据不足，建议使用2014年同期数据补偿'
        WHEN (SELECT COUNT(*) FROM eval_measure_power_winter_1126_0210) < 77 * 96 * 0.8 THEN 
            '冬季功率数据不足，建议使用2015年1-2月数据补偿2016年1-2月缺口'
        ELSE '功率数据基本充足，重点补偿气象数据'
    END as power_recommendation,
    CASE 
        WHEN (SELECT COUNT(*) FROM eval_measure_weather_spring_0211_0531) < 109 * 96 * 0.8 THEN 
            '春季气象数据严重不足，建议优先补偿'
        WHEN (SELECT COUNT(*) FROM eval_measure_weather_summer_0601_0901) < 93 * 96 * 0.8 THEN 
            '夏季气象数据不足，建议补偿'
        WHEN (SELECT COUNT(*) FROM eval_measure_weather_autumn_0902_1125) < 85 * 96 * 0.8 THEN 
            '秋季气象数据不足，建议补偿'
        WHEN (SELECT COUNT(*) FROM eval_measure_weather_winter_1126_0210) < 77 * 96 * 0.8 THEN 
            '冬季气象数据不足，建议补偿'
        ELSE '气象数据基本充足'
    END as weather_recommendation;

-- 清理临时表
DROP TEMPORARY TABLE IF EXISTS temp_spring_timeline;
DROP TEMPORARY TABLE IF EXISTS temp_summer_timeline;
DROP TEMPORARY TABLE IF EXISTS temp_autumn_timeline;
DROP TEMPORARY TABLE IF EXISTS temp_winter_timeline;

SELECT '数据缺口识别完成！' AS message;