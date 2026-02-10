package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalMeasureWeatherSummer;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalMeasureWeatherSummerMapper extends BaseMapper<EvalMeasureWeatherSummer> {
    @Select("SELECT * FROM eval_measure_weather_summer_0601_0901 WHERE curtime >= #{startTime} AND curtime <= #{endTime} ORDER BY curtime")
    List<EvalMeasureWeatherSummer> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
