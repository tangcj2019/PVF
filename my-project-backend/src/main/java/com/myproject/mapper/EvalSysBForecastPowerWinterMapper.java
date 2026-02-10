package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalSysBForecastPowerWinter;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalSysBForecastPowerWinterMapper extends BaseMapper<EvalSysBForecastPowerWinter> {
    @Select("SELECT * FROM eval_sysB_forecast_power_winter_1126_0210 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalSysBForecastPowerWinter> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
