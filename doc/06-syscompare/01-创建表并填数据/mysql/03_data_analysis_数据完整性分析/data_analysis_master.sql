-- ============================================
-- 12张表数据完整性分析脚本
-- 创建日期：2026-01-22
-- 功能：分析实测功率、实测气象、预测气象共12张表的数据完整性
-- 输出：每张表应有的数据日期范围、条数；已有数据的日期范围、条数；缺失数据范围、条数，完整率
-- ============================================

SET NAMES utf8mb4;
SET sql_mode = '';

-- ============================================
-- 第一部分：报告标题和系统配置
-- ============================================

SELECT '============================================' as '';
SELECT '12张表数据完整性分析报告' as '';
SELECT CONCAT('分析开始时间：', NOW()) as '';
SELECT '============================================' as '';
SELECT '' as '';

SELECT '【分析范围】' as '';
SELECT '实测功率表：4张（春季、夏季、秋季、冬季）' as '';
SELECT '实测气象表：4张（春季、夏季、秋季、冬季）' as '';
SELECT '预测气象表：4张（春季、夏季、秋季、冬季）' as '';
SELECT '总计：12张表' as '';
SELECT '' as '';

SELECT '【数据采集配置】' as '';
SELECT '数据采集间隔：15分钟' as '';
SELECT '每小时记录数：4条' as '';
SELECT '每天记录数：96条' as '';
SELECT '' as '';

-- ============================================
-- 第二部分：季节日期范围定义
-- ============================================

-- 定义各季节的日期范围
SET @spring_start = '2015-02-11 00:00:00';
SET @spring_end = '2015-05-31 23:59:59';
SET @spring_days = DATEDIFF('2015-05-31', '2015-02-11') + 1;

SET @summer_start = '2015-06-01 00:00:00';
SET @summer_end = '2015-09-01 23:59:59';
SET @summer_days = DATEDIFF('2015-09-01', '2015-06-01') + 1;

SET @autumn_start = '2015-09-02 00:00:00';
SET @autumn_end = '2015-11-25 23:59:59';
SET @autumn_days = DATEDIFF('2015-11-25', '2015-09-02') + 1;

SET @winter_start = '2015-11-26 00:00:00';
SET @winter_end = '2016-02-10 23:59:59';
-- 冬季跨年计算
SET @winter_days = DATEDIFF('2015-12-31', '2015-11-26') + 1 + DATEDIFF('2016-02-10', '2016-01-01') + 1;

-- ============================================
-- 第三部分：创建分析结果临时表
-- ============================================

DROP TEMPORARY TABLE IF EXISTS temp_table_analysis;
CREATE TEMPORARY TABLE temp_table_analysis (
    table_name VARCHAR(100),
    table_type VARCHAR(20),
    season VARCHAR(10),
    -- 应有数据信息
    expected_start_date DATETIME,
    expected_end_date DATETIME,
    expected_days INT,
    expected_records INT,
    -- 已有数据信息
    actual_start_date DATETIME,
    actual_end_date DATETIME,
    actual_records INT,
    -- 缺失数据信息
    missing_records INT,
    missing_period_start DATETIME,
    missing_period_end DATETIME,
    -- 统计信息
    completion_rate DECIMAL(5,2),
    status VARCHAR(50),
    analysis_notes TEXT
);

-- ============================================
-- 第四部分：分析实测功率表（4张）
-- ============================================

-- 分析春季实测功率表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_power_spring_0211_0531' as table_name,
    '实测功率' as table_type,
    '春季' as season,
    -- 应有数据信息
    @spring_start as expected_start_date,
    @spring_end as expected_end_date,
    @spring_days as expected_days,
    @spring_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @spring_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @spring_start THEN @spring_start
        WHEN MAX(curtime) < @spring_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @spring_start THEN MIN(curtime)
        WHEN MAX(curtime) < @spring_end THEN @spring_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@spring_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @spring_days * 96 THEN '完整'
        WHEN COUNT(*) >= @spring_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @spring_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @spring_days, '天，', @spring_days*96, '条记录') as analysis_notes
FROM eval_measure_power_spring_0211_0531
WHERE curtime BETWEEN @spring_start AND @spring_end;

