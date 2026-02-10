package com.myproject.entity;

import java.time.LocalDate;
import java.time.LocalDateTime;

public class StationBasicInfo {
    private String stationId;
    private String stationName;
    private String stationCode;
    private String region;
    private Float capacity;
    private LocalDate gridConnectionDate;
    private Float longitude;
    private Float latitude;
    private Float altitude;
    private String climateType;
    private String contactPerson;
    private String contactPhone;
    private Integer status;
    private LocalDateTime createdAt;
    private LocalDateTime updatedAt;

    // Getters and Setters
    public String getStationId() { return stationId; }
    public void setStationId(String stationId) { this.stationId = stationId; }
    
    public String getStationName() { return stationName; }
    public void setStationName(String stationName) { this.stationName = stationName; }
    
    public String getStationCode() { return stationCode; }
    public void setStationCode(String stationCode) { this.stationCode = stationCode; }
    
    public String getRegion() { return region; }
    public void setRegion(String region) { this.region = region; }
    
    public Float getCapacity() { return capacity; }
    public void setCapacity(Float capacity) { this.capacity = capacity; }
    
    public LocalDate getGridConnectionDate() { return gridConnectionDate; }
    public void setGridConnectionDate(LocalDate gridConnectionDate) { this.gridConnectionDate = gridConnectionDate; }
    
    public Float getLongitude() { return longitude; }
    public void setLongitude(Float longitude) { this.longitude = longitude; }
    
    public Float getLatitude() { return latitude; }
    public void setLatitude(Float latitude) { this.latitude = latitude; }
    
    public Float getAltitude() { return altitude; }
    public void setAltitude(Float altitude) { this.altitude = altitude; }
    
    public String getClimateType() { return climateType; }
    public void setClimateType(String climateType) { this.climateType = climateType; }
    
    public String getContactPerson() { return contactPerson; }
    public void setContactPerson(String contactPerson) { this.contactPerson = contactPerson; }
    
    public String getContactPhone() { return contactPhone; }
    public void setContactPhone(String contactPhone) { this.contactPhone = contactPhone; }
    
    public Integer getStatus() { return status; }
    public void setStatus(Integer status) { this.status = status; }
    
    public LocalDateTime getCreatedAt() { return createdAt; }
    public void setCreatedAt(LocalDateTime createdAt) { this.createdAt = createdAt; }
    
    public LocalDateTime getUpdatedAt() { return updatedAt; }
    public void setUpdatedAt(LocalDateTime updatedAt) { this.updatedAt = updatedAt; }
}
