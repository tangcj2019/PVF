package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@TableName("front_measure_weather")
public class FrontMeasureWeather {
    private Integer id;
    private LocalDateTime curtime;
    private String inverterTem;      // 逆变器温度
    private String winddirection;    // 风向
    private String radiation;        // 辐照度
    private String backTem;          // 背板温度
    private String windspeed;        // 风速
    private String temperature;      // 温度（注意：数据库字段是Temperature，大写T）
    private String humidity;         // 湿度
    private String airpressure;      // 气压
    private String rainfall;         // 降雨量
    private String scatter;          // 散射
    private String radiationFz;      // 辐照度分组
    private String stationId;


    private BigDecimal rainFall;

    private String dataModificationRecord;
    private String dataQualified;

    // 为了兼容前端，添加getter方法
    public Double getIrradiance() {
        return radiation != null && !radiation.isEmpty() ? Double.parseDouble(radiation) : null;
    }
    
    public Double getScatter() {
        return scatter != null && !scatter.isEmpty() ? Double.parseDouble(scatter) : null;
    }
    
    public Double getTemperature() {
        return temperature != null && !temperature.isEmpty() ? Double.parseDouble(temperature) : null;
    }
    
    public Double getPressure() {
        return airpressure != null && !airpressure.isEmpty() ? Double.parseDouble(airpressure) : null;
    }
    
    public Double getHumidity() {
        return humidity != null && !humidity.isEmpty() ? Double.parseDouble(humidity) : null;
    }
    
    public Double getWindDirection() {
        return winddirection != null && !winddirection.isEmpty() ? Double.parseDouble(winddirection) : null;
    }
    
    public Double getWindSpeed() {
        return windspeed != null && !windspeed.isEmpty() ? Double.parseDouble(windspeed) : null;
    }
    
    public Double getCloudCover() {
        // 数据库中没有云量字段，返回null
        return null;
    }
}
