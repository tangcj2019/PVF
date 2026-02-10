package com.myproject.controller;

import com.alibaba.fastjson2.JSONObject;
import com.myproject.entity.Fpower;
import com.myproject.entity.Myuser;
import com.myproject.entity.RestBean;
import com.myproject.mapper.FpowerMapper;
import com.myproject.mapper.MyuserMapper;
import com.myproject.service.UserService;
import com.myproject.utils.JwtUtils;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.util.HashMap;
import java.util.List;
import java.util.Map;

@RestController
@CrossOrigin
public class FpowerController {
    @Autowired
    private FpowerMapper m_fpowerMapper;

    @Autowired
    private MyuserMapper myuserMapper;
    
    @Autowired(required = false)
    private UserService userService;

    @GetMapping("/hello")
    public String hello() {
        System.out.println("hello()");
        return "Hello, World!";
    }

    @GetMapping("/forecastPower")
    public String forecastPower() {
        System.out.println("forecastPower()");
        List<Fpower> l_forecastPower = m_fpowerMapper.selectFpower();
        System.out.println(l_forecastPower);
        String jsons = JSONObject.toJSONString(l_forecastPower);
        System.out.println(jsons);
        return jsons;
    }

    @PostMapping("/api/user/login")
    public Map<String, Object> postlogin(@RequestBody JSONObject loginRequest) {
        System.out.println("\n--- POST登录请求 ---");
        System.out.println("时间: " + new java.util.Date());
        
        String username = loginRequest.getString("username");
        String password = loginRequest.getString("password");
        
        System.out.println("用户名: " + username);
        System.out.println("密码: ******"); // 密码掩码

        try {
            // Use UserService for authentication
            if (userService != null) {
                Map<String, Object> result = userService.login(username, password);
                System.out.println("使用UserService登录结果: " + result.get("success"));
                return result;
            }
            
            // Fallback to old method if UserService not available
            Myuser user = myuserMapper.findByUsername(username);

            if (user == null) {
                System.out.println("结果: 用户不存在");
                Map<String, Object> result = new HashMap<>();
                result.put("success", false);
                result.put("message", "用户不存在");
                return result;
            }

            // 简单密码比对 (实际项目应使用加密比对)
            if (!password.equals(user.getPassword())) {
                System.out.println("结果: 密码错误");
                Map<String, Object> result = new HashMap<>();
                result.put("success", false);
                result.put("message", "密码错误");
                return result;
            }

            // 生成JWT token
            String role = "user";  // 默认角色
            String token = JwtUtils.generateToken(role, role);
            System.out.println("生成JWT token: " + token);

            // 构建返回数据
            Map<String, Object> result = new HashMap<>();
            result.put("success", true);
            result.put("token", token);
            result.put("user", new HashMap<String, Object>() {{
                put("username", username);
                put("role", role);
            }});

            System.out.println("结果: 验证成功");
            return result;

        } catch (Exception e) {
            System.err.println("异常: " + e.getMessage());
            e.printStackTrace();
            Map<String, Object> result = new HashMap<>();
            result.put("success", false);
            result.put("message", "服务器内部错误");
            return result;
        }
    }

    /**
     * 测试接口：验证JWT token
     * 需要在请求头中携带token
     */
    @GetMapping("/api/user/profile")
    public RestBean<JSONObject> getUserProfile(@RequestHeader("Authorization") String authHeader) {
        System.out.println("\n--- 获取用户信息请求 ---");
        System.out.println("Authorization header: " + authHeader);

        try {
            // 提取token（去掉"Bearer "前缀）
            String token = authHeader;
            if (authHeader.startsWith("Bearer ")) {
                token = authHeader.substring(7);
            }

            // 验证token
            String username = JwtUtils.getUsernameFromToken(token);
            String role = JwtUtils.getRoleFromToken(token);

            if (username == null) {
                System.out.println("结果: Token无效或已过期");
                JSONObject errorData = new JSONObject();
                errorData.put("error", "Token无效或已过期");
                return RestBean.failure(401, errorData);
            }

            // 检查是否过期
            if (JwtUtils.isTokenExpired(token)) {
                System.out.println("结果: Token已过期");
                JSONObject errorData = new JSONObject();
                errorData.put("error", "Token已过期");
                return RestBean.failure(401, errorData);
            }

            // 返回用户信息
            JSONObject data = new JSONObject();
            data.put("username", username);
            data.put("role", role);
            data.put("expiresAt", JwtUtils.getExpirationDate(token));

            System.out.println("结果: Token验证成功，用户: " + username);
            return RestBean.success(data);

        } catch (Exception e) {
            System.err.println("异常: " + e.getMessage());
            e.printStackTrace();
            JSONObject errorData = new JSONObject();
            errorData.put("error", "验证失败");
            return RestBean.failure(500, errorData);
        }
    }
}
