package com.myproject.service;

import java.time.LocalDateTime;
import java.util.Map;

/**
 * 功率评估服务接口
 */
public interface PowerEvaluationService {
    
    /**
     * 评估短期功率预测
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 评估结果（包含5个核心指标）
     */
    Map<String, Object> evaluateShortPower(LocalDateTime startTime, LocalDateTime endTime);
    
    /**
     * 评估超短期功率预测
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 评估结果（包含5个核心指标）
     */
    Map<String, Object> evaluateUltrashortPower(LocalDateTime startTime, LocalDateTime endTime);
    
    /**
     * 保存评估结果到数据库
     * @param evaluationResult 评估结果
     * @return 是否保存成功
     */
    boolean saveEvaluationResult(Map<String, Object> evaluationResult);
    
    /**
     * 测试数据库连接
     * @return 是否连接成功
     */
    boolean testConnection();
}
