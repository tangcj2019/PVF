# PVF_WEB后端项目分析报告

## 1.1 使用的技术栈

### 1.1.1 核心框架
- **Spring Boot 3.5.0** - 最新版本的Spring Boot框架
- **Java 17** - 长期支持版本的Java
- **Maven** - 项目构建和依赖管理工具

### 1.1.2 Web框架
- **Spring Web** - Spring MVC Web框架
- **Spring Boot Starter Web** - Web应用快速启动器

### 1.1.3 安全框架
- **Spring Security** - 企业级安全框架
- **Spring Security Test** - 安全测试支持

### 1.1.4 数据库相关
- **MyBatis-Plus 3.5.7** - MyBatis增强工具，简化CRUD操作
- **MySQL Connector/J** - MySQL数据库驱动
- **数据库连接信息**：
  - 服务器：192.168.9.73:3306
  - 数据库：pvfforecast
  - 用户名：root

### 1.1.5 JSON处理
- **FastJSON 2.0.53** - 阿里巴巴高性能JSON处理库

### 1.1.6 开发工具
- **Lombok** - 简化Java代码的注解处理器
- **Spring Boot Test** - 测试框架支持

### 1.1.7 构建工具
- **Maven Compiler Plugin** - Maven编译插件
- **Spring Boot Maven Plugin** - Spring Boot Maven插件
- **GraalVM Native Plugin** - 原生镜像构建支持

## 1.2 实现的功能

### 1.2.1 用户认证功能
- **用户登录验证** - 支持GET和POST两种方式的登录接口
- **用户信息管理** - 基于数据库的用户信息存储和查询
- **密码验证** - 简单的明文密码比对（待加强为加密验证）
- **跨域支持** - 通过@CrossOrigin注解支持前后端分离

### 1.2.2 功率预测数据服务
- **预测功率数据查询** - 提供光伏功率预测数据的API接口
- **数据格式化** - 使用FastJSON进行数据序列化
- **数据库集成** - 通过MyBatis-Plus进行数据库操作

### 1.2.3 RESTful API设计
- **统一响应格式** - 使用RestBean统一API响应结构
- **错误处理** - 完整的异常捕获和错误码返回
- **日志记录** - 详细的请求和响应日志记录

### 1.2.4 数据模型管理
- **功率预测实体** - Fpower实体类管理预测功率数据
- **用户实体** - Myuser实体类管理用户信息
- **响应实体** - RestBean统一响应格式

## 1.3 项目目录说明

```
my-project-backend/
├── src/
│   ├── main/
│   │   ├── java/
│   │   │   └── com/
│   │   │       └── myproject/
│   │   │           ├── config/              # 配置类目录
│   │   │           ├── controller/          # 控制器层
│   │   │           │   └── FpowerController.java  # 功率预测控制器
│   │   │           ├── entity/              # 实体类
│   │   │           │   ├── Fpower.java      # 功率预测实体
│   │   │           │   ├── Myuser.java      # 用户实体
│   │   │           │   └── RestBean.java    # 统一响应实体
│   │   │           ├── mapper/              # 数据访问层
│   │   │           ├── service/             # 业务逻辑层
│   │   │           └── MyProjectBackendApplication.java  # 启动类
│   │   └── resources/
│   │       ├── application.properties       # 应用配置文件
│   │       ├── static/                      # 静态资源目录
│   │       └── templates/                   # 模板文件目录
│   └── test/
│       └── java/                            # 测试代码目录
├── target/                                  # 编译输出目录
├── .mvn/                                    # Maven Wrapper目录
├── pom.xml                                  # Maven项目配置文件
├── mvnw                                     # Maven Wrapper脚本(Unix)
├── mvnw.cmd                                 # Maven Wrapper脚本(Windows)
├── .gitignore                               # Git忽略文件配置
└── HELP.md                                  # 项目帮助文档
```

## 1.4 程序调用顺序

