package com.myproject.service.impl;

import com.alibaba.fastjson2.JSONObject;
import com.myproject.mapper.SimulationExecutionMapper;
import com.myproject.service.SimulationExecutionService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.*;

@Service
public class SimulationExecutionServiceImpl implements SimulationExecutionService {

    @Autowired
    private SimulationExecutionMapper mapper;

    private static final DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");

    // 30张表的定义
    private static final List<TableInfo> TABLE_DEFINITIONS = Arrays.asList(
        // input_12: 实测功率（4张）
        new TableInfo("eval_measure_power_spring_0211_0531", "input_12", "实测功率", "春季", "2015-02-11", "2015-05-31", 109, "measure"),
        new TableInfo("eval_measure_power_summer_0601_0901", "input_12", "实测功率", "夏季", "2015-06-01", "2015-09-01", 93, "measure"),
        new TableInfo("eval_measure_power_autumn_0902_1125", "input_12", "实测功率", "秋季", "2015-09-02", "2015-11-25", 85, "measure"),
        new TableInfo("eval_measure_power_winter_1126_0210", "input_12", "实测功率", "冬季", "2015-11-26", "2016-02-10", 77, "measure"),
        
        // input_12: 实测气象（4张）
        new TableInfo("eval_measure_weather_spring_0211_0531", "input_12", "实测气象", "春季", "2015-02-11", "2015-05-31", 109, "measure"),
        new TableInfo("eval_measure_weather_summer_0601_0901", "input_12", "实测气象", "夏季", "2015-06-01", "2015-09-01", 93, "measure"),
        new TableInfo("eval_measure_weather_autumn_0902_1125", "input_12", "实测气象", "秋季", "2015-09-02", "2015-11-25", 85, "measure"),
        new TableInfo("eval_measure_weather_winter_1126_0210", "input_12", "实测气象", "冬季", "2015-11-26", "2016-02-10", 77, "measure"),
        
        // input_12: 预测气象（4张）
        new TableInfo("eval_forecast_weather_spring_0211_0531", "input_12", "预测气象", "春季", "2015-02-11", "2015-05-31", 109, "forecast"),
        new TableInfo("eval_forecast_weather_summer_0601_0901", "input_12", "预测气象", "夏季", "2015-06-01", "2015-09-01", 93, "forecast"),
        new TableInfo("eval_forecast_weather_autumn_0902_1125", "input_12", "预测气象", "秋季", "2015-09-02", "2015-11-25", 85, "forecast"),
        new TableInfo("eval_forecast_weather_winter_1126_0210", "input_12", "预测气象", "冬季", "2015-11-26", "2016-02-10", 77, "forecast"),
        
        // output_forecast_power_8: 系统A预测功率（4张）
        new TableInfo("eval_sysA_forecast_power_spring_0211_0531", "output_forecast_8", "系统A预测", "春季", "2015-02-11", "2015-05-31", 109, "forecast"),
        new TableInfo("eval_sysA_forecast_power_summer_0601_0901", "output_forecast_8", "系统A预测", "夏季", "2015-06-01", "2015-09-01", 93, "forecast"),
        new TableInfo("eval_sysA_forecast_power_autumn_0902_1125", "output_forecast_8", "系统A预测", "秋季", "2015-09-02", "2015-11-25", 85, "forecast"),
        new TableInfo("eval_sysA_forecast_power_winter_1126_0210", "output_forecast_8", "系统A预测", "冬季", "2015-11-26", "2016-02-10", 77, "forecast"),
        
        // output_forecast_power_8: 系统B预测功率（4张）
        new TableInfo("eval_sysB_forecast_power_spring_0211_0531", "output_forecast_8", "系统B预测", "春季", "2015-02-11", "2015-05-31", 109, "forecast"),
        new TableInfo("eval_sysB_forecast_power_summer_0601_0901", "output_forecast_8", "系统B预测", "夏季", "2015-06-01", "2015-09-01", 93, "forecast"),
        new TableInfo("eval_sysB_forecast_power_autumn_0902_1125", "output_forecast_8", "系统B预测", "秋季", "2015-09-02", "2015-11-25", 85, "forecast"),
        new TableInfo("eval_sysB_forecast_power_winter_1126_0210", "output_forecast_8", "系统B预测", "冬季", "2015-11-26", "2016-02-10", 77, "forecast"),
        
        // output_evaluate_10: 系统A评估（5张）
        new TableInfo("eval_sysA_evaluate_power_spring_0211_0531", "output_evaluate_10", "系统A评估", "春季", "2015-02-11", "2015-05-31", 1, "evaluate"),
        new TableInfo("eval_sysA_evaluate_power_summer_0601_0901", "output_evaluate_10", "系统A评估", "夏季", "2015-06-01", "2015-09-01", 1, "evaluate"),
        new TableInfo("eval_sysA_evaluate_power_autumn_0902_1125", "output_evaluate_10", "系统A评估", "秋季", "2015-09-02", "2015-11-25", 1, "evaluate"),
        new TableInfo("eval_sysA_evaluate_power_winter_1126_0210", "output_evaluate_10", "系统A评估", "冬季", "2015-11-26", "2016-02-10", 1, "evaluate"),
        new TableInfo("eval_sysA_evaluate_power_yearly", "output_evaluate_10", "系统A评估", "全年", "2015-02-11", "2016-02-10", 4, "evaluate"),
        
        // output_evaluate_10: 系统B评估（5张）
        new TableInfo("eval_sysB_evaluate_power_spring_0211_0531", "output_evaluate_10", "系统B评估", "春季", "2015-02-11", "2015-05-31", 1, "evaluate"),
        new TableInfo("eval_sysB_evaluate_power_summer_0601_0901", "output_evaluate_10", "系统B评估", "夏季", "2015-06-01", "2015-09-01", 1, "evaluate"),
        new TableInfo("eval_sysB_evaluate_power_autumn_0902_1125", "output_evaluate_10", "系统B评估", "秋季", "2015-09-02", "2015-11-25", 1, "evaluate"),
        new TableInfo("eval_sysB_evaluate_power_winter_1126_0210", "output_evaluate_10", "系统B评估", "冬季", "2015-11-26", "2016-02-10", 1, "evaluate"),
        new TableInfo("eval_sysB_evaluate_power_yearly", "output_evaluate_10", "系统B评估", "全年", "2015-02-11", "2016-02-10", 4, "evaluate")
    );

