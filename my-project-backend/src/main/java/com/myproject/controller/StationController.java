package com.myproject.controller;

import com.myproject.entity.StationBasicInfo;
import com.myproject.mapper.StationMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;
import java.util.*;

@RestController
@RequestMapping("/api/station")
@CrossOrigin
public class StationController {
    
    @Autowired
    private StationMapper stationMapper;
    
    @GetMapping("/list")
    public Map<String, Object> getStationList() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<StationBasicInfo> stations = stationMapper.selectAllStations();
            result.put("success", true);
            result.put("data", stations);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @GetMapping("/tree")
    public Map<String, Object> getStationTree() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<StationBasicInfo> stations = stationMapper.selectAllStations();
            List<String> regions = stationMapper.selectAllRegions();
            
            List<Map<String, Object>> tree = new ArrayList<>();
            for (String region : regions) {
                Map<String, Object> node = new HashMap<>();
                node.put("id", region);
                node.put("label", region);
                
                List<Map<String, Object>> children = new ArrayList<>();
                for (StationBasicInfo station : stations) {
                    if (region.equals(station.getRegion())) {
                        Map<String, Object> child = new HashMap<>();
                        child.put("id", station.getStationId());
                        child.put("label", station.getStationName());
                        child.put("data", station);
                        children.add(child);
                    }
                }
                node.put("children", children);
                tree.add(node);
            }
            
            result.put("success", true);
            result.put("data", tree);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @GetMapping("/{id}")
    public Map<String, Object> getStation(@PathVariable String id) {
        Map<String, Object> result = new HashMap<>();
        try {
            StationBasicInfo station = stationMapper.selectStationById(id);
            result.put("success", true);
            result.put("data", station);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @PostMapping("/add")
    public Map<String, Object> addStation(@RequestBody StationBasicInfo station) {
        Map<String, Object> result = new HashMap<>();
        try {
            stationMapper.insertStation(station);
            result.put("success", true);
            result.put("message", "添加成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @PutMapping("/update")
    public Map<String, Object> updateStation(@RequestBody StationBasicInfo station) {
        Map<String, Object> result = new HashMap<>();
        try {
            stationMapper.updateStation(station);
            result.put("success", true);
            result.put("message", "更新成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @DeleteMapping("/delete/{id}")
    public Map<String, Object> deleteStation(@PathVariable String id) {
        Map<String, Object> result = new HashMap<>();
        try {
            stationMapper.deleteStation(id);
            result.put("success", true);
            result.put("message", "删除成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
}
