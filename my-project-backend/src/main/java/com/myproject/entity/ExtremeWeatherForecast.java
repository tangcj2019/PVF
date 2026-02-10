package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@TableName("extreme_weather_forecast")
public class ExtremeWeatherForecast {
    @TableId(type = IdType.AUTO)
    private Integer id;
    
    @TableField("forecast_time")
    private LocalDateTime forecastTime;
    
    @TableField("data_time")
    private LocalDateTime dataTime;
    
    @TableField("station_id")
    private String stationId;
    
    // 预测气象数据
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
    
    // 极端天气预测概率
    @TableField("typhoon_probability")
    private String typhoonProbabilityStr;
    
    @TableField("heavy_snow_probability")
    private String heavySnowProbabilityStr;
    
    @TableField("heavy_rain_probability")
    private String heavyRainProbabilityStr;
    
    @TableField("sandstorm_probability")
    private String sandstormProbabilityStr;
    
    @TableField("high_temp_probability")
    private String highTempProbabilityStr;
    
    @TableField("thunderstorm_probability")
    private String thunderstormProbabilityStr;
    
    @TableField("haze_probability")
    private String hazeProbabilityStr;
    
    @TableField("low_visibility_probability")
    private String lowVisibilityProbabilityStr;
    
    // 预测结果
    @TableField("predicted_weather_type")
    private String predictedWeatherType;
    
    @TableField("predicted_weather_level")
    private String predictedWeatherLevel;
    
    @TableField("predicted_power_impact")
    private String predictedPowerImpactStr;
    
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
    
    public Double getTyphoonProbability() {
        return parseDouble(typhoonProbabilityStr);
    }
    
    public Double getHeavySnowProbability() {
        return parseDouble(heavySnowProbabilityStr);
    }
    
    public Double getHeavyRainProbability() {
        return parseDouble(heavyRainProbabilityStr);
    }
    
    public Double getSandstormProbability() {
        return parseDouble(sandstormProbabilityStr);
    }
    
    public Double getHighTempProbability() {
        return parseDouble(highTempProbabilityStr);
    }
    
    public Double getThunderstormProbability() {
        return parseDouble(thunderstormProbabilityStr);
    }
    
    public Double getHazeProbability() {
        return parseDouble(hazeProbabilityStr);
    }
    
    public Double getLowVisibilityProbability() {
        return parseDouble(lowVisibilityProbabilityStr);
    }
    
    public Double getPredictedPowerImpact() {
        return parseDouble(predictedPowerImpactStr);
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