    @Override
    public JSONObject createTables() {
        // 这里不实际创建表，因为表已经存在
        // 只返回检查结果
        JSONObject result = new JSONObject();
        result.put("message", "表已存在，无需创建");
        result.put("totalTables", 30);
        return result;
    }

    @Override
    public List<JSONObject> checkTablesStatus() {
        System.out.println("开始检查30张表的状态...");
        
        List<JSONObject> results = new ArrayList<>();
        
        for (TableInfo tableInfo : TABLE_DEFINITIONS) {
            JSONObject status = new JSONObject();
            
            // 基本信息
            status.put("tableName", tableInfo.tableName);
            status.put("category", tableInfo.category);
            status.put("dataType", tableInfo.dataType);
            status.put("season", tableInfo.season);
            status.put("expectedDateRange", tableInfo.startDate + " ~ " + tableInfo.endDate);
            status.put("expectedDays", tableInfo.expectedDays);
            status.put("expectedRecords", tableInfo.expectedDays * 96); // 每天96个点
            
            try {
                // 检查表是否存在
                int exists = mapper.checkTableExists(tableInfo.tableName);
                status.put("exists", exists > 0);
                
                if (exists > 0) {
                    // 获取记录数
                    int recordCount = mapper.getTableRecordCount(tableInfo.tableName);
                    status.put("actualRecords", recordCount);
                    status.put("hasData", recordCount > 0);
                    
                    // 计算完整率
                    int expectedRecords = tableInfo.expectedDays * 96;
                    double completeness = expectedRecords > 0 ? (recordCount * 100.0 / expectedRecords) : 0;
                    status.put("completeness", String.format("%.2f%%", completeness));
                    
                    // 获取时间范围
                    if (recordCount > 0) {
                        Map<String, Object> timeRange;
                        if ("measure".equals(tableInfo.tableType) || "evaluate".equals(tableInfo.tableType)) {
                            timeRange = mapper.getTableTimeRangeMeasure(tableInfo.tableName);
                        } else {
                            timeRange = mapper.getTableTimeRangeForecast(tableInfo.tableName);
                        }
                        
                        if (timeRange != null && timeRange.get("min_time") != null) {
                            status.put("actualDateRange", 
                                timeRange.get("min_time") + " ~ " + timeRange.get("max_time"));
                        } else {
                            status.put("actualDateRange", "无数据");
                        }
                    } else {
                        status.put("actualDateRange", "无数据");
                    }
                    
                    // 缺失记录数
                    int missingRecords = Math.max(0, expectedRecords - recordCount);
                    status.put("missingRecords", missingRecords);
                    
                } else {
                    status.put("actualRecords", 0);
                    status.put("hasData", false);
                    status.put("completeness", "0.00%");
                    status.put("actualDateRange", "表不存在");
                    status.put("missingRecords", tableInfo.expectedDays * 96);
                }
                
            } catch (Exception e) {
                System.err.println("检查表 " + tableInfo.tableName + " 失败: " + e.getMessage());
                status.put("exists", false);
                status.put("actualRecords", 0);
                status.put("hasData", false);
                status.put("completeness", "0.00%");
                status.put("actualDateRange", "检查失败");
                status.put("missingRecords", tableInfo.expectedDays * 96);
            }
            
            results.add(status);
        }
        
        System.out.println("表状态检查完成，共检查 " + results.size() + " 张表");
        return results;
    }

