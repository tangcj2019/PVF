package com.myproject.entity;

import java.time.LocalDateTime;

/**
 * 计算参数实体类
 * 对应数据库表：front_cal_paras
 */
public class CalcParas {
    private Integer id;
    private LocalDateTime curtime;
    private String stationId;                    // 电站ID
    
    // 辐照度计算参数
    private String calIllMPhi;                    // 经度φ
    private String calIllMPvmoduleBeta;          // 组件倾斜角β
    private String calIllMPvmoduleGamma;         // 组件方位角γ
    private String calIllMH;                     // 太阳高度角h
    private String calIllMGamma;                 // 方位角γ
    private String calIllMThetaZ;                // 太阳天顶角θz
    private String calIllMTheta;                 // 入射角Θ
    private String calIllMDelta;                 // 太阳赤纬角δ
    private String calIllMOmega;                 // 时角ω
    private String calIllMDayyear;               // 年积日
    private String calIllMAi;                    // 系数ai
    private String calIllMBif;                   // 系数bif
    private String calIllMHi;                    // 系数Hi
    private String calIllMA;                     // 系数a
    private String calIllMB;                     // 系数b
    private String calIllMC;                     // 系数c
    private String calIllMFn1;                   // 函数参数fn_1
    private String calIllMFn2;                   // 函数参数fn_2
    private String calIllMFn3;                   // 函数参数fn_3
    private String calIllType;                   // 计算类型
    
    // 功率计算参数
    private String calPowerDefaultIniMCount;     // 组件数量
    private String calPowerDefaultAgingLoss;     // 老化损失
    private String calPowerDefaultMismatchLoss;  // 失配损失
    private String calPowerDefaultDustLoss;      // 灰尘损失
    private String calPowerDefaultLineLoss;      // 线路损失
    private String calPowerDefaultStationLoss;   // 电站损失
    private String calPowerDefaultIniFN1;        // 函数参数f_n1
    private String calPowerDefaultIniFN2;        // 函数参数f_n2
    private String calPowerDefaultIniFN3;        // 函数参数f_n3
    private String calPowerDefaultIniFA;         // 函数参数f_A
    private String calPowerDefaultIniFTa;        // 函数参数f_Ta
    private String calPowerDefaultIniFTw;        // 函数参数f_Tw
    
    // 地理和其他参数
    private String geographicLongitude;          // 地理经度
    private String coefficientA;                 // 系数A
    private String irradianceUtilization;        // 辐照度利用率
    private String ratedPower;                   // 额定功率
    private String componentCount;               // 组件数量
    private String inverterEfficiency;           // 逆变器效率

    // Getters and Setters
    public Integer getId() {
        return id;
    }

    public void setId(Integer id) {
        this.id = id;
    }

    public LocalDateTime getCurtime() {
        return curtime;
    }

    public void setCurtime(LocalDateTime curtime) {
        this.curtime = curtime;
    }

    public String getStationId() {
        return stationId;
    }

    public void setStationId(String stationId) {
        this.stationId = stationId;
    }

    public String getCalIllMPhi() {
        return calIllMPhi;
    }

    public void setCalIllMPhi(String calIllMPhi) {
        this.calIllMPhi = calIllMPhi;
    }

    public String getCalIllMPvmoduleBeta() {
        return calIllMPvmoduleBeta;
    }

    public void setCalIllMPvmoduleBeta(String calIllMPvmoduleBeta) {
        this.calIllMPvmoduleBeta = calIllMPvmoduleBeta;
    }

    public String getCalIllMPvmoduleGamma() {
        return calIllMPvmoduleGamma;
    }

    public void setCalIllMPvmoduleGamma(String calIllMPvmoduleGamma) {
        this.calIllMPvmoduleGamma = calIllMPvmoduleGamma;
    }

    public String getCalIllMH() {
        return calIllMH;
    }

    public void setCalIllMH(String calIllMH) {
        this.calIllMH = calIllMH;
    }

    public String getCalIllMGamma() {
        return calIllMGamma;
    }

    public void setCalIllMGamma(String calIllMGamma) {
        this.calIllMGamma = calIllMGamma;
    }

    public String getCalIllMThetaZ() {
        return calIllMThetaZ;
    }

    public void setCalIllMThetaZ(String calIllMThetaZ) {
        this.calIllMThetaZ = calIllMThetaZ;
    }

    public String getCalIllMTheta() {
        return calIllMTheta;
    }

    public void setCalIllMTheta(String calIllMTheta) {
        this.calIllMTheta = calIllMTheta;
    }

    public String getCalIllMDelta() {
        return calIllMDelta;
    }

    public void setCalIllMDelta(String calIllMDelta) {
        this.calIllMDelta = calIllMDelta;
    }

    public String getCalIllMOmega() {
        return calIllMOmega;
    }

    public void setCalIllMOmega(String calIllMOmega) {
        this.calIllMOmega = calIllMOmega;
    }

    public String getCalIllMDayyear() {
        return calIllMDayyear;
    }

    public void setCalIllMDayyear(String calIllMDayyear) {
        this.calIllMDayyear = calIllMDayyear;
    }

    public String getCalIllMAi() {
        return calIllMAi;
    }

    public void setCalIllMAi(String calIllMAi) {
        this.calIllMAi = calIllMAi;
    }

    public String getCalIllMBif() {
        return calIllMBif;
    }

    public void setCalIllMBif(String calIllMBif) {
        this.calIllMBif = calIllMBif;
    }

    public String getCalIllMHi() {
        return calIllMHi;
    }

    public void setCalIllMHi(String calIllMHi) {
        this.calIllMHi = calIllMHi;
    }

