package com.myproject.controller;

import com.alibaba.fastjson2.JSONObject;
import com.myproject.entity.RestBean;
import com.myproject.service.SimulationExecutionService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@RestController
@CrossOrigin
@RequestMapping("/api/simulation-execution")
public class SimulationExecutionController {

    @Autowired
    private SimulationExecutionService simulationExecutionService;

    /**
     * 步骤1: 创建30张表
     */
    @PostMapping("/create-tables")
    public RestBean<JSONObject> createTables() {
        System.out.println("\n--- 创建30张表 ---");
        
        try {
            JSONObject result = simulationExecutionService.createTables();
            return RestBean.success(result, "表创建完成");
        } catch (Exception e) {
            System.err.println("创建表失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "创建表失败: " + e.getMessage());
        }
    }

    /**
     * 检查表状态
     */
    @GetMapping("/check-tables")
    public RestBean<List<JSONObject>> checkTables() {
        System.out.println("\n--- 检查表状态 ---");
        
        try {
            List<JSONObject> result = simulationExecutionService.checkTablesStatus();
            return RestBean.success(result, "检查完成");
        } catch (Exception e) {
            System.err.println("检查表失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "检查表失败: " + e.getMessage());
        }
    }

    /**
     * 清空指定表的数据
     */
    @PostMapping("/clear-table")
    public RestBean<String> clearTable(@RequestBody JSONObject request) {
        String tableName = request.getString("tableName");
        System.out.println("\n--- 清空表数据: " + tableName + " ---");
        
        try {
            simulationExecutionService.clearTableData(tableName);
            return RestBean.success("表数据已清空");
        } catch (Exception e) {
            System.err.println("清空表失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "清空表失败: " + e.getMessage());
        }
    }

    /**
     * 步骤2: 导入原始数据
     */
    @PostMapping("/import-data")
    public RestBean<List<JSONObject>> importData(@RequestBody JSONObject request) {
        Integer year = request.getInteger("year");
        System.out.println("\n--- 导入原始数据: 年份=" + year + " ---");
        
        try {
            List<JSONObject> result = simulationExecutionService.importOriginalData(year);
            return RestBean.success(result, "数据导入完成");
        } catch (Exception e) {
            System.err.println("导入数据失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "导入数据失败: " + e.getMessage());
        }
    }

    /**
     * 步骤3: 数据处理与修正
     */
    @PostMapping("/process-data")
    public RestBean<List<JSONObject>> processData(@RequestBody JSONObject request) {
        Integer year = request.getInteger("year");
        System.out.println("\n--- 数据处理与修正: 年份=" + year + " ---");
        
        try {
            List<JSONObject> result = simulationExecutionService.processAndFixData(year);
            return RestBean.success(result, "数据处理完成");
        } catch (Exception e) {
            System.err.println("数据处理失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "数据处理失败: " + e.getMessage());
        }
    }

    /**
     * 步骤3: 执行单个子项
     */
    @PostMapping("/process-step")
    public RestBean<JSONObject> processStep(@RequestBody JSONObject request) {
        Integer year = request.getInteger("year");
        Integer stepNumber = request.getInteger("stepNumber");
        System.out.println("\n--- 执行子项" + stepNumber + ": 年份=" + year + " ---");
        
        try {
            JSONObject result = simulationExecutionService.processSingleStep(year, stepNumber);
            return RestBean.success(result, "子项" + stepNumber + "执行完成");
        } catch (Exception e) {
            System.err.println("子项" + stepNumber + "执行失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "子项" + stepNumber + "执行失败: " + e.getMessage());
        }
    }

    /**
     * 步骤4: 系统A计算预测功率
     */
    @PostMapping("/calculate-system-a")
    public RestBean<List<JSONObject>> calculateSystemA() {
        System.out.println("\n--- 系统A计算预测功率 ---");
        
        try {
            List<JSONObject> result = simulationExecutionService.calculateSystemA();
            return RestBean.success(result, "系统A计算完成");
        } catch (Exception e) {
            System.err.println("系统A计算失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "系统A计算失败: " + e.getMessage());
        }
    }

    /**
     * 步骤4: 系统B计算预测功率
     */
    @PostMapping("/calculate-system-b")
    public RestBean<List<JSONObject>> calculateSystemB() {
        System.out.println("\n--- 系统B计算预测功率 ---");
        
        try {
            List<JSONObject> result = simulationExecutionService.calculateSystemB();
            return RestBean.success(result, "系统B计算完成");
        } catch (Exception e) {
            System.err.println("系统B计算失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "系统B计算失败: " + e.getMessage());
        }
    }

    /**
     * 步骤5: 评估预测数据
     */
    @PostMapping("/evaluate")
    public RestBean<List<JSONObject>> evaluate() {
        System.out.println("\n--- 评估预测数据 ---");
        
        try {
            List<JSONObject> result = simulationExecutionService.evaluatePrediction();
            return RestBean.success(result, "评估完成");
        } catch (Exception e) {
            System.err.println("评估失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "评估失败: " + e.getMessage());
        }
    }
}
