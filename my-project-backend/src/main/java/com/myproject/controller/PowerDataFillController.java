package com.myproject.controller;

import com.myproject.service.PowerDataFillService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.HashMap;
import java.util.Map;

/**
 * 功率数据补充Controller
 */
@RestController
@RequestMapping("/api/power-fill")
@CrossOrigin
public class PowerDataFillController {
    
    @Autowired
    private PowerDataFillService powerDataFillService;
    
    /**
     * 补充短期功率数据
     */
    @PostMapping("/short")
    public Map<String, Object> fillShortPower(@RequestBody Map<String, String> params) {
        try {
            String startTimeStr = params.get("startTime");
            String endTimeStr = params.get("endTime");
            String algorithm = params.get("algorithm");
            
            LocalDateTime startTime = LocalDateTime.parse(startTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            LocalDateTime endTime = LocalDateTime.parse(endTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            
            return powerDataFillService.fillShortPowerData(startTime, endTime, algorithm);
        } catch (Exception e) {
            Map<String, Object> result = new HashMap<>();
            result.put("success", false);
            result.put("message", "补充失败：" + e.getMessage());
            e.printStackTrace();
            return result;
        }
    }
    
    /**
     * 补充超短期功率数据
     */
    @PostMapping("/ultrashort")
    public Map<String, Object> fillUltrashortPower(@RequestBody Map<String, String> params) {
        try {
            String startTimeStr = params.get("startTime");
            String endTimeStr = params.get("endTime");
            String algorithm = params.get("algorithm");
            
            LocalDateTime startTime = LocalDateTime.parse(startTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            LocalDateTime endTime = LocalDateTime.parse(endTimeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            
            return powerDataFillService.fillUltrashortPowerData(startTime, endTime, algorithm);
        } catch (Exception e) {
            Map<String, Object> result = new HashMap<>();
            result.put("success", false);
            result.put("message", "补充失败：" + e.getMessage());
            e.printStackTrace();
            return result;
        }
    }
    
    /**
     * 测试数据库连接
     */
    @GetMapping("/test-connection")
    public Map<String, Object> testConnection() {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean connected = powerDataFillService.testConnection();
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
