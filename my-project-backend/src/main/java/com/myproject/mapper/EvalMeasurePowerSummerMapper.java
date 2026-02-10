package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalMeasurePowerSummer;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalMeasurePowerSummerMapper extends BaseMapper<EvalMeasurePowerSummer> {
    @Select("SELECT * FROM eval_measure_power_summer_0601_0901 WHERE curtime >= #{startTime} AND curtime <= #{endTime} ORDER BY curtime")
    List<EvalMeasurePowerSummer> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
