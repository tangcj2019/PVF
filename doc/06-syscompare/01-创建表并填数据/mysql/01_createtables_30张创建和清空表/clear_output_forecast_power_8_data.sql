-- ========================================
-- 清空 output_forecast_power_8 目录数据（8张表）
-- ========================================
-- 功能：清空预测功率表中的所有数据，保留表结构
-- 包含：系统A预测功率表（4张）+ 系统B预测功率表（4张）
-- ========================================

SELECT '========================================' AS '';
SELECT '清空 output_forecast_power_8 目录数据（8张表）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 1. 清空系统A预测功率表（4张）
-- ============================================

TRUNCATE TABLE `eval_sysA_forecast_power_spring_0211_0531`;
SELECT '✓ 已清空 eval_sysA_forecast_power_spring_0211_0531（系统A春季预测功率）' AS '执行结果';

TRUNCATE TABLE `eval_sysA_forecast_power_summer_0601_0901`;
SELECT '✓ 已清空 eval_sysA_forecast_power_summer_0601_0901（系统A夏季预测功率）' AS '执行结果';

TRUNCATE TABLE `eval_sysA_forecast_power_autumn_0902_1125`;
SELECT '✓ 已清空 eval_sysA_forecast_power_autumn_0902_1125（系统A秋季预测功率）' AS '执行结果';

TRUNCATE TABLE `eval_sysA_forecast_power_winter_1126_0210`;
SELECT '✓ 已清空 eval_sysA_forecast_power_winter_1126_0210（系统A冬季预测功率）' AS '执行结果';

-- ============================================
-- 2. 清空系统B预测功率表（4张）
-- ============================================

TRUNCATE TABLE `eval_sysB_forecast_power_spring_0211_0531`;
SELECT '✓ 已清空 eval_sysB_forecast_power_spring_0211_0531（系统B春季预测功率）' AS '执行结果';

TRUNCATE TABLE `eval_sysB_forecast_power_summer_0601_0901`;
SELECT '✓ 已清空 eval_sysB_forecast_power_summer_0601_0901（系统B夏季预测功率）' AS '执行结果';

TRUNCATE TABLE `eval_sysB_forecast_power_autumn_0902_1125`;
SELECT '✓ 已清空 eval_sysB_forecast_power_autumn_0902_1125（系统B秋季预测功率）' AS '执行结果';

TRUNCATE TABLE `eval_sysB_forecast_power_winter_1126_0210`;
SELECT '✓ 已清空 eval_sysB_forecast_power_winter_1126_0210（系统B冬季预测功率）' AS '执行结果';

SELECT '========================================' AS '';
SELECT '✓✓✓ output_forecast_power_8 目录数据全部清空完成！（共8张表）' AS '执行状态';
SELECT '========================================' AS '';
