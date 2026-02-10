package com.myproject.service;

import com.alibaba.fastjson2.JSONObject;
import java.util.List;

public interface SimulationExecutionService {
    
    /**
     * 创建30张表
     */
    JSONObject createTables();
    
    /**
     * 检查表状态
     */
    List<JSONObject> checkTablesStatus();
    
    /**
     * 清空表数据
     */
    void clearTableData(String tableName);
    
    /**
     * 导入原始数据
     */
    List<JSONObject> importOriginalData(Integer year);
    
    /**
     * 数据处理与修正
     */
    List<JSONObject> processAndFixData(Integer year);
    
    /**
     * 执行单个子项
     */
    JSONObject processSingleStep(Integer year, Integer stepNumber);
    
    /**
     * 系统A计算
     */
    List<JSONObject> calculateSystemA();
    
    /**
     * 系统B计算
     */
    List<JSONObject> calculateSystemB();
    
    /**
     * 评估预测数据
     */
    List<JSONObject> evaluatePrediction();
}
