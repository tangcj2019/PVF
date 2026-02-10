package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@TableName("front_measure_power")
public class FrontMeasurePower {
    private Integer id;
    private LocalDateTime curtime;
    
    @TableField("total_p")
    private String totalPStr;       // 数据库字段，varchar类型
    
    private String totalE;
    private String totalKjrl;
    private String nbq1TestTotalE;

    private String nbq1TestTotalKjrl;

    private String nbq1TestTotalP;

    private String nbq2TestTotalE;

    private String nbq2TestTotalKjrl;

    private String nbq2TestTotalP;

    private String stationId;
    private String dataModificationRecord;
    private String dataQualified;
    
    // 业务方法：返回Double类型的功率值
    public Double getTotalP() {
        try {
            return totalPStr != null && !totalPStr.isEmpty() ? Double.parseDouble(totalPStr) : null;
        } catch (NumberFormatException e) {
            return null;
        }
    }
    
    public void setTotalP(Double value) {
        this.totalPStr = value != null ? String.valueOf(value) : null;
    }
}
