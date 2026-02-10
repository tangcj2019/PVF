-- ============================================
-- 填入实测功率数据
-- 创建日期：2026-01-22
-- 说明：从front_measure_power复制数据到4个季节实测功率表
-- 策略：使用ON DUPLICATE KEY UPDATE避免重复数据
-- ============================================

SET NAMES utf8mb4;

SELECT '========================================' as '';
SELECT '开始填入实测功率数据...' as status;
SELECT '========================================' as '';

-- ============================================
-- 1. 春季实测功率填入 (2015-02-11 ~ 2015-05-31)
-- ============================================

INSERT INTO eval_measure_power_spring_0211_0531 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-02-11 00:00:00' AND curtime <= '2015-05-31 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p),
    total_e = VALUES(total_e),
    total_kjrl = VALUES(total_kjrl);

SELECT CONCAT('春季实测功率填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 2. 夏季实测功率填入 (2015-06-01 ~ 2015-09-01)
-- ============================================

INSERT INTO eval_measure_power_summer_0601_0901 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-06-01 00:00:00' AND curtime <= '2015-09-01 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p),
    total_e = VALUES(total_e),
    total_kjrl = VALUES(total_kjrl);

SELECT CONCAT('夏季实测功率填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 3. 秋季实测功率填入 (2015-09-02 ~ 2015-11-25)
-- ============================================

INSERT INTO eval_measure_power_autumn_0902_1125 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE curtime >= '2015-09-02 00:00:00' AND curtime <= '2015-11-25 23:59:59'
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p),
    total_e = VALUES(total_e),
    total_kjrl = VALUES(total_kjrl);

SELECT CONCAT('秋季实测功率填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

-- ============================================
-- 4. 冬季实测功率填入 (2015-11-26 ~ 2016-02-10)
-- ============================================

INSERT INTO eval_measure_power_winter_1126_0210 
(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, 
 NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id)
SELECT 
    curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p,
    NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id
FROM front_measure_power
WHERE (curtime >= '2015-11-26 00:00:00' AND curtime <= '2015-12-31 23:59:59')
   OR (curtime >= '2016-01-01 00:00:00' AND curtime <= '2016-02-10 23:59:59')
ON DUPLICATE KEY UPDATE 
    total_p = VALUES(total_p),
    total_e = VALUES(total_e),
    total_kjrl = VALUES(total_kjrl);

SELECT CONCAT('冬季实测功率填入完成，影响行数：', ROW_COUNT()) as result;
SELECT '' as '';

SELECT '========================================' as '';
SELECT '✓ 所有实测功率数据填入完成！' as final_status;
SELECT '========================================' as '';
