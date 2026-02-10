-- ========================================
-- 清空 output_evaluate_10 目录数据（10张表）
-- ========================================
-- 功能：清空评估结果表中的所有数据，保留表结构
-- 包含：系统A评估表（5张）+ 系统B评估表（5张）
-- ========================================

SELECT '========================================' AS '';
SELECT '清空 output_evaluate_10 目录数据（10张表）' AS '执行状态';
SELECT '========================================' AS '';

-- ============================================
-- 1. 清空系统A评估表（5张）
-- ============================================

TRUNCATE TABLE `eval_sysA_evaluate_power_spring_0211_0531`;
SELECT '✓ 已清空 eval_sysA_evaluate_power_spring_0211_0531（系统A春季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysA_evaluate_power_summer_0601_0901`;
SELECT '✓ 已清空 eval_sysA_evaluate_power_summer_0601_0901（系统A夏季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysA_evaluate_power_autumn_0902_1125`;
SELECT '✓ 已清空 eval_sysA_evaluate_power_autumn_0902_1125（系统A秋季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysA_evaluate_power_winter_1126_0210`;
SELECT '✓ 已清空 eval_sysA_evaluate_power_winter_1126_0210（系统A冬季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysA_evaluate_power_yearly`;
SELECT '✓ 已清空 eval_sysA_evaluate_power_yearly（系统A全年评估）' AS '执行结果';

-- ============================================
-- 2. 清空系统B评估表（5张）
-- ============================================

TRUNCATE TABLE `eval_sysB_evaluate_power_spring_0211_0531`;
SELECT '✓ 已清空 eval_sysB_evaluate_power_spring_0211_0531（系统B春季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysB_evaluate_power_summer_0601_0901`;
SELECT '✓ 已清空 eval_sysB_evaluate_power_summer_0601_0901（系统B夏季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysB_evaluate_power_autumn_0902_1125`;
SELECT '✓ 已清空 eval_sysB_evaluate_power_autumn_0902_1125（系统B秋季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysB_evaluate_power_winter_1126_0210`;
SELECT '✓ 已清空 eval_sysB_evaluate_power_winter_1126_0210（系统B冬季评估）' AS '执行结果';

TRUNCATE TABLE `eval_sysB_evaluate_power_yearly`;
SELECT '✓ 已清空 eval_sysB_evaluate_power_yearly（系统B全年评估）' AS '执行结果';

SELECT '========================================' AS '';
SELECT '✓✓✓ output_evaluate_10 目录数据全部清空完成！（共10张表）' AS '执行状态';
SELECT '========================================' AS '';
