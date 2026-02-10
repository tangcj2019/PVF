package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalMeasureWeatherAutumn;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalMeasureWeatherAutumnMapper extends BaseMapper<EvalMeasureWeatherAutumn> {
    @Select("SELECT * FROM eval_measure_weather_autumn_0902_1125 WHERE curtime >= #{startTime} AND curtime <= #{endTime} ORDER BY curtime")
    List<EvalMeasureWeatherAutumn> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