    public String getCalIllMA() {
        return calIllMA;
    }

    public void setCalIllMA(String calIllMA) {
        this.calIllMA = calIllMA;
    }

    public String getCalIllMB() {
        return calIllMB;
    }

    public void setCalIllMB(String calIllMB) {
        this.calIllMB = calIllMB;
    }

    public String getCalIllMC() {
        return calIllMC;
    }

    public void setCalIllMC(String calIllMC) {
        this.calIllMC = calIllMC;
    }

    public String getCalIllMFn1() {
        return calIllMFn1;
    }

    public void setCalIllMFn1(String calIllMFn1) {
        this.calIllMFn1 = calIllMFn1;
    }

    public String getCalIllMFn2() {
        return calIllMFn2;
    }

    public void setCalIllMFn2(String calIllMFn2) {
        this.calIllMFn2 = calIllMFn2;
    }

    public String getCalIllMFn3() {
        return calIllMFn3;
    }

    public void setCalIllMFn3(String calIllMFn3) {
        this.calIllMFn3 = calIllMFn3;
    }

    public String getCalIllType() {
        return calIllType;
    }

    public void setCalIllType(String calIllType) {
        this.calIllType = calIllType;
    }

    public String getCalPowerDefaultIniMCount() {
        return calPowerDefaultIniMCount;
    }

    public void setCalPowerDefaultIniMCount(String calPowerDefaultIniMCount) {
        this.calPowerDefaultIniMCount = calPowerDefaultIniMCount;
    }

    public String getCalPowerDefaultAgingLoss() {
        return calPowerDefaultAgingLoss;
    }

    public void setCalPowerDefaultAgingLoss(String calPowerDefaultAgingLoss) {
        this.calPowerDefaultAgingLoss = calPowerDefaultAgingLoss;
    }

    public String getCalPowerDefaultMismatchLoss() {
        return calPowerDefaultMismatchLoss;
    }

    public void setCalPowerDefaultMismatchLoss(String calPowerDefaultMismatchLoss) {
        this.calPowerDefaultMismatchLoss = calPowerDefaultMismatchLoss;
    }

    public String getCalPowerDefaultDustLoss() {
        return calPowerDefaultDustLoss;
    }

    public void setCalPowerDefaultDustLoss(String calPowerDefaultDustLoss) {
        this.calPowerDefaultDustLoss = calPowerDefaultDustLoss;
    }

    public String getCalPowerDefaultLineLoss() {
        return calPowerDefaultLineLoss;
    }

    public void setCalPowerDefaultLineLoss(String calPowerDefaultLineLoss) {
        this.calPowerDefaultLineLoss = calPowerDefaultLineLoss;
    }

    public String getCalPowerDefaultStationLoss() {
        return calPowerDefaultStationLoss;
    }

    public void setCalPowerDefaultStationLoss(String calPowerDefaultStationLoss) {
        this.calPowerDefaultStationLoss = calPowerDefaultStationLoss;
    }

    public String getCalPowerDefaultIniFN1() {
        return calPowerDefaultIniFN1;
    }

    public void setCalPowerDefaultIniFN1(String calPowerDefaultIniFN1) {
        this.calPowerDefaultIniFN1 = calPowerDefaultIniFN1;
    }

    public String getCalPowerDefaultIniFN2() {
        return calPowerDefaultIniFN2;
    }

    public void setCalPowerDefaultIniFN2(String calPowerDefaultIniFN2) {
        this.calPowerDefaultIniFN2 = calPowerDefaultIniFN2;
    }

    public String getCalPowerDefaultIniFN3() {
        return calPowerDefaultIniFN3;
    }

    public void setCalPowerDefaultIniFN3(String calPowerDefaultIniFN3) {
        this.calPowerDefaultIniFN3 = calPowerDefaultIniFN3;
    }

    public String getCalPowerDefaultIniFA() {
        return calPowerDefaultIniFA;
    }

    public void setCalPowerDefaultIniFA(String calPowerDefaultIniFA) {
        this.calPowerDefaultIniFA = calPowerDefaultIniFA;
    }

    public String getCalPowerDefaultIniFTa() {
        return calPowerDefaultIniFTa;
    }

    public void setCalPowerDefaultIniFTa(String calPowerDefaultIniFTa) {
        this.calPowerDefaultIniFTa = calPowerDefaultIniFTa;
    }

    public String getCalPowerDefaultIniFTw() {
        return calPowerDefaultIniFTw;
    }

    public void setCalPowerDefaultIniFTw(String calPowerDefaultIniFTw) {
        this.calPowerDefaultIniFTw = calPowerDefaultIniFTw;
    }

    public String getGeographicLongitude() {
        return geographicLongitude;
    }

    public void setGeographicLongitude(String geographicLongitude) {
        this.geographicLongitude = geographicLongitude;
    }

    public String getCoefficientA() {
        return coefficientA;
    }

    public void setCoefficientA(String coefficientA) {
        this.coefficientA = coefficientA;
    }

    public String getIrradianceUtilization() {
        return irradianceUtilization;
    }

    public void setIrradianceUtilization(String irradianceUtilization) {
        this.irradianceUtilization = irradianceUtilization;
    }

    public String getRatedPower() {
        return ratedPower;
    }

    public void setRatedPower(String ratedPower) {
        this.ratedPower = ratedPower;
    }

    public String getComponentCount() {
        return componentCount;
    }

    public void setComponentCount(String componentCount) {
        this.componentCount = componentCount;
    }

    public String getInverterEfficiency() {
        return inverterEfficiency;
    }

    public void setInverterEfficiency(String inverterEfficiency) {
        this.inverterEfficiency = inverterEfficiency;
    }
}