-- 分析夏季实测功率表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_power_summer_0601_0901' as table_name,
    '实测功率' as table_type,
    '夏季' as season,
    -- 应有数据信息
    @summer_start as expected_start_date,
    @summer_end as expected_end_date,
    @summer_days as expected_days,
    @summer_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @summer_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @summer_start THEN @summer_start
        WHEN MAX(curtime) < @summer_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @summer_start THEN MIN(curtime)
        WHEN MAX(curtime) < @summer_end THEN @summer_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@summer_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @summer_days * 96 THEN '完整'
        WHEN COUNT(*) >= @summer_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @summer_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @summer_days, '天，', @summer_days*96, '条记录') as analysis_notes
FROM eval_measure_power_summer_0601_0901
WHERE curtime BETWEEN @summer_start AND @summer_end;

-- 分析秋季实测功率表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_power_autumn_0902_1125' as table_name,
    '实测功率' as table_type,
    '秋季' as season,
    -- 应有数据信息
    @autumn_start as expected_start_date,
    @autumn_end as expected_end_date,
    @autumn_days as expected_days,
    @autumn_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @autumn_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @autumn_start THEN @autumn_start
        WHEN MAX(curtime) < @autumn_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @autumn_start THEN MIN(curtime)
        WHEN MAX(curtime) < @autumn_end THEN @autumn_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@autumn_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @autumn_days * 96 THEN '完整'
        WHEN COUNT(*) >= @autumn_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @autumn_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @autumn_days, '天，', @autumn_days*96, '条记录') as analysis_notes
FROM eval_measure_power_autumn_0902_1125
WHERE curtime BETWEEN @autumn_start AND @autumn_end;

-- 分析冬季实测功率表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_power_winter_1126_0210' as table_name,
    '实测功率' as table_type,
    '冬季' as season,
    -- 应有数据信息
    @winter_start as expected_start_date,
    @winter_end as expected_end_date,
    @winter_days as expected_days,
    @winter_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @winter_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @winter_start THEN @winter_start
        WHEN MAX(curtime) < @winter_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @winter_start THEN MIN(curtime)
        WHEN MAX(curtime) < @winter_end THEN @winter_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@winter_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @winter_days * 96 THEN '完整'
        WHEN COUNT(*) >= @winter_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @winter_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @winter_days, '天，', @winter_days*96, '条记录（跨年）') as analysis_notes
FROM eval_measure_power_winter_1126_0210
WHERE (curtime >= '2015-11-26 00:00:00' AND curtime <= '2015-12-31 23:59:59')
   OR (curtime >= '2016-01-01 00:00:00' AND curtime <= '2016-02-10 23:59:59');

-- ============================================
-- 第五部分：分析实测气象表（4张）
-- ============================================

-- 分析春季实测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_weather_spring_0211_0531' as table_name,
    '实测气象' as table_type,
    '春季' as season,
    -- 应有数据信息
    @spring_start as expected_start_date,
    @spring_end as expected_end_date,
    @spring_days as expected_days,
    @spring_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @spring_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @spring_start THEN @spring_start
        WHEN MAX(curtime) < @spring_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @spring_start THEN MIN(curtime)
        WHEN MAX(curtime) < @spring_end THEN @spring_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@spring_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @spring_days * 96 THEN '完整'
        WHEN COUNT(*) >= @spring_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @spring_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @spring_days, '天，', @spring_days*96, '条记录') as analysis_notes
FROM eval_measure_weather_spring_0211_0531
WHERE curtime BETWEEN @spring_start AND @spring_end;

-- 分析夏季实测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_weather_summer_0601_0901' as table_name,
    '实测气象' as table_type,
    '夏季' as season,
    -- 应有数据信息
    @summer_start as expected_start_date,
    @summer_end as expected_end_date,
    @summer_days as expected_days,
    @summer_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @summer_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @summer_start THEN @summer_start
        WHEN MAX(curtime) < @summer_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @summer_start THEN MIN(curtime)
        WHEN MAX(curtime) < @summer_end THEN @summer_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@summer_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @summer_days * 96 THEN '完整'
        WHEN COUNT(*) >= @summer_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @summer_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @summer_days, '天，', @summer_days*96, '条记录') as analysis_notes
FROM eval_measure_weather_summer_0601_0901
WHERE curtime BETWEEN @summer_start AND @summer_end;

