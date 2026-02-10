package com.myproject.controller;

import com.myproject.entity.SysUser;
import com.myproject.service.UserService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * User Management Controller
 */
@RestController
@RequestMapping("/api/user")
@CrossOrigin
public class UserController {
    
    @Autowired
    private UserService userService;
    
    /**
     * Test endpoint - no authentication required
     */
    @GetMapping("/api/user/test")
    public Map<String, Object> testEndpoint() {
        Map<String, Object> result = new HashMap<>();
        result.put("success", true);
        result.put("message", "User API is accessible without authentication");
        result.put("timestamp", System.currentTimeMillis());
        return result;
    }
    
    /**
     * Test add user with simple data
     */
    @PostMapping("/api/user/test-add")
    public Map<String, Object> testAddUser() {
        Map<String, Object> result = new HashMap<>();
        try {
            SysUser user = new SysUser();
            user.setUsername("testuser");
            user.setPassword("test123");
            user.setRealName("测试用户");
            user.setRole("user");
            user.setStatus(1);
            
            System.out.println("=== 测试添加用户 ===");
            System.out.println("用户对象: " + user);
            
            boolean success = userService.addUser(user);
            result.put("success", success);
            result.put("message", success ? "Test user added" : "Failed");
        } catch (Exception e) {
            System.err.println("测试添加用户失败: " + e.getMessage());
            e.printStackTrace();
            result.put("success", false);
            result.put("message", e.getMessage());
            result.put("error", e.getClass().getSimpleName());
        }
        return result;
    }
    
    /**
     * Get user list
     */
    @GetMapping("/list")
    public Map<String, Object> getUserList() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<SysUser> users = userService.getAllUsers();
            // Remove password field for security
            users.forEach(user -> user.setPassword(null));
            result.put("success", true);
            result.put("data", users);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get user by ID
     */
    @GetMapping("/{id}")
    public Map<String, Object> getUserById(@PathVariable Integer id) {
        Map<String, Object> result = new HashMap<>();
        try {
            SysUser user = userService.getUserById(id);
            if (user != null) {
                user.setPassword(null);
                result.put("success", true);
                result.put("data", user);
            } else {
                result.put("success", false);
                result.put("message", "User not found");
            }
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Add user
     */
    @PostMapping("/add")
    public Map<String, Object> addUser(@RequestBody SysUser user) {
        Map<String, Object> result = new HashMap<>();
        try {
            System.out.println("=== 接收到添加用户请求 ===");
            System.out.println("用户对象: " + user);
            System.out.println("用户名: " + user.getUsername());
            System.out.println("密码: " + (user.getPassword() != null ? "******" : "null"));
            System.out.println("角色: " + user.getRole());
            
            boolean success = userService.addUser(user);
            result.put("success", success);
            result.put("message", success ? "User added successfully" : "Failed to add user");
            
            System.out.println("添加结果: " + success);
        } catch (Exception e) {
            System.err.println("=== 添加用户异常 ===");
            System.err.println("异常类型: " + e.getClass().getName());
            System.err.println("异常消息: " + e.getMessage());
            e.printStackTrace();
            
            result.put("success", false);
            result.put("message", e.getMessage());
            result.put("error", e.getClass().getSimpleName());
        }
        return result;
    }
    
    /**
     * Update user
     */
    @PutMapping("/update")
    public Map<String, Object> updateUser(@RequestBody SysUser user) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean success = userService.updateUser(user);
            result.put("success", success);
            result.put("message", success ? "User updated successfully" : "Failed to update user");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Delete user
     */
    @DeleteMapping("/delete/{id}")
    public Map<String, Object> deleteUser(@PathVariable Integer id) {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean success = userService.deleteUser(id);
            result.put("success", success);
            result.put("message", success ? "User deleted successfully" : "Failed to delete user");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Update user status
     */
    @PutMapping("/status/{id}")
    public Map<String, Object> updateStatus(@PathVariable Integer id, @RequestBody Map<String, Integer> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            Integer status = params.get("status");
            boolean success = userService.updateUserStatus(id, status);
            result.put("success", success);
            result.put("message", success ? "Status updated successfully" : "Failed to update status");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Reset password
     */
    @PostMapping("/reset-password")
    public Map<String, Object> resetPassword(@RequestBody Map<String, Object> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            Integer id = (Integer) params.get("id");
            String newPassword = (String) params.get("newPassword");
            boolean success = userService.resetPassword(id, newPassword);
            result.put("success", success);
            result.put("message", success ? "Password reset successfully" : "Failed to reset password");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
}
