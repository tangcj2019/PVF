package com.myproject.mapper;

import com.myproject.entity.SysRolePermission;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * Role Permission Mapper Interface
 */
@Mapper
public interface RolePermissionMapper {
    
    /**
     * Select permissions by role
     */
    List<SysRolePermission> selectPermissionsByRole(@Param("role") String role);
    
    /**
     * Select all permissions
     */
    List<SysRolePermission> selectAllPermissions();
    
    /**
     * Insert permission
     */
    int insertPermission(SysRolePermission permission);
    
    /**
     * Update permission
     */
    int updatePermission(SysRolePermission permission);
    
    /**
     * Delete permission by ID
     */
    int deletePermission(@Param("id") Integer id);
    
    /**
     * Delete permissions by role
     */
    int deletePermissionsByRole(@Param("role") String role);
    
    /**
     * Check if user has permission
     */
    int checkPermission(@Param("role") String role, @Param("menuId") Integer menuId);
}
