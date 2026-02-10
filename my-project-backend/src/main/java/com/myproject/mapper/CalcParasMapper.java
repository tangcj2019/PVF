package com.myproject.mapper;

import com.myproject.entity.CalcParas;
import org.apache.ibatis.annotations.Mapper;

import java.util.List;

/**
 * 计算参数Mapper接口
 * 对应数据库表：front_cal_paras
 */
@Mapper
public interface CalcParasMapper {
    
    /**
     * 查询最新的计算参数
     * @return 最新的计算参数记录
     */
    CalcParas selectLatest();
    
    /**
     * 根据ID查询
     * @param id 参数ID
     * @return 计算参数
     */
    CalcParas selectById(Integer id);
    
    /**
     * 查询所有计算参数
     * @return 计算参数列表
     */
    List<CalcParas> selectAll();
    
    /**
     * 插入新的计算参数
     * @param calcParas 计算参数对象
     * @return 影响的行数
     */
    int insert(CalcParas calcParas);
    
    /**
     * 更新计算参数
     * @param calcParas 计算参数对象
     * @return 影响的行数
     */
    int update(CalcParas calcParas);
    
    /**
     * 删除计算参数
     * @param id 参数ID
     * @return 影响的行数
     */
    int deleteById(Integer id);
}
