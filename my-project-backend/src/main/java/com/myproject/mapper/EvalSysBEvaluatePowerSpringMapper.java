package com.myproject.mapper;

import com.myproject.entity.EvalSysAEvaluatePowerSpring;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface EvalSysBEvaluatePowerSpringMapper {
    
    @Select("SELECT * FROM eval_sysB_evaluate_power_spring_0211_0531")
    List<EvalSysAEvaluatePowerSpring> selectAll();
}
