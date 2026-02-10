package com.myproject.mapper;

import com.myproject.entity.EvalSysAEvaluatePowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface EvalSysBEvaluatePowerWinterMapper {
    
    @Select("SELECT * FROM eval_sysB_evaluate_power_winter_1126_0210")
    List<EvalSysAEvaluatePowerSpring> selectAll();
}
