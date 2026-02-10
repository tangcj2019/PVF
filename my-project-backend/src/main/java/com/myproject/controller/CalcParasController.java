package com.myproject.controller;

import com.myproject.entity.CalcParas;
import com.myproject.service.CalcParasService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * 计算参数Controller
 */
@RestController
@RequestMapping("/api/calc-paras")
@CrossOrigin
public class CalcParasController {
    
    @Autowired
    private CalcParasService calcParasService;
    
    /**
     * 获取最新的计算参数
     */
    @GetMapping("/latest")
    public Map<String, Object> getLatest() {
        Map<String, Object> result = new HashMap<>();
        try {
            CalcParas calcParas = calcParasService.getLatest();
            result.put("success", true);
            result.put("data", calcParas);
            result.put("message", "获取成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "获取失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 获取所有计算参数
     */
    @GetMapping("/all")
    public Map<String, Object> getAll() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<CalcParas> list = calcParasService.getAll();
            result.put("success", true);
            result.put("data", list);
            result.put("message", "获取成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "获取失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 保存计算参数
     */
    @PostMapping("/save")
    public Map<String, Object> save(@RequestBody CalcParas calcParas) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean success = calcParasService.save(calcParas);
            result.put("success", success);
            result.put("message", success ? "保存成功" : "保存失败");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "保存失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 获取默认参数
     */
    @GetMapping("/default")
    public Map<String, Object> getDefault() {
        Map<String, Object> result = new HashMap<>();
        try {
            Map<String, String> defaults = calcParasService.getDefaultParams();
            result.put("success", true);
            result.put("data", defaults);
            result.put("message", "获取成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "获取失败：" + e.getMessage());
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
            boolean connected = calcParasService.testConnection();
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
