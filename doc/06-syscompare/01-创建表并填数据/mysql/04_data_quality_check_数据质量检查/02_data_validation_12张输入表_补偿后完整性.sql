-- ============================================
-- 数据补偿后验证查询脚本
-- 创建日期：2026-01-21
-- 需求：3.1, 3.2, 3.3
-- 功能：重新检查所有季节表数据完整性，比较补偿前后的数据统计，识别剩余的数据缺口
-- ============================================

SET NAMES utf8mb4;
SET CHARACTER SET utf8mb4;

-- ============================================
-- 创建临时表存储验证结果
-- ============================================

-- 创建补偿前后对比结果表
DROP TEMPORARY TABLE IF EXISTS temp_validation_results;
CREATE TEMPORARY TABLE temp_validation_results (
    table_name VARCHAR(100),
    table_type VARCHAR(50),
    season VARCHAR(20),
    expected_records INT,
    actual_records_before INT,
    actual_records_after INT,
    missing_records_before INT,
    missing_records_after INT,
    completion_rate_before DECIMAL(5,2),
    completion_rate_after DECIMAL(5,2),
    improvement_records INT,
    improvement_rate DECIMAL(5,2),
    validation_status VARCHAR(50),
    remaining_gaps TEXT,
    min_time DATETIME,
    max_time DATETIME
);

-- ============================================
-- 数据完整性验证查询
-- ============================================

-- 1. 检查所有季节表数据完整性
SELECT 
    '============================================' as '';
SELECT 
    '数据补偿后验证报告' as '';
SELECT 
    CONCAT('验证时间：', NOW()) as '';
SELECT 
    '============================================' as '';

-- ============================================
-- 春季数据验证 (2015-02-11 至 2015-05-31)
-- ============================================

SET @spring_start = '2015-02-11';
SET @spring_end = '2015-05-31';
SET @spring_days = DATEDIFF(@spring_end, @spring_start) + 1;
SET @spring_expected = @spring_days * 96; -- 每天96条记录(15分钟间隔)

-- 验证春季实测功率表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_power_spring_0211_0531' as table_name,
    '实测功率' as table_type,
    '春季' as season,
    @spring_expected as expected_records,
    0 as actual_records_before, -- 这里需要从补偿前的备份或日志中获取
    COALESCE(COUNT(*), 0) as actual_records_after,
    @spring_expected as missing_records_before, -- 假设补偿前为空
    @spring_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @spring_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @spring_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @spring_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @spring_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @spring_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @spring_expected THEN 
            CONCAT('仍缺失 ', @spring_expected - COUNT(*), ' 条记录')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_power_spring_0211_0531
WHERE curtime >= @spring_start AND curtime <= CONCAT(@spring_end, ' 23:59:59');

-- 验证春季实测气象表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_weather_spring_0211_0531' as table_name,
    '实测气象' as table_type,
    '春季' as season,
    @spring_expected as expected_records,
    0 as actual_records_before,
    COALESCE(COUNT(*), 0) as actual_records_after,
    @spring_expected as missing_records_before,
    @spring_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @spring_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @spring_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @spring_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @spring_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @spring_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @spring_expected THEN 
            CONCAT('仍缺失 ', @spring_expected - COUNT(*), ' 条记录')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_weather_spring_0211_0531
WHERE curtime >= @spring_start AND curtime <= CONCAT(@spring_end, ' 23:59:59');

-- ============================================
-- 夏季数据验证 (2015-06-01 至 2015-09-01)
-- ============================================

SET @summer_start = '2015-06-01';
SET @summer_end = '2015-09-01';
SET @summer_days = DATEDIFF(@summer_end, @summer_start) + 1;
SET @summer_expected = @summer_days * 96;

-- 验证夏季实测功率表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_power_summer_0601_0901' as table_name,
    '实测功率' as table_type,
    '夏季' as season,
    @summer_expected as expected_records,
    0 as actual_records_before,
    COALESCE(COUNT(*), 0) as actual_records_after,
    @summer_expected as missing_records_before,
    @summer_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @summer_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @summer_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @summer_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @summer_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @summer_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @summer_expected THEN 
            CONCAT('仍缺失 ', @summer_expected - COUNT(*), ' 条记录')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_power_summer_0601_0901
WHERE curtime >= @summer_start AND curtime <= CONCAT(@summer_end, ' 23:59:59');

