package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalForecastWeatherSummer;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalForecastWeatherSummerMapper extends BaseMapper<EvalForecastWeatherSummer> {
    @Select("SELECT * FROM eval_forecast_weather_summer_0601_0901 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalForecastWeatherSummer> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
