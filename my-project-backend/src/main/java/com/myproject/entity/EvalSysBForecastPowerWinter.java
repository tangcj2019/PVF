package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("eval_sysB_forecast_power_winter_1126_0210")
public class EvalSysBForecastPowerWinter {
    @TableId(type = IdType.AUTO)
    private Integer id;
    @TableField("forecast_time")
    private LocalDateTime forecastTime;
    @TableField("data_time")
    private LocalDateTime dataTime;
    @TableField("powervalue")
    private String powervalue;
    
    public Double getPowervalueAsDouble() {
        try { return powervalue != null ? Double.parseDouble(powervalue) : null; } catch (Exception e) { return null; }
    }
}
