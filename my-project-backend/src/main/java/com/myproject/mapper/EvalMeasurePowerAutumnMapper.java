package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalMeasurePowerAutumn;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface EvalMeasurePowerAutumnMapper extends BaseMapper<EvalMeasurePowerAutumn> {
    @Select("SELECT * FROM eval_measure_power_autumn_0902_1125 WHERE curtime >= #{startTime} AND curtime <= #{endTime} ORDER BY curtime")
    List<EvalMeasurePowerAutumn> selectByTimeRange(LocalDateTime startTime, LocalDateTime endTime);
}
