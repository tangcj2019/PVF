package com.myproject.service;

import com.myproject.entity.Myuser;
import com.myproject.mapper.MyuserMapper;
import jakarta.annotation.Resource;
import org.springframework.security.core.userdetails.User;
import org.springframework.security.core.userdetails.UserDetails;
import org.springframework.security.core.userdetails.UserDetailsService;
import org.springframework.security.core.userdetails.UsernameNotFoundException;
import org.springframework.stereotype.Service;

@Service
public class MyAuthorizeService implements UserDetailsService {

    @Resource
    MyuserMapper myuserMapper;

    @Override
    public UserDetails loadUserByUsername(String username)   throws UsernameNotFoundException {
            if(username == null)
                throw new UsernameNotFoundException("用户名不能为空");
            Myuser myuser = myuserMapper.getuserbyusername(username);
            if(myuser == null)
                throw new UsernameNotFoundException("用户名或密码错误");
            //User 这是一个库里的类
            return User
                    .withUsername(myuser.getUsername())
                    .password(myuser.getPassword())
                    .roles("user")
                    .build();
    }
}