    @Override
    public void clearTableData(String tableName) {
        System.out.println("清空表: " + tableName);
        mapper.truncateTable(tableName);
    }

    @Override
    public List<JSONObject> importOriginalData(Integer year) {
        // TODO: 实现数据导入
        return new ArrayList<>();
    }

    @Override
    public List<JSONObject> processAndFixData(Integer year) {
        System.out.println("开始数据处理与修正流程，年份: " + year);
        
        List<JSONObject> results = new ArrayList<>();
        
        try {
            // 子项1: 初始数据填充
            JSONObject step1 = fillInitialData(year);
            results.add(step1);
            
            // 子项2: 数据完整性分析
            JSONObject step2 = analyzeDataCompleteness();
            results.add(step2);
            
            // 子项3: 数据质量检查
            JSONObject step3 = checkDataQuality();
            results.add(step3);
            
            // 子项4: 数据缺口识别
            JSONObject step4 = identifyDataGaps();
            results.add(step4);
            
            // 子项5: 迭代数据填充
            JSONObject step5 = fillDataIteratively(year);
            results.add(step5);
            
            // 子项6: 数据去重
            JSONObject step6 = deduplicateData();
            results.add(step6);
            
            // 子项7: 最终验证
            JSONObject step7 = finalValidation();
            results.add(step7);
            
        } catch (Exception e) {
            System.err.println("数据处理失败: " + e.getMessage());
            e.printStackTrace();
        }
        
        return results;
    }
    
    @Override
    public JSONObject processSingleStep(Integer year, Integer stepNumber) {
        System.out.println("执行单个子项: " + stepNumber + ", 年份: " + year);
        
        JSONObject result = new JSONObject();
        
        try {
            switch (stepNumber) {
                case 1:
                    result = fillInitialData(year);
                    break;
                case 2:
                    result = analyzeDataCompleteness();
                    break;
                case 3:
                    result = checkDataQuality();
                    break;
                case 4:
                    result = identifyDataGaps();
                    break;
                case 5:
                    result = fillDataIteratively(year);
                    break;
                case 6:
                    result = deduplicateData();
                    break;
                case 7:
                    result = finalValidation();
                    break;
                default:
                    result.put("step", stepNumber.toString());
                    result.put("name", "未知子项");
                    result.put("status", "error");
                    result.put("message", "无效的子项编号: " + stepNumber);
            }
        } catch (Exception e) {
            result.put("step", stepNumber.toString());
            result.put("name", "子项" + stepNumber);
            result.put("status", "error");
            result.put("message", "执行失败: " + e.getMessage());
            System.err.println("子项" + stepNumber + "执行失败: " + e.getMessage());
            e.printStackTrace();
        }
        
        return result;
    }
    