-- 验证夏季实测气象表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_weather_summer_0601_0901' as table_name,
    '实测气象' as table_type,
    '夏季' as season,
    @summer_expected as expected_records,
    0 as actual_records_before,
    COALESCE(COUNT(*), 0) as actual_records_after,
    @summer_expected as missing_records_before,
    @summer_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @summer_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @summer_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @summer_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @summer_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @summer_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @summer_expected THEN 
            CONCAT('仍缺失 ', @summer_expected - COUNT(*), ' 条记录')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_weather_summer_0601_0901
WHERE curtime >= @summer_start AND curtime <= CONCAT(@summer_end, ' 23:59:59');

-- ============================================
-- 秋季数据验证 (2015-09-02 至 2015-11-25)
-- ============================================

SET @autumn_start = '2015-09-02';
SET @autumn_end = '2015-11-25';
SET @autumn_days = DATEDIFF(@autumn_end, @autumn_start) + 1;
SET @autumn_expected = @autumn_days * 96;

-- 验证秋季实测功率表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_power_autumn_0902_1125' as table_name,
    '实测功率' as table_type,
    '秋季' as season,
    @autumn_expected as expected_records,
    0 as actual_records_before,
    COALESCE(COUNT(*), 0) as actual_records_after,
    @autumn_expected as missing_records_before,
    @autumn_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @autumn_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @autumn_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @autumn_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @autumn_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @autumn_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @autumn_expected THEN 
            CONCAT('仍缺失 ', @autumn_expected - COUNT(*), ' 条记录')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_power_autumn_0902_1125
WHERE curtime >= @autumn_start AND curtime <= CONCAT(@autumn_end, ' 23:59:59');

-- 验证秋季实测气象表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_weather_autumn_0902_1125' as table_name,
    '实测气象' as table_type,
    '秋季' as season,
    @autumn_expected as expected_records,
    0 as actual_records_before,
    COALESCE(COUNT(*), 0) as actual_records_after,
    @autumn_expected as missing_records_before,
    @autumn_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @autumn_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @autumn_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @autumn_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @autumn_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @autumn_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @autumn_expected THEN 
            CONCAT('仍缺失 ', @autumn_expected - COUNT(*), ' 条记录')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_weather_autumn_0902_1125
WHERE curtime >= @autumn_start AND curtime <= CONCAT(@autumn_end, ' 23:59:59');

-- ============================================
-- 冬季数据验证 (2015-11-26 至 2016-02-10)
-- ============================================

SET @winter_start1 = '2015-11-26';
SET @winter_end1 = '2015-12-31';
SET @winter_start2 = '2016-01-01';
SET @winter_end2 = '2016-02-10';
SET @winter_days = DATEDIFF(@winter_end1, @winter_start1) + 1 + DATEDIFF(@winter_end2, @winter_start2) + 1;
SET @winter_expected = @winter_days * 96;

-- 验证冬季实测功率表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_power_winter_1126_0210' as table_name,
    '实测功率' as table_type,
    '冬季' as season,
    @winter_expected as expected_records,
    0 as actual_records_before,
    COALESCE(COUNT(*), 0) as actual_records_after,
    @winter_expected as missing_records_before,
    @winter_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @winter_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @winter_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @winter_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @winter_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @winter_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @winter_expected THEN 
            CONCAT('仍缺失 ', @winter_expected - COUNT(*), ' 条记录（跨年数据）')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_power_winter_1126_0210
WHERE (curtime >= @winter_start1 AND curtime <= CONCAT(@winter_end1, ' 23:59:59'))
   OR (curtime >= @winter_start2 AND curtime <= CONCAT(@winter_end2, ' 23:59:59'));

-- 验证冬季实测气象表
INSERT INTO temp_validation_results
SELECT 
    'eval_measure_weather_winter_1126_0210' as table_name,
    '实测气象' as table_type,
    '冬季' as season,
    @winter_expected as expected_records,
    0 as actual_records_before,
    COALESCE(COUNT(*), 0) as actual_records_after,
    @winter_expected as missing_records_before,
    @winter_expected - COALESCE(COUNT(*), 0) as missing_records_after,
    0.00 as completion_rate_before,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @winter_expected, 2) as completion_rate_after,
    COALESCE(COUNT(*), 0) as improvement_records,
    ROUND(COALESCE(COUNT(*), 0) * 100.0 / @winter_expected, 2) as improvement_rate,
    CASE 
        WHEN COUNT(*) = @winter_expected THEN '完全补偿成功'
        WHEN COUNT(*) >= @winter_expected * 0.95 THEN '基本补偿成功'
        WHEN COUNT(*) >= @winter_expected * 0.8 THEN '部分补偿成功'
        ELSE '补偿不完整'
    END as validation_status,
    CASE 
        WHEN COUNT(*) < @winter_expected THEN 
            CONCAT('仍缺失 ', @winter_expected - COUNT(*), ' 条记录（跨年数据）')
        ELSE '无剩余缺口'
    END as remaining_gaps,
    MIN(curtime) as min_time,
    MAX(curtime) as max_time
