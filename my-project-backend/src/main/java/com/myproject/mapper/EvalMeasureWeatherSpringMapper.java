package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalMeasureWeatherSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalMeasureWeatherSpringMapper extends BaseMapper<EvalMeasureWeatherSpring> {
    @Select("SELECT * FROM eval_measure_weather_spring_0211_0531 WHERE curtime >= #{startTime} AND curtime <= #{endTime} ORDER BY curtime")
    List<EvalMeasureWeatherSpring> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
