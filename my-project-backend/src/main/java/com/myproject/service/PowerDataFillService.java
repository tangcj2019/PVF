package com.myproject.service;

import java.time.LocalDateTime;
import java.util.Map;

/**
 * 功率数据补充服务接口
 */
public interface PowerDataFillService {
    
    /**
     * 补充短期功率数据
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @param algorithm 补充算法 (forward/linear)
     * @return 补充结果统计
     */
    Map<String, Object> fillShortPowerData(LocalDateTime startTime, LocalDateTime endTime, String algorithm);
    
    /**
     * 补充超短期功率数据
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @param algorithm 补充算法 (forward/linear)
     * @return 补充结果统计
     */
    Map<String, Object> fillUltrashortPowerData(LocalDateTime startTime, LocalDateTime endTime, String algorithm);
    
    /**
     * 测试数据库连接
     * @return 是否连接成功
     */
    boolean testConnection();
}