FROM eval_measure_weather_winter_1126_0210
WHERE (curtime >= @winter_start1 AND curtime <= CONCAT(@winter_end1, ' 23:59:59'))
   OR (curtime >= @winter_start2 AND curtime <= CONCAT(@winter_end2, ' 23:59:59'));

-- ============================================
-- 数据缺口详细分析
-- ============================================

-- 检查具体的数据缺口时间段（仅对仍有缺口的表进行详细分析）
SELECT '============================================' as '';
SELECT '数据缺口详细分析' as '';
SELECT '============================================' as '';

-- 创建临时表存储缺口详情
DROP TEMPORARY TABLE IF EXISTS temp_gap_analysis;
CREATE TEMPORARY TABLE temp_gap_analysis (
    table_name VARCHAR(100),
    gap_start DATETIME,
    gap_end DATETIME,
    gap_duration_hours INT,
    missing_records INT
);

-- 分析春季功率表缺口（示例 - 实际需要根据具体缺失情况调整）
-- 这里使用简化的缺口检测逻辑
INSERT INTO temp_gap_analysis
SELECT 
    'eval_measure_power_spring_0211_0531' as table_name,
    '2015-02-11 00:00:00' as gap_start,
    '2015-05-31 23:45:00' as gap_end,
    TIMESTAMPDIFF(HOUR, '2015-02-11 00:00:00', '2015-05-31 23:45:00') as gap_duration_hours,
    @spring_expected - (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) as missing_records
WHERE (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) < @spring_expected;

-- 显示缺口分析结果
SELECT 
    table_name as '表名',
    gap_start as '缺口开始时间',
    gap_end as '缺口结束时间',
    gap_duration_hours as '缺口持续小时数',
    missing_records as '缺失记录数'
FROM temp_gap_analysis
WHERE missing_records > 0;

-- ============================================
-- 重复数据检查
-- ============================================

SELECT '============================================' as '';
SELECT '重复数据检查' as '';
SELECT '============================================' as '';

SELECT 
    table_name as '表名',
    duplicate_timestamps as '重复时间戳数量',
    CASE 
        WHEN duplicate_timestamps = 0 THEN '无重复数据'
        WHEN duplicate_timestamps <= 10 THEN '少量重复数据'
        ELSE '大量重复数据，需要清理'
    END as '重复状态'
FROM (
    SELECT 
        'spring_power' as table_name,
        COUNT(*) - COUNT(DISTINCT curtime) as duplicate_timestamps
    FROM eval_measure_power_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'summer_power',
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'autumn_power',
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'winter_power',
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_winter_1126_0210
    
    UNION ALL
    
    SELECT 
        'spring_weather',
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'summer_weather',
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'autumn_weather',
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'winter_weather',
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_winter_1126_0210
) duplicate_check;

-- ============================================
-- 数据质量检查
-- ============================================

SELECT '============================================' as '';
SELECT '数据质量检查' as '';
SELECT '============================================' as '';

-- 检查NULL值和异常值
SELECT 
    '春季功率表质量' as '检查项目',
    SUM(CASE WHEN total_p IS NULL THEN 1 ELSE 0 END) as 'NULL_total_p',
    SUM(CASE WHEN total_e IS NULL THEN 1 ELSE 0 END) as 'NULL_total_e',
    SUM(CASE WHEN station_id IS NULL THEN 1 ELSE 0 END) as 'NULL_station_id',
    SUM(CASE WHEN total_p < 0 THEN 1 ELSE 0 END) as '负功率值',
    SUM(CASE WHEN total_p > 10000 THEN 1 ELSE 0 END) as '异常高功率值'
FROM eval_measure_power_spring_0211_0531

UNION ALL

SELECT 
    '春季气象表质量',
    SUM(CASE WHEN Temperature IS NULL THEN 1 ELSE 0 END),
    SUM(CASE WHEN humidity IS NULL THEN 1 ELSE 0 END),
    SUM(CASE WHEN radiation IS NULL THEN 1 ELSE 0 END),
    SUM(CASE WHEN Temperature < -50 THEN 1 ELSE 0 END),
    SUM(CASE WHEN Temperature > 60 THEN 1 ELSE 0 END)
