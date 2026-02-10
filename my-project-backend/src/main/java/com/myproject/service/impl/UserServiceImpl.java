package com.myproject.service.impl;

import com.myproject.entity.SysUser;
import com.myproject.mapper.UserMapper;
import com.myproject.service.UserService;
import com.myproject.utils.JwtUtils;
import com.myproject.utils.PasswordEncoder;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * User Service Implementation
 */
@Service
public class UserServiceImpl implements UserService {
    
    @Autowired
    private UserMapper userMapper;
    
    @Override
    public List<SysUser> getAllUsers() {
        return userMapper.selectAllUsers();
    }
    
    @Override
    public SysUser getUserById(Integer id) {
        return userMapper.selectUserById(id);
    }
    
    @Override
    public SysUser getUserByUsername(String username) {
        return userMapper.selectUserByUsername(username);
    }
    
    @Override
    public boolean addUser(SysUser user) {
        // Check if username exists
        SysUser existingUser = userMapper.selectUserByUsername(user.getUsername());
        if (existingUser != null) {
            throw new RuntimeException("Username already exists");
        }
        
        // Encode password
        String encodedPassword = PasswordEncoder.encode(user.getPassword());
        user.setPassword(encodedPassword);
        
        // Set default values
        if (user.getStatus() == null) {
            user.setStatus(1);
        }
        if (user.getRole() == null) {
            user.setRole("user");
        }
        
        return userMapper.insertUser(user) > 0;
    }
    
    @Override
    public boolean updateUser(SysUser user) {
        return userMapper.updateUser(user) > 0;
    }
    
    @Override
    public boolean deleteUser(Integer id) {
        return userMapper.deleteUser(id) > 0;
    }
    
    @Override
    public boolean updateUserStatus(Integer id, Integer status) {
        return userMapper.updateUserStatus(id, status) > 0;
    }
    
    @Override
    public boolean resetPassword(Integer id, String newPassword) {
        String encodedPassword = PasswordEncoder.encode(newPassword);
        return userMapper.updatePassword(id, encodedPassword) > 0;
    }
    
    @Override
    public Map<String, Object> login(String username, String password) {
        Map<String, Object> result = new HashMap<>();
        
        // Find user
        SysUser user = userMapper.selectUserByUsername(username);
        if (user == null) {
            result.put("success", false);
            result.put("message", "User not found");
            return result;
        }
        
        // Check status
        if (user.getStatus() == 0) {
            result.put("success", false);
            result.put("message", "User is disabled");
            return result;
        }
        
        // Check expiration
        if (user.getExpireTime() != null && user.getExpireTime().isBefore(LocalDateTime.now())) {
            result.put("success", false);
            result.put("message", "User account has expired");
            return result;
        }
        
        // Verify password
        if (!PasswordEncoder.matches(password, user.getPassword())) {
            result.put("success", false);
            result.put("message", "Invalid password");
            return result;
        }
        
        // Update last login time
        userMapper.updateLastLoginTime(user.getId());
        
        // Generate token with role
        Map<String, Object> claims = new HashMap<>();
        claims.put("userId", user.getId());
        claims.put("username", user.getUsername());
        claims.put("role", user.getRole());
        String token = JwtUtils.generateToken(claims);
        
        // Return user info (without password)
        user.setPassword(null);
        result.put("success", true);
        result.put("token", token);
        result.put("user", user);
        
        return result;
    }
    
    @Override
    public void updateLastLoginTime(Integer id) {
        userMapper.updateLastLoginTime(id);
    }
}
