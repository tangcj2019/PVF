package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.Fpower;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface FpowerMapper extends BaseMapper<Fpower> {

    @Select("select * from forecastpower")
    public List<Fpower> selectFpower();
}
