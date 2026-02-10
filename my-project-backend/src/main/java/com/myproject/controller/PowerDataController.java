package com.myproject.controller;

import com.alibaba.fastjson2.JSONObject;
import com.myproject.entity.FrontMeasurePower;
import com.myproject.entity.FrontForecastUltrashortpower;
import com.myproject.entity.RestBean;
import com.myproject.mapper.PowerDataMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.List;

@RestController
@CrossOrigin
@RequestMapping("/api/power")
public class PowerDataController {

    @Autowired
    private PowerDataMapper powerDataMapper;

    private static final DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");

    /**
     * 查询超短期功率数据
     */
    @GetMapping("/ultrashort")
    public RestBean<List<JSONObject>> getUltraShortPower(
            @RequestParam String stationId,
            @RequestParam String forecastTime) {
        
        System.out.println("\n--- 查询超短期功率数据 ---");
        System.out.println("电站ID: " + stationId);
        System.out.println("预测时间: " + forecastTime);
        
        try {
            // 解析时间并调整到15分钟整点
            LocalDateTime time = LocalDateTime.parse(forecastTime, formatter);
            int adjustedMinute = (time.getMinute() / 15) * 15;
            LocalDateTime adjustedTime = time.withMinute(adjustedMinute).withSecond(0).withNano(0);
            
            System.out.println("调整后时间: " + adjustedTime);
            
            // 查询实测数据
            List<FrontMeasurePower> measureList = powerDataMapper.selectMeasurePowerUltraShort(adjustedTime, stationId);
            System.out.println("实测数据条数: " + measureList.size());
            
            // 查询预测数据（预测时间为当前时间-15分钟）
            LocalDateTime forecastTimeAdjusted = adjustedTime.minusMinutes(15);
            List<FrontForecastUltrashortpower> forecastList = powerDataMapper.selectForecastPowerUltraShort(forecastTimeAdjusted, stationId);
            System.out.println("预测数据条数: " + forecastList.size());
            
            // 合并数据
            List<JSONObject> result = new ArrayList<>();
            for (int i = 0; i < 16; i++) {
                JSONObject item = new JSONObject();
                LocalDateTime dataTime = adjustedTime.plusMinutes(i * 15);
                item.put("dataTime", dataTime.format(formatter));
                item.put("forecastTime", forecastTimeAdjusted.format(formatter)); // 添加预测时间
                
                // 实测功率
                Double measurePower = null;
                if (i < measureList.size()) {
                    measurePower = measureList.get(i).getTotalP();
                }
                item.put("measurePower", measurePower);
                
                // 预测功率
                Double forecastPower = null;
                if (i < forecastList.size()) {
                    forecastPower = forecastList.get(i).getForecastPower();
                }
                item.put("forecastPower", forecastPower);
                
                // 计算上下限
                if (measurePower != null) {
                    item.put("lowerLimit", measurePower * 0.85);
                    item.put("upperLimit", measurePower * 1.15);
                    
                    // 合格判断
                    if (forecastPower != null) {
                        boolean qualified = forecastPower >= measurePower * 0.85 && forecastPower <= measurePower * 1.15;
                        item.put("qualified", qualified ? "合格" : "不合格");
                        item.put("deviation", Math.abs(forecastPower - measurePower));
                    } else {
                        item.put("qualified", "无法判断");
                        item.put("deviation", 0);
                    }
                } else {
                    item.put("lowerLimit", null);
                    item.put("upperLimit", null);
                    item.put("qualified", "无法判断");
                    item.put("deviation", 0);
                }
                
                result.add(item);
            }
            
            System.out.println("返回数据条数: " + result.size());
            return RestBean.success(result, "查询成功");
            
        } catch (Exception e) {
            System.err.println("查询失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, new ArrayList<>(), "查询失败: " + e.getMessage());
        }
    }

    /**
     * 查询短期功率数据
     */
    @GetMapping("/short")
    public RestBean<List<JSONObject>> getShortPower(
            @RequestParam String stationId,
            @RequestParam String forecastTime,
            @RequestParam int days) {
        
        System.out.println("\n--- 查询短期功率数据 ---");
        System.out.println("电站ID: " + stationId);
        System.out.println("预测时间: " + forecastTime);
        System.out.println("预测天数: " + days);
        
        try {
            // 解析时间并调整到当天00:00:00
            LocalDateTime time = LocalDateTime.parse(forecastTime, formatter);
            LocalDateTime startTime = time.withHour(0).withMinute(0).withSecond(0).withNano(0);
            int limit = days * 96; // 每天96个点
            
            System.out.println("查询起始时间: " + startTime);
            System.out.println("查询数据点数: " + limit);
            
            // 查询实测数据
            List<FrontMeasurePower> measureList = powerDataMapper.selectMeasurePowerShort(startTime, stationId, limit);
            System.out.println("实测数据条数: " + measureList.size());
            if (measureList.size() > 0) {
                System.out.println("第一条实测数据: curtime=" + measureList.get(0).getCurtime() + ", total_p=" + measureList.get(0).getTotalP());
            }
            
            // 查询预测数据
            List<FrontForecastUltrashortpower> forecastList = powerDataMapper.selectForecastPowerShort(startTime, stationId, limit);
            System.out.println("预测数据条数: " + forecastList.size());
            if (forecastList.size() > 0) {
                FrontForecastUltrashortpower first = forecastList.get(0);
                System.out.println("第一条预测数据: forecast_time=" + first.getForecastTime() + 
                                 ", data_time=" + first.getDataTime() + 
                                 ", powervalue=" + first.getPowervalue() + 
                                 ", getForecastPower()=" + first.getForecastPower());
            }
            
            // 合并数据
            List<JSONObject> result = new ArrayList<>();
            for (int i = 0; i < limit; i++) {
                JSONObject item = new JSONObject();
                LocalDateTime dataTime = startTime.plusMinutes(i * 15);
                item.put("dataTime", dataTime.format(formatter));
                item.put("forecastTime", startTime.format(formatter)); // 添加预测时间（短期预测时间=数据时间）
                
                Double measurePower = i < measureList.size() ? measureList.get(i).getTotalP() : null;
                Double forecastPower = i < forecastList.size() ? forecastList.get(i).getForecastPower() : null;
                
                item.put("measurePower", measurePower);
                item.put("forecastPower", forecastPower);
                
                if (measurePower != null) {
                    item.put("lowerLimit", measurePower * 0.85);
                    item.put("upperLimit", measurePower * 1.15);
                    
                    if (forecastPower != null) {
                        boolean qualified = forecastPower >= measurePower * 0.85 && forecastPower <= measurePower * 1.15;
                        item.put("qualified", qualified ? "合格" : "不合格");
                        item.put("deviation", Math.abs(forecastPower - measurePower));
                    } else {
                        item.put("qualified", "无法判断");
                        item.put("deviation", 0);
                    }
                } else {
                    item.put("lowerLimit", null);
                    item.put("upperLimit", null);
                    item.put("qualified", "无法判断");
                    item.put("deviation", 0);
                }
                
                result.add(item);
            }
            
            System.out.println("返回数据条数: " + result.size());
            return RestBean.success(result, "查询成功");
            
        } catch (Exception e) {
            System.err.println("查询失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, new ArrayList<>(), "查询失败: " + e.getMessage());
        }
    }

    /**
     * 更新功率数据
     */
    @PostMapping("/update")
    public RestBean<String> updatePower(@RequestBody JSONObject data) {
        System.out.println("\n--- 更新功率数据 ---");
        
        try {
            String stationId = data.getString("stationId");
            String dataTime = data.getString("dataTime");
            String type = data.getString("type"); // "measure" or "forecast"
            Double value = data.getDouble("value");
            
            LocalDateTime time = LocalDateTime.parse(dataTime, formatter);
            
            int result;
            if ("measure".equals(type)) {
                result = powerDataMapper.updateMeasurePower(time, stationId, String.valueOf(value));
            } else {
                String forecastTime = data.getString("forecastTime");
                LocalDateTime fTime = LocalDateTime.parse(forecastTime, formatter);
                result = powerDataMapper.updateForecastPower(time, fTime, stationId, String.valueOf(value));
            }
            
            if (result > 0) {
                return RestBean.success("更新成功");
            } else {
                return RestBean.failure(404, "数据不存在");
            }
            
        } catch (Exception e) {
            System.err.println("更新失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "更新失败: " + e.getMessage());
        }
    }

    /**
     * 批量保存超短期功率数据修改
     */
    @PostMapping("/ultrashort/save")
    public RestBean<String> saveUltraShortPower(@RequestBody List<JSONObject> dataList) {
        System.out.println("\n--- 批量保存超短期功率数据 ---");
        System.out.println("修改数据条数: " + dataList.size());
        
        if (dataList == null || dataList.isEmpty()) {
            return RestBean.failure(400, "没有需要保存的数据");
        }
        
        try {
            int successCount = 0;
            int failCount = 0;
            StringBuilder errorMsg = new StringBuilder();
            
            for (JSONObject data : dataList) {
                try {
                    String dataTime = data.getString("dataTime");
                    String forecastTime = data.getString("forecastTime"); // 获取预测时间
                    Double measurePower = data.getDouble("measurePower");
                    Double forecastPower = data.getDouble("forecastPower");
                    String dataQualified = data.getString("dataQualified");
                    String dataModificationRecord = data.getString("dataModificationRecord");
                    String modifyType = data.getString("modifyType");
                    
                    System.out.println("处理数据: time=" + dataTime + ", forecastTime=" + forecastTime + 
                                     ", type=" + modifyType + ", measure=" + measurePower + ", forecast=" + forecastPower);
                    
                    LocalDateTime time = LocalDateTime.parse(dataTime, formatter);
                    LocalDateTime fTime = forecastTime != null ? LocalDateTime.parse(forecastTime, formatter) : null;
                    
                    if ("measure".equals(modifyType)) {
                        // 更新实测功率表
                        int result = powerDataMapper.updateMeasurePowerWithRecord(
                            time, "1", String.valueOf(measurePower), dataQualified, dataModificationRecord);
                        System.out.println("更新实测功率结果: " + result);
                        if (result > 0) successCount++;
                        else {
                            failCount++;
                            errorMsg.append("时间").append(dataTime).append("更新失败; ");
                        }
                    } else if ("forecast".equals(modifyType)) {
                        // 更新预测功率表（需要forecast_time）
                        int result = powerDataMapper.updateForecastPowerWithRecord(
                            time, fTime, "1", String.valueOf(forecastPower), dataQualified, dataModificationRecord);
                        System.out.println("更新预测功率结果: " + result);
                        if (result > 0) successCount++;
                        else {
                            failCount++;
                            errorMsg.append("时间").append(dataTime).append("更新失败; ");
                        }
                    }
                } catch (Exception e) {
                    System.err.println("保存单条数据失败: " + e.getMessage());
                    e.printStackTrace();
                    failCount++;
                    errorMsg.append(e.getMessage()).append("; ");
                }
            }
            
            System.out.println("保存成功: " + successCount + " 条, 失败: " + failCount + " 条");
            
            if (successCount > 0) {
                String msg = "保存成功: " + successCount + " 条";
                if (failCount > 0) {
                    msg += ", 失败: " + failCount + " 条 (" + errorMsg.toString() + ")";
                }
                return RestBean.success(msg);
            } else {
                return RestBean.failure(500, "保存失败: " + errorMsg.toString());
            }
            
        } catch (Exception e) {
            System.err.println("批量保存失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "保存失败: " + e.getMessage());
        }
    }

    /**
     * 批量保存短期功率数据修改
     */
    @PostMapping("/short/save")
    public RestBean<String> saveShortPower(@RequestBody List<JSONObject> dataList) {
        System.out.println("\n--- 批量保存短期功率数据 ---");
        System.out.println("修改数据条数: " + dataList.size());
        
        if (dataList == null || dataList.isEmpty()) {
            return RestBean.failure(400, "没有需要保存的数据");
        }
        
        try {
            int successCount = 0;
            int failCount = 0;
            StringBuilder errorMsg = new StringBuilder();
            
            for (JSONObject data : dataList) {
                try {
                    String dataTime = data.getString("dataTime");
                    String forecastTime = data.getString("forecastTime"); // 获取预测时间
                    Double measurePower = data.getDouble("measurePower");
                    Double forecastPower = data.getDouble("forecastPower");
                    String dataQualified = data.getString("dataQualified");
                    String dataModificationRecord = data.getString("dataModificationRecord");
                    String modifyType = data.getString("modifyType");
                    
                    System.out.println("处理数据: time=" + dataTime + ", forecastTime=" + forecastTime + 
                                     ", type=" + modifyType + ", measure=" + measurePower + ", forecast=" + forecastPower);
                    
                    LocalDateTime time = LocalDateTime.parse(dataTime, formatter);
                    LocalDateTime fTime = forecastTime != null ? LocalDateTime.parse(forecastTime, formatter) : null;
                    
                    if ("measure".equals(modifyType)) {
                        int result = powerDataMapper.updateMeasurePowerWithRecord(
                            time, "1", String.valueOf(measurePower), dataQualified, dataModificationRecord);
                        System.out.println("更新实测功率结果: " + result);
                        if (result > 0) successCount++;
                        else {
                            failCount++;
                            errorMsg.append("时间").append(dataTime).append("更新失败; ");
                        }
                    } else if ("forecast".equals(modifyType)) {
                        // 短期功率使用front_forecast_power表
                        int result = powerDataMapper.updateForecastPowerShortWithRecord(
                            time, fTime, "1", String.valueOf(forecastPower), dataQualified, dataModificationRecord);
                        System.out.println("更新短期预测功率结果: " + result);
                        if (result > 0) successCount++;
                        else {
                            failCount++;
                            errorMsg.append("时间").append(dataTime).append("更新失败; ");
                        }
                    }
                } catch (Exception e) {
                    System.err.println("保存单条数据失败: " + e.getMessage());
                    e.printStackTrace();
                    failCount++;
                    errorMsg.append(e.getMessage()).append("; ");
                }
            }
            
            System.out.println("保存成功: " + successCount + " 条, 失败: " + failCount + " 条");
            
            if (successCount > 0) {
                String msg = "保存成功: " + successCount + " 条";
                if (failCount > 0) {
                    msg += ", 失败: " + failCount + " 条 (" + errorMsg.toString() + ")";
                }
                return RestBean.success(msg);
            } else {
                return RestBean.failure(500, "保存失败: " + errorMsg.toString());
            }
            
        } catch (Exception e) {
            System.err.println("批量保存失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "保存失败: " + e.getMessage());
        }
    }
}
