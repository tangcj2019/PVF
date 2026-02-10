package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalSysAForecastPowerAutumn;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalSysAForecastPowerAutumnMapper extends BaseMapper<EvalSysAForecastPowerAutumn> {
    @Select("SELECT * FROM eval_sysA_forecast_power_autumn_0902_1125 WHERE data_time >= #{startTime} AND data_time <= #{endTime} ORDER BY data_time")
    List<EvalSysAForecastPowerAutumn> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
