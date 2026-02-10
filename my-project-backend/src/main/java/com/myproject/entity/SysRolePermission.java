package com.myproject.entity;

import java.time.LocalDateTime;

/**
 * System Role Permission Entity
 */
public class SysRolePermission {
    
    private Integer id;
    private String role;
    private Integer menuId;
    private String permission;
    private Integer canView;
    private Integer canAdd;
    private Integer canEdit;
    private Integer canDelete;
    private LocalDateTime createdAt;
    
    // Constructors
    public SysRolePermission() {
    }
    
    // Getters and Setters
    public Integer getId() {
        return id;
    }
    
    public void setId(Integer id) {
        this.id = id;
    }
    
    public String getRole() {
        return role;
    }
    
    public void setRole(String role) {
        this.role = role;
    }
    
    public Integer getMenuId() {
        return menuId;
    }
    
    public void setMenuId(Integer menuId) {
        this.menuId = menuId;
    }
    
    public String getPermission() {
        return permission;
    }
    
    public void setPermission(String permission) {
        this.permission = permission;
    }
    
    public Integer getCanView() {
        return canView;
    }
    
    public void setCanView(Integer canView) {
        this.canView = canView;
    }
    
    public Integer getCanAdd() {
        return canAdd;
    }
    
    public void setCanAdd(Integer canAdd) {
        this.canAdd = canAdd;
    }
    
    public Integer getCanEdit() {
        return canEdit;
    }
    
    public void setCanEdit(Integer canEdit) {
        this.canEdit = canEdit;
    }
    
    public Integer getCanDelete() {
        return canDelete;
    }
    
    public void setCanDelete(Integer canDelete) {
        this.canDelete = canDelete;
    }
    
    public LocalDateTime getCreatedAt() {
        return createdAt;
    }
    
    public void setCreatedAt(LocalDateTime createdAt) {
        this.createdAt = createdAt;
    }
    
    @Override
    public String toString() {
        return "SysRolePermission{" +
                "id=" + id +
                ", role='" + role + '\'' +
                ", menuId=" + menuId +
                ", permission='" + permission + '\'' +
                '}';
    }
}
