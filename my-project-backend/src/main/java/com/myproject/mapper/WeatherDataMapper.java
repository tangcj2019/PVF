package com.myproject.mapper;

import com.myproject.entity.FrontMeasureWeather;
import com.myproject.entity.FrontForecastWeather;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;
import org.apache.ibatis.annotations.Insert;

import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface WeatherDataMapper {

    /**
     * 查询实测天气数据
     * 注意：字段名与数据库实际字段对应
     */
    @Select("SELECT * FROM front_measure_weather WHERE curtime >= #{startTime} AND station_id = #{stationId} ORDER BY curtime ASC LIMIT #{limit}")
    List<FrontMeasureWeather> selectMeasureWeather(@Param("startTime") LocalDateTime startTime, @Param("stationId") String stationId, @Param("limit") int limit);

    /**
     * 查询预测天气数据
     * 注意：字段名与数据库实际字段对应
     */
    @Select("SELECT * FROM front_forecast_weather WHERE forecast_time = #{forecastTime} AND station_id = #{stationId} ORDER BY data_time ASC LIMIT #{limit}")
    List<FrontForecastWeather> selectForecastWeather(@Param("forecastTime") LocalDateTime forecastTime, @Param("stationId") String stationId, @Param("limit") int limit);

    /**
     * 更新实测天气数据
     * 根据数据类型更新对应字段
     */
    @Update("<script>" +
            "UPDATE front_measure_weather SET " +
            "<if test='dataType == \"irradiance\"'>radiation = #{value}</if>" +
            "<if test='dataType == \"scatter\"'>scatter = #{value}</if>" +
            "<if test='dataType == \"temperature\"'>Temperature = #{value}</if>" +
            "<if test='dataType == \"pressure\"'>airpressure = #{value}</if>" +
            "<if test='dataType == \"humidity\"'>humidity = #{value}</if>" +
            "<if test='dataType == \"windDirection\"'>winddirection = #{value}</if>" +
            "<if test='dataType == \"windSpeed\"'>windspeed = #{value}</if>" +
            " WHERE curtime = #{curtime} AND station_id = #{stationId}" +
            "</script>")
    int updateMeasureWeather(@Param("curtime") LocalDateTime curtime, 
                             @Param("stationId") String stationId,
                             @Param("dataType") String dataType,
                             @Param("value") String value);

    /**
     * 更新预测天气数据
     * 根据数据类型更新对应字段
     */
    @Update("<script>" +
            "UPDATE front_forecast_weather SET " +
            "<if test='dataType == \"irradiance\"'>radiation = #{value}</if>" +
            "<if test='dataType == \"scatter\"'>scatter = #{value}</if>" +
            "<if test='dataType == \"temperature\"'>temperature = #{value}</if>" +
            "<if test='dataType == \"pressure\"'>airpressure = #{value}</if>" +
            "<if test='dataType == \"humidity\"'>humidity = #{value}</if>" +
            "<if test='dataType == \"windDirection\"'>winddirection = #{value}</if>" +
            "<if test='dataType == \"windSpeed\"'>windspeed = #{value}</if>" +
            "<if test='dataType == \"cloudCover\"'>cloudcover = #{value}</if>" +
            " WHERE data_time = #{dataTime} AND forecast_time = #{forecastTime} AND station_id = #{stationId}" +
            "</script>")
    int updateForecastWeather(@Param("dataTime") LocalDateTime dataTime, 
                              @Param("forecastTime") LocalDateTime forecastTime,
                              @Param("stationId") String stationId,
                              @Param("dataType") String dataType,
                              @Param("value") String value);

    /**
     * 更新实测天气数据（带记录）- 如果不存在则插入
     */
    @Insert("<script>" +
            "INSERT INTO front_measure_weather " +
            "(curtime, station_id, " +
            "<if test='dataType == \"irradiance\"'>radiation, </if>" +
            "<if test='dataType == \"scatter\"'>scatter, </if>" +
            "<if test='dataType == \"temperature\"'>Temperature, </if>" +
            "<if test='dataType == \"pressure\"'>airpressure, </if>" +
            "<if test='dataType == \"humidity\"'>humidity, </if>" +
            "<if test='dataType == \"windDirection\"'>winddirection, </if>" +
            "<if test='dataType == \"windSpeed\"'>windspeed, </if>" +
            "data_qualified, data_modification_record) " +
            "VALUES (#{curtime}, #{stationId}, " +
            "<if test='dataType == \"irradiance\"'>#{value}, </if>" +
            "<if test='dataType == \"scatter\"'>#{value}, </if>" +
            "<if test='dataType == \"temperature\"'>#{value}, </if>" +
            "<if test='dataType == \"pressure\"'>#{value}, </if>" +
            "<if test='dataType == \"humidity\"'>#{value}, </if>" +
            "<if test='dataType == \"windDirection\"'>#{value}, </if>" +
            "<if test='dataType == \"windSpeed\"'>#{value}, </if>" +
            "#{dataQualified}, #{dataModificationRecord}) " +
            "ON DUPLICATE KEY UPDATE " +
            "<if test='dataType == \"irradiance\"'>radiation = VALUES(radiation), </if>" +
            "<if test='dataType == \"scatter\"'>scatter = VALUES(scatter), </if>" +
            "<if test='dataType == \"temperature\"'>Temperature = VALUES(Temperature), </if>" +
            "<if test='dataType == \"pressure\"'>airpressure = VALUES(airpressure), </if>" +
            "<if test='dataType == \"humidity\"'>humidity = VALUES(humidity), </if>" +
            "<if test='dataType == \"windDirection\"'>winddirection = VALUES(winddirection), </if>" +
            "<if test='dataType == \"windSpeed\"'>windspeed = VALUES(windspeed), </if>" +
            "data_qualified = VALUES(data_qualified), " +
            "data_modification_record = VALUES(data_modification_record)" +
            "</script>")
    int updateMeasureWeatherWithRecord(@Param("curtime") LocalDateTime curtime, 
                                       @Param("stationId") String stationId,
                                       @Param("dataType") String dataType,
                                       @Param("value") String value,
                                       @Param("dataQualified") String dataQualified,
                                       @Param("dataModificationRecord") String dataModificationRecord);

    /**
     * 更新预测天气数据（带记录）- 如果不存在则插入
     */
    @Insert("<script>" +
            "INSERT INTO front_forecast_weather " +
            "(forecast_time, data_time, station_id, " +
            "<if test='dataType == \"irradiance\"'>radiation, </if>" +
            "<if test='dataType == \"scatter\"'>scatter, </if>" +
            "<if test='dataType == \"temperature\"'>temperature, </if>" +
            "<if test='dataType == \"pressure\"'>airpressure, </if>" +
            "<if test='dataType == \"humidity\"'>humidity, </if>" +
            "<if test='dataType == \"windDirection\"'>winddirection, </if>" +
            "<if test='dataType == \"windSpeed\"'>windspeed, </if>" +
            "<if test='dataType == \"cloudCover\"'>cloudcover, </if>" +
            "data_qualified, data_modification_record) " +
            "VALUES (#{forecastTime}, #{dataTime}, #{stationId}, " +
            "<if test='dataType == \"irradiance\"'>#{value}, </if>" +
            "<if test='dataType == \"scatter\"'>#{value}, </if>" +
            "<if test='dataType == \"temperature\"'>#{value}, </if>" +
            "<if test='dataType == \"pressure\"'>#{value}, </if>" +
            "<if test='dataType == \"humidity\"'>#{value}, </if>" +
            "<if test='dataType == \"windDirection\"'>#{value}, </if>" +
            "<if test='dataType == \"windSpeed\"'>#{value}, </if>" +
            "<if test='dataType == \"cloudCover\"'>#{value}, </if>" +
            "#{dataQualified}, #{dataModificationRecord}) " +
            "ON DUPLICATE KEY UPDATE " +
            "<if test='dataType == \"irradiance\"'>radiation = VALUES(radiation), </if>" +
            "<if test='dataType == \"scatter\"'>scatter = VALUES(scatter), </if>" +
            "<if test='dataType == \"temperature\"'>temperature = VALUES(temperature), </if>" +
            "<if test='dataType == \"pressure\"'>airpressure = VALUES(airpressure), </if>" +
            "<if test='dataType == \"humidity\"'>humidity = VALUES(humidity), </if>" +
            "<if test='dataType == \"windDirection\"'>winddirection = VALUES(winddirection), </if>" +
            "<if test='dataType == \"windSpeed\"'>windspeed = VALUES(windspeed), </if>" +
            "<if test='dataType == \"cloudCover\"'>cloudcover = VALUES(cloudcover), </if>" +
            "data_qualified = VALUES(data_qualified), " +
            "data_modification_record = VALUES(data_modification_record)" +
            "</script>")
    int updateForecastWeatherWithRecord(@Param("dataTime") LocalDateTime dataTime,
                                        @Param("forecastTime") LocalDateTime forecastTime,
                                        @Param("stationId") String stationId,
                                        @Param("dataType") String dataType,
                                        @Param("value") String value,
                                        @Param("dataQualified") String dataQualified,
                                        @Param("dataModificationRecord") String dataModificationRecord);
}
