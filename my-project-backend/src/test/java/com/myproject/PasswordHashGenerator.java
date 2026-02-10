package com.myproject;

import org.springframework.security.crypto.bcrypt.BCryptPasswordEncoder;

/**
 * Password Hash Generator
 * 用于生成BCrypt密码hash
 */
public class PasswordHashGenerator {
    
    public static void main(String[] args) {
        BCryptPasswordEncoder encoder = new BCryptPasswordEncoder();
        
        // 生成常用测试密码的hash
        System.out.println("=== BCrypt密码Hash生成器 ===\n");
        
        String[] passwords = {"admin123", "user123", "guest123", "123456"};
        
        for (String password : passwords) {
            String hash = encoder.encode(password);
            System.out.println("明文密码: " + password);
            System.out.println("BCrypt Hash: " + hash);
            System.out.println("Hash长度: " + hash.length());
            System.out.println();
        }
        
        // 验证示例
        System.out.println("=== 验证示例 ===");
        String testPassword = "admin123";
        String testHash = encoder.encode(testPassword);
        boolean matches = encoder.matches(testPassword, testHash);
        System.out.println("密码: " + testPassword);
        System.out.println("Hash: " + testHash);
        System.out.println("验证结果: " + matches);
    }
}
