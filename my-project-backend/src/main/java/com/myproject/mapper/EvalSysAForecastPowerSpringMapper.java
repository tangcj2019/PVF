package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalSysAForecastPowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalSysAForecastPowerSpringMapper extends BaseMapper<EvalSysAForecastPowerSpring> {
    @Select("SELECT * FROM eval_sysA_forecast_power_spring_0211_0531 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalSysAForecastPowerSpring> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
