package com.myproject.service.impl;

import com.myproject.service.PowerEvaluationService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * 功率评估服务实现
 */
@Service
public class PowerEvaluationServiceImpl implements PowerEvaluationService {
    
    @Autowired
    private JdbcTemplate jdbcTemplate;
    
    private static final String STATION_ID = "INT";
    
    @Override
    public Map<String, Object> evaluateShortPower(LocalDateTime startTime, LocalDateTime endTime) {
        return evaluatePower("front_forecast_power", "short", startTime, endTime);
    }
    
    @Override
    public Map<String, Object> evaluateUltrashortPower(LocalDateTime startTime, LocalDateTime endTime) {
        return evaluatePower("front_forecast_ultrashortpower", "ultrashort", startTime, endTime);
    }
    
    /**
     * 通用功率评估方法
     */
    private Map<String, Object> evaluatePower(String forecastTable, String powerType, 
                                              LocalDateTime startTime, LocalDateTime endTime) {
        Map<String, Object> result = new HashMap<>();
        
        try {
            DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
            String startStr = startTime.format(formatter);
            String endStr = endTime.format(formatter);
            
            // 查询预测值和实测值
            String sql = String.format(
                "SELECT f.powervalue as forecast_value, m.powervalue as measure_value " +
                "FROM %s f " +
                "INNER JOIN front_measure_power m " +
                "ON f.station_id = m.station_id AND f.data_time = m.data_time " +
                "WHERE f.station_id = ? AND f.data_time >= ? AND f.data_time <= ? " +
                "AND f.powervalue IS NOT NULL AND m.powervalue IS NOT NULL",
                forecastTable
            );
            
            List<Map<String, Object>> rows = jdbcTemplate.queryForList(sql, STATION_ID, startStr, endStr);
            
            if (rows.isEmpty()) {
                result.put("success", false);
                result.put("message", "没有找到可评估的数据");
                return result;
            }
            
            // 计算5个核心指标
            double rmse = calculateRMSE(rows);
            double mae = calculateMAE(rows);
            double correlation = calculateCorrelation(rows);
            double accuracy = calculateAccuracy(rows);
            double qualifiedRate = calculateQualifiedRate(rows);
            
            result.put("success", true);
            result.put("powerType", powerType);
            result.put("startTime", startStr);
            result.put("endTime", endStr);
            result.put("dataCount", rows.size());
            result.put("rmse", rmse);
            result.put("mae", mae);
            result.put("correlation", correlation);
            result.put("accuracy", accuracy);
            result.put("qualifiedRate", qualifiedRate);
            result.put("message", "评估完成");
            
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "评估失败：" + e.getMessage());
            e.printStackTrace();
        }
        
        return result;
    }
    
    /**
     * 计算均方根误差 (RMSE)
     */
    private double calculateRMSE(List<Map<String, Object>> rows) {
        double sumSquaredError = 0.0;
        for (Map<String, Object> row : rows) {
            double forecast = Double.parseDouble(row.get("forecast_value").toString());
            double measure = Double.parseDouble(row.get("measure_value").toString());
            double error = forecast - measure;
            sumSquaredError += error * error;
        }
        return Math.sqrt(sumSquaredError / rows.size());
    }
    
    /**
     * 计算平均绝对误差 (MAE)
     */
    private double calculateMAE(List<Map<String, Object>> rows) {
        double sumAbsError = 0.0;
        for (Map<String, Object> row : rows) {
            double forecast = Double.parseDouble(row.get("forecast_value").toString());
            double measure = Double.parseDouble(row.get("measure_value").toString());
            sumAbsError += Math.abs(forecast - measure);
        }
        return sumAbsError / rows.size();
    }
    
    /**
     * 计算相关系数
     */
    private double calculateCorrelation(List<Map<String, Object>> rows) {
        int n = rows.size();
        double sumForecast = 0.0, sumMeasure = 0.0;
        double sumForecastSquare = 0.0, sumMeasureSquare = 0.0;
        double sumProduct = 0.0;
        
        for (Map<String, Object> row : rows) {
            double forecast = Double.parseDouble(row.get("forecast_value").toString());
            double measure = Double.parseDouble(row.get("measure_value").toString());
            
            sumForecast += forecast;
            sumMeasure += measure;
            sumForecastSquare += forecast * forecast;
            sumMeasureSquare += measure * measure;
            sumProduct += forecast * measure;
        }
        
        double numerator = n * sumProduct - sumForecast * sumMeasure;
        double denominator = Math.sqrt((n * sumForecastSquare - sumForecast * sumForecast) * 
                                      (n * sumMeasureSquare - sumMeasure * sumMeasure));
        
        return denominator == 0 ? 0 : numerator / denominator;
    }
    
    /**
     * 计算准确率（误差在±15%以内的比例）
     */
    private double calculateAccuracy(List<Map<String, Object>> rows) {
        int accurateCount = 0;
        for (Map<String, Object> row : rows) {
            double forecast = Double.parseDouble(row.get("forecast_value").toString());
            double measure = Double.parseDouble(row.get("measure_value").toString());
            
            if (measure > 0) {
                double errorRate = Math.abs(forecast - measure) / measure;
                if (errorRate <= 0.15) {
                    accurateCount++;
                }
            }
        }
        return (double) accurateCount / rows.size() * 100;
    }
    
    /**
     * 计算合格率（误差在±20%以内的比例）
     */
    private double calculateQualifiedRate(List<Map<String, Object>> rows) {
        int qualifiedCount = 0;
        for (Map<String, Object> row : rows) {
            double forecast = Double.parseDouble(row.get("forecast_value").toString());
            double measure = Double.parseDouble(row.get("measure_value").toString());
            
            if (measure > 0) {
                double errorRate = Math.abs(forecast - measure) / measure;
                if (errorRate <= 0.20) {
                    qualifiedCount++;
                }
            }
        }
        return (double) qualifiedCount / rows.size() * 100;
    }
    
    @Override
    public boolean saveEvaluationResult(Map<String, Object> evaluationResult) {
        try {
            String sql = "INSERT INTO front_evaluate_power " +
                        "(station_id, power_type, start_time, end_time, data_count, " +
                        "rmse, mae, correlation, accuracy, qualified_rate, evaluate_time) " +
                        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, NOW())";
            
            jdbcTemplate.update(sql,
                    STATION_ID,
                    evaluationResult.get("powerType"),
                    evaluationResult.get("startTime"),
                    evaluationResult.get("endTime"),
                    evaluationResult.get("dataCount"),
                    evaluationResult.get("rmse"),
                    evaluationResult.get("mae"),
                    evaluationResult.get("correlation"),
                    evaluationResult.get("accuracy"),
                    evaluationResult.get("qualifiedRate")
            );
            
            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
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
