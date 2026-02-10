package com.myproject.service.impl;

import com.myproject.entity.SysRolePermission;
import com.myproject.mapper.RolePermissionMapper;
import com.myproject.service.RolePermissionService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.List;

/**
 * Role Permission Service Implementation
 */
@Service
public class RolePermissionServiceImpl implements RolePermissionService {
    
    @Autowired
    private RolePermissionMapper rolePermissionMapper;
    
    @Override
    public List<SysRolePermission> getPermissionsByRole(String role) {
        return rolePermissionMapper.selectPermissionsByRole(role);
    }
    
    @Override
    public List<SysRolePermission> getAllPermissions() {
        return rolePermissionMapper.selectAllPermissions();
    }
    
    @Override
    public boolean addPermission(SysRolePermission permission) {
        return rolePermissionMapper.insertPermission(permission) > 0;
    }
    
    @Override
    public boolean updatePermission(SysRolePermission permission) {
        return rolePermissionMapper.updatePermission(permission) > 0;
    }
    
    @Override
    public boolean deletePermission(Integer id) {
        return rolePermissionMapper.deletePermission(id) > 0;
    }
    
    @Override
    public boolean deletePermissionsByRole(String role) {
        return rolePermissionMapper.deletePermissionsByRole(role) > 0;
    }
    
    @Override
    public boolean hasPermission(String role, Integer menuId) {
        // Admin has all permissions
        if ("admin".equals(role)) {
            return true;
        }
        return rolePermissionMapper.checkPermission(role, menuId) > 0;
    }
    
    @Override
    @Transactional
    public boolean batchUpdatePermissions(String role, List<SysRolePermission> permissions) {
        // Delete existing permissions
        rolePermissionMapper.deletePermissionsByRole(role);
        
        // Insert new permissions
        for (SysRolePermission permission : permissions) {
            permission.setRole(role);
            rolePermissionMapper.insertPermission(permission);
        }
        
        return true;
    }
}
