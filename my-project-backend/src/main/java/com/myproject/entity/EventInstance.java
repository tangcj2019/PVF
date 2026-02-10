package com.myproject.entity;

import java.time.LocalDateTime;

/**
 * Event Instance Entity
 * Represents a specific event instance in a simulation run
 */
public class EventInstance {
    
    private String instanceId;
    private String runId;
    private String typeId;
    private String eventName;
    private LocalDateTime triggerTime;
    private Integer duration;
    private Integer priority;
    private String parameters;
    private String impactModelParams;
    private String status;
    private LocalDateTime createdAt;
    
    // Constructors
    public EventInstance() {
    }
    
    public EventInstance(String instanceId, String runId, String typeId, String eventName) {
        this.instanceId = instanceId;
        this.runId = runId;
        this.typeId = typeId;
        this.eventName = eventName;
    }
    
    // Getters and Setters
    public String getInstanceId() {
        return instanceId;
    }
    
    public void setInstanceId(String instanceId) {
        this.instanceId = instanceId;
    }
    
    public String getRunId() {
        return runId;
    }
    
    public void setRunId(String runId) {
        this.runId = runId;
    }
    
    public String getTypeId() {
        return typeId;
    }
    
    public void setTypeId(String typeId) {
        this.typeId = typeId;
    }
    
    public String getEventName() {
        return eventName;
    }
    
    public void setEventName(String eventName) {
        this.eventName = eventName;
    }
    
    public LocalDateTime getTriggerTime() {
        return triggerTime;
    }
    
    public void setTriggerTime(LocalDateTime triggerTime) {
        this.triggerTime = triggerTime;
    }
    
    public Integer getDuration() {
        return duration;
    }
    
    public void setDuration(Integer duration) {
        this.duration = duration;
    }
    
    public Integer getPriority() {
        return priority;
    }
    
    public void setPriority(Integer priority) {
        this.priority = priority;
    }
    
    public String getParameters() {
        return parameters;
    }
    
    public void setParameters(String parameters) {
        this.parameters = parameters;
    }
    
    public String getImpactModelParams() {
        return impactModelParams;
    }
    
    public void setImpactModelParams(String impactModelParams) {
        this.impactModelParams = impactModelParams;
    }
    
    public String getStatus() {
        return status;
    }
    
    public void setStatus(String status) {
        this.status = status;
    }
    
    public LocalDateTime getCreatedAt() {
        return createdAt;
    }
    
    public void setCreatedAt(LocalDateTime createdAt) {
        this.createdAt = createdAt;
    }
    
    @Override
    public String toString() {
        return "EventInstance{" +
                "instanceId='" + instanceId + '\'' +
                ", runId='" + runId + '\'' +
                ", typeId='" + typeId + '\'' +
                ", eventName='" + eventName + '\'' +
                ", triggerTime=" + triggerTime +
                ", duration=" + duration +
                ", priority=" + priority +
                ", status='" + status + '\'' +
                '}';
    }
}
