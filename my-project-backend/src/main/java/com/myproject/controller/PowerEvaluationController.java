package com.myproject.controller;

import com.myproject.service.PowerEvaluationService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.HashMap;
import java.util.Map;

/**
 * 功率评估Controller
 */
@RestController
@RequestMapping("/api/power-evaluation")
@CrossOrigin
public class PowerEvaluationController {
    
    @Autowired
    private PowerEvaluationService powerEvaluationService;
    
    /**
     * 评估短期功率
     */
    @PostMapping("/short")
    public Map<String, Object> evaluateShort(@RequestBody Map<String, String> params) {
        try {
            String startTimeStr = params.get("startTime");
            String endTimeStr = params.get("endTime");
            
            LocalDateTime startTime = LocalDateTime.parse(startTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            LocalDateTime endTime = LocalDateTime.parse(endTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            
            return powerEvaluationService.evaluateShortPower(startTime, endTime);
        } catch (Exception e) {
            Map<String, Object> result = new HashMap<>();
            result.put("success", false);
            result.put("message", "评估失败：" + e.getMessage());
            e.printStackTrace();
            return result;
        }
    }
    
    /**
     * 评估超短期功率
     */
    @PostMapping("/ultrashort")
    public Map<String, Object> evaluateUltrashort(@RequestBody Map<String, String> params) {
        try {
            String startTimeStr = params.get("startTime");
            String endTimeStr = params.get("endTime");
            
            LocalDateTime startTime = LocalDateTime.parse(startTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            LocalDateTime endTime = LocalDateTime.parse(endTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            
            return powerEvaluationService.evaluateUltrashortPower(startTime, endTime);
        } catch (Exception e) {
            Map<String, Object> result = new HashMap<>();
            result.put("success", false);
            result.put("message", "评估失败：" + e.getMessage());
            e.printStackTrace();
            return result;
        }
    }
    
    /**
     * 保存评估结果
     */
    @PostMapping("/save")
    public Map<String, Object> saveResult(@RequestBody Map<String, Object> evaluationResult) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean success = powerEvaluationService.saveEvaluationResult(evaluationResult);
            result.put("success", success);
            result.put("message", success ? "评估结果保存成功" : "评估结果保存失败");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "保存失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 测试数据库连接
     */
    @GetMapping("/test-connection")
    public Map<String, Object> testConnection() {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean connected = powerEvaluationService.testConnection();
            result.put("success", connected);
            result.put("message", connected ? "数据库连接正常" : "数据库连接失败");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "连接测试失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
}
