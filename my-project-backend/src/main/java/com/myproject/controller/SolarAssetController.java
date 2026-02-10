package com.myproject.controller;

import com.myproject.entity.FrontCalParas;
import com.myproject.entity.RestBean;
import com.myproject.mapper.FrontCalParasMapper;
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
@RequestMapping("/api/solar-asset")
public class SolarAssetController {
    
    @Autowired
    private FrontCalParasMapper frontCalParasMapper;
    
    /**
     * 查询太阳能资产参数数据
     */
    @GetMapping("/query")
    public RestBean<Map<String, Object>> queryData(
            @RequestParam(required = false) String stationId,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd") LocalDate queryDate) {
        
        try {
            LocalDateTime startTime = LocalDateTime.of(queryDate, LocalTime.MIN);
            LocalDateTime endTime = LocalDateTime.of(queryDate, LocalTime.MAX);
            
            List<FrontCalParas> dataList = frontCalParasMapper.queryByTimeRange(startTime, endTime);
            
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
     * 获取最新参数
     */
    @GetMapping("/latest")
    public RestBean<FrontCalParas> getLatest() {
        try {
            FrontCalParas latest = frontCalParasMapper.queryLatest();
            return RestBean.success(latest);
        } catch (Exception e) {
            e.printStackTrace();
            return RestBean.failure(500, "查询失败: " + e.getMessage());
        }
    }
    
    /**
     * 更新参数数据
     */
    @PostMapping("/update")
    public RestBean<String> updateData(@RequestBody List<FrontCalParas> dataList) {
        try {
            for (FrontCalParas data : dataList) {
                frontCalParasMapper.updateById(data);
            }
            return RestBean.success("更新成功");
        } catch (Exception e) {
            e.printStackTrace();
            return RestBean.failure(500, "更新失败: " + e.getMessage());
        }
    }
}
