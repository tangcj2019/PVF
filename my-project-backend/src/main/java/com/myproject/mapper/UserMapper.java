package com.myproject.mapper;

import com.myproject.entity.SysUser;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * User Mapper Interface
 */
@Mapper
public interface UserMapper {
    
    /**
     * Select all users
     */
    List<SysUser> selectAllUsers();
    
    /**
     * Select user by ID
     */
    SysUser selectUserById(@Param("id") Integer id);
    
    /**
     * Select user by username
     */
    SysUser selectUserByUsername(@Param("username") String username);
    
    /**
     * Insert new user
     */
    int insertUser(SysUser user);
    
    /**
     * Update user information
     */
    int updateUser(SysUser user);
    
    /**
     * Delete user by ID
     */
    int deleteUser(@Param("id") Integer id);
    
    /**
     * Update user status
     */
    int updateUserStatus(@Param("id") Integer id, @Param("status") Integer status);
    
    /**
     * Update user password
     */
    int updatePassword(@Param("id") Integer id, @Param("password") String password);
    
    /**
     * Update last login time
     */
    int updateLastLoginTime(@Param("id") Integer id);
}
