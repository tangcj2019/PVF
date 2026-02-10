package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalForecastWeatherAutumn;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalForecastWeatherAutumnMapper extends BaseMapper<EvalForecastWeatherAutumn> {
    @Select("SELECT * FROM eval_forecast_weather_autumn_0902_1125 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalForecastWeatherAutumn> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
