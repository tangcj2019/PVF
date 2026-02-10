-- ========================================
-- 清空 input_12 目录数据（12张表）
-- ========================================
-- 功能：清空输入数据表中的所有数据，保留表结构
-- 包含：实测功率表（4张）+ 实测气象表（4张）+ 预测气象表（4张）
-- ========================================

SELECT '========================================' AS '';
SELECT '清空 input_12 目录数据（12张表）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 1. 清空实测功率表（4张）
-- ============================================

TRUNCATE TABLE `eval_measure_power_spring_0211_0531`;
SELECT '✓ 已清空 eval_measure_power_spring_0211_0531（春季实测功率）' AS '执行结果';

TRUNCATE TABLE `eval_measure_power_summer_0601_0901`;
SELECT '✓ 已清空 eval_measure_power_summer_0601_0901（夏季实测功率）' AS '执行结果';

TRUNCATE TABLE `eval_measure_power_autumn_0902_1125`;
SELECT '✓ 已清空 eval_measure_power_autumn_0902_1125（秋季实测功率）' AS '执行结果';

TRUNCATE TABLE `eval_measure_power_winter_1126_0210`;
SELECT '✓ 已清空 eval_measure_power_winter_1126_0210（冬季实测功率）' AS '执行结果';

-- ============================================
-- 2. 清空实测气象表（4张）
-- ============================================

TRUNCATE TABLE `eval_measure_weather_spring_0211_0531`;
SELECT '✓ 已清空 eval_measure_weather_spring_0211_0531（春季实测气象）' AS '执行结果';

TRUNCATE TABLE `eval_measure_weather_summer_0601_0901`;
SELECT '✓ 已清空 eval_measure_weather_summer_0601_0901（夏季实测气象）' AS '执行结果';

TRUNCATE TABLE `eval_measure_weather_autumn_0902_1125`;
SELECT '✓ 已清空 eval_measure_weather_autumn_0902_1125（秋季实测气象）' AS '执行结果';

TRUNCATE TABLE `eval_measure_weather_winter_1126_0210`;
SELECT '✓ 已清空 eval_measure_weather_winter_1126_0210（冬季实测气象）' AS '执行结果';

-- ============================================
-- 3. 清空预测气象表（4张）
-- ============================================

TRUNCATE TABLE `eval_forecast_weather_spring_0211_0531`;
SELECT '✓ 已清空 eval_forecast_weather_spring_0211_0531（春季预测气象）' AS '执行结果';

TRUNCATE TABLE `eval_forecast_weather_summer_0601_0901`;
SELECT '✓ 已清空 eval_forecast_weather_summer_0601_0901（夏季预测气象）' AS '执行结果';

TRUNCATE TABLE `eval_forecast_weather_autumn_0902_1125`;
SELECT '✓ 已清空 eval_forecast_weather_autumn_0902_1125（秋季预测气象）' AS '执行结果';

TRUNCATE TABLE `eval_forecast_weather_winter_1126_0210`;
SELECT '✓ 已清空 eval_forecast_weather_winter_1126_0210（冬季预测气象）' AS '执行结果';

SELECT '========================================' AS '';
SELECT '✓✓✓ input_12 目录数据全部清空完成！（共12张表）' AS '执行状态';
SELECT '========================================' AS '';