-- 分析秋季实测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_weather_autumn_0902_1125' as table_name,
    '实测气象' as table_type,
    '秋季' as season,
    -- 应有数据信息
    @autumn_start as expected_start_date,
    @autumn_end as expected_end_date,
    @autumn_days as expected_days,
    @autumn_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @autumn_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @autumn_start THEN @autumn_start
        WHEN MAX(curtime) < @autumn_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @autumn_start THEN MIN(curtime)
        WHEN MAX(curtime) < @autumn_end THEN @autumn_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@autumn_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @autumn_days * 96 THEN '完整'
        WHEN COUNT(*) >= @autumn_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @autumn_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @autumn_days, '天，', @autumn_days*96, '条记录') as analysis_notes
FROM eval_measure_weather_autumn_0902_1125
WHERE curtime BETWEEN @autumn_start AND @autumn_end;

-- 分析冬季实测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_measure_weather_winter_1126_0210' as table_name,
    '实测气象' as table_type,
    '冬季' as season,
    -- 应有数据信息
    @winter_start as expected_start_date,
    @winter_end as expected_end_date,
    @winter_days as expected_days,
    @winter_days * 96 as expected_records,
    -- 已有数据信息
    MIN(curtime) as actual_start_date,
    MAX(curtime) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @winter_days * 96 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(curtime) > @winter_start THEN @winter_start
        WHEN MAX(curtime) < @winter_end THEN DATE_ADD(MAX(curtime), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(curtime) > @winter_start THEN MIN(curtime)
        WHEN MAX(curtime) < @winter_end THEN @winter_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@winter_days * 96), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @winter_days * 96 THEN '完整'
        WHEN COUNT(*) >= @winter_days * 96 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @winter_days * 96 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @winter_days, '天，', @winter_days*96, '条记录（跨年）') as analysis_notes
FROM eval_measure_weather_winter_1126_0210
WHERE (curtime >= '2015-11-26 00:00:00' AND curtime <= '2015-12-31 23:59:59')
   OR (curtime >= '2016-01-01 00:00:00' AND curtime <= '2016-02-10 23:59:59');

-- ============================================
-- 第六部分：分析预测气象表（4张）
-- ============================================

-- 注：预测气象表使用 data_time 字段（不是 curtime）
-- 分析春季预测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_forecast_weather_spring_0211_0531' as table_name,
    '预测气象' as table_type,
    '春季' as season,
    -- 应有数据信息
    @spring_start as expected_start_date,
    @spring_end as expected_end_date,
    @spring_days as expected_days,
    @spring_days * 288 as expected_records,
    -- 已有数据信息
    MIN(data_time) as actual_start_date,
    MAX(data_time) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @spring_days * 288 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(data_time) > @spring_start THEN @spring_start
        WHEN MAX(data_time) < @spring_end THEN DATE_ADD(MAX(data_time), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(data_time) > @spring_start THEN MIN(data_time)
        WHEN MAX(data_time) < @spring_end THEN @spring_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@spring_days * 288), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @spring_days * 288 THEN '完整'
        WHEN COUNT(*) >= @spring_days * 288 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @spring_days * 288 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @spring_days, '天，', @spring_days*288, '条记录') as analysis_notes
FROM eval_forecast_weather_spring_0211_0531
WHERE data_time BETWEEN @spring_start AND @spring_end;

-- 分析夏季预测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_forecast_weather_summer_0601_0901' as table_name,
    '预测气象' as table_type,
    '夏季' as season,
    -- 应有数据信息
    @summer_start as expected_start_date,
    @summer_end as expected_end_date,
    @summer_days as expected_days,
    @summer_days * 288 as expected_records,
    -- 已有数据信息
    MIN(data_time) as actual_start_date,
    MAX(data_time) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @summer_days * 288 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(data_time) > @summer_start THEN @summer_start
        WHEN MAX(data_time) < @summer_end THEN DATE_ADD(MAX(data_time), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(data_time) > @summer_start THEN MIN(data_time)
        WHEN MAX(data_time) < @summer_end THEN @summer_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@summer_days * 288), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @summer_days * 288 THEN '完整'
        WHEN COUNT(*) >= @summer_days * 288 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @summer_days * 288 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @summer_days, '天，', @summer_days*288, '条记录') as analysis_notes
FROM eval_forecast_weather_summer_0601_0901
WHERE data_time BETWEEN @summer_start AND @summer_end;

