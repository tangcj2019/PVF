package com.myproject.mapper;

import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

import java.util.List;
import java.util.Map;

@Mapper
public interface SimulationExecutionMapper {
    
    /**
     * 检查表是否存在
     */
    @Select("SELECT COUNT(*) FROM information_schema.TABLES " +
            "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = #{tableName}")
    int checkTableExists(@Param("tableName") String tableName);
    
    /**
     * 获取表的记录数
     */
    @Select("SELECT COUNT(*) FROM ${tableName}")
    int getTableRecordCount(@Param("tableName") String tableName);
    
    /**
     * 获取表的时间范围（实测表）
     */
    @Select("SELECT MIN(curtime) as min_time, MAX(curtime) as max_time FROM ${tableName}")
    Map<String, Object> getTableTimeRangeMeasure(@Param("tableName") String tableName);
    
    /**
     * 获取表的时间范围（预测表）
     */
    @Select("SELECT MIN(data_time) as min_time, MAX(data_time) as max_time FROM ${tableName}")
    Map<String, Object> getTableTimeRangeForecast(@Param("tableName") String tableName);
    
    /**
     * 清空表数据
     */
    @Update("TRUNCATE TABLE ${tableName}")
    void truncateTable(@Param("tableName") String tableName);
    
    /**
     * 获取所有表名
     */
    @Select("SELECT TABLE_NAME FROM information_schema.TABLES " +
            "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME LIKE 'eval_%'")
    List<String> getAllEvalTables();
    
    // ============================================
    // 步骤3: 数据填充方法
    // ============================================
    
    /**
     * 填充春季实测功率数据
     */
    @Update("INSERT IGNORE INTO eval_measure_power_spring_0211_0531 " +
            "(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id) " +
            "SELECT curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id " +
            "FROM front_measure_power " +
            "WHERE curtime >= CONCAT(#{year}, '-02-11 00:00:00') AND curtime <= CONCAT(#{year}, '-05-31 23:59:59')")
    int fillMeasurePowerSpring(@Param("year") Integer year);
    
    /**
     * 填充夏季实测功率数据
     */
    @Update("INSERT IGNORE INTO eval_measure_power_summer_0601_0901 " +
            "(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id) " +
            "SELECT curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id " +
            "FROM front_measure_power " +
            "WHERE curtime >= CONCAT(#{year}, '-06-01 00:00:00') AND curtime <= CONCAT(#{year}, '-09-01 23:59:59')")
    int fillMeasurePowerSummer(@Param("year") Integer year);
    
    /**
     * 填充秋季实测功率数据
     */
    @Update("INSERT IGNORE INTO eval_measure_power_autumn_0902_1125 " +
            "(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id) " +
            "SELECT curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id " +
            "FROM front_measure_power " +
            "WHERE curtime >= CONCAT(#{year}, '-09-02 00:00:00') AND curtime <= CONCAT(#{year}, '-11-25 23:59:59')")
    int fillMeasurePowerAutumn(@Param("year") Integer year);
    
    /**
     * 填充冬季实测功率数据（当年11-12月）
     */
    @Update("INSERT IGNORE INTO eval_measure_power_winter_1126_0210 " +
            "(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id) " +
            "SELECT curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id " +
            "FROM front_measure_power " +
            "WHERE curtime >= CONCAT(#{year}, '-11-26 00:00:00') AND curtime <= CONCAT(#{year} + 1, '-02-10 23:59:59')")
    int fillMeasurePowerWinter(@Param("year") Integer year);
    
    /**
     * 填充春季实测气象数据
     */
    @Update("INSERT IGNORE INTO eval_measure_weather_spring_0211_0531 " +
            "(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id) " +
            "SELECT curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id " +
            "FROM front_measure_weather " +
            "WHERE curtime >= CONCAT(#{year}, '-02-11 00:00:00') AND curtime <= CONCAT(#{year}, '-05-31 23:59:59')")
    int fillMeasureWeatherSpring(@Param("year") Integer year);
    
    /**
     * 填充夏季实测气象数据
     */
    @Update("INSERT IGNORE INTO eval_measure_weather_summer_0601_0901 " +
            "(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id) " +
            "SELECT curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id " +
            "FROM front_measure_weather " +
            "WHERE curtime >= CONCAT(#{year}, '-06-01 00:00:00') AND curtime <= CONCAT(#{year}, '-09-01 23:59:59')")
    int fillMeasureWeatherSummer(@Param("year") Integer year);
    
