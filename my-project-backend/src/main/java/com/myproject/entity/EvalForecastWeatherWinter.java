package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("eval_forecast_weather_winter_1126_0210")
public class EvalForecastWeatherWinter {
    @TableId(type = IdType.AUTO)
    private Integer id;
    @TableField("forecast_time")
    private LocalDateTime forecastTime;
    @TableField("data_time")
    private LocalDateTime dataTime;
    @TableField("temperature")
    private String temperature;
    @TableField("radiation")
    private String radiation;
    @TableField("windspeed")
    private String windspeed;
    @TableField("humidity")
    private String humidity;
    
    public Double getTemperatureAsDouble() {
        try { return temperature != null ? Double.parseDouble(temperature) : null; } catch (Exception e) { return null; }
    }
    public Double getRadiationAsDouble() {
        try { return radiation != null ? Double.parseDouble(radiation) : null; } catch (Exception e) { return null; }
    }
    public Double getWindspeedAsDouble() {
        try { return windspeed != null ? Double.parseDouble(windspeed) : null; } catch (Exception e) { return null; }
    }
    public Double getHumidityAsDouble() {
        try { return humidity != null ? Double.parseDouble(humidity) : null; } catch (Exception e) { return null; }
    }
}
