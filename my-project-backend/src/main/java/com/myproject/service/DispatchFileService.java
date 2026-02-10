package com.myproject.service;

import java.time.LocalDateTime;
import java.util.Map;

/**
 * 调度文件生成服务接口
 */
public interface DispatchFileService {
    
    /**
     * 生成超短期功率文件
     * @param generateTime 生成时间
     * @return 文件内容
     */
    String generateUltrashortPowerFile(LocalDateTime generateTime);
    
    /**
     * 生成短期功率文件
     * @param generateTime 生成时间
     * @return 文件内容
     */
    String generateShortPowerFile(LocalDateTime generateTime);
    
    /**
     * 获取文件名
     * @param fileType 文件类型 (ultrashort/short)
     * @param generateTime 生成时间
     * @return 文件名
     */
    String getFileName(String fileType, LocalDateTime generateTime);
    
    /**
     * 测试数据库连接
     * @return 是否连接成功
     */
    boolean testConnection();
}