    /**
     * 填充秋季实测气象数据
     */
    @Update("INSERT IGNORE INTO eval_measure_weather_autumn_0902_1125 " +
            "(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id) " +
            "SELECT curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id " +
            "FROM front_measure_weather " +
            "WHERE curtime >= CONCAT(#{year}, '-09-02 00:00:00') AND curtime <= CONCAT(#{year}, '-11-25 23:59:59')")
    int fillMeasureWeatherAutumn(@Param("year") Integer year);
    
    /**
     * 填充冬季实测气象数据
     */
    @Update("INSERT IGNORE INTO eval_measure_weather_winter_1126_0210 " +
            "(curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id) " +
            "SELECT curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, " +
            "humidity, airpressure, RainFall, scatter, radiation_fz, station_id " +
            "FROM front_measure_weather " +
            "WHERE curtime >= CONCAT(#{year}, '-11-26 00:00:00') AND curtime <= CONCAT(#{year} + 1, '-02-10 23:59:59')")
    int fillMeasureWeatherWinter(@Param("year") Integer year);
    
    /**
     * 填充春季预测气象数据
     */
    @Update("INSERT IGNORE INTO eval_forecast_weather_spring_0211_0531 " +
            "(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id) " +
            "SELECT forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id " +
            "FROM front_forecast_weather " +
            "WHERE data_time >= CONCAT(#{year}, '-02-11 00:00:00') AND data_time <= CONCAT(#{year}, '-05-31 23:59:59')")
    int fillForecastWeatherSpring(@Param("year") Integer year);
    
    /**
     * 填充夏季预测气象数据
     */
    @Update("INSERT IGNORE INTO eval_forecast_weather_summer_0601_0901 " +
            "(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id) " +
            "SELECT forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id " +
            "FROM front_forecast_weather " +
            "WHERE data_time >= CONCAT(#{year}, '-06-01 00:00:00') AND data_time <= CONCAT(#{year}, '-09-01 23:59:59')")
    int fillForecastWeatherSummer(@Param("year") Integer year);
    
    /**
     * 填充秋季预测气象数据
     */
    @Update("INSERT IGNORE INTO eval_forecast_weather_autumn_0902_1125 " +
            "(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id) " +
            "SELECT forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id " +
            "FROM front_forecast_weather " +
            "WHERE data_time >= CONCAT(#{year}, '-09-02 00:00:00') AND data_time <= CONCAT(#{year}, '-11-25 23:59:59')")
    int fillForecastWeatherAutumn(@Param("year") Integer year);
    
    /**
     * 填充冬季预测气象数据
     */
    @Update("INSERT IGNORE INTO eval_forecast_weather_winter_1126_0210 " +
            "(forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id) " +
            "SELECT forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, " +
            "windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, " +
            "inuse_capacity, scatter, normalright, radiation_fz, station_id " +
            "FROM front_forecast_weather " +
            "WHERE data_time >= CONCAT(#{year}, '-11-26 00:00:00') AND data_time <= CONCAT(#{year} + 1, '-02-10 23:59:59')")
    int fillForecastWeatherWinter(@Param("year") Integer year);
    
    /**
     * 使用前一年数据补充春季实测功率
     */
    @Update("INSERT IGNORE INTO eval_measure_power_spring_0211_0531 " +
            "(curtime, total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id) " +
            "SELECT DATE_ADD(curtime, INTERVAL 1 YEAR) as curtime, " +
            "total_p, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, " +
            "NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, station_id " +
            "FROM front_measure_power " +
            "WHERE curtime >= CONCAT(#{year} - 1, '-02-11 00:00:00') AND curtime <= CONCAT(#{year} - 1, '-05-31 23:59:59')")
    int fillMeasurePowerSpringFromPrevYear(@Param("year") Integer year);
    
    /**
     * 去重 - 春季实测功率（删除重复的curtime，保留最小id）
     */
    @Update("DELETE t1 FROM eval_measure_power_spring_0211_0531 t1 " +
            "INNER JOIN eval_measure_power_spring_0211_0531 t2 " +
            "WHERE t1.curtime = t2.curtime AND t1.id > t2.id")
    int deduplicateSpringPower();
    
    /**
     * 去重 - 春季实测气象
     */
    @Update("DELETE t1 FROM eval_measure_weather_spring_0211_0531 t1 " +
            "INNER JOIN eval_measure_weather_spring_0211_0531 t2 " +
            "WHERE t1.curtime = t2.curtime AND t1.id > t2.id")
    int deduplicateSpringWeather();
    
    /**
     * 去重 - 春季预测气象
     */
    @Update("DELETE t1 FROM eval_forecast_weather_spring_0211_0531 t1 " +
            "INNER JOIN eval_forecast_weather_spring_0211_0531 t2 " +
            "WHERE t1.data_time = t2.data_time AND t1.forecast_time = t2.forecast_time AND t1.id > t2.id")
    int deduplicateSpringForecast();
}
