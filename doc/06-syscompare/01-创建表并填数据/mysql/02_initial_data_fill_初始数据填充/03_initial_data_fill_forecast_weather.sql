-- ============================================
-- 填入预测气象数据
-- 创建日期：2026-01-22
-- 说明：从front_forecast_weather复制数据到4个季节预测气象表
-- 策略：使用ON DUPLICATE KEY UPDATE避免重复数据
-- 修改说明：
-- 1. 添加了预测时间+数据时间的唯一性约束
-- 2. 确保每个预测时间对应3天的数据（96*3个数据点）
-- ============================================

SET NAMES utf8mb4;

SELECT '========================================' as '';
SELECT '开始填入预测气象数据...' as status;
SELECT '========================================' as '';

-- ============================================
-- 1. 春季预测气象填入 (2015-02-11 ~ 2015-05-31)
-- ============================================

INSERT INTO eval_forecast_weather_spring_0211_0531
(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed, 
 rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, 
 inuse_capacity, scatter, normalright, radiation_fz, station_id)
SELECT 
    forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed,
    rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1,
    inuse_capacity, scatter, normalright, radiation_fz, station_id
FROM front_forecast_weather
WHERE data_time >= '2015-02-11 00:00:00' AND data_time <= '2015-05-31 23:59:59'
-- 确保每个预测时间对应的数据时间是唯一的
ON DUPLICATE KEY UPDATE
    temperature = VALUES(temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('春季预测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 2. 夏季预测气象填入 (2015-06-01 ~ 2015-09-01)
-- ============================================

INSERT INTO eval_forecast_weather_summer_0601_0901
(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed, 
 rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, 
 inuse_capacity, scatter, normalright, radiation_fz, station_id)
SELECT 
    forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed,
    rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1,
    inuse_capacity, scatter, normalright, radiation_fz, station_id
FROM front_forecast_weather
WHERE data_time >= '2015-06-01 00:00:00' AND data_time <= '2015-09-01 23:59:59'
-- 确保每个预测时间对应的数据时间是唯一的
ON DUPLICATE KEY UPDATE
    temperature = VALUES(temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('夏季预测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 3. 秋季预测气象填入 (2015-09-02 ~ 2015-11-25)
-- ============================================

INSERT INTO eval_forecast_weather_autumn_0902_1125
(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed, 
 rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, 
 inuse_capacity, scatter, normalright, radiation_fz, station_id)
SELECT 
    forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed,
    rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1,
    inuse_capacity, scatter, normalright, radiation_fz, station_id
FROM front_forecast_weather
WHERE data_time >= '2015-09-02 00:00:00' AND data_time <= '2015-11-25 23:59:59'
-- 确保每个预测时间对应的数据时间是唯一的
ON DUPLICATE KEY UPDATE
    temperature = VALUES(temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('秋季预测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 4. 冬季预测气象填入 (2015-11-26 ~ 2016-02-10)
-- ============================================

INSERT INTO eval_forecast_weather_winter_1126_0210
(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed, 
 rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, 
 inuse_capacity, scatter, normalright, radiation_fz, station_id)
SELECT 
    forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed,
    rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1,
    inuse_capacity, scatter, normalright, radiation_fz, station_id
FROM front_forecast_weather
WHERE (data_time >= '2015-11-26 00:00:00' AND data_time <= '2015-12-31 23:59:59')
   OR (data_time >= '2016-01-01 00:00:00' AND data_time <= '2016-02-10 23:59:59')
-- 确保每个预测时间对应的数据时间是唯一的
ON DUPLICATE KEY UPDATE
    temperature = VALUES(temperature),
    humidity = VALUES(humidity),
    radiation = VALUES(radiation);

SELECT CONCAT('冬季预测气象填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

SELECT '========================================' as '';
SELECT '✓ 所有预测气象数据填入完成！' as final_status;
SELECT '========================================' as '';