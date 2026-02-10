package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalForecastWeatherSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalForecastWeatherSpringMapper extends BaseMapper<EvalForecastWeatherSpring> {
    @Select("SELECT * FROM eval_forecast_weather_spring_0211_0531 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalForecastWeatherSpring> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
