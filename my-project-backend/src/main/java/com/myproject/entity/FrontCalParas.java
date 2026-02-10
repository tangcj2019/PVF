package com.myproject.entity;

import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@TableName("front_cal_paras")
public class FrontCalParas {
    @TableId
    private Integer id;
    
    private LocalDateTime curtime;
    
    // 辐照度计算参数
    @TableField("cal_ill_m_φ")
    private String calIllMPhi;
    
    @TableField("cal_ill_m_pvmoduleβ")
    private String calIllMPvmoduleBeta;
    
    @TableField("cal_ill_m_pvmoduleγ")
    private String calIllMPvmoduleGamma;
    
    @TableField("cal_ill_m_h")
    private String calIllMH;
    
    @TableField("cal_ill_m_γ")
    private String calIllMGamma;
    
    @TableField("cal_ill_m_θz")
    private String calIllMThetaZ;
    
    @TableField("cal_ill_m_Θ")
    private String calIllMTheta;
    
    @TableField("cal_ill_m_δ")
    private String calIllMDelta;
    
    @TableField("cal_ill_m_ω")
    private String calIllMOmega;
    
    @TableField("cal_ill_m_dayyear")
    private String calIllMDayyear;
    
    @TableField("cal_ill_m_ai")
    private String calIllMAi;
    
    @TableField("cal_ill_m_bif")
    private String calIllMBif;
    
    @TableField("cal_ill_m_Hi")
    private String calIllMHi;
    
    @TableField("cal_ill_m_a")
    private String calIllMA;
    
    @TableField("cal_ill_m_b")
    private String calIllMB;
    
    @TableField("cal_ill_m_c")
    private String calIllMC;
    
    @TableField("cal_ill_m_fn_1")
    private String calIllMFn1;
    
    @TableField("cal_ill_m_fn_2")
    private String calIllMFn2;
    
    @TableField("cal_ill_m_fn_3")
    private String calIllMFn3;
    
    @TableField("cal_ill_type")
    private String calIllType;
    
    // 功率计算参数
    @TableField("cal_power_DEFAULT_INI_m_count")
    private String calPowerDefaultIniMCount;
    
    @TableField("cal_power_DEFAULT_AGING_LOSS")
    private String calPowerDefaultAgingLoss;
    
    @TableField("cal_power_DEFAULT_MISMATCH_LOSS")
    private String calPowerDefaultMismatchLoss;
    
    @TableField("cal_power_DEFAULT_DUST_LOSS")
    private String calPowerDefaultDustLoss;
    
    @TableField("cal_power_DEFAULT_LINE_LOSS")
    private String calPowerDefaultLineLoss;
    
    @TableField("cal_power_DEFAULT_STATION_LOSS")
    private String calPowerDefaultStationLoss;
    
    @TableField("cal_power_DEFAULT_INI_f_n1")
    private String calPowerDefaultIniFN1;
    
    @TableField("cal_power_DEFAULT_INI_f_n2")
    private String calPowerDefaultIniFN2;
    
    @TableField("cal_power_DEFAULT_INI_f_n3")
    private String calPowerDefaultIniFN3;
    
    @TableField("cal_power_DEFAULT_INI_f_A")
    private String calPowerDefaultIniFa;
    
    @TableField("cal_power_DEFAULT_INI_f_Ta")
    private String calPowerDefaultIniFTa;
    
    @TableField("cal_power_DEFAULT_INI_f_Tw")
    private String calPowerDefaultIniFTw;
    
    // Getter methods for converting String to Double
    public Double getCalIllMPhiValue() {
        return parseDouble(calIllMPhi);
    }
    
    public Double getCalPowerDefaultAgingLossValue() {
        return parseDouble(calPowerDefaultAgingLoss);
    }
    
    public Double getCalPowerDefaultMismatchLossValue() {
        return parseDouble(calPowerDefaultMismatchLoss);
    }
    
    public Double getCalPowerDefaultDustLossValue() {
        return parseDouble(calPowerDefaultDustLoss);
    }
    
    public Double getCalPowerDefaultLineLossValue() {
        return parseDouble(calPowerDefaultLineLoss);
    }
    
    public Double getCalPowerDefaultStationLossValue() {
        return parseDouble(calPowerDefaultStationLoss);
    }
    
    private Double parseDouble(String value) {
        if (value == null || value.trim().isEmpty()) {
            return null;
        }
        try {
            return Double.parseDouble(value);
        } catch (NumberFormatException e) {
            return null;
        }
    }
}
