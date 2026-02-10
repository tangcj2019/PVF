-- ========================================
-- 数据质量检查 - Data Quality Check
-- ========================================
-- 功能：检查数据质量问题（NULL值、负值、超出范围值）
-- 输出：问题数据报告
-- ========================================

-- 创建存储过程进行数据质量检查
DROP PROCEDURE IF EXISTS sp_quality_check;

DELIMITER //

CREATE PROCEDURE sp_quality_check()
BEGIN
    -- 创建临时表存储质量检查结果
    CREATE TEMPORARY TABLE IF NOT EXISTS tmp_quality_report (
        table_name VARCHAR(50),
        check_type VARCHAR(20),
        issue_count INT,
        description VARCHAR(200)
    );
    
    -- 1. 春季表质量检查
    -- 检查NULL值
    INSERT INTO tmp_quality_report
    SELECT 
        'season_spring_2015' AS table_name,
        'NULL值' AS check_type,
        COUNT(*) AS issue_count,
        'temperature, humidity, wind_speed, wind_direction, pressure, irradiance中的NULL值' AS description
    FROM season_spring_2015
    WHERE temperature IS NULL 
       OR humidity IS NULL 
       OR wind_speed IS NULL 
       OR wind_direction IS NULL 
       OR pressure IS NULL 
       OR irradiance IS NULL;
    
    -- 检查负值
    INSERT INTO tmp_quality_report
    SELECT 
        'season_spring_2015' AS table_name,
        '负值' AS check_type,
        COUNT(*) AS issue_count,
        'temperature, humidity, wind_speed, pressure, irradiance中的负值' AS description
    FROM season_spring_2015
    WHERE temperature < 0 
       OR humidity < 0 
       OR wind_speed < 0 
       OR pressure < 0 
       OR irradiance < 0;
    
    -- 检查超出范围值
    INSERT INTO tmp_quality_report
    SELECT 
        'season_spring_2015' AS table_name,
        '超出范围' AS check_type,
        COUNT(*) AS issue_count,
        'temperature>60, humidity>100, wind_speed>100, pressure<900 or >1100' AS description
    FROM season_spring_2015
    WHERE temperature > 60 
       OR humidity > 100 
       OR wind_speed > 100 
       OR pressure < 900 
       OR pressure > 1100;
    
    -- 2. 夏季表质量检查
    INSERT INTO tmp_quality_report
    SELECT 
        'season_summer_2015',
        'NULL值',
        COUNT(*),
        '主要字段中的NULL值'
    FROM season_summer_2015
    WHERE temperature IS NULL 
       OR humidity IS NULL 
       OR wind_speed IS NULL 
       OR wind_direction IS NULL 
       OR pressure IS NULL 
       OR irradiance IS NULL;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_summer_2015',
        '负值',
        COUNT(*),
        '不应有负值的字段'
    FROM season_summer_2015
    WHERE temperature < 0 
       OR humidity < 0 
       OR wind_speed < 0 
       OR pressure < 0 
       OR irradiance < 0;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_summer_2015',
        '超出范围',
        COUNT(*),
        '超出合理范围的值'
    FROM season_summer_2015
    WHERE temperature > 60 
       OR humidity > 100 
       OR wind_speed > 100 
       OR pressure < 900 
       OR pressure > 1100;
    
    -- 3. 秋季表质量检查
    INSERT INTO tmp_quality_report
    SELECT 
        'season_autumn_2015',
        'NULL值',
        COUNT(*),
        '主要字段中的NULL值'
    FROM season_autumn_2015
    WHERE temperature IS NULL 
       OR humidity IS NULL 
       OR wind_speed IS NULL 
       OR wind_direction IS NULL 
       OR pressure IS NULL 
       OR irradiance IS NULL;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_autumn_2015',
        '负值',
        COUNT(*),
        '不应有负值的字段'
    FROM season_autumn_2015
    WHERE temperature < 0 
       OR humidity < 0 
       OR wind_speed < 0 
       OR pressure < 0 
       OR irradiance < 0;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_autumn_2015',
        '超出范围',
        COUNT(*),
        '超出合理范围的值'
    FROM season_autumn_2015
    WHERE temperature > 60 
       OR humidity > 100 
       OR wind_speed > 100 
       OR pressure < 900 
       OR pressure > 1100;
    
    -- 4. 冬季表质量检查
    INSERT INTO tmp_quality_report
    SELECT 
        'season_winter_2015_2016',
        'NULL值',
        COUNT(*),
        '主要字段中的NULL值'
    FROM season_winter_2015_2016
    WHERE temperature IS NULL 
       OR humidity IS NULL 
       OR wind_speed IS NULL 
       OR wind_direction IS NULL 
       OR pressure IS NULL 
       OR irradiance IS NULL;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_winter_2015_2016',
        '负值',
        COUNT(*),
        '不应有负值的字段'
    FROM season_winter_2015_2016
    WHERE temperature < -50 
       OR humidity < 0 
       OR wind_speed < 0 
       OR pressure < 0 
       OR irradiance < 0;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_winter_2015_2016',
        '超出范围',
        COUNT(*),
        '超出合理范围的值'
    FROM season_winter_2015_2016
    WHERE temperature > 60 
       OR humidity > 100 
       OR wind_speed > 100 
       OR pressure < 900 
       OR pressure > 1100;
    
    -- 5. 春季功率表质量检查
    INSERT INTO tmp_quality_report
    SELECT 
        'season_spring_2015_power',
        'NULL值',
        COUNT(*),
        '功率字段中的NULL值'
    FROM season_spring_2015_power
    WHERE active_power IS NULL 
       OR reactive_power IS NULL 
       OR apparent_power IS NULL 
       OR power_factor IS NULL;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_spring_2015_power',
        '负值',
        COUNT(*),
        'active_power, reactive_power, apparent_power中的负值'
    FROM season_spring_2015_power
    WHERE active_power < 0 
       OR reactive_power < 0 
       OR apparent_power < 0;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_spring_2015_power',
        '超出范围',
        COUNT(*),
        'power_factor<0 or >1'
    FROM season_spring_2015_power
    WHERE power_factor < 0 OR power_factor > 1;
    
    -- 6. 夏季功率表质量检查
    INSERT INTO tmp_quality_report
    SELECT 
        'season_summer_2015_power',
        'NULL值',
        COUNT(*),
        '功率字段中的NULL值'
    FROM season_summer_2015_power
    WHERE active_power IS NULL 
       OR reactive_power IS NULL 
       OR apparent_power IS NULL 
       OR power_factor IS NULL;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_summer_2015_power',
        '负值',
        COUNT(*),
        '功率字段中的负值'
    FROM season_summer_2015_power
    WHERE active_power < 0 
       OR reactive_power < 0 
       OR apparent_power < 0;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_summer_2015_power',
        '超出范围',
        COUNT(*),
        'power_factor超出范围'
    FROM season_summer_2015_power
    WHERE power_factor < 0 OR power_factor > 1;
    
    -- 7. 秋季功率表质量检查
    INSERT INTO tmp_quality_report
    SELECT 
        'season_autumn_2015_power',
        'NULL值',
        COUNT(*),
        '功率字段中的NULL值'
    FROM season_autumn_2015_power
    WHERE active_power IS NULL 
       OR reactive_power IS NULL 
       OR apparent_power IS NULL 
       OR power_factor IS NULL;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_autumn_2015_power',
        '负值',
        COUNT(*),
        '功率字段中的负值'
    FROM season_autumn_2015_power
    WHERE active_power < 0 
       OR reactive_power < 0 
       OR apparent_power < 0;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_autumn_2015_power',
        '超出范围',
        COUNT(*),
        'power_factor超出范围'
    FROM season_autumn_2015_power
    WHERE power_factor < 0 OR power_factor > 1;
    
    -- 8. 冬季功率表质量检查
    INSERT INTO tmp_quality_report
    SELECT 
        'season_winter_2015_2016_power',
        'NULL值',
        COUNT(*),
        '功率字段中的NULL值'
    FROM season_winter_2015_2016_power
    WHERE active_power IS NULL 
       OR reactive_power IS NULL 
       OR apparent_power IS NULL 
       OR power_factor IS NULL;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_winter_2015_2016_power',
        '负值',
        COUNT(*),
        '功率字段中的负值'
    FROM season_winter_2015_2016_power
    WHERE active_power < 0 
       OR reactive_power < 0 
       OR apparent_power < 0;
    
    INSERT INTO tmp_quality_report
    SELECT 
        'season_winter_2015_2016_power',
        '超出范围',
        COUNT(*),
        'power_factor超出范围'
    FROM season_winter_2015_2016_power
    WHERE power_factor < 0 OR power_factor > 1;
    
    -- 显示质量检查报告
    SELECT 
        table_name AS '表名',
        check_type AS '检查类型',
        issue_count AS '问题数量',
        description AS '问题描述'
    FROM tmp_quality_report
    WHERE issue_count > 0
    ORDER BY table_name, check_type;
    
    -- 显示总体统计
    SELECT 
        COUNT(*) AS '存在问题的表数量',
        SUM(issue_count) AS '总问题数量'
    FROM tmp_quality_report
    WHERE issue_count > 0;
    
    -- 清理临时表
    DROP TEMPORARY TABLE IF EXISTS tmp_quality_report;
    
END //

DELIMITER ;

-- ========================================
-- 执行数据质量检查
-- ========================================
CALL sp_quality_check();
