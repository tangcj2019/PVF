-- ============================================
-- 光伏预测对比实验 - 数据验证检查SQL
-- 创建日期：2026-01-16
-- 说明：检查表名、表个数、表数据是否正确
-- ============================================

SET NAMES utf8mb4;

-- ============================================
-- 第一部分：检查表是否存在
-- ============================================

-- 1.1 检查input_12输入数据表（12张）
SELECT '===== 输入数据表检查 (应有12张) =====' AS check_section;

SELECT 
    '实测功率表' AS table_type,
    SUM(CASE WHEN table_name = 'eval_measure_power_spring_0211_0531' THEN 1 ELSE 0 END) AS spring,
    SUM(CASE WHEN table_name = 'eval_measure_power_summer_0601_0901' THEN 1 ELSE 0 END) AS summer,
    SUM(CASE WHEN table_name = 'eval_measure_power_autumn_0902_1125' THEN 1 ELSE 0 END) AS autumn,
    SUM(CASE WHEN table_name = 'eval_measure_power_winter_1126_0210' THEN 1 ELSE 0 END) AS winter
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND table_name LIKE 'eval_measure_power_%';

SELECT 
    '实测气象表' AS table_type,
    SUM(CASE WHEN table_name = 'eval_measure_weather_spring_0211_0531' THEN 1 ELSE 0 END) AS spring,
    SUM(CASE WHEN table_name = 'eval_measure_weather_summer_0601_0901' THEN 1 ELSE 0 END) AS summer,
    SUM(CASE WHEN table_name = 'eval_measure_weather_autumn_0902_1125' THEN 1 ELSE 0 END) AS autumn,
    SUM(CASE WHEN table_name = 'eval_measure_weather_winter_1126_0210' THEN 1 ELSE 0 END) AS winter
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND table_name LIKE 'eval_measure_weather_%';

SELECT 
    '预测气象表' AS table_type,
    SUM(CASE WHEN table_name = 'eval_forecast_weather_spring_0211_0531' THEN 1 ELSE 0 END) AS spring,
    SUM(CASE WHEN table_name = 'eval_forecast_weather_summer_0601_0901' THEN 1 ELSE 0 END) AS summer,
    SUM(CASE WHEN table_name = 'eval_forecast_weather_autumn_0902_1125' THEN 1 ELSE 0 END) AS autumn,
    SUM(CASE WHEN table_name = 'eval_forecast_weather_winter_1126_0210' THEN 1 ELSE 0 END) AS winter
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND table_name LIKE 'eval_forecast_weather_%';

-- 1.2 检查output_forecast_power_8预测功率表（8张）
SELECT '===== 预测功率表检查 (应有8张) =====' AS check_section;

SELECT 
    '系统A预测功率表' AS table_type,
    SUM(CASE WHEN table_name = 'eval_forecast_power_spring_0211_0531' THEN 1 ELSE 0 END) AS spring,
    SUM(CASE WHEN table_name = 'eval_forecast_power_summer_0601_0901' THEN 1 ELSE 0 END) AS summer,
    SUM(CASE WHEN table_name = 'eval_forecast_power_autumn_0902_1125' THEN 1 ELSE 0 END) AS autumn,
    SUM(CASE WHEN table_name = 'eval_forecast_power_winter_1126_0210' THEN 1 ELSE 0 END) AS winter
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND table_name LIKE 'eval_forecast_power_%' AND table_name NOT LIKE '%_sysB';

SELECT 
    '系统B预测功率表' AS table_type,
    SUM(CASE WHEN table_name = 'eval_forecast_power_spring_0211_0531_sysB' THEN 1 ELSE 0 END) AS spring,
    SUM(CASE WHEN table_name = 'eval_forecast_power_summer_0601_0901_sysB' THEN 1 ELSE 0 END) AS summer,
    SUM(CASE WHEN table_name = 'eval_forecast_power_autumn_0902_1125_sysB' THEN 1 ELSE 0 END) AS autumn,
    SUM(CASE WHEN table_name = 'eval_forecast_power_winter_1126_0210_sysB' THEN 1 ELSE 0 END) AS winter
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND table_name LIKE 'eval_forecast_power_%_sysB';

