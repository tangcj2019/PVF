package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@TableName("front_forecast_ultrashortpower")
public class FrontForecastUltrashortpower {
    private Integer id;
    private LocalDateTime forecastTime;
    private LocalDateTime dataTime;
    private String valuename;
    
    @TableField("powervalue")
    private String powervalue;              // 数据库字段，varchar类型
    
    private String powervalueLowerlimit;    // 下限
    private String powervalueUpperlimit;    // 上限
    private String stationId;
    private String dataModificationRecord;
    private String dataQualified;

    // 业务方法：返回Double类型的预测功率值
    public Double getForecastPower() {
        try {
            return powervalue != null && !powervalue.isEmpty() ? Double.parseDouble(powervalue) : null;
        } catch (NumberFormatException e) {
            return null;
        }
    }
    
    public void setForecastPower(Double value) {
        this.powervalue = value != null ? String.valueOf(value) : null;
    }
}
