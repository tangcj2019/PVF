package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalForecastWeatherWinter;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalForecastWeatherWinterMapper extends BaseMapper<EvalForecastWeatherWinter> {
    @Select("SELECT * FROM eval_forecast_weather_winter_1126_0210 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalForecastWeatherWinter> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