### 1.4.1 应用启动流程
```
1. MyProjectBackendApplication.main() 启动
   ↓
2. Spring Boot 自动配置加载
   ├── 加载application.properties配置
   ├── 初始化数据源连接
   ├── 配置MyBatis-Plus
   ├── 初始化Spring Security
   └── 扫描并注册Bean
   ↓
3. Web服务器启动 (默认端口8080)
   ↓
4. 应用就绪，等待HTTP请求
```

### 1.4.2 用户登录流程
```
1. 前端发送登录请求
   ├── GET /api/auth/login?username=xxx&password=xxx
   └── POST /api/auth/login (表单数据)
   ↓
2. FpowerController接收请求
   ├── 记录请求日志
   ├── 提取用户名和密码参数
   └── 调用登录验证逻辑
   ↓
3. 数据库用户验证
   ├── MyuserMapper.findByUsername() 查询用户
   ├── 验证用户是否存在
   ├── 比对密码是否正确
   └── 返回验证结果
   ↓
4. 构造响应结果
   ├── 成功：RestBean.success("验证成功")
   ├── 失败：RestBean.failure(401, "错误信息")
   └── 异常：RestBean.failure(500, "服务器内部错误")
   ↓
5. 返回JSON响应给前端
```

### 1.4.3 功率预测数据查询流程
```
1. 前端发送数据查询请求
   ↓
2. GET /forecastPower 接口处理
   ├── FpowerController.forecastPower() 方法执行
   └── 记录方法调用日志
   ↓
3. 数据库查询操作
   ├── FpowerMapper.selectFpower() 查询所有预测功率数据
   ├── MyBatis-Plus执行SQL查询
   └── 返回List<Fpower>结果集
   ↓
4. 数据序列化处理
   ├── 使用FastJSON将对象转换为JSON字符串
   ├── JSONObject.toJSONString(l_forecastPower)
   └── 记录序列化结果日志
   ↓
5. 返回JSON字符串给前端
```

### 1.4.4 数据库连接流程
```
1. Spring Boot启动时读取application.properties
   ↓
2. 数据源配置初始化
   ├── 驱动类：com.mysql.cj.jdbc.Driver
   ├── 连接URL：jdbc:mysql://192.168.9.73:3306/pvfforecast
   ├── 用户名：root
   └── 密码：INT@4001093999
   ↓
3. MyBatis-Plus自动配置
   ├── 扫描Mapper接口
   ├── 生成代理实现类
   └── 注册到Spring容器
   ↓
4. 数据库连接池创建
   ↓
5. 准备接受数据库操作请求
```

### 1.4.5 异常处理流程
```
1. 业务方法执行过程中发生异常
   ↓
2. try-catch块捕获异常
   ├── 记录异常信息到控制台
   ├── 打印异常堆栈跟踪
   └── 构造错误响应
   ↓
3. 返回统一错误格式
   ├── RestBean.failure(500, "服务器内部错误")
   └── 前端接收到错误响应
```

### 1.4.6 跨域请求处理流程
```
1. 前端发送跨域请求
   ↓
2. @CrossOrigin注解生效
   ├── 自动添加CORS响应头
   ├── Access-Control-Allow-Origin: *
   ├── Access-Control-Allow-Methods: GET,POST,PUT,DELETE
   └── Access-Control-Allow-Headers: *
   ↓
3. 浏览器接收到CORS头信息
   ↓
4. 允许跨域请求通过
```

## 技术特点

### 现代化Java技术栈
- 使用Java 17 LTS版本，享受最新语言特性
- Spring Boot 3.5.0提供最新的企业级功能
- MyBatis-Plus简化数据库操作代码

### 企业级安全设计
- 集成Spring Security安全框架
- 支持多种认证方式
- 完整的权限控制体系

### 高性能数据处理
- FastJSON提供高性能JSON序列化
- MyBatis-Plus优化数据库查询
- 连接池管理数据库连接

### 完善的开发支持
- Lombok减少样板代码
- 完整的测试框架支持
- Maven标准化项目管理

### 微服务就绪
- RESTful API设计
- 统一的响应格式
- 完善的日志记录

这个光伏功率预测系统后端是一个基于Spring Boot 3的现代化Java应用，采用了企业级的技术栈，具备完善的用户认证、数据查询、异常处理等功能，为前端提供稳定可靠的API服务。