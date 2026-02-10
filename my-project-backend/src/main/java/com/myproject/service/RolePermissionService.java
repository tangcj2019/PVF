package com.myproject.service;

import com.myproject.entity.SysRolePermission;

import java.util.List;

/**
 * Role Permission Service Interface
 */
public interface RolePermissionService {
    
    /**
     * Get permissions by role
     */
    List<SysRolePermission> getPermissionsByRole(String role);
    
    /**
     * Get all permissions
     */
    List<SysRolePermission> getAllPermissions();
    
    /**
     * Add permission
     */
    boolean addPermission(SysRolePermission permission);
    
    /**
     * Update permission
     */
    boolean updatePermission(SysRolePermission permission);
    
    /**
     * Delete permission
     */
    boolean deletePermission(Integer id);
    
    /**
     * Delete permissions by role
     */
    boolean deletePermissionsByRole(String role);
    
    /**
     * Check if user has permission
     */
    boolean hasPermission(String role, Integer menuId);
    
    /**
     * Batch update role permissions
     */
    boolean batchUpdatePermissions(String role, List<SysRolePermission> permissions);
}
