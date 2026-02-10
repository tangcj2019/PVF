package com.myproject.controller;

import com.myproject.entity.ExtremeWeatherForecast;
import com.myproject.entity.ExtremeWeatherMeasure;
import com.myproject.entity.RestBean;
import com.myproject.mapper.ExtremeWeatherMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.format.annotation.DateTimeFormat;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.LocalTime;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

@RestController
@RequestMapping("/api/extreme-weather")
public class ExtremeWeatherController {
    
    @Autowired
    private ExtremeWeatherMapper extremeWeatherMapper;
    
    /**
     * 查询极端天气实测数据
     */
    @GetMapping("/measure")
    public RestBean<Map<String, Object>> queryMeasureData(
            @RequestParam String stationId,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd") LocalDate queryDate) {
        
        try {
            LocalDateTime dateTime = LocalDateTime.of(queryDate, LocalTime.NOON);
            List<ExtremeWeatherMeasure> dataList = extremeWeatherMapper.queryMeasureData(stationId, dateTime);
            
            Map<String, Object> result = new HashMap<>();
            result.put("dataList", dataList);
            result.put("total", dataList.size());
            
            return RestBean.success(result);
        } catch (Exception e) {
            e.printStackTrace();
            return RestBean.failure(500, "查询失败: " + e.getMessage());
        }
    }
    
    /**
     * 查询极端天气预测数据
     */
    @GetMapping("/forecast")
    public RestBean<Map<String, Object>> queryForecastData(
            @RequestParam String stationId,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime forecastTime) {
        
        try {
            List<ExtremeWeatherForecast> dataList = extremeWeatherMapper.queryForecastData(stationId, forecastTime);
            
            Map<String, Object> result = new HashMap<>();
            result.put("dataList", dataList);
            result.put("total", dataList.size());
            
            return RestBean.success(result);
        } catch (Exception e) {
            e.printStackTrace();
            return RestBean.failure(500, "查询失败: " + e.getMessage());
        }
    }
    
    /**
     * 查询指定时间范围的实测数据
     */
    @GetMapping("/measure/range")
    public RestBean<Map<String, Object>> queryMeasureDataByTimeRange(
            @RequestParam String stationId,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime startTime,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime endTime) {
        
        try {
            List<ExtremeWeatherMeasure> dataList = extremeWeatherMapper.queryMeasureDataByTimeRange(stationId, startTime, endTime);
            
            Map<String, Object> result = new HashMap<>();
            result.put("dataList", dataList);
            result.put("total", dataList.size());
            
            return RestBean.success(result);
        } catch (Exception e) {
            e.printStackTrace();
            return RestBean.failure(500, "查询失败: " + e.getMessage());
        }
    }
    
    /**
     * 更新实测数据
     */
    @PostMapping("/measure/update")
    public RestBean<String> updateMeasureData(@RequestBody List<ExtremeWeatherMeasure> dataList) {
        try {
            for (ExtremeWeatherMeasure data : dataList) {
                extremeWeatherMapper.updateById(data);
            }
            return RestBean.success("更新成功");
        } catch (Exception e) {
            e.printStackTrace();
            return RestBean.failure(500, "更新失败: " + e.getMessage());
        }
    }
}
