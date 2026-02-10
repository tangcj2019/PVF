package com.myproject.entity;

import java.time.LocalDateTime;

/**
 * 系统A春季评估功率实体类
 */
public class EvalSysAEvaluatePowerSpring {
    private Integer id;
    private LocalDateTime curtime;
    private String startDatetime;
    private String endDatetime;
    private String completenessRate;
    private String rmseCapacitybased;
    private String rmsePowerbased;
    private String mae;
    private String correlationCoefficient;
    private String accuracyCapacitybased;
    private String accuracyPowerbased;
    private String qualificationRate;
    private String noonpeakAccuracy;
    private String percentile95deviationRate;
    private String annualenergyAccuracy;
    private String reliability;
    private String averageBandwidth;
    private String quantileLoss;
    private String stationId;
    private String systemId;
    private String p90cl;
    private String p95cl;
    private String p80cl;
    private String p85cl;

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

    public String getStartDatetime() {
        return startDatetime;
    }

    public void setStartDatetime(String startDatetime) {
        this.startDatetime = startDatetime;
    }

    public String getEndDatetime() {
        return endDatetime;
    }

    public void setEndDatetime(String endDatetime) {
        this.endDatetime = endDatetime;
    }

    public String getCompletenessRate() {
        return completenessRate;
    }

    public void setCompletenessRate(String completenessRate) {
        this.completenessRate = completenessRate;
    }

    public String getRmseCapacitybased() {
        return rmseCapacitybased;
    }

    public void setRmseCapacitybased(String rmseCapacitybased) {
        this.rmseCapacitybased = rmseCapacitybased;
    }

    public String getRmsePowerbased() {
        return rmsePowerbased;
    }

    public void setRmsePowerbased(String rmsePowerbased) {
        this.rmsePowerbased = rmsePowerbased;
    }

    public String getMae() {
        return mae;
    }

    public void setMae(String mae) {
        this.mae = mae;
    }

    public String getCorrelationCoefficient() {
        return correlationCoefficient;
    }

    public void setCorrelationCoefficient(String correlationCoefficient) {
        this.correlationCoefficient = correlationCoefficient;
    }

    public String getAccuracyCapacitybased() {
        return accuracyCapacitybased;
    }

    public void setAccuracyCapacitybased(String accuracyCapacitybased) {
        this.accuracyCapacitybased = accuracyCapacitybased;
    }

    public String getAccuracyPowerbased() {
        return accuracyPowerbased;
    }

    public void setAccuracyPowerbased(String accuracyPowerbased) {
        this.accuracyPowerbased = accuracyPowerbased;
    }

    public String getQualificationRate() {
        return qualificationRate;
    }

    public void setQualificationRate(String qualificationRate) {
        this.qualificationRate = qualificationRate;
    }

    public String getNoonpeakAccuracy() {
        return noonpeakAccuracy;
    }

    public void setNoonpeakAccuracy(String noonpeakAccuracy) {
        this.noonpeakAccuracy = noonpeakAccuracy;
    }

    public String getPercentile95deviationRate() {
        return percentile95deviationRate;
    }

    public void setPercentile95deviationRate(String percentile95deviationRate) {
        this.percentile95deviationRate = percentile95deviationRate;
    }

    public String getAnnualenergyAccuracy() {
        return annualenergyAccuracy;
    }

    public void setAnnualenergyAccuracy(String annualenergyAccuracy) {
        this.annualenergyAccuracy = annualenergyAccuracy;
    }

    public String getReliability() {
        return reliability;
    }

    public void setReliability(String reliability) {
        this.reliability = reliability;
    }

    public String getAverageBandwidth() {
        return averageBandwidth;
    }

    public void setAverageBandwidth(String averageBandwidth) {
        this.averageBandwidth = averageBandwidth;
    }

    public String getQuantileLoss() {
        return quantileLoss;
    }

    public void setQuantileLoss(String quantileLoss) {
        this.quantileLoss = quantileLoss;
    }

    public String getStationId() {
        return stationId;
    }

    public void setStationId(String stationId) {
        this.stationId = stationId;
    }

    public String getSystemId() {
        return systemId;
    }

    public void setSystemId(String systemId) {
        this.systemId = systemId;
    }

    public String getP90cl() {
        return p90cl;
    }

    public void setP90cl(String p90cl) {
        this.p90cl = p90cl;
    }

    public String getP95cl() {
        return p95cl;
    }

    public void setP95cl(String p95cl) {
        this.p95cl = p95cl;
    }

    public String getP80cl() {
        return p80cl;
    }

    public void setP80cl(String p80cl) {
        this.p80cl = p80cl;
    }

    public String getP85cl() {
        return p85cl;
    }

    public void setP85cl(String p85cl) {
        this.p85cl = p85cl;
    }
}
