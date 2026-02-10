-- ============================================
-- 跨年数据填充 - 使用2014年、2013年、2012年数据补充2015年
-- 修改日期：2024年（基于原08_cross_year_fill.sql调整）
-- 说明：使用2014年->2013年->2012年的同日数据补全2015年数据
-- ============================================

SET NAMES utf8mb4;

SELECT '开始跨年数据填充：2014年→2013年→2012年→2015年...' AS message;

-- ============================================
-- 1. 优先使用2014年数据补充2015年缺口（同日数据）
-- ============================================
SELECT '第一步：使用2014年同日数据补充2015年...' AS progress;

-- 1.1 春季数据补充（2014年数据+1年）
INSERT IGNORE INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,  -- 2014年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2014-02-11 00:00:00' 
  AND curtime <= '2014-05-31 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) >= '2015-02-11 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) <= '2015-05-31 23:59:59';

-- 1.2 夏季数据补充
INSERT IGNORE INTO eval_measure_power_summer_0601_0901 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,  -- 2014年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2014-06-01 00:00:00' 
  AND curtime <= '2014-09-01 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) >= '2015-06-01 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) <= '2015-09-01 23:59:59';

-- 1.3 秋季数据补充
INSERT IGNORE INTO eval_measure_power_autumn_0902_1125 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,  -- 2014年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2014-09-02 00:00:00' 
  AND curtime <= '2014-11-25 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) >= '2015-09-02 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) <= '2015-11-25 23:59:59';

-- 1.4 冬季数据补充（2014年11月-12月部分）
INSERT IGNORE INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,  -- 2014年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2014-11-26 00:00:00' 
  AND curtime <= '2014-12-31 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) >= '2015-11-26 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) <= '2015-12-31 23:59:59';

-- 冬季数据补充（2014年1月-2月部分 → 2015年1月-2月）
INSERT IGNORE INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,  -- 2014年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2014-01-01 00:00:00' 
  AND curtime <= '2014-02-10 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) >= '2015-01-01 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 1 YEAR) <= '2015-02-10 23:59:59';

-- ============================================
-- 2. 第二步：用2013年数据补充2015年剩余缺口
-- ============================================
SELECT '第二步：使用2013年同日数据补充2015年剩余缺口...' AS progress;

-- 2.1 春季数据补充（2013年数据+2年）
INSERT IGNORE INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 2 YEAR) as curtime,  -- 2013年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2013-02-11 00:00:00' 
  AND curtime <= '2013-05-31 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) >= '2015-02-11 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) <= '2015-05-31 23:59:59';

-- 2.2 夏季数据补充
INSERT IGNORE INTO eval_measure_power_summer_0601_0901 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 2 YEAR) as curtime,  -- 2013年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2013-06-01 00:00:00' 
  AND curtime <= '2013-09-01 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) >= '2015-06-01 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) <= '2015-09-01 23:59:59';

-- 2.3 秋季数据补充
INSERT IGNORE INTO eval_measure_power_autumn_0902_1125 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 2 YEAR) as curtime,  -- 2013年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2013-09-02 00:00:00' 
  AND curtime <= '2013-11-25 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) >= '2015-09-02 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) <= '2015-11-25 23:59:59';

-- 2.4 冬季数据补充
INSERT IGNORE INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 2 YEAR) as curtime,  -- 2013年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2013-11-26 00:00:00' 
  AND curtime <= '2014-02-10 23:59:59'  -- 注意：这里取到2014-02-10是因为跨年
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) >= '2015-11-26 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 2 YEAR) <= '2016-02-10 23:59:59';

-- ============================================
-- 3. 第三步：最后用2012年数据补充2015年剩余缺口
-- ============================================
SELECT '第三步：使用2012年同日数据补充2015年最后缺口...' AS progress;

-- 3.1 春季数据补充（2012年数据+3年）
INSERT IGNORE INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 3 YEAR) as curtime,  -- 2012年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2012-02-11 00:00:00' 
  AND curtime <= '2012-05-31 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) >= '2015-02-11 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) <= '2015-05-31 23:59:59';

-- 3.2 夏季数据补充
INSERT IGNORE INTO eval_measure_power_summer_0601_0901 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 3 YEAR) as curtime,  -- 2012年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2012-06-01 00:00:00' 
  AND curtime <= '2012-09-01 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) >= '2015-06-01 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) <= '2015-09-01 23:59:59';

-- 3.3 秋季数据补充
INSERT IGNORE INTO eval_measure_power_autumn_0902_1125 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 3 YEAR) as curtime,  -- 2012年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2012-09-02 00:00:00' 
  AND curtime <= '2012-11-25 23:59:59'
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) >= '2015-09-02 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) <= '2015-11-25 23:59:59';

-- 3.4 冬季数据补充
INSERT IGNORE INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 3 YEAR) as curtime,  -- 2012年 → 2015年
    total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2012-11-26 00:00:00' 
  AND curtime <= '2013-02-10 23:59:59'  -- 注意跨年
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) >= '2015-11-26 00:00:00'
  AND DATE_ADD(curtime, INTERVAL 3 YEAR) <= '2016-02-10 23:59:59';

-- ============================================
-- 4. 气象数据同样按年份优先级补充（修复版 - 修正列名）
-- ============================================
SELECT '补充气象数据：2014年→2013年→2012年...' AS progress;

