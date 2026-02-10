package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("eval_sysA_forecast_power_spring_0211_0531")
public class EvalSysAForecastPowerSpring {
    @TableId(type = IdType.AUTO)
    private Integer id;
    @TableField("forecast_time")
    private LocalDateTime forecastTime;
    @TableField("data_time")
    private LocalDateTime dataTime;
    @TableField("valuename")
    private String valuename;
    @TableField("powervalue")
    private String powervalue;
    @TableField("station_id")
    private String stationId;
    @TableField("system_id")
    private String systemId;
    
    public Double getPowervalueAsDouble() {
        try { return powervalue != null ? Double.parseDouble(powervalue) : null; } catch (Exception e) { return null; }
    }
}