-- 分析秋季预测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_forecast_weather_autumn_0902_1125' as table_name,
    '预测气象' as table_type,
    '秋季' as season,
    -- 应有数据信息
    @autumn_start as expected_start_date,
    @autumn_end as expected_end_date,
    @autumn_days as expected_days,
    @autumn_days * 288 as expected_records,
    -- 已有数据信息
    MIN(data_time) as actual_start_date,
    MAX(data_time) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @autumn_days * 288 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(data_time) > @autumn_start THEN @autumn_start
        WHEN MAX(data_time) < @autumn_end THEN DATE_ADD(MAX(data_time), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(data_time) > @autumn_start THEN MIN(data_time)
        WHEN MAX(data_time) < @autumn_end THEN @autumn_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@autumn_days * 288), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @autumn_days * 288 THEN '完整'
        WHEN COUNT(*) >= @autumn_days * 288 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @autumn_days * 288 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @autumn_days, '天，', @autumn_days*288, '条记录') as analysis_notes
FROM eval_forecast_weather_autumn_0902_1125
WHERE data_time BETWEEN @autumn_start AND @autumn_end;

-- 分析冬季预测气象表
INSERT INTO temp_table_analysis
SELECT 
    'eval_forecast_weather_winter_1126_0210' as table_name,
    '预测气象' as table_type,
    '冬季' as season,
    -- 应有数据信息
    @winter_start as expected_start_date,
    @winter_end as expected_end_date,
    @winter_days as expected_days,
    @winter_days * 288 as expected_records,
    -- 已有数据信息
    MIN(data_time) as actual_start_date,
    MAX(data_time) as actual_end_date,
    COUNT(*) as actual_records,
    -- 缺失数据信息
    @winter_days * 288 - COUNT(*) as missing_records,
    CASE 
        WHEN MIN(data_time) > @winter_start THEN @winter_start
        WHEN MAX(data_time) < @winter_end THEN DATE_ADD(MAX(data_time), INTERVAL 15 MINUTE)
        ELSE NULL 
    END as missing_period_start,
    CASE 
        WHEN MIN(data_time) > @winter_start THEN MIN(data_time)
        WHEN MAX(data_time) < @winter_end THEN @winter_end
        ELSE NULL 
    END as missing_period_end,
    -- 统计信息
    ROUND(COUNT(*) * 100.0 / (@winter_days * 288), 2) as completion_rate,
    CASE 
        WHEN COUNT(*) = @winter_days * 288 THEN '完整'
        WHEN COUNT(*) >= @winter_days * 288 * 0.95 THEN '基本完整(≥95%)'
        WHEN COUNT(*) >= @winter_days * 288 * 0.8 THEN '部分完整(≥80%)'
        WHEN COUNT(*) = 0 THEN '空表'
        ELSE '数据缺失'
    END as status,
    CONCAT('应有', @winter_days, '天，', @winter_days*288, '条记录（跨年）') as analysis_notes
FROM eval_forecast_weather_winter_1126_0210
WHERE (data_time >= '2015-11-26 00:00:00' AND data_time <= '2015-12-31 23:59:59')
   OR (data_time >= '2016-01-01 00:00:00' AND data_time <= '2016-02-10 23:59:59');

-- ============================================
-- 第七部分：生成详细分析报告
-- ============================================

SELECT '【详细数据完整性分析】' as '';
SELECT 
    table_name as '表名',
    table_type as '表类型',
    season as '季节',
    -- 应有数据
    CONCAT(DATE(expected_start_date), ' 至 ', DATE(expected_end_date)) as '应有数据日期范围',
    CONCAT(expected_days, '天') as '应有天数',
    CONCAT(FORMAT(expected_records, 0), '条') as '应有记录数',
    -- 已有数据
    CASE 
        WHEN actual_start_date IS NULL THEN '无数据'
        ELSE CONCAT(DATE(actual_start_date), ' 至 ', DATE(actual_end_date))
    END as '已有数据日期范围',
    CONCAT(FORMAT(actual_records, 0), '条') as '已有记录数',
    -- 缺失数据
    CASE 
        WHEN missing_period_start IS NULL THEN '无缺失'
        ELSE CONCAT(DATE(missing_period_start), ' 至 ', DATE(missing_period_end))
    END as '缺失数据日期范围',
    CONCAT(FORMAT(missing_records, 0), '条') as '缺失记录数',
    -- 统计信息
    CONCAT(completion_rate, '%') as '完整率',
    status as '状态',
    analysis_notes as '说明'
