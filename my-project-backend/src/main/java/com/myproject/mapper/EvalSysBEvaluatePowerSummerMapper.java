package com.myproject.mapper;

import com.myproject.entity.EvalSysAEvaluatePowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface EvalSysBEvaluatePowerSummerMapper {
    
    @Select("SELECT * FROM eval_sysB_evaluate_power_summer_0601_0901")
    List<EvalSysAEvaluatePowerSpring> selectAll();
}
