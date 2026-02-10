-- ============================================
-- 填入实测气象数据
-- 创建日期：2026-01-22
-- 说明：从front_measure_weather复制数据到4个季节实测气象表
-- 策略：使用ON DUPLICATE KEY UPDATE避免重复数据
-- ============================================

SET NAMES utf8mb4;

SELECT '========================================' as '';
SELECT '开始填入实测气象数据...' as status;
SELECT '========================================' as '';

-- ============================================
-- 1. 春季实测气象填入 (2015-02-11 ~ 2015-05-31)
-- ============================================

INSERT INTO eval_measure_weather_spring_0211_0531
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-02-11 00:00:00' AND curtime <= '2015-05-31 23:59:59'
ON DUPLICATE KEY UPDATE 
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('春季实测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 2. 夏季实测气象填入 (2015-06-01 ~ 2015-09-01)
-- ============================================

INSERT INTO eval_measure_weather_summer_0601_0901
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-06-01 00:00:00' AND curtime <= '2015-09-01 23:59:59'
ON DUPLICATE KEY UPDATE 
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('夏季实测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 3. 秋季实测气象填入 (2015-09-02 ~ 2015-11-25)
-- ============================================

INSERT INTO eval_measure_weather_autumn_0902_1125
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE curtime >= '2015-09-02 00:00:00' AND curtime <= '2015-11-25 23:59:59'
ON DUPLICATE KEY UPDATE 
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('秋季实测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 4. 冬季实测气象填入 (2015-11-26 ~ 2016-02-10)
-- ============================================

INSERT INTO eval_measure_weather_winter_1126_0210
(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, 
 airpressure, RainFall, scatter, radiation_fz, station_id)
SELECT 
    curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity,
    airpressure, RainFall, scatter, radiation_fz, station_id
FROM front_measure_weather
WHERE (curtime >= '2015-11-26 00:00:00' AND curtime <= '2015-12-31 23:59:59')
   OR (curtime >= '2016-01-01 00:00:00' AND curtime <= '2016-02-10 23:59:59')
ON DUPLICATE KEY UPDATE 
    Temperature = VALUES(Temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('冬季实测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

SELECT '========================================' as '';
SELECT '✓ 所有实测气象数据填入完成！' as final_status;
SELECT '========================================' as '';