FROM temp_table_analysis
ORDER BY 
    table_type,
    CASE season 
        WHEN '春季' THEN 1 
        WHEN '夏季' THEN 2 
        WHEN '秋季' THEN 3 
        WHEN '冬季' THEN 4 
    END;

SELECT '' as '';

-- ============================================
-- 第八部分：汇总统计
-- ============================================

SELECT '【按表类型汇总统计】' as '';
SELECT 
    table_type as '表类型',
    COUNT(*) as '表数量',
    CONCAT(FORMAT(SUM(expected_days), 0), ' 天') as '总应有天数',
    CONCAT(FORMAT(SUM(expected_records), 0), ' 条') as '总应有记录数',
    CONCAT(FORMAT(SUM(actual_records), 0), ' 条') as '总已有记录数',
    CONCAT(FORMAT(SUM(missing_records), 0), ' 条') as '总缺失记录数',
    CONCAT(ROUND(SUM(actual_records) * 100.0 / SUM(expected_records), 2), '%') as '整体完整率'
FROM temp_table_analysis
GROUP BY table_type
ORDER BY table_type;

SELECT '' as '';

SELECT '【按季节汇总统计】' as '';
SELECT 
    season as '季节',
    COUNT(*) as '表数量',
    CONCAT(FORMAT(SUM(expected_days), 0), ' 天') as '总应有天数',
    CONCAT(FORMAT(SUM(expected_records), 0), ' 条') as '总应有记录数',
    CONCAT(FORMAT(SUM(actual_records), 0), ' 条') as '总已有记录数',
    CONCAT(FORMAT(SUM(missing_records), 0), ' 条') as '总缺失记录数',
    CONCAT(ROUND(SUM(actual_records) * 100.0 / SUM(expected_records), 2), '%') as '整体完整率'
FROM temp_table_analysis
GROUP BY season
ORDER BY 
    CASE season 
        WHEN '春季' THEN 1 
        WHEN '夏季' THEN 2 
        WHEN '秋季' THEN 3 
        WHEN '冬季' THEN 4 
    END;

SELECT '' as '';

-- ============================================
-- 第九部分：整体统计和问题识别
-- ============================================

SELECT '【整体统计】' as '';
SELECT 
    '12张表' as '统计项',
    CONCAT(FORMAT(SUM(expected_records), 0), ' 条') as '总应有记录数',
    CONCAT(FORMAT(SUM(actual_records), 0), ' 条') as '总已有记录数',
    CONCAT(FORMAT(SUM(missing_records), 0), ' 条') as '总缺失记录数',
    CONCAT(ROUND(SUM(actual_records) * 100.0 / SUM(expected_records), 2), '%') as '整体完整率'
FROM temp_table_analysis;

SELECT '' as '';

SELECT '【需要重点关注的表（完整率<95%）】' as '';
SELECT 
    table_name as '表名',
    table_type as '表类型',
    season as '季节',
    CONCAT(completion_rate, '%') as '完整率',
    CONCAT(FORMAT(missing_records, 0), ' 条') as '缺失记录数',
    CASE 
        WHEN missing_period_start IS NULL THEN '无明确缺失时段'
        ELSE CONCAT(DATE(missing_period_start), ' 至 ', DATE(missing_period_end))
    END as '缺失时间段',
    status as '状态'
FROM temp_table_analysis
WHERE completion_rate < 95
ORDER BY completion_rate;

SELECT '' as '';

-- ============================================
-- 第十部分：报告结束
-- ============================================

SELECT '============================================' as '';
SELECT CONCAT('分析完成时间：', NOW()) as '';
SELECT '============================================' as '';
SELECT '' as '';

SELECT '【报告总结】' as '';
SELECT CONCAT('本次分析了 ', COUNT(*), ' 张表') as ''
FROM temp_table_analysis;

SELECT CONCAT('发现 ', COUNT(*), ' 张表需要数据补偿（完整率<95%）') as ''
FROM temp_table_analysis
WHERE completion_rate < 95;

SELECT CONCAT('总计需要补偿 ', FORMAT(SUM(missing_records), 0), ' 条记录') as ''
FROM temp_table_analysis
WHERE completion_rate < 95;

SELECT '' as '';
SELECT '数据完整性分析完成！' as '';

-- 清理临时表
DROP TEMPORARY TABLE IF EXISTS temp_table_analysis;