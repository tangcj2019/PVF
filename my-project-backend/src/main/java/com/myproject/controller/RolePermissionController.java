package com.myproject.controller;

import com.myproject.entity.SysRolePermission;
import com.myproject.service.RolePermissionService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * Role Permission Controller
 */
@RestController
@RequestMapping("/api/permission")
@CrossOrigin
public class RolePermissionController {
    
    @Autowired
    private RolePermissionService rolePermissionService;
    
    /**
     * Get permissions by role
     */
    @GetMapping("/role/{role}")
    public Map<String, Object> getPermissionsByRole(@PathVariable String role) {
        Map<String, Object> result = new HashMap<>();
        try {
            List<SysRolePermission> permissions = rolePermissionService.getPermissionsByRole(role);
            result.put("success", true);
            result.put("data", permissions);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get all permissions
     */
    @GetMapping("/list")
    public Map<String, Object> getAllPermissions() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<SysRolePermission> permissions = rolePermissionService.getAllPermissions();
            result.put("success", true);
            result.put("data", permissions);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Add permission
     */
    @PostMapping("/add")
    public Map<String, Object> addPermission(@RequestBody SysRolePermission permission) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean success = rolePermissionService.addPermission(permission);
            result.put("success", success);
            result.put("message", success ? "Permission added successfully" : "Failed to add permission");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Update permission
     */
    @PutMapping("/update")
    public Map<String, Object> updatePermission(@RequestBody SysRolePermission permission) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean success = rolePermissionService.updatePermission(permission);
            result.put("success", success);
            result.put("message", success ? "Permission updated successfully" : "Failed to update permission");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Delete permission
     */
    @DeleteMapping("/delete/{id}")
    public Map<String, Object> deletePermission(@PathVariable Integer id) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean success = rolePermissionService.deletePermission(id);
            result.put("success", success);
            result.put("message", success ? "Permission deleted successfully" : "Failed to delete permission");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Batch update role permissions
     */
    @PostMapping("/batch-update")
    public Map<String, Object> batchUpdatePermissions(@RequestBody Map<String, Object> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            String role = (String) params.get("role");
            
            // 手动转换permissions
            @SuppressWarnings("unchecked")
            List<Map<String, Object>> permissionMaps = (List<Map<String, Object>>) params.get("permissions");
            
            List<SysRolePermission> permissions = new java.util.ArrayList<>();
            for (Map<String, Object> map : permissionMaps) {
                SysRolePermission perm = new SysRolePermission();
                perm.setMenuId((Integer) map.get("menuId"));
                perm.setPermission((String) map.get("permission"));
                perm.setCanView((Integer) map.get("canView"));
                perm.setCanAdd((Integer) map.get("canAdd"));
                perm.setCanEdit((Integer) map.get("canEdit"));
                perm.setCanDelete((Integer) map.get("canDelete"));
                permissions.add(perm);
            }
            
            boolean success = rolePermissionService.batchUpdatePermissions(role, permissions);
            result.put("success", success);
            result.put("message", success ? "Permissions updated successfully" : "Failed to update permissions");
        } catch (Exception e) {
            e.printStackTrace();
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Check permission
     */
    @GetMapping("/check")
    public Map<String, Object> checkPermission(@RequestParam String role, @RequestParam Integer menuId) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean hasPermission = rolePermissionService.hasPermission(role, menuId);
            result.put("success", true);
            result.put("hasPermission", hasPermission);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
}
