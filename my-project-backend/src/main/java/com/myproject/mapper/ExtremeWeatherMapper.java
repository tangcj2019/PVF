package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.ExtremeWeatherForecast;
import com.myproject.entity.ExtremeWeatherMeasure;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface ExtremeWeatherMapper extends BaseMapper<ExtremeWeatherMeasure> {
    
    @Select("SELECT * FROM extreme_weather_measure " +
            "WHERE station_id = #{stationId} " +
            "AND DATE(curtime) = DATE(#{queryDate}) " +
            "ORDER BY curtime")
    List<ExtremeWeatherMeasure> queryMeasureData(@Param("stationId") String stationId, 
                                                   @Param("queryDate") LocalDateTime queryDate);
    
    @Select("SELECT * FROM extreme_weather_forecast " +
            "WHERE station_id = #{stationId} " +
            "AND DATE(forecast_time) = DATE(#{forecastTime}) " +
            "ORDER BY data_time")
    List<ExtremeWeatherForecast> queryForecastData(@Param("stationId") String stationId, 
                                                     @Param("forecastTime") LocalDateTime forecastTime);
    
    @Select("SELECT * FROM extreme_weather_measure " +
            "WHERE station_id = #{stationId} " +
            "AND curtime BETWEEN #{startTime} AND #{endTime} " +
            "ORDER BY curtime")
    List<ExtremeWeatherMeasure> queryMeasureDataByTimeRange(@Param("stationId") String stationId,
                                                              @Param("startTime") LocalDateTime startTime,
                                                              @Param("endTime") LocalDateTime endTime);
}
