package com.myproject.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.myproject.entity.FrontCalParas;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface FrontCalParasMapper extends BaseMapper<FrontCalParas> {
    
    @Select("SELECT * FROM front_cal_paras " +
            "WHERE DATE(curtime) = DATE(#{queryDate}) " +
            "ORDER BY curtime")
    List<FrontCalParas> queryByDate(@Param("queryDate") LocalDateTime queryDate);
    
    @Select("SELECT * FROM front_cal_paras " +
            "WHERE curtime BETWEEN #{startTime} AND #{endTime} " +
            "ORDER BY curtime")
    List<FrontCalParas> queryByTimeRange(@Param("startTime") LocalDateTime startTime,
                                          @Param("endTime") LocalDateTime endTime);
    
    @Select("SELECT * FROM front_cal_paras " +
            "ORDER BY curtime DESC LIMIT 1")
    FrontCalParas queryLatest();
}
