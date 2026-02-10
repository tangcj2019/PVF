package com.myproject.service;

import com.myproject.entity.SysUser;

import java.util.List;
import java.util.Map;

/**
 * User Service Interface
 */
public interface UserService {
    
    /**
     * Get all users
     */
    List<SysUser> getAllUsers();
    
    /**
     * Get user by ID
     */
    SysUser getUserById(Integer id);
    
    /**
     * Get user by username
     */
    SysUser getUserByUsername(String username);
    
    /**
     * Add new user
     */
    boolean addUser(SysUser user);
    
    /**
     * Update user information
     */
    boolean updateUser(SysUser user);
    
    /**
     * Delete user
     */
    boolean deleteUser(Integer id);
    
    /**
     * Update user status
     */
    boolean updateUserStatus(Integer id, Integer status);
    
    /**
     * Reset user password
     */
    boolean resetPassword(Integer id, String newPassword);
    
    /**
     * User login
     */
    Map<String, Object> login(String username, String password);
    
    /**
     * Update last login time
     */
    void updateLastLoginTime(Integer id);
}