-- 1.3 检查output_evaluate_10评估结果表（10张）
SELECT '===== 评估结果表检查 (应有10张) =====' AS check_section;

SELECT 
    '系统A评估表' AS table_type,
    SUM(CASE WHEN table_name = 'eval_evaluate_power_spring_0211_0531' THEN 1 ELSE 0 END) AS spring,
    SUM(CASE WHEN table_name = 'eval_evaluate_power_summer_0601_0901' THEN 1 ELSE 0 END) AS summer,
    SUM(CASE WHEN table_name = 'eval_evaluate_power_autumn_0902_1125' THEN 1 ELSE 0 END) AS autumn,
    SUM(CASE WHEN table_name = 'eval_evaluate_power_winter_1126_0210' THEN 1 ELSE 0 END) AS winter,
    SUM(CASE WHEN table_name = 'eval_evaluate_power_yearly' THEN 1 ELSE 0 END) AS yearly
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND table_name LIKE 'eval_evaluate_power_%';

SELECT 
    '系统B评估表' AS table_type,
    SUM(CASE WHEN table_name = 'front_evaluate_power_spring_0211_0531' THEN 1 ELSE 0 END) AS spring,
    SUM(CASE WHEN table_name = 'front_evaluate_power_summer_0601_0901' THEN 1 ELSE 0 END) AS summer,
    SUM(CASE WHEN table_name = 'front_evaluate_power_autumn_0902_1125' THEN 1 ELSE 0 END) AS autumn,
    SUM(CASE WHEN table_name = 'front_evaluate_power_winter_1126_0210' THEN 1 ELSE 0 END) AS winter,
    SUM(CASE WHEN table_name = 'front_evaluate_power_yearly' THEN 1 ELSE 0 END) AS yearly
FROM information_schema.tables 
WHERE table_schema = DATABASE() 
AND table_name LIKE 'front_evaluate_power_%';

-- ============================================
-- 第二部分：检查表数据量和时间范围
-- ============================================

SELECT '===== 数据量和时间范围检查 =====' AS check_section;

-- 2.1 实测功率表数据检查
SELECT 'eval_measure_power_spring_0211_0531' as table_name, 
       COUNT(*) as row_count, 
       MIN(curtime) as min_time, 
       MAX(curtime) as max_time,
       CASE WHEN MIN(curtime) <= '2015-02-11' AND MAX(curtime) >= '2015-05-31' THEN 'OK' ELSE 'MISSING DATA' END as status
FROM eval_measure_power_spring_0211_0531
UNION ALL
SELECT 'eval_measure_power_summer_0601_0901', COUNT(*), MIN(curtime), MAX(curtime),
       CASE WHEN MIN(curtime) <= '2015-06-01' AND MAX(curtime) >= '2015-09-01' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_measure_power_summer_0601_0901
UNION ALL
SELECT 'eval_measure_power_autumn_0902_1125', COUNT(*), MIN(curtime), MAX(curtime),
       CASE WHEN MIN(curtime) <= '2015-09-02' AND MAX(curtime) >= '2015-11-25' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_measure_power_autumn_0902_1125
UNION ALL
SELECT 'eval_measure_power_winter_1126_0210', COUNT(*), MIN(curtime), MAX(curtime),
       CASE WHEN MIN(curtime) <= '2015-11-26' AND MAX(curtime) >= '2016-02-10' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_measure_power_winter_1126_0210;

-- 2.2 实测气象表数据检查
SELECT 'eval_measure_weather_spring_0211_0531' as table_name, 
       COUNT(*) as row_count, 
       MIN(curtime) as min_time, 
       MAX(curtime) as max_time,
       CASE WHEN MIN(curtime) <= '2015-02-11' AND MAX(curtime) >= '2015-05-31' THEN 'OK' ELSE 'MISSING DATA' END as status
