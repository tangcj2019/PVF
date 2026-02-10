package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import java.time.LocalDateTime;

/**
 * 春季实测功率表
 * 表名：eval_measure_power_spring_0211_0531
 * 时间范围：2015-02-11 ~ 2015-05-31
 */
@Data
@TableName("eval_measure_power_spring_0211_0531")
public class EvalMeasurePowerSpring {
    
    @TableId(type = IdType.AUTO)
    private Integer id;
    
    @TableField("curtime")
    private LocalDateTime curtime;
    
    @TableField("total_p")
    private String totalP;
    
    @TableField("total_e")
    private String totalE;
    
    @TableField("total_kjrl")
    private String totalKjrl;
    
    @TableField("NBQ1_test_total_e")
    private String nbq1TestTotalE;
    
    @TableField("NBQ1_test_total_kjrl")
    private String nbq1TestTotalKjrl;
    
    @TableField("NBQ1_test_total_p")
    private String nbq1TestTotalP;
    
    @TableField("NBQ2_test_total_e")
    private String nbq2TestTotalE;
    
    @TableField("NBQ2_test_total_kjrl")
    private String nbq2TestTotalKjrl;
    
    @TableField("NBQ2_test_total_p")
    private String nbq2TestTotalP;
    
    @TableField("station_id")
    private String stationId;
    
    // 数据转换方法
    public Double getTotalPAsDouble() {
        try {
            return totalP != null ? Double.parseDouble(totalP) : null;
        } catch (NumberFormatException e) {
            return null;
        }
    }
    
    public Double getTotalEAsDouble() {
        try {
            return totalE != null ? Double.parseDouble(totalE) : null;
        } catch (NumberFormatException e) {
            return null;
        }
    }
    
    public Double getNbq1TestTotalPAsDouble() {
        try {
            return nbq1TestTotalP != null ? Double.parseDouble(nbq1TestTotalP) : null;
        } catch (NumberFormatException e) {
            return null;
        }
    }
    
    public Double getNbq2TestTotalPAsDouble() {
        try {
            return nbq2TestTotalP != null ? Double.parseDouble(nbq2TestTotalP) : null;
        } catch (NumberFormatException e) {
            return null;
        }
    }
}
