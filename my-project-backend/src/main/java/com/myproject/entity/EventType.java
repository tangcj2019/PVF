package com.myproject.entity;

import java.time.LocalDateTime;

/**
 * 事件类型实体类（三级分类）
 */
public class EventType {
    private String typeId;
    private String parentId;
    private String typeName;
    private String category;
    private String impactModel;
    private String description;
    private String version;
    private Boolean isActive;
    private LocalDateTime createdAt;

    // Getters and Setters
    public String getTypeId() { return typeId; }
    public void setTypeId(String typeId) { this.typeId = typeId; }
    public String getParentId() { return parentId; }
    public void setParentId(String parentId) { this.parentId = parentId; }
    public String getTypeName() { return typeName; }
    public void setTypeName(String typeName) { this.typeName = typeName; }
    public String getCategory() { return category; }
    public void setCategory(String category) { this.category = category; }
    public String getImpactModel() { return impactModel; }
    public void setImpactModel(String impactModel) { this.impactModel = impactModel; }
    public String getDescription() { return description; }
    public void setDescription(String description) { this.description = description; }
    public String getVersion() { return version; }
    public void setVersion(String version) { this.version = version; }
    public Boolean getIsActive() { return isActive; }
    public void setIsActive(Boolean isActive) { this.isActive = isActive; }
    public LocalDateTime getCreatedAt() { return createdAt; }
    public void setCreatedAt(LocalDateTime createdAt) { this.createdAt = createdAt; }
}