    /**
     * 子项1: 初始数据填充
     */
    private JSONObject fillInitialData(Integer year) {
        System.out.println("子项1: 初始数据填充...");
        
        JSONObject result = new JSONObject();
        result.put("step", "1");
        result.put("name", "初始数据填充");
        result.put("status", "processing");
        
        try {
            int totalFilled = 0;
            
            // 填充春季实测功率
            int springPower = mapper.fillMeasurePowerSpring(year);
            totalFilled += springPower;
            
            // 填充夏季实测功率
            int summerPower = mapper.fillMeasurePowerSummer(year);
            totalFilled += summerPower;
            
            // 填充秋季实测功率
            int autumnPower = mapper.fillMeasurePowerAutumn(year);
            totalFilled += autumnPower;
            
            // 填充冬季实测功率（包括跨年）
            int winterPower = mapper.fillMeasurePowerWinter(year);
            totalFilled += winterPower;
            
            // 填充实测气象数据
            int springWeather = mapper.fillMeasureWeatherSpring(year);
            int summerWeather = mapper.fillMeasureWeatherSummer(year);
            int autumnWeather = mapper.fillMeasureWeatherAutumn(year);
            int winterWeather = mapper.fillMeasureWeatherWinter(year);
            totalFilled += springWeather + summerWeather + autumnWeather + winterWeather;
            
            // 填充预测气象数据
            int springForecast = mapper.fillForecastWeatherSpring(year);
            int summerForecast = mapper.fillForecastWeatherSummer(year);
            int autumnForecast = mapper.fillForecastWeatherAutumn(year);
            int winterForecast = mapper.fillForecastWeatherWinter(year);
            totalFilled += springForecast + summerForecast + autumnForecast + winterForecast;
            
            result.put("status", "success");
            result.put("totalFilled", totalFilled);
            result.put("message", "初始数据填充完成，共填充 " + totalFilled + " 条记录");
            
        } catch (Exception e) {
            result.put("status", "error");
            result.put("message", "初始数据填充失败: " + e.getMessage());
        }
        
        return result;
    }
    
    /**
     * 子项2: 数据完整性分析
     */
    private JSONObject analyzeDataCompleteness() {
        System.out.println("子项2: 数据完整性分析...");
        
        JSONObject result = new JSONObject();
        result.put("step", "2");
        result.put("name", "数据完整性分析");
        result.put("status", "processing");
        
        try {
            List<JSONObject> analysis = new ArrayList<>();
            
            // 分析12张输入表
            for (TableInfo tableInfo : TABLE_DEFINITIONS) {
                if (tableInfo.category.equals("input_12")) {
                    JSONObject tableAnalysis = analyzeTableCompleteness(tableInfo);
                    analysis.add(tableAnalysis);
                }
            }
            
            // 计算总体完整率
            int totalExpected = analysis.stream()
                .mapToInt(a -> a.getInteger("expectedRecords"))
                .sum();
            int totalActual = analysis.stream()
                .mapToInt(a -> a.getInteger("actualRecords"))
                .sum();
            double overallCompleteness = totalExpected > 0 ? (totalActual * 100.0 / totalExpected) : 0;
            
            result.put("status", "success");
            result.put("analysis", analysis);
            result.put("overallCompleteness", String.format("%.2f%%", overallCompleteness));
            result.put("message", "数据完整性分析完成，总体完整率: " + String.format("%.2f%%", overallCompleteness));
            
        } catch (Exception e) {
            result.put("status", "error");
            result.put("message", "数据完整性分析失败: " + e.getMessage());
        }
        
        return result;
    }
    
    /**
     * 分析单个表的完整性
     */
    private JSONObject analyzeTableCompleteness(TableInfo tableInfo) {
        JSONObject analysis = new JSONObject();
        analysis.put("tableName", tableInfo.tableName);
        analysis.put("season", tableInfo.season);
        analysis.put("dataType", tableInfo.dataType);
        
        try {
            int expectedRecords = tableInfo.expectedDays * 96;
            int actualRecords = mapper.getTableRecordCount(tableInfo.tableName);
            double completeness = expectedRecords > 0 ? (actualRecords * 100.0 / expectedRecords) : 0;
            
            analysis.put("expectedRecords", expectedRecords);
            analysis.put("actualRecords", actualRecords);
            analysis.put("missingRecords", expectedRecords - actualRecords);
            analysis.put("completeness", String.format("%.2f%%", completeness));
            
        } catch (Exception e) {
            analysis.put("error", e.getMessage());
        }
        
        return analysis;
    }
    
