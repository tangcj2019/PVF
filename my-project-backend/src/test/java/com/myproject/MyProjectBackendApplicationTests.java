package com.myproject;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import com.baomidou.mybatisplus.extension.activerecord.Model;
import com.baomidou.mybatisplus.extension.handlers.JacksonTypeHandler;
import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;
import org.junit.jupiter.api.Test;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.security.crypto.bcrypt.BCryptPasswordEncoder;

@SpringBootTest
class MyProjectBackendApplicationTests {

    @Test
    void contextLoads() {
        BCryptPasswordEncoder encoder = new BCryptPasswordEncoder();
        System.out.println(encoder.encode("123456"));
    }

   /* @Test
    @Data
    @Builder
    @NoArgsConstructor
    @AllArgsConstructor
    @TableName(value="forecastpower",autoResultMap=true)// 指定表名 forecastpower
    void insertmysql()
    {
        @TableId(type= IdType.AUTO)
        private Long id;

        private String name;
        @TableField(value="",typeHandler = JacksonTypeHandler.class)
        private String colum1;

    }*/

}
