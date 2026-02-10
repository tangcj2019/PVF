package com.myproject.controller;

import com.alibaba.fastjson2.JSONObject;
import com.myproject.entity.FrontMeasureWeather;
import com.myproject.entity.FrontForecastWeather;
import com.myproject.entity.RestBean;
import com.myproject.mapper.WeatherDataMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.List;

@RestController
@CrossOrigin
@RequestMapping("/api/weather")
public class WeatherDataController {

    @Autowired
    private WeatherDataMapper weatherDataMapper;

    private static final DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");

    /**
     * 查询天气数据
     */
    @GetMapping("/query")
    public RestBean<List<JSONObject>> getWeatherData(
            @RequestParam String stationId,
            @RequestParam String forecastTime,
            @RequestParam int days,
            @RequestParam String dataType) {
        
        System.out.println("\n--- 查询天气数据 ---");
        System.out.println("电站ID: " + stationId);
        System.out.println("预测时间: " + forecastTime);
        System.out.println("预测天数: " + days);
        System.out.println("数据类型: " + dataType);
        
        try {
            // 解析时间并调整到当天00:00:00
            LocalDateTime time = LocalDateTime.parse(forecastTime, formatter);
            LocalDateTime startTime = time.withHour(0).withMinute(0).withSecond(0).withNano(0);
            int limit = days * 96; // 每天96个点
            
            // 查询实测数据
            List<FrontMeasureWeather> measureList = weatherDataMapper.selectMeasureWeather(startTime, stationId, limit);
            System.out.println("实测数据条数: " + measureList.size());
            
            // 查询预测数据
            List<FrontForecastWeather> forecastList = weatherDataMapper.selectForecastWeather(startTime, stationId, limit);
            System.out.println("预测数据条数: " + forecastList.size());
            
            // 合并数据
            List<JSONObject> result = new ArrayList<>();
            for (int i = 0; i < limit; i++) {
                JSONObject item = new JSONObject();
                LocalDateTime dataTime = startTime.plusMinutes(i * 15);
                item.put("dataTime", dataTime.format(formatter));
                
                // 根据数据类型提取对应字段
                Double measureValue = null;
                Double forecastValue = null;
                
                if (i < measureList.size()) {
                    measureValue = getWeatherValue(measureList.get(i), dataType);
                }
                
                if (i < forecastList.size()) {
                    forecastValue = getWeatherValue(forecastList.get(i), dataType);
                }
                
                item.put("measureValue", measureValue);
                item.put("forecastValue", forecastValue);
                
                // 计算偏差
                if (measureValue != null && forecastValue != null) {
                    item.put("deviation", Math.abs(forecastValue - measureValue));
                } else {
                    item.put("deviation", 0);
                }
                
                item.put("unit", getWeatherUnit(dataType));
                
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
     * 根据数据类型获取对应的值（实测）
     */
    private Double getWeatherValue(FrontMeasureWeather weather, String dataType) {
        switch (dataType) {
            case "irradiance": return weather.getIrradiance();
            case "scatter": return weather.getScatter();
            case "temperature": return weather.getTemperature();
            case "pressure": return weather.getPressure();
            case "humidity": return weather.getHumidity();
            case "windDirection": return weather.getWindDirection();
            case "windSpeed": return weather.getWindSpeed();
            case "cloudCover": return weather.getCloudCover();
            default: return null;
        }
    }

    /**
     * 根据数据类型获取对应的值（预测）
     */
    private Double getWeatherValue(FrontForecastWeather weather, String dataType) {
        switch (dataType) {
            case "irradiance": return weather.getIrradiance();
            case "scatter": return weather.getScatter();
            case "temperature": return weather.getTemperature();
            case "pressure": return weather.getPressure();
            case "humidity": return weather.getHumidity();
            case "windDirection": return weather.getWindDirection();
            case "windSpeed": return weather.getWindSpeed();
            case "cloudCover": return weather.getCloudCover();
            default: return null;
        }
    }

    /**
     * 获取数据单位
     */
    private String getWeatherUnit(String dataType) {
        switch (dataType) {
            case "irradiance": return "W/m²";
            case "scatter": return "W/m²";
            case "temperature": return "°C";
            case "pressure": return "hPa";
            case "humidity": return "%";
            case "windDirection": return "°";
            case "windSpeed": return "m/s";
            case "cloudCover": return "%";
            default: return "";
        }
    }

    /**
     * 更新天气数据
     */
    @PostMapping("/update")
    public RestBean<String> updateWeather(@RequestBody JSONObject data) {
        System.out.println("\n--- 更新天气数据 ---");
        
        try {
            String stationId = data.getString("stationId");
            String dataTime = data.getString("dataTime");
            String type = data.getString("type"); // "measure" or "forecast"
            String dataType = data.getString("dataType");
            Double value = data.getDouble("value");
            
            LocalDateTime time = LocalDateTime.parse(dataTime, formatter);
            
            int result;
            if ("measure".equals(type)) {
                result = weatherDataMapper.updateMeasureWeather(time, stationId, dataType, String.valueOf(value));
            } else {
                String forecastTime = data.getString("forecastTime");
                LocalDateTime fTime = LocalDateTime.parse(forecastTime, formatter);
                result = weatherDataMapper.updateForecastWeather(time, fTime, stationId, dataType, String.valueOf(value));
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
     * 批量保存天气数据修改
     */
    @PostMapping("/save")
    public RestBean<String> saveWeatherData(@RequestBody List<JSONObject> dataList) {
        System.out.println("\n--- 批量保存天气数据 ---");
        System.out.println("修改数据条数: " + dataList.size());
        
        try {
            int successCount = 0;
            int failCount = 0;
            
            for (JSONObject data : dataList) {
                String dataTime = data.getString("dataTime");
                String forecastTime = data.getString("forecastTime"); // 获取预测时间
                Double measureValue = data.getDouble("measureValue");
                Double forecastValue = data.getDouble("forecastValue");
                String dataQualified = data.getString("dataQualified");
                String dataModificationRecord = data.getString("dataModificationRecord");
                String modifyType = data.getString("modifyType");
                String dataType = data.getString("dataType");
                
                LocalDateTime time = LocalDateTime.parse(dataTime, formatter);
                LocalDateTime fTime = forecastTime != null ? LocalDateTime.parse(forecastTime, formatter) : null;
                
                try {
                    if ("measure".equals(modifyType)) {
                        // 更新实测气象表
                        int result = weatherDataMapper.updateMeasureWeatherWithRecord(
                            time, "1", dataType, String.valueOf(measureValue), dataQualified, dataModificationRecord);
                        if (result > 0) successCount++;
                        else failCount++;
                    } else if ("forecast".equals(modifyType)) {
                        // 更新预测气象表（需要forecast_time）
                        int result = weatherDataMapper.updateForecastWeatherWithRecord(
                            time, fTime, "1", dataType, String.valueOf(forecastValue), dataQualified, dataModificationRecord);
                        if (result > 0) successCount++;
                        else failCount++;
                    }
                } catch (Exception e) {
                    System.err.println("保存单条数据失败: " + e.getMessage());
                    failCount++;
                }
            }
            
            System.out.println("保存成功: " + successCount + " 条, 失败: " + failCount + " 条");
            
            if (successCount > 0) {
                return RestBean.success("保存成功: " + successCount + " 条" + 
                    (failCount > 0 ? ", 失败: " + failCount + " 条" : ""));
            } else {
                return RestBean.failure(500, "保存失败");
            }
            
        } catch (Exception e) {
            System.err.println("批量保存失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "保存失败: " + e.getMessage());
        }
    }
}