    /**
     * 子项3: 数据质量检查
     */
    private JSONObject checkDataQuality() {
        System.out.println("子项3: 数据质量检查...");
        
        JSONObject result = new JSONObject();
        result.put("step", "3");
        result.put("name", "数据质量检查");
        result.put("status", "processing");
        
        try {
            // 简单检查：统计各表的记录数
            List<JSONObject> qualityChecks = new ArrayList<>();
            
            for (TableInfo tableInfo : TABLE_DEFINITIONS) {
                if (tableInfo.category.equals("input_12")) {
                    JSONObject check = new JSONObject();
                    check.put("tableName", tableInfo.tableName);
                    check.put("season", tableInfo.season);
                    
                    int recordCount = mapper.getTableRecordCount(tableInfo.tableName);
                    check.put("recordCount", recordCount);
                    check.put("status", recordCount > 0 ? "有数据" : "无数据");
                    
                    qualityChecks.add(check);
                }
            }
            
            result.put("status", "success");
            result.put("checks", qualityChecks);
            result.put("message", "数据质量检查完成");
            
        } catch (Exception e) {
            result.put("status", "error");
            result.put("message", "数据质量检查失败: " + e.getMessage());
        }
        
        return result;
    }
    
    /**
     * 子项4: 数据缺口识别
     */
    private JSONObject identifyDataGaps() {
        System.out.println("子项4: 数据缺口识别...");
        
        JSONObject result = new JSONObject();
        result.put("step", "4");
        result.put("name", "数据缺口识别");
        result.put("status", "processing");
        
        try {
            List<JSONObject> gaps = new ArrayList<>();
            
            for (TableInfo tableInfo : TABLE_DEFINITIONS) {
                if (tableInfo.category.equals("input_12")) {
                    int expectedRecords = tableInfo.expectedDays * 96;
                    int actualRecords = mapper.getTableRecordCount(tableInfo.tableName);
                    int missingRecords = expectedRecords - actualRecords;
                    
                    if (missingRecords > 0) {
                        JSONObject gap = new JSONObject();
                        gap.put("tableName", tableInfo.tableName);
                        gap.put("season", tableInfo.season);
                        gap.put("missingRecords", missingRecords);
                        gap.put("completeness", String.format("%.2f%%", actualRecords * 100.0 / expectedRecords));
                        gaps.add(gap);
                    }
                }
            }
            
            result.put("status", "success");
            result.put("gaps", gaps);
            result.put("totalGaps", gaps.size());
            result.put("message", "数据缺口识别完成，发现 " + gaps.size() + " 个表有缺口");
            
        } catch (Exception e) {
            result.put("status", "error");
            result.put("message", "数据缺口识别失败: " + e.getMessage());
        }
        
        return result;
    }
    
    /**
     * 子项5: 迭代数据填充（使用前一年数据补充）
     */
    private JSONObject fillDataIteratively(Integer year) {
        System.out.println("子项5: 迭代数据填充...");
        
        JSONObject result = new JSONObject();
        result.put("step", "5");
        result.put("name", "迭代数据填充");
        result.put("status", "processing");
        
        try {
            // 使用前一年数据补充春季
            int filled = mapper.fillMeasurePowerSpringFromPrevYear(year);
            
            result.put("status", "success");
            result.put("filledRecords", filled);
            result.put("message", "迭代数据填充完成，补充 " + filled + " 条记录");
            
        } catch (Exception e) {
            result.put("status", "error");
            result.put("message", "迭代数据填充失败: " + e.getMessage());
        }
        
        return result;
    }
    
