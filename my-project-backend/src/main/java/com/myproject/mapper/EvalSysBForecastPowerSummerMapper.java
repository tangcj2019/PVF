package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalSysBForecastPowerSummer;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalSysBForecastPowerSummerMapper extends BaseMapper<EvalSysBForecastPowerSummer> {
    @Select("SELECT * FROM eval_sysB_forecast_power_summer_0601_0901 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalSysBForecastPowerSummer> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
