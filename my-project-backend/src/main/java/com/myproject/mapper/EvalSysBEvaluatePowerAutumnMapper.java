package com.myproject.mapper;

import com.myproject.entity.EvalSysAEvaluatePowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface EvalSysBEvaluatePowerAutumnMapper {
    
    @Select("SELECT * FROM eval_sysB_evaluate_power_autumn_0902_1125")
    List<EvalSysAEvaluatePowerSpring> selectAll();
}