    /**
     * 子项6: 数据去重
     */
    private JSONObject deduplicateData() {
        System.out.println("子项6: 数据去重...");
        
        JSONObject result = new JSONObject();
        result.put("step", "6");
        result.put("name", "数据去重");
        result.put("status", "processing");
        
        try {
            // 统计去重前的记录数
            int beforePower = mapper.getTableRecordCount("eval_measure_power_spring_0211_0531");
            int beforeWeather = mapper.getTableRecordCount("eval_measure_weather_spring_0211_0531");
            int beforeForecast = mapper.getTableRecordCount("eval_forecast_weather_spring_0211_0531");
            int beforeTotal = beforePower + beforeWeather + beforeForecast;
            
            // 执行去重
            int deletedPower = mapper.deduplicateSpringPower();
            int deletedWeather = mapper.deduplicateSpringWeather();
            int deletedForecast = mapper.deduplicateSpringForecast();
            int deletedTotal = deletedPower + deletedWeather + deletedForecast;
            
            // 统计去重后的记录数
            int afterPower = mapper.getTableRecordCount("eval_measure_power_spring_0211_0531");
            int afterWeather = mapper.getTableRecordCount("eval_measure_weather_spring_0211_0531");
            int afterForecast = mapper.getTableRecordCount("eval_forecast_weather_spring_0211_0531");
            int afterTotal = afterPower + afterWeather + afterForecast;
            
            result.put("status", "success");
            result.put("beforeCount", beforeTotal);
            result.put("afterCount", afterTotal);
            result.put("duplicatesRemoved", deletedTotal);
            result.put("message", "数据去重完成，删除 " + deletedTotal + " 条重复记录（功率:" + deletedPower + ", 实测气象:" + deletedWeather + ", 预测气象:" + deletedForecast + "）");
            
        } catch (Exception e) {
            result.put("status", "error");
            result.put("message", "数据去重失败: " + e.getMessage());
        }
        
        return result;
    }
    
    /**
     * 子项7: 最终验证
     */
    private JSONObject finalValidation() {
        System.out.println("子项7: 最终验证...");
        
        JSONObject result = new JSONObject();
        result.put("step", "7");
        result.put("name", "最终验证");
        result.put("status", "processing");
        
        try {
            int totalExpected = 0;
            int totalActual = 0;
            int tablesComplete = 0;
            
            for (TableInfo tableInfo : TABLE_DEFINITIONS) {
                if (tableInfo.category.equals("input_12")) {
                    int expectedRecords = tableInfo.expectedDays * 96;
                    int actualRecords = mapper.getTableRecordCount(tableInfo.tableName);
                    
                    totalExpected += expectedRecords;
                    totalActual += actualRecords;
                    
                    double completeness = expectedRecords > 0 ? (actualRecords * 100.0 / expectedRecords) : 0;
                    if (completeness >= 95.0) {
                        tablesComplete++;
                    }
                }
            }
            
            double overallCompleteness = totalExpected > 0 ? (totalActual * 100.0 / totalExpected) : 0;
            
            String verdict;
            if (overallCompleteness >= 95.0) {
                verdict = "优秀 - 数据补全达到预期目标";
            } else if (overallCompleteness >= 90.0) {
                verdict = "良好 - 数据补全基本达标";
            } else {
                verdict = "需要改进 - 建议检查数据源或补偿策略";
            }
            
            result.put("status", "success");
            result.put("totalExpected", totalExpected);
            result.put("totalActual", totalActual);
            result.put("overallCompleteness", String.format("%.2f%%", overallCompleteness));
            result.put("tablesComplete", tablesComplete);
            result.put("totalTables", 12);
            result.put("verdict", verdict);
            result.put("message", "最终验证完成，总体完整率: " + String.format("%.2f%%", overallCompleteness));
            
        } catch (Exception e) {
            result.put("status", "error");
            result.put("message", "最终验证失败: " + e.getMessage());
        }
        
        return result;
    }

    @Override
    public List<JSONObject> calculateSystemA() {
        System.out.println("查询系统A预测功率表状态...");
        
        List<JSONObject> results = new ArrayList<>();
        
        // 系统A的4张预测功率表
        String[] tables = {
            "eval_sysA_forecast_power_spring_0211_0531",
            "eval_sysA_forecast_power_summer_0601_0901",
            "eval_sysA_forecast_power_autumn_0902_1125",
            "eval_sysA_forecast_power_winter_1126_0210"
        };
        
        for (TableInfo tableInfo : TABLE_DEFINITIONS) {
            if (tableInfo.dataType.equals("系统A预测")) {
                results.add(getTableStatus(tableInfo));
            }
        }
        
        return results;
    }

