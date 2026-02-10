-- ============================================
-- 迭代式数据补全系统 - 数据质量检查
-- 创建日期：2026-01-22
-- 说明：检查数据质量并判断是否达到合格标准
-- ============================================

SET NAMES utf8mb4;

SELECT '========== 数据质量检查 ==========' AS section_header;

-- ============================================
-- 1. 数据完整性检查
-- ============================================
SELECT '===== 数据完整性检查 =====' AS subsection;

-- 检查各表的数据完整性
SELECT 
    table_name,
    current_count,
    expected_count,
    missing_count,
    completion_percentage,
    CASE 
        WHEN completion_percentage >= 95 THEN '优秀'
        WHEN completion_percentage >= 90 THEN '良好'
        WHEN completion_percentage >= 80 THEN '一般'
        ELSE '需要改进'
    END as quality_grade
FROM (
    SELECT 
        'eval_measure_power_spring_0211_0531' as table_name,
        COUNT(*) as current_count,
        109 * 96 as expected_count,
        109 * 96 - COUNT(*) as missing_count,
        ROUND(COUNT(*) / (109 * 96) * 100, 2) as completion_percentage
    FROM eval_measure_power_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_summer_0601_0901',
        COUNT(*),
        93 * 96,
        93 * 96 - COUNT(*),
        ROUND(COUNT(*) / (93 * 96) * 100, 2)
    FROM eval_measure_power_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_autumn_0902_1125',
        COUNT(*),
        85 * 96,
        85 * 96 - COUNT(*),
        ROUND(COUNT(*) / (85 * 96) * 100, 2)
    FROM eval_measure_power_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_winter_1126_0210',
        COUNT(*),
        77 * 96,
        77 * 96 - COUNT(*),
        ROUND(COUNT(*) / (77 * 96) * 100, 2)
    FROM eval_measure_power_winter_1126_0210
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_spring_0211_0531',
        COUNT(*),
        109 * 96,
        109 * 96 - COUNT(*),
        ROUND(COUNT(*) / (109 * 96) * 100, 2)
    FROM eval_measure_weather_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_summer_0601_0901',
        COUNT(*),
        93 * 96,
        93 * 96 - COUNT(*),
        ROUND(COUNT(*) / (93 * 96) * 100, 2)
    FROM eval_measure_weather_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_autumn_0902_1125',
        COUNT(*),
        85 * 96,
        85 * 96 - COUNT(*),
        ROUND(COUNT(*) / (85 * 96) * 100, 2)
    FROM eval_measure_weather_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_winter_1126_0210',
        COUNT(*),
        77 * 96,
        77 * 96 - COUNT(*),
        ROUND(COUNT(*) / (77 * 96) * 100, 2)
    FROM eval_measure_weather_winter_1126_0210
) as quality_stats;

-- ============================================
-- 2. 时间连续性检查
-- ============================================
SELECT '===== 时间连续性检查 =====' AS subsection;

-- 检查春季数据时间连续性
SELECT 
    '春季功率数据' as data_type,
    MIN(curtime) as start_time,
    MAX(curtime) as end_time,
    CASE 
        WHEN MIN(curtime) <= '2015-02-11 00:15:00' AND MAX(curtime) >= '2015-05-31 23:30:00' 
        THEN '时间范围正常'
        ELSE '时间范围不完整'
    END as time_range_status
FROM eval_measure_power_spring_0211_0531

UNION ALL

SELECT 
    '夏季功率数据',
    MIN(curtime),
    MAX(curtime),
    CASE 
        WHEN MIN(curtime) <= '2015-06-01 00:15:00' AND MAX(curtime) >= '2015-09-01 23:30:00' 
        THEN '时间范围正常'
        ELSE '时间范围不完整'
    END
FROM eval_measure_power_summer_0601_0901

UNION ALL

SELECT 
    '秋季功率数据',
    MIN(curtime),
    MAX(curtime),
    CASE 
        WHEN MIN(curtime) <= '2015-09-02 00:15:00' AND MAX(curtime) >= '2015-11-25 23:30:00' 
        THEN '时间范围正常'
        ELSE '时间范围不完整'
    END
FROM eval_measure_power_autumn_0902_1125

UNION ALL

SELECT 
    '冬季功率数据',
    MIN(curtime),
    MAX(curtime),
    CASE 
        WHEN MIN(curtime) <= '2015-11-26 00:15:00' AND MAX(curtime) >= '2016-02-10 23:30:00' 
        THEN '时间范围正常'
        ELSE '时间范围不完整'
    END
FROM eval_measure_power_winter_1126_0210;

-- ============================================
-- 3. 数据重复性检查
-- ============================================
SELECT '===== 数据重复性检查 =====' AS subsection;

