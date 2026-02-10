package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("eval_measure_weather_spring_0211_0531")
public class EvalMeasureWeatherSpring {
    @TableId(type = IdType.AUTO)
    private Integer id;
    @TableField("curtime")
    private LocalDateTime curtime;
    @TableField("Temperature")
    private String temperature;
    @TableField("radiation")
    private String radiation;
    @TableField("windspeed")
    private String windspeed;
    @TableField("humidity")
    private String humidity;
    @TableField("station_id")
    private String stationId;
    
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
