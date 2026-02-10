package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@TableName("extreme_weather_measure")
public class ExtremeWeatherMeasure {
    @TableId(type = IdType.AUTO)
    private Integer id;
    
    private LocalDateTime curtime;
    
    @TableField("station_id")
    private String stationId;
    
    // 基础气象数据 - 数据库中是decimal类型，但读取为String更安全
    @TableField("temperature")
    private String temperatureStr;
    
    @TableField("humidity")
    private String humidityStr;
    
    @TableField("windspeed")
    private String windspeedStr;
    
    @TableField("winddirection")
    private String winddirectionStr;
    
    @TableField("airpressure")
    private String airpressureStr;
    
    @TableField("rainfall")
    private String rainfallStr;
    
    @TableField("visibility")
    private String visibilityStr;
    
    @TableField("pm25")
    private String pm25Str;
    
    @TableField("pm10")
    private String pm10Str;
    
    @TableField("snow_depth")
    private String snowDepthStr;
    
    @TableField("lightning_count")
    private Integer lightningCount;
    
    // 极端天气判定标准和状态
    @TableField("is_typhoon")
    private Boolean isTyphoon;
    
    @TableField("is_heavy_snow")
    private Boolean isHeavySnow;
    
    @TableField("is_heavy_rain")
    private Boolean isHeavyRain;
    
    @TableField("is_sandstorm")
    private Boolean isSandstorm;
    
    @TableField("is_high_temp")
    private Boolean isHighTemp;
    
    @TableField("is_thunderstorm")
    private Boolean isThunderstorm;
    
    @TableField("is_haze")
    private Boolean isHaze;
    
    @TableField("is_low_visibility")
    private Boolean isLowVisibility;
    
    // 极端天气等级
    @TableField("weather_level")
    private String weatherLevel;
    
    @TableField("weather_type")
    private String weatherType;
    
    @TableField("weather_description")
    private String weatherDescription;
    
    // 对光伏发电的影响评估
    @TableField("power_impact_level")
    private String powerImpactLevel;
    
    @TableField("estimated_power_loss")
    private String estimatedPowerLossStr;
    
    // Getter methods for converting String to Double
    public Double getTemperature() {
        return parseDouble(temperatureStr);
    }
    
    public Double getHumidity() {
        return parseDouble(humidityStr);
    }
    
    public Double getWindspeed() {
        return parseDouble(windspeedStr);
    }
    
    public Double getWinddirection() {
        return parseDouble(winddirectionStr);
    }
    
    public Double getAirpressure() {
        return parseDouble(airpressureStr);
    }
    
    public Double getRainfall() {
        return parseDouble(rainfallStr);
    }
    
    public Double getVisibility() {
        return parseDouble(visibilityStr);
    }
    
    public Double getPm25() {
        return parseDouble(pm25Str);
    }
    
    public Double getPm10() {
        return parseDouble(pm10Str);
    }
    
    public Double getSnowDepth() {
        return parseDouble(snowDepthStr);
    }
    
    public Double getEstimatedPowerLoss() {
        return parseDouble(estimatedPowerLossStr);
    }
    
    private Double parseDouble(String value) {
        if (value == null || value.trim().isEmpty()) {
            return null;
        }
        try {
            return Double.parseDouble(value);
        } catch (NumberFormatException e) {
            return null;
        }
    }
}
