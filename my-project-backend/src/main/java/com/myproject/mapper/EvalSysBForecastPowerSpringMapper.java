package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalSysBForecastPowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalSysBForecastPowerSpringMapper extends BaseMapper<EvalSysBForecastPowerSpring> {
    @Select("SELECT * FROM eval_sysB_forecast_power_spring_0211_0531 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalSysBForecastPowerSpring> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