FROM eval_measure_weather_spring_0211_0531
UNION ALL
SELECT 'eval_measure_weather_summer_0601_0901', COUNT(*), MIN(curtime), MAX(curtime),
       CASE WHEN MIN(curtime) <= '2015-06-01' AND MAX(curtime) >= '2015-09-01' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_measure_weather_summer_0601_0901
UNION ALL
SELECT 'eval_measure_weather_autumn_0902_1125', COUNT(*), MIN(curtime), MAX(curtime),
       CASE WHEN MIN(curtime) <= '2015-09-02' AND MAX(curtime) >= '2015-11-25' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_measure_weather_autumn_0902_1125
UNION ALL
SELECT 'eval_measure_weather_winter_1126_0210', COUNT(*), MIN(curtime), MAX(curtime),
       CASE WHEN MIN(curtime) <= '2015-11-26' AND MAX(curtime) >= '2016-02-10' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_measure_weather_winter_1126_0210;

-- 2.3 预测气象表数据检查
SELECT 'eval_forecast_weather_spring_0211_0531' as table_name, 
       COUNT(*) as row_count, 
       MIN(data_time) as min_time, 
       MAX(data_time) as max_time,
       CASE WHEN MIN(data_time) <= '2015-02-11' AND MAX(data_time) >= '2015-05-31' THEN 'OK' ELSE 'MISSING DATA' END as status
FROM eval_forecast_weather_spring_0211_0531
UNION ALL
SELECT 'eval_forecast_weather_summer_0601_0901', COUNT(*), MIN(data_time), MAX(data_time),
       CASE WHEN MIN(data_time) <= '2015-06-01' AND MAX(data_time) >= '2015-09-01' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_forecast_weather_summer_0601_0901
UNION ALL
SELECT 'eval_forecast_weather_autumn_0902_1125', COUNT(*), MIN(data_time), MAX(data_time),
       CASE WHEN MIN(data_time) <= '2015-09-02' AND MAX(data_time) >= '2015-11-25' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_forecast_weather_autumn_0902_1125
UNION ALL
SELECT 'eval_forecast_weather_winter_1126_0210', COUNT(*), MIN(data_time), MAX(data_time),
       CASE WHEN MIN(data_time) <= '2015-11-26' AND MAX(data_time) >= '2016-02-10' THEN 'OK' ELSE 'MISSING DATA' END
FROM eval_forecast_weather_winter_1126_0210;

-- ============================================
-- 第三部分：汇总统计
-- ============================================

SELECT '===== 表统计汇总 =====' AS check_section;

SELECT 
    'input_12' AS folder,
    (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
     AND (table_name LIKE 'eval_measure_power_%' OR table_name LIKE 'eval_measure_weather_%' OR table_name LIKE 'eval_forecast_weather_%')) AS actual_count,
    12 AS expected_count,
    CASE WHEN (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
     AND (table_name LIKE 'eval_measure_power_%' OR table_name LIKE 'eval_measure_weather_%' OR table_name LIKE 'eval_forecast_weather_%')) = 12 
    THEN 'OK' ELSE 'MISMATCH' END AS status
UNION ALL
SELECT 
    'output_forecast_power_8',
    (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
     AND table_name LIKE 'eval_forecast_power_%'),
    8,
    CASE WHEN (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
     AND table_name LIKE 'eval_forecast_power_%') = 8 THEN 'OK' ELSE 'MISMATCH' END
UNION ALL
SELECT 
    'output_evaluate_10',
    (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
     AND (table_name LIKE 'eval_evaluate_power_%' OR table_name LIKE 'front_evaluate_power_%')),
    10,
    CASE WHEN (SELECT COUNT(*) FROM information_schema.tables WHERE table_schema = DATABASE() 
     AND (table_name LIKE 'eval_evaluate_power_%' OR table_name LIKE 'front_evaluate_power_%')) = 10 THEN 'OK' ELSE 'MISMATCH' END;
