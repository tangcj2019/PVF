package com.myproject.mapper;

import com.myproject.entity.Myuser;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;

@Mapper
public interface MyuserMapper {

    @Select("select * from myuser where username = #{username}")
    Myuser findByUsername(String username);

    @Select("select * from myuser where username = #{username}")
    Myuser getuserbyusername(String username);
}
