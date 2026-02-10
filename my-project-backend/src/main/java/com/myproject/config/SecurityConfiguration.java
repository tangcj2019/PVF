package com.myproject.config;
//1.JSON相关:
import com.alibaba.fastjson2.JSONObject; //Fastjson库的JSONObject类，用于处理JSON数据
import com.myproject.entity.RestBean;    //自定义的REST API响应封装类
import com.myproject.service.MyAuthorizeService;

//2.Servlet相关:
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletRequest;  //Servlet相关:HTTP请求对象
import jakarta.servlet.http.HttpServletResponse;
//3 Spring 上下文：
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
//4.Spring Security 核心 用户认证
import org.springframework.http.HttpMethod;
import org.springframework.security.authentication.AuthenticationManager;
import org.springframework.security.config.annotation.authentication.builders.AuthenticationManagerBuilder;
import org.springframework.security.core.Authentication;         //代表用户认证信息的接口
import org.springframework.security.core.AuthenticationException;//认证异常基类
//5.Spring Security 配置
import org.springframework.security.config.annotation.web.builders.HttpSecurity;
import org.springframework.security.config.annotation.web.configuration.EnableWebSecurity;

//6.Spring Security 密码编码器
import org.springframework.security.crypto.bcrypt.BCryptPasswordEncoder;
//7.Spring Security 安全过滤器链
import org.springframework.security.web.SecurityFilterChain;
import org.springframework.web.cors.CorsConfiguration;
import org.springframework.web.cors.CorsConfigurationSource;
import org.springframework.web.cors.UrlBasedCorsConfigurationSource;


import java.io.IOException;

@Configuration
@EnableWebSecurity
public class SecurityConfiguration {

    @Resource
    MyAuthorizeService myauthorizeService;

    @Bean
    public SecurityFilterChain filterChain(HttpSecurity http) throws Exception {

        return http
                .authorizeHttpRequests(auth -> auth
                        .requestMatchers("/api/user/**").permitAll()    // 允许用户管理接口访问
                        .requestMatchers("/api/permission/**").permitAll() // 允许权限管理接口访问
                        .requestMatchers("/api/menu/**").permitAll()    // 允许菜单接口访问
                        .requestMatchers("/api/station/**").permitAll() // 允许场站管理接口访问
                        .requestMatchers("/api/config/**").permitAll()  // 允许配置文件接口访问
                        .requestMatchers("/api/database/**").permitAll() // 允许数据库管理接口访问
                        .requestMatchers("/api/calc-paras/**").permitAll() // 允许计算参数接口访问
                        .requestMatchers("/api/power/**").permitAll()   // 允许功率数据接口访问
                        .requestMatchers("/api/weather/**").permitAll() // 允许天气数据接口访问
                        .requestMatchers("/api/solar-asset/**").permitAll() // 允许太阳能资产接口访问
                        .requestMatchers("/api/extreme-weather/**").permitAll() // 允许极端天气接口访问
                        .requestMatchers("/api/simulation/**").permitAll() // 允许仿真平台接口访问
                        .requestMatchers("/api/simulation-execution/**").permitAll() // 允许仿真执行流程接口访问
                        .requestMatchers("/hello").permitAll()
                        .requestMatchers("/forecastPower").permitAll()
                        .anyRequest().authenticated()
                )
                // 表单登录配置 - 只用于/api/auth/login
                .formLogin(login -> login
                        .loginProcessingUrl("/api/auth/login")
                        .successHandler(this::onAuthenticationSuccess)
                        .failureHandler(this::onAuthenticationFailure)
                )
                .logout(logout -> logout
                        .logoutUrl("/api/auth/logout")
                        .logoutSuccessHandler(this::onAuthenticationSuccess)
                )
               // .userDetailsService(myauthorizeService)
                .csrf(csrf -> csrf.disable())
                .cors(cors -> cors
                        .configurationSource(this.corsConfigurationSource())
                )
                .exceptionHandling(exception -> exception
                        .authenticationEntryPoint(this::onAuthenticationFailure)

                )
                .build();
    }


    private CorsConfigurationSource corsConfigurationSource() {
        CorsConfiguration cors = new CorsConfiguration();
        cors.addAllowedOriginPattern("*");
        cors.setAllowCredentials(true);
        cors.addAllowedHeader("*");
        cors.addAllowedMethod("*");
        cors.addExposedHeader("*");
        UrlBasedCorsConfigurationSource source = new UrlBasedCorsConfigurationSource();
        source.registerCorsConfiguration("/**", cors);
        return source;
    }

    @Bean
    public AuthenticationManager authenticationManager(HttpSecurity security)  throws Exception{
        return  security
                .userDetailsService(myauthorizeService)
                .getSharedObject(AuthenticationManagerBuilder.class)
                .build();
    }
  @Bean
  public BCryptPasswordEncoder passwordEncoder(){
      return new BCryptPasswordEncoder();
  }


    public void onAuthenticationSuccess(HttpServletRequest request, HttpServletResponse response, Authentication authentication) throws IOException {
        response.setCharacterEncoding("utf-8");
        if(request.getRequestURI().endsWith("/login"))
            response.getWriter().write(JSONObject.toJSONString(RestBean.success("登录成功")));
        else if(request.getRequestURI().endsWith("/logout"))
            response.getWriter().write(JSONObject.toJSONString(RestBean.success("退出登录成功")));
    }

    public void onAuthenticationFailure(HttpServletRequest request, HttpServletResponse response, AuthenticationException exception) throws IOException {
        response.setCharacterEncoding("utf-8");
        response.getWriter().write(JSONObject.toJSONString(RestBean.failure(401, exception.getMessage())));

    }

}