-- 4.1 使用2014年气象数据补充2015年（修复列名）
INSERT IGNORE INTO eval_measure_weather_spring_0211_0531 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2014-02-11 00:00:00' 
  AND curtime <= '2014-05-31 23:59:59';

INSERT IGNORE INTO eval_measure_weather_summer_0601_0901 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2014-06-01 00:00:00' 
  AND curtime <= '2014-09-01 23:59:59';

INSERT IGNORE INTO eval_measure_weather_autumn_0902_1125 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2014-09-02 00:00:00' 
  AND curtime <= '2014-11-25 23:59:59';

-- 注意：这里需要拆分为两个部分，因为跨越了年份
-- 2014-11-26 到 2014-12-31 的部分
INSERT IGNORE INTO eval_measure_weather_winter_1126_0210 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2014-11-26 00:00:00' 
  AND curtime <= '2014-12-31 23:59:59';

-- 2014-01-01 到 2014-02-10 的部分
INSERT IGNORE INTO eval_measure_weather_winter_1126_0210 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2014-01-01 00:00:00' 
  AND curtime <= '2014-02-10 23:59:59';

-- 4.2 使用2013年气象数据补充2015年（修复列名）
INSERT IGNORE INTO eval_measure_weather_spring_0211_0531 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 2 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2013-02-11 00:00:00' 
  AND curtime <= '2013-05-31 23:59:59';

INSERT IGNORE INTO eval_measure_weather_summer_0601_0901 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 2 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2013-06-01 00:00:00' 
  AND curtime <= '2013-09-01 23:59:59';

INSERT IGNORE INTO eval_measure_weather_autumn_0902_1125 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 2 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2013-09-02 00:00:00' 
  AND curtime <= '2013-11-25 23:59:59';

-- 4.3 使用2012年气象数据补充2015年（修复列名）
INSERT IGNORE INTO eval_measure_weather_spring_0211_0531 
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    DATE_ADD(curtime, INTERVAL 3 YEAR) as curtime,
    InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2012-02-11 00:00:00' 
  AND curtime <= '2012-05-31 23:59:59';
-- ============================================
-- 5. 填充结果统计
-- ============================================
SELECT '===== 跨年填充结果统计 =====' AS section;

SELECT 
    'eval_measure_power_spring_0211_0531' as table_name,
    COUNT(*) as current_count,
    109 * 96 as expected_count,
    ROUND(COUNT(*) / (109 * 96) * 100, 2) as completion_percentage,
    CASE 
        WHEN COUNT(*) >= 109 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 109 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 109 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END as fill_status
FROM eval_measure_power_spring_0211_0531

UNION ALL

SELECT 
    'eval_measure_power_summer_0601_0901',
    COUNT(*),
    93 * 96,
    ROUND(COUNT(*) / (93 * 96) * 100, 2),
    CASE 
        WHEN COUNT(*) >= 93 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 93 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 93 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END
FROM eval_measure_power_summer_0601_0901

UNION ALL

SELECT 
    'eval_measure_power_autumn_0902_1125',
    COUNT(*),
    85 * 96,
    ROUND(COUNT(*) / (85 * 96) * 100, 2),
    CASE 
        WHEN COUNT(*) >= 85 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 85 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 85 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END
FROM eval_measure_power_autumn_0902_1125

UNION ALL

SELECT 
    'eval_measure_power_winter_1126_0210',
    COUNT(*),
    77 * 96,
    ROUND(COUNT(*) / (77 * 96) * 100, 2),
    CASE 
        WHEN COUNT(*) >= 77 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 77 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 77 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END
FROM eval_measure_power_winter_1126_0210

UNION ALL

SELECT 
    'eval_measure_weather_spring_0211_0531',
    COUNT(*),
    109 * 96,
    ROUND(COUNT(*) / (109 * 96) * 100, 2),
    CASE 
        WHEN COUNT(*) >= 109 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 109 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 109 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END
FROM eval_measure_weather_spring_0211_0531

UNION ALL

SELECT 
    'eval_measure_weather_summer_0601_0901',
    COUNT(*),
    93 * 96,
    ROUND(COUNT(*) / (93 * 96) * 100, 2),
    CASE 
        WHEN COUNT(*) >= 93 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 93 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 93 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END
FROM eval_measure_weather_summer_0601_0901

UNION ALL

SELECT 
    'eval_measure_weather_autumn_0902_1125',
    COUNT(*),
    85 * 96,
    ROUND(COUNT(*) / (85 * 96) * 100, 2),
    CASE 
        WHEN COUNT(*) >= 85 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 85 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 85 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END
FROM eval_measure_weather_autumn_0902_1125

UNION ALL

SELECT 
    'eval_measure_weather_winter_1126_0210',
    COUNT(*),
    77 * 96,
    ROUND(COUNT(*) / (77 * 96) * 100, 2),
    CASE 
        WHEN COUNT(*) >= 77 * 96 * 0.95 THEN '优秀'
        WHEN COUNT(*) >= 77 * 96 * 0.90 THEN '良好'
        WHEN COUNT(*) >= 77 * 96 * 0.80 THEN '一般'
        ELSE '需要继续补充'
    END
FROM eval_measure_weather_winter_1126_0210;

SELECT '跨年数据填充完成！按2014年→2013年→2012年优先级补充2015年数据。' AS message;