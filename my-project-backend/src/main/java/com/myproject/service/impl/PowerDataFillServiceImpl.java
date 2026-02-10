package com.myproject.service.impl;

import com.myproject.service.PowerDataFillService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * 功率数据补充服务实现
 */
@Service
public class PowerDataFillServiceImpl implements PowerDataFillService {
    
    @Autowired
    private JdbcTemplate jdbcTemplate;
    
    private static final String STATION_ID = "INT";
    
    @Override
    public Map<String, Object> fillShortPowerData(LocalDateTime startTime, LocalDateTime endTime, String algorithm) {
        return fillPowerData("front_forecast_power", startTime, endTime, algorithm);
    }
    
    @Override
    public Map<String, Object> fillUltrashortPowerData(LocalDateTime startTime, LocalDateTime endTime, String algorithm) {
        return fillPowerData("front_forecast_ultrashortpower", startTime, endTime, algorithm);
    }
    
    /**
     * 通用功率数据补充方法
     */
    private Map<String, Object> fillPowerData(String tableName, LocalDateTime startTime, LocalDateTime endTime, String algorithm) {
        Map<String, Object> result = new HashMap<>();
        
        try {
            DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
            String startStr = startTime.format(formatter);
            String endStr = endTime.format(formatter);
            
            // 查询缺失数据的记录
            String queryMissingSql = String.format(
                "SELECT data_time, forecast_time FROM %s " +
                "WHERE station_id = ? AND data_time >= ? AND data_time <= ? " +
                "AND (powervalue IS NULL OR powervalue = 0) " +
                "ORDER BY data_time ASC",
                tableName
            );
            
            List<Map<String, Object>> missingRecords = jdbcTemplate.queryForList(
                queryMissingSql, STATION_ID, startStr, endStr
            );
            
            int totalMissing = missingRecords.size();
            int filled = 0;
            
            // 根据算法补充数据
            if ("forward".equals(algorithm)) {
                // 前值填充
                filled = fillWithForwardValue(tableName, missingRecords);
            } else if ("linear".equals(algorithm)) {
                // 线性插值
                filled = fillWithLinearInterpolation(tableName, missingRecords);
            }
            
            result.put("success", true);
            result.put("totalMissing", totalMissing);
            result.put("filled", filled);
            result.put("message", String.format("补充完成：共发现%d条缺失数据，成功补充%d条", totalMissing, filled));
            
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "补充失败：" + e.getMessage());
            e.printStackTrace();
        }
        
