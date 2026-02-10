package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.EvalMeasurePowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.time.LocalDateTime;
import java.util.List;

/**
 * 春季实测功率表 Mapper
 */
@Mapper
public interface EvalMeasurePowerSpringMapper extends BaseMapper<EvalMeasurePowerSpring> {
    
    /**
     * 根据时间范围查询数据
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 数据列表
     */
    @Select("SELECT * FROM eval_measure_power_spring_0211_0531 " +
            "WHERE curtime >= #{startTime} AND curtime <= #{endTime} " +
            "ORDER BY curtime ASC")
    List<EvalMeasurePowerSpring> selectByTimeRange(
            @Param("startTime") LocalDateTime startTime,
            @Param("endTime") LocalDateTime endTime
    );
    
    /**
     * 查询指定时间范围内的总功率数据
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 数据列表
     */
    @Select("SELECT curtime, total_p FROM eval_measure_power_spring_0211_0531 " +
            "WHERE curtime >= #{startTime} AND curtime <= #{endTime} " +
            "ORDER BY curtime ASC")
    List<EvalMeasurePowerSpring> selectTotalPowerByTimeRange(
            @Param("startTime") LocalDateTime startTime,
            @Param("endTime") LocalDateTime endTime
    );
}