FROM eval_measure_weather_spring_0211_0531;

-- ============================================
-- 显示验证结果汇总
-- ============================================

SELECT '============================================' as '';
SELECT '验证结果汇总' as '';
SELECT '============================================' as '';

-- 显示详细验证结果
SELECT 
    CONCAT('表名：', table_name) as '数据表信息',
    CONCAT('类型：', table_type, ' | 季节：', season) as '表类型和季节',
    CONCAT('预期记录数：', FORMAT(expected_records, 0), ' 条') as '预期数据量',
    CONCAT('补偿后记录数：', FORMAT(actual_records_after, 0), ' 条') as '补偿后数据量',
    CONCAT('仍缺失记录数：', FORMAT(missing_records_after, 0), ' 条') as '剩余缺失量',
    CONCAT('补偿后完整率：', completion_rate_after, '%') as '补偿后完整率',
    CONCAT('改进记录数：', FORMAT(improvement_records, 0), ' 条') as '补偿改进量',
    validation_status as '验证状态',
    remaining_gaps as '剩余问题',
    CONCAT('时间范围：', COALESCE(min_time, '无数据'), ' 至 ', COALESCE(max_time, '无数据')) as '实际时间范围'
FROM temp_validation_results
ORDER BY 
    CASE season 
        WHEN '春季' THEN 1 
        WHEN '夏季' THEN 2 
        WHEN '秋季' THEN 3 
        WHEN '冬季' THEN 4 
    END,
    table_type;

-- ============================================
-- 验证总结
-- ============================================

SELECT '============================================' as '';
SELECT '验证总结' as '';
SELECT '============================================' as '';

-- 整体验证统计
SELECT 
    '整体验证统计' as '统计类型',
    COUNT(*) as '验证表数量',
    CONCAT(FORMAT(SUM(expected_records), 0), ' 条') as '总预期记录数',
    CONCAT(FORMAT(SUM(actual_records_after), 0), ' 条') as '总补偿后记录数',
    CONCAT(FORMAT(SUM(missing_records_after), 0), ' 条') as '总剩余缺失数',
    CONCAT(ROUND(SUM(actual_records_after) * 100.0 / SUM(expected_records), 2), '%') as '整体完整率',
    CONCAT(FORMAT(SUM(improvement_records), 0), ' 条') as '总改进记录数'
FROM temp_validation_results;

-- 按验证状态分组统计
SELECT 
    validation_status as '验证状态',
    COUNT(*) as '表数量',
    CONCAT(ROUND(COUNT(*) * 100.0 / (SELECT COUNT(*) FROM temp_validation_results), 2), '%') as '占比'
FROM temp_validation_results
GROUP BY validation_status
ORDER BY COUNT(*) DESC;

-- 需要进一步处理的表
SELECT 
    '需要进一步处理的表' as '类别',
    table_name as '表名',
    validation_status as '当前状态',
    remaining_gaps as '剩余问题'
FROM temp_validation_results
WHERE validation_status NOT IN ('完全补偿成功', '基本补偿成功')
ORDER BY missing_records_after DESC;

-- 操作建议
SELECT '============================================' as '';
SELECT '操作建议' as '';
SELECT '============================================' as '';

SELECT 
    CASE 
        WHEN (SELECT COUNT(*) FROM temp_validation_results WHERE validation_status = '完全补偿成功') = 
             (SELECT COUNT(*) FROM temp_validation_results) 
        THEN '✓ 所有表补偿完成，数据完整性验证通过'
        WHEN (SELECT COUNT(*) FROM temp_validation_results WHERE validation_status IN ('完全补偿成功', '基本补偿成功')) >= 
             (SELECT COUNT(*) FROM temp_validation_results) * 0.8
        THEN '⚠ 大部分表补偿成功，建议检查剩余问题表'
        ELSE '✗ 补偿效果不理想，建议重新检查补偿策略'
    END as '总体评估';

SELECT 
    '1. 对于"补偿不完整"的表，建议检查源数据可用性' as '建议';
SELECT 
    '2. 对于仍有缺口的表，考虑使用其他年份数据进行跨年补偿' as '';
SELECT 
    '3. 冬季表需要特别注意跨年处理的正确性' as '';
SELECT 
    '4. 如发现重复数据，建议运行去重脚本' as '';
SELECT 
    '5. 补偿完成后建议备份数据以防后续操作影响' as '';

-- 清理临时表
DROP TEMPORARY TABLE IF EXISTS temp_validation_results;
DROP TEMPORARY TABLE IF EXISTS temp_gap_analysis;