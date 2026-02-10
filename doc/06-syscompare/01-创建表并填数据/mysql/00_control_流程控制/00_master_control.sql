-- ============================================
-- 迭代式数据补全系统 - 主控制脚本
-- 创建日期：2026-01-22
-- 说明：自动执行完整的数据补全循环流程
-- ============================================

SET NAMES utf8mb4;
SET @iteration_count = 0;
SET @max_iterations = 10;
SET @completion_status = 'INCOMPLETE';

-- ============================================
-- 显示开始信息
-- ============================================
SELECT '========================================' AS message;
SELECT '开始迭代式数据补全流程' AS message;
SELECT '========================================' AS message;

-- ============================================
-- 第一步：建表（如果需要）
-- ============================================
SELECT '第1步：检查和创建表结构...' AS step;
-- 这里可以调用建表脚本，或者假设表已存在

-- ============================================
-- 第二步：初始数据填充
-- ============================================
SELECT '第2步：执行初始数据填充...' AS step;
SOURCE 02_initial_data_fill.sql;

-- ============================================
-- 开始迭代循环
-- ============================================
iteration_loop: LOOP
    SET @iteration_count = @iteration_count + 1;
    
    SELECT CONCAT('========== 第 ', @iteration_count, ' 次迭代 ==========') AS iteration_info;
    
    -- 如果超过最大迭代次数，退出循环
    IF @iteration_count > @max_iterations THEN
        SELECT '已达到最大迭代次数，退出循环' AS warning;
        LEAVE iteration_loop;
    END IF;
    
    -- 第3步：数据分析
    SELECT '第3步：执行数据完整性分析...' AS step;
    SOURCE 03_data_analysis.sql;
    
    -- 第4步：质量检查
    SELECT '第4步：执行数据质量检查...' AS step;
    SOURCE 04_quality_check.sql;
    
    -- 检查是否合格（这里需要根据实际情况调整判断逻辑）
    SELECT 
        CASE 
            WHEN (
                -- 检查所有表是否有足够数据
                (SELECT COUNT(*) FROM eval_measure_power_spring_0211_0531) >= 7000 AND
                (SELECT COUNT(*) FROM eval_measure_power_summer_0601_0901) >= 8500 AND
                (SELECT COUNT(*) FROM eval_measure_power_autumn_0902_1125) >= 7500 AND
                (SELECT COUNT(*) FROM eval_measure_power_winter_1126_0210) >= 7500 AND
                (SELECT COUNT(*) FROM eval_measure_weather_spring_0211_0531) >= 7000 AND
                (SELECT COUNT(*) FROM eval_measure_weather_summer_0601_0901) >= 8500 AND
                (SELECT COUNT(*) FROM eval_measure_weather_autumn_0902_1125) >= 7500 AND
                (SELECT COUNT(*) FROM eval_measure_weather_winter_1126_0210) >= 7500
            ) THEN 'COMPLETE'
            ELSE 'INCOMPLETE'
        END INTO @completion_status;
    
    SELECT CONCAT('当前状态: ', @completion_status) AS status_check;
    
    -- 如果已完成，退出循环
    IF @completion_status = 'COMPLETE' THEN
        SELECT '数据补全已完成，所有表数据充足！' AS success_message;
        LEAVE iteration_loop;
    END IF;
    
    -- 第5步：识别数据缺口
    SELECT '第5步：识别数据缺口...' AS step;
    SOURCE 05_gap_identification.sql;
    
    -- 第6步：迭代补偿
    SELECT '第6步：执行迭代数据补偿...' AS step;
    SOURCE 06_iterative_compensation.sql;
    
    -- 第7步：去重处理
    SELECT '第7步：执行数据去重...' AS step;
    SOURCE 07_deduplication.sql;
    
    -- 第8步：跨年填充
    SELECT '第8步：执行跨年数据填充...' AS step;
    SOURCE 08_cross_year_fill.sql;
    
END LOOP iteration_loop;

-- ============================================
-- 最终验证和报告
-- ============================================
SELECT '第9步：执行最终验证...' AS step;
SOURCE 09_final_validation.sql;

SELECT '第10步：生成完成报告...' AS step;
SOURCE 10_completion_report.sql;

-- ============================================
-- 显示完成信息
-- ============================================
SELECT '========================================' AS message;
SELECT CONCAT('迭代式数据补全流程完成！总共执行了 ', @iteration_count, ' 次迭代') AS completion_message;
SELECT CONCAT('最终状态: ', @completion_status) AS final_status;
SELECT '========================================' AS message;