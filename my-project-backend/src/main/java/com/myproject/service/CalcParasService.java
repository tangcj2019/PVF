package com.myproject.service;

import com.myproject.entity.CalcParas;

import java.util.List;
import java.util.Map;

/**
 * 计算参数Service接口
 */
public interface CalcParasService {
    
    /**
     * 获取最新的计算参数
     * @return 最新的计算参数
     */
    CalcParas getLatest();
    
    /**
     * 获取所有计算参数
     * @return 计算参数列表
     */
    List<CalcParas> getAll();
    
    /**
     * 保存计算参数
     * @param calcParas 计算参数对象
     * @return 是否保存成功
     */
    boolean save(CalcParas calcParas);
    
    /**
     * 获取默认参数
     * @return 默认参数Map
     */
    Map<String, String> getDefaultParams();
    
    /**
     * 测试数据库连接
     * @return 是否连接成功
     */
    boolean testConnection();
}
