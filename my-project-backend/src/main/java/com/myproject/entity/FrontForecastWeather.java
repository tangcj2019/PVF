package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@TableName("front_forecast_weather")
public class FrontForecastWeather {
    private Integer id;
    private LocalDateTime forecastTime;
    private LocalDateTime dataTime;
    private String temperature;         // 温度
    private String inverterTem;         // 逆变器温度
    private String airpressure;         // 气压
    private String humidity;            // 湿度
    private String winddirection;       // 风向
    private String windspeed;           // 风速
    private String rainfall;            // 降雨量
    private String cloudcover;          // 云量
    private String radiation;           // 辐照度
    private String radiationCoe1;       // 辐照系数1
    private String weatherCoe1;         // 天气系数1
    private String modelCoe1;           // 模型系数1
    private String inuseCapacity;       // 可用容量
    private String scatter;             // 散射
    private String normalright;         // 法向直射
    private String radiationFz;         // 辐照度分组
    private String stationId;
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
        return cloudcover != null && !cloudcover.isEmpty() ? Double.parseDouble(cloudcover) : null;
    }
}
