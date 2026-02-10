package com.myproject.controller;

import com.myproject.entity.*;
import com.myproject.mapper.*;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.format.annotation.DateTimeFormat;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

/**
 * 仿真平台系统对比 Controller
 */
@RestController
@RequestMapping("/api/simulation/compare")
@CrossOrigin
public class SimulationCompareController {
    
    @Autowired
    private EvalMeasurePowerSpringMapper evalMeasurePowerSpringMapper;
    
    @Autowired
    private EvalMeasurePowerSummerMapper evalMeasurePowerSummerMapper;
    
    @Autowired
    private EvalMeasurePowerAutumnMapper evalMeasurePowerAutumnMapper;
    
    @Autowired
    private EvalMeasurePowerWinterMapper evalMeasurePowerWinterMapper;
    
    @Autowired
    private EvalSysAForecastPowerSpringMapper evalSysAForecastPowerSpringMapper;
    
    @Autowired
    private EvalSysBForecastPowerSpringMapper evalSysBForecastPowerSpringMapper;
    
    @Autowired
    private EvalSysAForecastPowerSummerMapper evalSysAForecastPowerSummerMapper;
    
    @Autowired
    private EvalSysBForecastPowerSummerMapper evalSysBForecastPowerSummerMapper;
    
    @Autowired
    private EvalSysAForecastPowerAutumnMapper evalSysAForecastPowerAutumnMapper;
    
    @Autowired
    private EvalSysBForecastPowerAutumnMapper evalSysBForecastPowerAutumnMapper;
    
    @Autowired
    private EvalSysAForecastPowerWinterMapper evalSysAForecastPowerWinterMapper;
    
    @Autowired
    private EvalSysBForecastPowerWinterMapper evalSysBForecastPowerWinterMapper;
    
    @Autowired
    private EvalMeasureWeatherSpringMapper evalMeasureWeatherSpringMapper;
    
    @Autowired
    private EvalMeasureWeatherSummerMapper evalMeasureWeatherSummerMapper;
    
    @Autowired
    private EvalMeasureWeatherAutumnMapper evalMeasureWeatherAutumnMapper;
    
    @Autowired
    private EvalMeasureWeatherWinterMapper evalMeasureWeatherWinterMapper;
    
    @Autowired
    private EvalForecastWeatherSpringMapper evalForecastWeatherSpringMapper;
    
    @Autowired
    private EvalForecastWeatherSummerMapper evalForecastWeatherSummerMapper;
    
    @Autowired
    private EvalForecastWeatherAutumnMapper evalForecastWeatherAutumnMapper;
    
    @Autowired
    private EvalForecastWeatherWinterMapper evalForecastWeatherWinterMapper;
    
    @Autowired
    private EvalSysAEvaluatePowerSpringMapper evalSysAEvaluatePowerSpringMapper;
    
    @Autowired
    private EvalSysAEvaluatePowerSummerMapper evalSysAEvaluatePowerSummerMapper;
    
    @Autowired
    private EvalSysAEvaluatePowerAutumnMapper evalSysAEvaluatePowerAutumnMapper;
    
    @Autowired
    private EvalSysAEvaluatePowerWinterMapper evalSysAEvaluatePowerWinterMapper;
    
    @Autowired
    private EvalSysBEvaluatePowerSpringMapper evalSysBEvaluatePowerSpringMapper;
    
    @Autowired
    private EvalSysBEvaluatePowerSummerMapper evalSysBEvaluatePowerSummerMapper;
    
    @Autowired
    private EvalSysBEvaluatePowerAutumnMapper evalSysBEvaluatePowerAutumnMapper;
    
    @Autowired
    private EvalSysBEvaluatePowerWinterMapper evalSysBEvaluatePowerWinterMapper;
    