        return result;
    }
    
    /**
     * 前值填充算法
     */
    private int fillWithForwardValue(String tableName, List<Map<String, Object>> missingRecords) {
        int filled = 0;
        
        for (Map<String, Object> record : missingRecords) {
            String dataTime = record.get("data_time").toString();
            String forecastTime = record.get("forecast_time").toString();
            
            // 查找前一个有效值
            String queryPrevSql = String.format(
                "SELECT powervalue FROM %s " +
                "WHERE station_id = ? AND forecast_time = ? AND data_time < ? " +
                "AND powervalue IS NOT NULL AND powervalue > 0 " +
                "ORDER BY data_time DESC LIMIT 1",
                tableName
            );
            
            try {
                List<Map<String, Object>> prevRecords = jdbcTemplate.queryForList(
                    queryPrevSql, STATION_ID, forecastTime, dataTime
                );
                
                if (!prevRecords.isEmpty()) {
                    Object prevValue = prevRecords.get(0).get("powervalue");
                    
                    // 更新缺失值
                    String updateSql = String.format(
                        "UPDATE %s SET powervalue = ? " +
                        "WHERE station_id = ? AND forecast_time = ? AND data_time = ?",
                        tableName
                    );
                    
                    int updated = jdbcTemplate.update(updateSql, prevValue, STATION_ID, forecastTime, dataTime);
                    if (updated > 0) {
                        filled++;
                    }
                }
            } catch (Exception e) {
                e.printStackTrace();
            }
        }
        
        return filled;
    }
    
    /**
     * 线性插值算法
     */
    private int fillWithLinearInterpolation(String tableName, List<Map<String, Object>> missingRecords) {
        int filled = 0;
        
        for (Map<String, Object> record : missingRecords) {
            String dataTime = record.get("data_time").toString();
            String forecastTime = record.get("forecast_time").toString();
            
            // 查找前一个有效值
            String queryPrevSql = String.format(
                "SELECT data_time, powervalue FROM %s " +
                "WHERE station_id = ? AND forecast_time = ? AND data_time < ? " +
                "AND powervalue IS NOT NULL AND powervalue > 0 " +
                "ORDER BY data_time DESC LIMIT 1",
                tableName
            );
            
            // 查找后一个有效值
            String queryNextSql = String.format(
                "SELECT data_time, powervalue FROM %s " +
                "WHERE station_id = ? AND forecast_time = ? AND data_time > ? " +
                "AND powervalue IS NOT NULL AND powervalue > 0 " +
                "ORDER BY data_time ASC LIMIT 1",
                tableName
            );
            
            try {
                List<Map<String, Object>> prevRecords = jdbcTemplate.queryForList(
                    queryPrevSql, STATION_ID, forecastTime, dataTime
                );
                List<Map<String, Object>> nextRecords = jdbcTemplate.queryForList(
                    queryNextSql, STATION_ID, forecastTime, dataTime
                );
                
                if (!prevRecords.isEmpty() && !nextRecords.isEmpty()) {
                    // 有前后值，进行线性插值
                    double prevValue = Double.parseDouble(prevRecords.get(0).get("powervalue").toString());
                    double nextValue = Double.parseDouble(nextRecords.get(0).get("powervalue").toString());
                    
                    LocalDateTime prevTime = LocalDateTime.parse(
                        prevRecords.get(0).get("data_time").toString().replace(" ", "T")
                    );
                    LocalDateTime nextTime = LocalDateTime.parse(
                        nextRecords.get(0).get("data_time").toString().replace(" ", "T")
                    );
                    LocalDateTime currentTime = LocalDateTime.parse(
                        dataTime.replace(" ", "T")
                    );
                    
                    // 计算插值
                    long totalSeconds = java.time.Duration.between(prevTime, nextTime).getSeconds();
                    long currentSeconds = java.time.Duration.between(prevTime, currentTime).getSeconds();
                    double ratio = (double) currentSeconds / totalSeconds;
                    double interpolatedValue = prevValue + (nextValue - prevValue) * ratio;
                    
                    // 更新缺失值
                    String updateSql = String.format(
                        "UPDATE %s SET powervalue = ? " +
                        "WHERE station_id = ? AND forecast_time = ? AND data_time = ?",
                        tableName
                    );
                    
                    int updated = jdbcTemplate.update(updateSql, interpolatedValue, STATION_ID, forecastTime, dataTime);
                    if (updated > 0) {
                        filled++;
                    }
                } else if (!prevRecords.isEmpty()) {
                    // 只有前值，使用前值填充
                    Object prevValue = prevRecords.get(0).get("powervalue");
                    String updateSql = String.format(
                        "UPDATE %s SET powervalue = ? " +
                        "WHERE station_id = ? AND forecast_time = ? AND data_time = ?",
                        tableName
                    );
                    int updated = jdbcTemplate.update(updateSql, prevValue, STATION_ID, forecastTime, dataTime);
                    if (updated > 0) {
                        filled++;
                    }
                }
            } catch (Exception e) {
                e.printStackTrace();
            }
        }
        
        return filled;
    }
    
    @Override
    public boolean testConnection() {
        try {
            jdbcTemplate.queryForObject("SELECT 1", Integer.class);
            return true;
        } catch (Exception e) {
            return false;
        }
    }
}