SELECT 
    table_name,
    total_records,
    unique_records,
    duplicate_count,
    CASE 
        WHEN duplicate_count = 0 THEN '无重复数据'
        WHEN duplicate_count <= total_records * 0.01 THEN '重复数据较少'
        ELSE '重复数据较多'
    END as duplicate_status
FROM (
    SELECT 
        'eval_measure_power_spring_0211_0531' as table_name,
        COUNT(*) as total_records,
        COUNT(DISTINCT curtime) as unique_records,
        COUNT(*) - COUNT(DISTINCT curtime) as duplicate_count
    FROM eval_measure_power_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_summer_0601_0901',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_autumn_0902_1125',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'eval_measure_power_winter_1126_0210',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_power_winter_1126_0210
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_spring_0211_0531',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_spring_0211_0531
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_summer_0601_0901',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_summer_0601_0901
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_autumn_0902_1125',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_autumn_0902_1125
    
    UNION ALL
    
    SELECT 
        'eval_measure_weather_winter_1126_0210',
        COUNT(*),
        COUNT(DISTINCT curtime),
        COUNT(*) - COUNT(DISTINCT curtime)
    FROM eval_measure_weather_winter_1126_0210
) as duplicate_stats;

-- ============================================
-- 4. 数据值合理性检查
-- ============================================
SELECT '===== 数据值合理性检查 =====' AS subsection;

-- 检查功率数据是否有异常值
SELECT 
    '春季功率数据异常值' as check_type,
    COUNT(*) as total_records,
    SUM(CASE WHEN total_p < 0 OR total_p > 10000 THEN 1 ELSE 0 END) as abnormal_power,
    SUM(CASE WHEN total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END) as abnormal_energy,
    CASE 
        WHEN SUM(CASE WHEN total_p < 0 OR total_p > 10000 OR total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END) = 0 
        THEN '数据值正常'
        ELSE '存在异常值'
    END as value_status
FROM eval_measure_power_spring_0211_0531

UNION ALL

SELECT 
    '夏季功率数据异常值',
    COUNT(*),
    SUM(CASE WHEN total_p < 0 OR total_p > 10000 THEN 1 ELSE 0 END),
    SUM(CASE WHEN total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END),
    CASE 
        WHEN SUM(CASE WHEN total_p < 0 OR total_p > 10000 OR total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END) = 0 
        THEN '数据值正常'
        ELSE '存在异常值'
    END
FROM eval_measure_power_summer_0601_0901

UNION ALL

SELECT 
    '秋季功率数据异常值',
    COUNT(*),
    SUM(CASE WHEN total_p < 0 OR total_p > 10000 THEN 1 ELSE 0 END),
    SUM(CASE WHEN total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END),
    CASE 
        WHEN SUM(CASE WHEN total_p < 0 OR total_p > 10000 OR total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END) = 0 
        THEN '数据值正常'
        ELSE '存在异常值'
    END
FROM eval_measure_power_autumn_0902_1125

UNION ALL

SELECT 
    '冬季功率数据异常值',
    COUNT(*),
    SUM(CASE WHEN total_p < 0 OR total_p > 10000 THEN 1 ELSE 0 END),
    SUM(CASE WHEN total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END),
    CASE 
        WHEN SUM(CASE WHEN total_p < 0 OR total_p > 10000 OR total_e < 0 OR total_e > 100000 THEN 1 ELSE 0 END) = 0 
        THEN '数据值正常'
        ELSE '存在异常值'
    END
FROM eval_measure_power_winter_1126_0210;

-- ============================================
-- 5. 综合质量评估
-- ============================================
SELECT '===== 综合质量评估 =====' AS subsection;

SELECT 
    '数据质量综合评估' as assessment_type,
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
    ) as overall_completion,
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
        ) THEN '合格 - 可以结束补偿'
        WHEN (
            (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) >= 109 * 96 * 0.80 AND
            (SELECT COUNT(*) FROM eval_measure_power_summer_0601_0901) >= 93 * 96 * 0.80 AND
            (SELECT COUNT(*) FROM eval_measure_power_autumn_0902_1125) >= 85 * 96 * 0.80 AND
            (SELECT COUNT(*) FROM eval_measure_power_winter_1126_0210) >= 77 * 96 * 0.80 AND
            (SELECT COUNT(*) FROM eval_measure_weather_spring_0211_0531) >= 109 * 96 * 0.80 AND
            (SELECT COUNT(*) FROM eval_measure_weather_summer_0601_0901) >= 93 * 96 * 0.80 AND
            (SELECT COUNT(*) FROM eval_measure_weather_autumn_0902_1125) >= 85 * 96 * 0.80 AND
            (SELECT COUNT(*) FROM eval_measure_weather_winter_1126_0210) >= 77 * 96 * 0.80
        ) THEN '基本合格 - 建议继续补偿'
        ELSE '不合格 - 需要继续补偿'
    END as quality_verdict;

SELECT '数据质量检查完成！' AS message;