    /**
     * 查询春季实测功率数据
     * @param startTime 开始时间
     * @param endTime 结束时间
     * @return 查询结果
     */
    @GetMapping("/spring/measure-power")
    public Map<String, Object> getSpringMeasurePower(
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime startTime,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime endTime
    ) {
        Map<String, Object> result = new HashMap<>();
        try {
            List<EvalMeasurePowerSpring> dataList = evalMeasurePowerSpringMapper.selectByTimeRange(startTime, endTime);
            
            // 转换为前端需要的格式
            List<Map<String, Object>> chartData = dataList.stream().map(data -> {
                Map<String, Object> item = new HashMap<>();
                item.put("time", data.getCurtime());
                item.put("totalP", data.getTotalPAsDouble());
                item.put("nbq1P", data.getNbq1TestTotalPAsDouble());
                item.put("nbq2P", data.getNbq2TestTotalPAsDouble());
                return item;
            }).collect(Collectors.toList());
            
            result.put("success", true);
            result.put("data", chartData);
            result.put("message", "查询成功");
            result.put("total", chartData.size());
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "查询失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 查询对比数据（通用接口）
     */
    @GetMapping("/query")
    public Map<String, Object> queryCompareData(
            @RequestParam String season,
            @RequestParam String dataType,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime startTime,
            @RequestParam @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime endTime
    ) {
        Map<String, Object> result = new HashMap<>();
        try {
            // 实测功率
            if ("measure-power".equals(dataType)) {
                return queryMeasurePower(season, startTime, endTime);
            }
            // 预测功率
            else if ("forecast-power".equals(dataType)) {
                return queryForecastPower(season, startTime, endTime);
            }
            // 实测气象
            else if ("measure-weather".equals(dataType)) {
                return queryMeasureWeather(season, startTime, endTime);
            }
            // 预测气象
            else if ("forecast-weather".equals(dataType)) {
                return queryForecastWeather(season, startTime, endTime);
            }
            else {
                result.put("success", false);
                result.put("message", "暂不支持该数据类型：" + dataType);
            }
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "查询失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 查询实测功率
     */
    private Map<String, Object> queryMeasurePower(String season, LocalDateTime startTime, LocalDateTime endTime) {
        Map<String, Object> result = new HashMap<>();
        List<?> dataList = null;
        
        switch (season) {
            case "spring":
                dataList = evalMeasurePowerSpringMapper.selectByTimeRange(startTime, endTime);
                break;
            case "summer":
                dataList = evalMeasurePowerSummerMapper.selectByTimeRange(startTime, endTime);
                break;
            case "autumn":
                dataList = evalMeasurePowerAutumnMapper.selectByTimeRange(startTime, endTime);
                break;
            case "winter":
                dataList = evalMeasurePowerWinterMapper.selectByTimeRange(startTime, endTime);
                break;
            default:
                result.put("success", false);
                result.put("message", "不支持的季节：" + season);
                return result;
        }
        
        List<Map<String, Object>> chartData = dataList.stream().map(data -> {
            Map<String, Object> item = new HashMap<>();
            if (data instanceof EvalMeasurePowerSpring) {
                EvalMeasurePowerSpring d = (EvalMeasurePowerSpring) data;
                item.put("time", d.getCurtime());
                item.put("totalP", d.getTotalPAsDouble());
                item.put("nbq1P", d.getNbq1TestTotalPAsDouble());
                item.put("nbq2P", d.getNbq2TestTotalPAsDouble());
            } else if (data instanceof EvalMeasurePowerSummer) {
                EvalMeasurePowerSummer d = (EvalMeasurePowerSummer) data;
                item.put("time", d.getCurtime());
                item.put("totalP", d.getTotalPAsDouble());
                item.put("nbq1P", d.getNbq1TestTotalPAsDouble());
                item.put("nbq2P", d.getNbq2TestTotalPAsDouble());
            } else if (data instanceof EvalMeasurePowerAutumn) {
                EvalMeasurePowerAutumn d = (EvalMeasurePowerAutumn) data;
                item.put("time", d.getCurtime());
                item.put("totalP", d.getTotalPAsDouble());
                item.put("nbq1P", d.getNbq1TestTotalPAsDouble());
                item.put("nbq2P", d.getNbq2TestTotalPAsDouble());
            } else if (data instanceof EvalMeasurePowerWinter) {
                EvalMeasurePowerWinter d = (EvalMeasurePowerWinter) data;
                item.put("time", d.getCurtime());
                item.put("totalP", d.getTotalPAsDouble());
                item.put("nbq1P", d.getNbq1TestTotalPAsDouble());
                item.put("nbq2P", d.getNbq2TestTotalPAsDouble());
            }
            return item;
        }).collect(Collectors.toList());
        
        result.put("success", true);
        result.put("data", chartData);
        result.put("message", "查询成功");
        result.put("total", chartData.size());
        return result;
    }
    
    /**
     * 查询预测功率（系统A和系统B）
     */
    private Map<String, Object> queryForecastPower(String season, LocalDateTime startTime, LocalDateTime endTime) {
        Map<String, Object> result = new HashMap<>();
        
        try {
            List<Map<String, Object>> chartData = new java.util.ArrayList<>();
            
            // 根据季节查询不同的表
            switch (season) {
                case "spring":
                    List<EvalSysAForecastPowerSpring> sysASpring = evalSysAForecastPowerSpringMapper.selectByTimeRange(startTime, endTime);
                    List<EvalSysBForecastPowerSpring> sysBSpring = evalSysBForecastPowerSpringMapper.selectByTimeRange(startTime, endTime);
                    chartData = mergeForecastData(sysASpring, sysBSpring, "spring");
                    break;
                case "summer":
                    List<EvalSysAForecastPowerSummer> sysASummer = evalSysAForecastPowerSummerMapper.selectByTimeRange(startTime, endTime);
                    List<EvalSysBForecastPowerSummer> sysBSummer = evalSysBForecastPowerSummerMapper.selectByTimeRange(startTime, endTime);
                    chartData = mergeForecastData(sysASummer, sysBSummer, "summer");
                    break;
                case "autumn":
                    List<EvalSysAForecastPowerAutumn> sysAAutumn = evalSysAForecastPowerAutumnMapper.selectByTimeRange(startTime, endTime);
                    List<EvalSysBForecastPowerAutumn> sysBAutumn = evalSysBForecastPowerAutumnMapper.selectByTimeRange(startTime, endTime);
                    chartData = mergeForecastData(sysAAutumn, sysBAutumn, "autumn");
                    break;
                case "winter":
                    List<EvalSysAForecastPowerWinter> sysAWinter = evalSysAForecastPowerWinterMapper.selectByTimeRange(startTime, endTime);
                    List<EvalSysBForecastPowerWinter> sysBWinter = evalSysBForecastPowerWinterMapper.selectByTimeRange(startTime, endTime);
                    chartData = mergeForecastData(sysAWinter, sysBWinter, "winter");
                    break;
                default:
                    result.put("success", false);
                    result.put("message", "不支持的季节：" + season);
                    return result;
            }
            
            result.put("success", true);
            result.put("data", chartData);
            result.put("message", "查询成功");
            result.put("total", chartData.size());
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "查询失败：" + e.getMessage());
            e.printStackTrace();
        }
        
        return result;
    }
    
    /**
     * 合并系统A和系统B的预测功率数据
     */
    private List<Map<String, Object>> mergeForecastData(List<?> sysAData, List<?> sysBData, String season) {
        List<Map<String, Object>> chartData = new java.util.ArrayList<>();
        
        // 添加系统A数据
        for (Object obj : sysAData) {
            Map<String, Object> item = new HashMap<>();
            LocalDateTime time = null;
            Double powerValue = null;
            
            if (obj instanceof EvalSysAForecastPowerSpring) {
                EvalSysAForecastPowerSpring data = (EvalSysAForecastPowerSpring) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            } else if (obj instanceof EvalSysAForecastPowerSummer) {
                EvalSysAForecastPowerSummer data = (EvalSysAForecastPowerSummer) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            } else if (obj instanceof EvalSysAForecastPowerAutumn) {
                EvalSysAForecastPowerAutumn data = (EvalSysAForecastPowerAutumn) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            } else if (obj instanceof EvalSysAForecastPowerWinter) {
                EvalSysAForecastPowerWinter data = (EvalSysAForecastPowerWinter) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            }
            
            item.put("time", time);
            item.put("nbq1P", powerValue);
            item.put("nbq2P", null);
            chartData.add(item);
        }
        
        // 添加系统B数据（合并到相同时间点）
        for (Object obj : sysBData) {
            LocalDateTime time = null;
            Double powerValue = null;
            
            if (obj instanceof EvalSysBForecastPowerSpring) {
                EvalSysBForecastPowerSpring data = (EvalSysBForecastPowerSpring) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            } else if (obj instanceof EvalSysBForecastPowerSummer) {
                EvalSysBForecastPowerSummer data = (EvalSysBForecastPowerSummer) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            } else if (obj instanceof EvalSysBForecastPowerAutumn) {
                EvalSysBForecastPowerAutumn data = (EvalSysBForecastPowerAutumn) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            } else if (obj instanceof EvalSysBForecastPowerWinter) {
                EvalSysBForecastPowerWinter data = (EvalSysBForecastPowerWinter) obj;
                time = data.getDataTime();
                powerValue = data.getPowervalueAsDouble();
            }
            
            boolean found = false;
            for (Map<String, Object> item : chartData) {
                if (item.get("time").equals(time)) {
                    item.put("nbq2P", powerValue);
                    found = true;
                    break;
                }
            }
            
            if (!found) {
                Map<String, Object> item = new HashMap<>();
                item.put("time", time);
                item.put("nbq1P", null);
                item.put("nbq2P", powerValue);
                chartData.add(item);
            }
        }
        
        return chartData;
    }
    
    /**
     * 查询实测气象数据
     */
    private Map<String, Object> queryMeasureWeather(String season, LocalDateTime startTime, LocalDateTime endTime) {
        Map<String, Object> result = new HashMap<>();
        
        try {
            List<?> dataList = null;
            
            switch (season) {
                case "spring":
                    dataList = evalMeasureWeatherSpringMapper.selectByTimeRange(startTime, endTime);
                    break;
                case "summer":
                    dataList = evalMeasureWeatherSummerMapper.selectByTimeRange(startTime, endTime);
                    break;
                case "autumn":
                    dataList = evalMeasureWeatherAutumnMapper.selectByTimeRange(startTime, endTime);
                    break;
                case "winter":
                    dataList = evalMeasureWeatherWinterMapper.selectByTimeRange(startTime, endTime);
                    break;
                default:
                    result.put("success", false);
                    result.put("message", "不支持的季节：" + season);
                    return result;
            }
            
            List<Map<String, Object>> chartData = dataList.stream().map(data -> {
                Map<String, Object> item = new HashMap<>();
                if (data instanceof EvalMeasureWeatherSpring) {
                    EvalMeasureWeatherSpring d = (EvalMeasureWeatherSpring) data;
                    item.put("time", d.getCurtime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                } else if (data instanceof EvalMeasureWeatherSummer) {
                    EvalMeasureWeatherSummer d = (EvalMeasureWeatherSummer) data;
                    item.put("time", d.getCurtime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                } else if (data instanceof EvalMeasureWeatherAutumn) {
                    EvalMeasureWeatherAutumn d = (EvalMeasureWeatherAutumn) data;
                    item.put("time", d.getCurtime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                } else if (data instanceof EvalMeasureWeatherWinter) {
                    EvalMeasureWeatherWinter d = (EvalMeasureWeatherWinter) data;
                    item.put("time", d.getCurtime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                }
                return item;
            }).collect(Collectors.toList());
            
            result.put("success", true);
            result.put("data", chartData);
            result.put("message", "查询成功");
            result.put("total", chartData.size());
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "查询失败：" + e.getMessage());
            e.printStackTrace();
        }
        
        return result;
    }
    
    /**
     * 查询预测气象数据
     */
    private Map<String, Object> queryForecastWeather(String season, LocalDateTime startTime, LocalDateTime endTime) {
        Map<String, Object> result = new HashMap<>();
        
        try {
            List<?> dataList = null;
            
            switch (season) {
                case "spring":
                    dataList = evalForecastWeatherSpringMapper.selectByTimeRange(startTime, endTime);
                    break;
                case "summer":
                    dataList = evalForecastWeatherSummerMapper.selectByTimeRange(startTime, endTime);
                    break;
                case "autumn":
                    dataList = evalForecastWeatherAutumnMapper.selectByTimeRange(startTime, endTime);
                    break;
                case "winter":
                    dataList = evalForecastWeatherWinterMapper.selectByTimeRange(startTime, endTime);
                    break;
                default:
                    result.put("success", false);
                    result.put("message", "不支持的季节：" + season);
                    return result;
            }
            
            List<Map<String, Object>> chartData = dataList.stream().map(data -> {
                Map<String, Object> item = new HashMap<>();
                if (data instanceof EvalForecastWeatherSpring) {
                    EvalForecastWeatherSpring d = (EvalForecastWeatherSpring) data;
                    item.put("time", d.getDataTime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                } else if (data instanceof EvalForecastWeatherSummer) {
                    EvalForecastWeatherSummer d = (EvalForecastWeatherSummer) data;
                    item.put("time", d.getDataTime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                } else if (data instanceof EvalForecastWeatherAutumn) {
                    EvalForecastWeatherAutumn d = (EvalForecastWeatherAutumn) data;
                    item.put("time", d.getDataTime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                } else if (data instanceof EvalForecastWeatherWinter) {
                    EvalForecastWeatherWinter d = (EvalForecastWeatherWinter) data;
                    item.put("time", d.getDataTime());
                    item.put("temperature", d.getTemperatureAsDouble());
                    item.put("radiation", d.getRadiationAsDouble());
                    item.put("windspeed", d.getWindspeedAsDouble());
                    item.put("humidity", d.getHumidityAsDouble());
                }
                return item;
            }).collect(Collectors.toList());
            
            result.put("success", true);
            result.put("data", chartData);
            result.put("message", "查询成功");
            result.put("total", chartData.size());
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "查询失败：" + e.getMessage());
            e.printStackTrace();
        }
        
        return result;
    }
    
    /**
     * 查询评估数据
     */
    @GetMapping("/evaluate")
    public Map<String, Object> queryEvaluateData(
            @RequestParam String season,
            @RequestParam String compareSystem,
            @RequestParam(required = false) String evaluateStandard
    ) {
        Map<String, Object> result = new HashMap<>();
        
        try {
            List<Map<String, Object>> evaluateData = new java.util.ArrayList<>();
            
            // 查询系统A数据
            if ("ab".equals(compareSystem) || "a".equals(compareSystem)) {
                List<?> sysAData = querySysAEvaluateData(season);
                for (Object obj : sysAData) {
                    Map<String, Object> item = convertEvaluateData(obj, "系统A", season);
                    evaluateData.add(item);
                }
            }
            
            // 查询系统B数据
            if ("ab".equals(compareSystem) || "b".equals(compareSystem)) {
                List<?> sysBData = querySysBEvaluateData(season);
                for (Object obj : sysBData) {
                    Map<String, Object> item = convertEvaluateData(obj, "系统B", season);
                    evaluateData.add(item);
                }
            }
            
            result.put("success", true);
            result.put("data", evaluateData);
            result.put("message", "查询成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "查询失败：" + e.getMessage());
            e.printStackTrace();
        }
        
        return result;
    }
    
    /**
     * 查询系统A评估数据
     */
    private List<?> querySysAEvaluateData(String season) {
        switch (season) {
            case "spring":
                return evalSysAEvaluatePowerSpringMapper.selectAll();
            case "summer":
                return evalSysAEvaluatePowerSummerMapper.selectAll();
            case "autumn":
                return evalSysAEvaluatePowerAutumnMapper.selectAll();
            case "winter":
                return evalSysAEvaluatePowerWinterMapper.selectAll();
            default:
                return new java.util.ArrayList<>();
        }
    }
    
    /**
     * 查询系统B评估数据
     */
    private List<?> querySysBEvaluateData(String season) {
        switch (season) {
            case "spring":
                return evalSysBEvaluatePowerSpringMapper.selectAll();
            case "summer":
                return evalSysBEvaluatePowerSummerMapper.selectAll();
            case "autumn":
                return evalSysBEvaluatePowerAutumnMapper.selectAll();
            case "winter":
                return evalSysBEvaluatePowerWinterMapper.selectAll();
            default:
                return new java.util.ArrayList<>();
        }
    }
    
    /**
     * 转换评估数据为Map格式
     */
    private Map<String, Object> convertEvaluateData(Object obj, String systemName, String season) {
        Map<String, Object> item = new HashMap<>();
        item.put("system_id", systemName);
        item.put("season", getSeasonName(season));
        
        // 使用反射获取字段值（简化处理）
        try {
            java.lang.reflect.Method[] methods = obj.getClass().getMethods();
            for (java.lang.reflect.Method method : methods) {
                String methodName = method.getName();
                if (methodName.startsWith("get") && !methodName.equals("getClass")) {
                    String fieldName = methodName.substring(3);
                    fieldName = fieldName.substring(0, 1).toLowerCase() + fieldName.substring(1);
                    
                    // 转换为下划线命名
                    fieldName = fieldName.replaceAll("([A-Z])", "_$1").toLowerCase();
                    
                    Object value = method.invoke(obj);
                    item.put(fieldName, value);
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        
        return item;
    }
    
    /**
     * 获取季节中文名称
     */
    private String getSeasonName(String season) {
        switch (season) {
            case "spring": return "春季";
            case "summer": return "夏季";
            case "autumn": return "秋季";
            case "winter": return "冬季";
            default: return season;
        }
    }
}
