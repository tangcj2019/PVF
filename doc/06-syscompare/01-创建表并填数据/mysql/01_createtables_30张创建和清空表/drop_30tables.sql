-- ========================================
-- 删除光伏预测对比实验 - 全部30张表
-- ========================================
-- 功能：删除所有30张表，包括：
--   - input_12目录：12张输入数据表
--   - output_forecast_power_8目录：8张预测功率表
--   - output_evaluate_10目录：10张评估结果表
-- ========================================

SET FOREIGN_KEY_CHECKS = 0;

SELECT '========================================' AS '';
SELECT '开始删除全部30张表' AS '执行状态';
SELECT '========================================' AS '';

-- ############################################
-- 第一部分：删除 input_12 输入数据表（12张）
-- ############################################

SELECT '========================================' AS '';
SELECT '第一部分：删除 input_12 输入数据表（12张）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 1.1 删除实测功率表（4张）
-- ============================================

DROP TABLE IF EXISTS `eval_measure_power_spring_0211_0531`;
SELECT '✓ 已删除 eval_measure_power_spring_0211_0531（春季实测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_measure_power_summer_0601_0901`;
SELECT '✓ 已删除 eval_measure_power_summer_0601_0901（夏季实测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_measure_power_autumn_0902_1125`;
SELECT '✓ 已删除 eval_measure_power_autumn_0902_1125（秋季实测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_measure_power_winter_1126_0210`;
SELECT '✓ 已删除 eval_measure_power_winter_1126_0210（冬季实测功率）' AS '执行结果';

-- ============================================
-- 1.2 删除实测气象表（4张）
-- ============================================

DROP TABLE IF EXISTS `eval_measure_weather_spring_0211_0531`;
SELECT '✓ 已删除 eval_measure_weather_spring_0211_0531（春季实测气象）' AS '执行结果';

DROP TABLE IF EXISTS `eval_measure_weather_summer_0601_0901`;
SELECT '✓ 已删除 eval_measure_weather_summer_0601_0901（夏季实测气象）' AS '执行结果';

DROP TABLE IF EXISTS `eval_measure_weather_autumn_0902_1125`;
SELECT '✓ 已删除 eval_measure_weather_autumn_0902_1125（秋季实测气象）' AS '执行结果';

DROP TABLE IF EXISTS `eval_measure_weather_winter_1126_0210`;
SELECT '✓ 已删除 eval_measure_weather_winter_1126_0210（冬季实测气象）' AS '执行结果';

-- ============================================
-- 1.3 删除预测气象表（4张）
-- ============================================

DROP TABLE IF EXISTS `eval_forecast_weather_spring_0211_0531`;
SELECT '✓ 已删除 eval_forecast_weather_spring_0211_0531（春季预测气象）' AS '执行结果';

DROP TABLE IF EXISTS `eval_forecast_weather_summer_0601_0901`;
SELECT '✓ 已删除 eval_forecast_weather_summer_0601_0901（夏季预测气象）' AS '执行结果';

DROP TABLE IF EXISTS `eval_forecast_weather_autumn_0902_1125`;
SELECT '✓ 已删除 eval_forecast_weather_autumn_0902_1125（秋季预测气象）' AS '执行结果';

DROP TABLE IF EXISTS `eval_forecast_weather_winter_1126_0210`;
SELECT '✓ 已删除 eval_forecast_weather_winter_1126_0210（冬季预测气象）' AS '执行结果';

SELECT '✓ input_12 目录表删除完成（共12张）' AS '执行状态';

-- ############################################
-- 第二部分：删除 output_forecast_power_8 预测功率表（8张）
-- ############################################

SELECT '========================================' AS '';
SELECT '第二部分：删除 output_forecast_power_8 预测功率表（8张）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 2.1 删除系统A预测功率表（4张）
-- ============================================

DROP TABLE IF EXISTS `eval_sysA_forecast_power_spring_0211_0531`;
SELECT '✓ 已删除 eval_sysA_forecast_power_spring_0211_0531（系统A春季预测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysA_forecast_power_summer_0601_0901`;
SELECT '✓ 已删除 eval_sysA_forecast_power_summer_0601_0901（系统A夏季预测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysA_forecast_power_autumn_0902_1125`;
SELECT '✓ 已删除 eval_sysA_forecast_power_autumn_0902_1125（系统A秋季预测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysA_forecast_power_winter_1126_0210`;
SELECT '✓ 已删除 eval_sysA_forecast_power_winter_1126_0210（系统A冬季预测功率）' AS '执行结果';

