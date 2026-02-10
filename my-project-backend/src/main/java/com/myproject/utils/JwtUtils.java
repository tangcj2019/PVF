package com.myproject.utils;

import com.auth0.jwt.JWT;
import com.auth0.jwt.algorithms.Algorithm;
import com.auth0.jwt.exceptions.JWTVerificationException;
import com.auth0.jwt.interfaces.DecodedJWT;
import com.auth0.jwt.interfaces.JWTVerifier;

import java.util.Date;
import java.util.Map;

/**
 * JWT工具类
 * 用于生成和验证JWT token
 */
public class JwtUtils {
    
    // 密钥（实际项目中应该放在配置文件中）
    private static final String SECRET_KEY = "my-secret-key-pvf-int-2026";
    
    // token有效期：24小时（单位：毫秒）
    private static final long EXPIRATION_TIME = 24 * 60 * 60 * 1000;
    
    // 签名算法
    private static final Algorithm ALGORITHM = Algorithm.HMAC256(SECRET_KEY);
    
    /**
     * 生成JWT token
     * @param username 用户名
     * @param role 用户角色
     * @return JWT token字符串
     */
    public static String generateToken(String username, String role) {
        try {
            Date now = new Date();
            Date expiresAt = new Date(now.getTime() + EXPIRATION_TIME);
            
            return JWT.create()
                    .withIssuer("pvf-int-system")           // 签发者
                    .withSubject(username)                   // 主题（用户名）
                    .withClaim("username", username)         // 自定义声明：用户名
                    .withClaim("role", role)                 // 自定义声明：角色
                    .withIssuedAt(now)                       // 签发时间
                    .withExpiresAt(expiresAt)                // 过期时间
                    .sign(ALGORITHM);                        // 签名
        } catch (Exception e) {
            throw new RuntimeException("生成JWT token失败", e);
        }
    }
    
    /**
     * 生成JWT token (with claims map)
     * @param claims 自定义声明
     * @return JWT token字符串
     */
    public static String generateToken(Map<String, Object> claims) {
        try {
            Date now = new Date();
            Date expiresAt = new Date(now.getTime() + EXPIRATION_TIME);
            
            var builder = JWT.create()
                    .withIssuer("pvf-int-system")
                    .withIssuedAt(now)
                    .withExpiresAt(expiresAt);
            
            // Add all claims
            for (Map.Entry<String, Object> entry : claims.entrySet()) {
                String key = entry.getKey();
                Object value = entry.getValue();
                if (value instanceof String) {
                    builder.withClaim(key, (String) value);
                } else if (value instanceof Integer) {
                    builder.withClaim(key, (Integer) value);
                } else if (value instanceof Long) {
                    builder.withClaim(key, (Long) value);
                }
            }
            
            // Set subject to username if present
            if (claims.containsKey("username")) {
                builder.withSubject((String) claims.get("username"));
            }
            
            return builder.sign(ALGORITHM);
        } catch (Exception e) {
            throw new RuntimeException("生成JWT token失败", e);
        }
    }
    
    /**
     * 验证JWT token
     * @param token JWT token字符串
     * @return 解码后的JWT对象，如果验证失败返回null
     */
    public static DecodedJWT verifyToken(String token) {
        try {
            JWTVerifier verifier = JWT.require(ALGORITHM)
                    .withIssuer("pvf-int-system")
                    .build();
            
            return verifier.verify(token);
        } catch (JWTVerificationException e) {
            System.err.println("JWT验证失败: " + e.getMessage());
            return null;
        }
    }
    
    /**
     * 从token中获取用户名
     * @param token JWT token字符串
     * @return 用户名，如果token无效返回null
     */
    public static String getUsernameFromToken(String token) {
        DecodedJWT jwt = verifyToken(token);
        if (jwt != null) {
            return jwt.getClaim("username").asString();
        }
        return null;
    }
    
    /**
     * 从token中获取角色
     * @param token JWT token字符串
     * @return 角色，如果token无效返回null
     */
    public static String getRoleFromToken(String token) {
        DecodedJWT jwt = verifyToken(token);
        if (jwt != null) {
            return jwt.getClaim("role").asString();
        }
        return null;
    }
    
    /**
     * 检查token是否过期
     * @param token JWT token字符串
     * @return true表示已过期，false表示未过期
     */
    public static boolean isTokenExpired(String token) {
        DecodedJWT jwt = verifyToken(token);
        if (jwt != null) {
            Date expiresAt = jwt.getExpiresAt();
            return expiresAt.before(new Date());
        }
        return true; // 如果验证失败，视为已过期
    }
    
    /**
     * 获取token的过期时间
     * @param token JWT token字符串
     * @return 过期时间，如果token无效返回null
     */
    public static Date getExpirationDate(String token) {
        DecodedJWT jwt = verifyToken(token);
        if (jwt != null) {
            return jwt.getExpiresAt();
        }
        return null;
    }
}
