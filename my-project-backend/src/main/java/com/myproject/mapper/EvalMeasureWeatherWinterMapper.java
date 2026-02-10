package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalMeasureWeatherWinter;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalMeasureWeatherWinterMapper extends BaseMapper<EvalMeasureWeatherWinter> {
    @Select("SELECT * FROM eval_measure_weather_winter_1126_0210 WHERE curtime >= #{startTime} AND curtime <= #{endTime} ORDER BY curtime")
    List<EvalMeasureWeatherWinter> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