-- ============================================
-- 2.2 删除系统B预测功率表（4张）
-- ============================================

DROP TABLE IF EXISTS `eval_sysB_forecast_power_spring_0211_0531`;
SELECT '✓ 已删除 eval_sysB_forecast_power_spring_0211_0531（系统B春季预测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysB_forecast_power_summer_0601_0901`;
SELECT '✓ 已删除 eval_sysB_forecast_power_summer_0601_0901（系统B夏季预测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysB_forecast_power_autumn_0902_1125`;
SELECT '✓ 已删除 eval_sysB_forecast_power_autumn_0902_1125（系统B秋季预测功率）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysB_forecast_power_winter_1126_0210`;
SELECT '✓ 已删除 eval_sysB_forecast_power_winter_1126_0210（系统B冬季预测功率）' AS '执行结果';

SELECT '✓ output_forecast_power_8 目录表删除完成（共8张）' AS '执行状态';

-- ############################################
-- 第三部分：删除 output_evaluate_10 评估结果表（10张）
-- ############################################

SELECT '========================================' AS '';
SELECT '第三部分：删除 output_evaluate_10 评估结果表（10张）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 3.1 删除系统A评估表（5张）
-- ============================================

DROP TABLE IF EXISTS `eval_sysA_evaluate_power_spring_0211_0531`;
SELECT '✓ 已删除 eval_sysA_evaluate_power_spring_0211_0531（系统A春季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysA_evaluate_power_summer_0601_0901`;
SELECT '✓ 已删除 eval_sysA_evaluate_power_summer_0601_0901（系统A夏季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysA_evaluate_power_autumn_0902_1125`;
SELECT '✓ 已删除 eval_sysA_evaluate_power_autumn_0902_1125（系统A秋季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysA_evaluate_power_winter_1126_0210`;
SELECT '✓ 已删除 eval_sysA_evaluate_power_winter_1126_0210（系统A冬季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysA_evaluate_power_yearly`;
SELECT '✓ 已删除 eval_sysA_evaluate_power_yearly（系统A全年评估）' AS '执行结果';

-- ============================================
-- 3.2 删除系统B评估表（5张）
-- ============================================

DROP TABLE IF EXISTS `eval_sysB_evaluate_power_spring_0211_0531`;
SELECT '✓ 已删除 eval_sysB_evaluate_power_spring_0211_0531（系统B春季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysB_evaluate_power_summer_0601_0901`;
SELECT '✓ 已删除 eval_sysB_evaluate_power_summer_0601_0901（系统B夏季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysB_evaluate_power_autumn_0902_1125`;
SELECT '✓ 已删除 eval_sysB_evaluate_power_autumn_0902_1125（系统B秋季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysB_evaluate_power_winter_1126_0210`;
SELECT '✓ 已删除 eval_sysB_evaluate_power_winter_1126_0210（系统B冬季评估）' AS '执行结果';

DROP TABLE IF EXISTS `eval_sysB_evaluate_power_yearly`;
SELECT '✓ 已删除 eval_sysB_evaluate_power_yearly（系统B全年评估）' AS '执行结果';

SELECT '✓ output_evaluate_10 目录表删除完成（共10张）' AS '执行状态';

SET FOREIGN_KEY_CHECKS = 1;

-- ############################################
-- 删除完成验证
-- ############################################

SELECT '========================================' AS '';
SELECT '✓✓✓ 全部30张表删除完成！' AS '执行状态';
SELECT '========================================' AS '';

SELECT '表删除统计汇总：' AS '说明';
SELECT CONCAT('  input_12目录：12张（实测功率4张+实测气象4张+预测气象4张）') AS '明细'
UNION ALL SELECT '  output_forecast_power_8目录：8张（系统A预测功率4张+系统B预测功率4张）'
UNION ALL SELECT '  output_evaluate_10目录：10张（系统A评估5张+系统B评估5张）'
UNION ALL SELECT '  总计：30张表全部删除';

SELECT '========================================' AS '';
SELECT '⚠️  警告：所有表和数据已删除，无法恢复！' AS '提示';
SELECT '========================================' AS '';
