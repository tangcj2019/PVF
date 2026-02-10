package com.myproject.mapper;

import com.myproject.entity.EvalSysAEvaluatePowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface EvalSysAEvaluatePowerSummerMapper {
    
    @Select("SELECT * FROM eval_sysA_evaluate_power_summer_0601_0901")
    List<EvalSysAEvaluatePowerSpring> selectAll();
}
