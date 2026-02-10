package com.myproject.mapper;

import com.myproject.entity.FrontMeasurePower;
import com.myproject.entity.FrontForecastUltrashortpower;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;
import org.apache.ibatis.annotations.Insert;

import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface PowerDataMapper {

    /**
     * 查询实测功率数据（超短期）
     */
    @Select("SELECT * FROM front_measure_power WHERE curtime >= #{startTime} AND station_id = #{stationId} ORDER BY curtime ASC LIMIT 16")
    List<FrontMeasurePower> selectMeasurePowerUltraShort(@Param("startTime") LocalDateTime startTime, @Param("stationId") String stationId);

    /**
     * 查询预测功率数据（超短期）
     * 注意：字段名是 powervalue，不是 forecast_power
     */
    @Select("SELECT * FROM front_forecast_ultrashortpower WHERE forecast_time = #{forecastTime} AND station_id = #{stationId} ORDER BY data_time ASC LIMIT 16")
    List<FrontForecastUltrashortpower> selectForecastPowerUltraShort(@Param("forecastTime") LocalDateTime forecastTime, @Param("stationId") String stationId);

    /**
     * 查询实测功率数据（短期）
     */
    @Select("SELECT * FROM front_measure_power WHERE curtime >= #{startTime} AND station_id = #{stationId} ORDER BY curtime ASC LIMIT #{limit}")
    List<FrontMeasurePower> selectMeasurePowerShort(@Param("startTime") LocalDateTime startTime, @Param("stationId") String stationId, @Param("limit") int limit);

    /**
     * 查询预测功率数据（短期）
     * 注意：字段名是 powervalue，不是 forecast_power
     */
    @Select("SELECT * FROM front_forecast_power WHERE forecast_time = #{forecastTime} AND station_id = #{stationId} ORDER BY data_time ASC LIMIT #{limit}")
    List<FrontForecastUltrashortpower> selectForecastPowerShort(@Param("forecastTime") LocalDateTime forecastTime, @Param("stationId") String stationId, @Param("limit") int limit);

    /**
     * 更新实测功率
     */
    @Update("UPDATE front_measure_power SET total_p = #{totalP} WHERE curtime = #{curtime} AND station_id = #{stationId}")
    int updateMeasurePower(@Param("curtime") LocalDateTime curtime, @Param("stationId") String stationId, @Param("totalP") String totalP);

    /**
     * 更新预测功率（超短期）
     */
    @Update("UPDATE front_forecast_ultrashortpower SET powervalue = #{powervalue} WHERE data_time = #{dataTime} AND forecast_time = #{forecastTime} AND station_id = #{stationId}")
    int updateForecastPower(@Param("dataTime") LocalDateTime dataTime, @Param("forecastTime") LocalDateTime forecastTime, @Param("stationId") String stationId, @Param("powervalue") String powervalue);

    /**
     * 更新实测功率（带记录）- 如果不存在则插入
     */
    @Insert("INSERT INTO front_measure_power " +
            "(curtime, station_id, total_p, data_qualified, data_modification_record) " +
            "VALUES (#{curtime}, #{stationId}, #{totalP}, #{dataQualified}, #{dataModificationRecord}) " +
            "ON DUPLICATE KEY UPDATE " +
            "total_p = VALUES(total_p), " +
            "data_qualified = VALUES(data_qualified), " +
            "data_modification_record = VALUES(data_modification_record)")
    int updateMeasurePowerWithRecord(@Param("curtime") LocalDateTime curtime, @Param("stationId") String stationId, @Param("totalP") String totalP, @Param("dataQualified") String dataQualified, @Param("dataModificationRecord") String dataModificationRecord);

    /**
     * 更新预测功率（带记录）- 如果不存在则插入（超短期）
     */
    @Insert("INSERT INTO front_forecast_ultrashortpower " +
            "(forecast_time, data_time, station_id, powervalue, data_qualified, data_modification_record, valuename) " +
            "VALUES (#{forecastTime}, #{dataTime}, #{stationId}, #{powervalue}, #{dataQualified}, #{dataModificationRecord}, 'power') " +
            "ON DUPLICATE KEY UPDATE " +
            "powervalue = VALUES(powervalue), " +
            "data_qualified = VALUES(data_qualified), " +
            "data_modification_record = VALUES(data_modification_record)")
    int updateForecastPowerWithRecord(@Param("dataTime") LocalDateTime dataTime, @Param("forecastTime") LocalDateTime forecastTime, @Param("stationId") String stationId, @Param("powervalue") String powervalue, @Param("dataQualified") String dataQualified, @Param("dataModificationRecord") String dataModificationRecord);

    /**
     * 更新预测功率（带记录）- 如果不存在则插入（短期）
     */
    @Insert("INSERT INTO front_forecast_power " +
            "(forecast_time, data_time, station_id, powervalue, data_qualified, data_modification_record, valuename) " +
            "VALUES (#{forecastTime}, #{dataTime}, #{stationId}, #{powervalue}, #{dataQualified}, #{dataModificationRecord}, 'power') " +
            "ON DUPLICATE KEY UPDATE " +
            "powervalue = VALUES(powervalue), " +
            "data_qualified = VALUES(data_qualified), " +
            "data_modification_record = VALUES(data_modification_record)")
    int updateForecastPowerShortWithRecord(@Param("dataTime") LocalDateTime dataTime, @Param("forecastTime") LocalDateTime forecastTime, @Param("stationId") String stationId, @Param("powervalue") String powervalue, @Param("dataQualified") String dataQualified, @Param("dataModificationRecord") String dataModificationRecord);
}
