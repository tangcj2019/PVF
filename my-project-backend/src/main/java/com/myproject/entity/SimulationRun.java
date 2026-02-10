package com.myproject.entity;

import java.time.LocalDateTime;

/**
 * 仿真运行记录实体类
 */
public class SimulationRun {
    private String runId;
    private String runName;
    private String templateId;
    private String stationId;
    private LocalDateTime startTime;
    private LocalDateTime endTime;
    private Integer timeStep;
    private Integer speedFactor;
    private String scenarioParams;
    private String status;
    private Double progress;
    private String createdBy;
    private LocalDateTime createdAt;
    private LocalDateTime startedAt;
    private LocalDateTime completedAt;

    // Getters and Setters
    public String getRunId() { return runId; }
    public void setRunId(String runId) { this.runId = runId; }
    public String getRunName() { return runName; }
    public void setRunName(String runName) { this.runName = runName; }
    public String getTemplateId() { return templateId; }
    public void setTemplateId(String templateId) { this.templateId = templateId; }
    public String getStationId() { return stationId; }
    public void setStationId(String stationId) { this.stationId = stationId; }
    public LocalDateTime getStartTime() { return startTime; }
    public void setStartTime(LocalDateTime startTime) { this.startTime = startTime; }
    public LocalDateTime getEndTime() { return endTime; }
    public void setEndTime(LocalDateTime endTime) { this.endTime = endTime; }
    public Integer getTimeStep() { return timeStep; }
    public void setTimeStep(Integer timeStep) { this.timeStep = timeStep; }
    public Integer getSpeedFactor() { return speedFactor; }
    public void setSpeedFactor(Integer speedFactor) { this.speedFactor = speedFactor; }
    public String getScenarioParams() { return scenarioParams; }
    public void setScenarioParams(String scenarioParams) { this.scenarioParams = scenarioParams; }
    public String getStatus() { return status; }
    public void setStatus(String status) { this.status = status; }
    public Double getProgress() { return progress; }
    public void setProgress(Double progress) { this.progress = progress; }
    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String createdBy) { this.createdBy = createdBy; }
    public LocalDateTime getCreatedAt() { return createdAt; }
    public void setCreatedAt(LocalDateTime createdAt) { this.createdAt = createdAt; }
    public LocalDateTime getStartedAt() { return startedAt; }
    public void setStartedAt(LocalDateTime startedAt) { this.startedAt = startedAt; }
    public LocalDateTime getCompletedAt() { return completedAt; }
    public void setCompletedAt(LocalDateTime completedAt) { this.completedAt = completedAt; }
}