    @Override
    public List<JSONObject> calculateSystemB() {
        System.out.println("查询系统B预测功率表状态...");
        
        List<JSONObject> results = new ArrayList<>();
        
        for (TableInfo tableInfo : TABLE_DEFINITIONS) {
            if (tableInfo.dataType.equals("系统B预测")) {
                results.add(getTableStatus(tableInfo));
            }
        }
        
        return results;
    }

    @Override
    public List<JSONObject> evaluatePrediction() {
        System.out.println("查询评估表状态...");
        
        List<JSONObject> results = new ArrayList<>();
        
        for (TableInfo tableInfo : TABLE_DEFINITIONS) {
            if (tableInfo.dataType.contains("评估")) {
                results.add(getTableStatus(tableInfo));
            }
        }
        
        return results;
    }

    /**
     * 获取单个表的状态信息（复用代码）
     */
    private JSONObject getTableStatus(TableInfo tableInfo) {
        JSONObject status = new JSONObject();
        
        // 基本信息
        status.put("tableName", tableInfo.tableName);
        status.put("category", tableInfo.category);
        status.put("dataType", tableInfo.dataType);
        status.put("season", tableInfo.season);
        status.put("expectedDateRange", tableInfo.startDate + " ~ " + tableInfo.endDate);
        status.put("expectedDays", tableInfo.expectedDays);
        status.put("expectedRecords", tableInfo.expectedDays * 96);
        
        try {
            // 检查表是否存在
            int exists = mapper.checkTableExists(tableInfo.tableName);
            status.put("exists", exists > 0);
            
            if (exists > 0) {
                // 获取记录数
                int recordCount = mapper.getTableRecordCount(tableInfo.tableName);
                status.put("actualRecords", recordCount);
                status.put("hasData", recordCount > 0);
                
                // 计算完整率
                int expectedRecords = tableInfo.expectedDays * 96;
                double completeness = expectedRecords > 0 ? (recordCount * 100.0 / expectedRecords) : 0;
                status.put("completeness", String.format("%.2f%%", completeness));
                
                // 获取时间范围
                if (recordCount > 0) {
                    Map<String, Object> timeRange;
                    if ("measure".equals(tableInfo.tableType) || "evaluate".equals(tableInfo.tableType)) {
                        timeRange = mapper.getTableTimeRangeMeasure(tableInfo.tableName);
                    } else {
                        timeRange = mapper.getTableTimeRangeForecast(tableInfo.tableName);
                    }
                    
                    if (timeRange != null && timeRange.get("min_time") != null) {
                        status.put("actualDateRange", 
                            timeRange.get("min_time") + " ~ " + timeRange.get("max_time"));
                    } else {
                        status.put("actualDateRange", "无数据");
                    }
                } else {
                    status.put("actualDateRange", "无数据");
                }
                
                // 缺失记录数
                int missingRecords = Math.max(0, expectedRecords - recordCount);
                status.put("missingRecords", missingRecords);
                
            } else {
                status.put("actualRecords", 0);
                status.put("hasData", false);
                status.put("completeness", "0.00%");
                status.put("actualDateRange", "表不存在");
                status.put("missingRecords", tableInfo.expectedDays * 96);
            }
            
        } catch (Exception e) {
            System.err.println("检查表 " + tableInfo.tableName + " 失败: " + e.getMessage());
            status.put("exists", false);
            status.put("actualRecords", 0);
            status.put("hasData", false);
            status.put("completeness", "0.00%");
            status.put("actualDateRange", "检查失败");
            status.put("missingRecords", tableInfo.expectedDays * 96);
        }
        
        return status;
    }

    // 表信息内部类
    private static class TableInfo {
        String tableName;
        String category;
        String dataType;
        String season;
        String startDate;
        String endDate;
        int expectedDays;
        String tableType; // measure, forecast, evaluate
        
        TableInfo(String tableName, String category, String dataType, String season, 
                  String startDate, String endDate, int expectedDays, String tableType) {
            this.tableName = tableName;
            this.category = category;
            this.dataType = dataType;
            this.season = season;
            this.startDate = startDate;
            this.endDate = endDate;
            this.expectedDays = expectedDays;
            this.tableType = tableType;
        }
    }
}
