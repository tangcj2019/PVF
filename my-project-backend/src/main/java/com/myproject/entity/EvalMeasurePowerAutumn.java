package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("eval_measure_power_autumn_0902_1125")
public class EvalMeasurePowerAutumn {
    @TableId(type = IdType.AUTO)
    private Integer id;
    @TableField("curtime")
    private LocalDateTime curtime;
    @TableField("total_p")
    private String totalP;
    @TableField("NBQ1_test_total_p")
    private String nbq1TestTotalP;
    @TableField("NBQ2_test_total_p")
    private String nbq2TestTotalP;
    @TableField("station_id")
    private String stationId;
    
    public Double getTotalPAsDouble() {
        try { return totalP != null ? Double.parseDouble(totalP) : null; } catch (Exception e) { return null; }
    }
    public Double getNbq1TestTotalPAsDouble() {
        try { return nbq1TestTotalP != null ? Double.parseDouble(nbq1TestTotalP) : null; } catch (Exception e) { return null; }
    }
    public Double getNbq2TestTotalPAsDouble() {
        try { return nbq2TestTotalP != null ? Double.parseDouble(nbq2TestTotalP) : null; } catch (Exception e) { return null; }
    }
}
