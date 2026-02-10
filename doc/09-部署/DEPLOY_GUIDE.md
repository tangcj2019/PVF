# 项目部署完整指南

## 目录
1. [Windows部署](#windows部署)
2. [Ubuntu 24.04部署](#ubuntu-2404部署)
3. [数据库表清单](#数据库表清单)

---

## Windows部署

### 前置要求
- JDK 17+
- Node.js 16+
- MySQL 8.0+
- Maven 3.6+

### 步骤1: 数据库初始化
```cmd
# 登录MySQL
mysql -u root -p

# 执行初始化脚本
source D:\PVF_WEB\doc\DEPLOY_COMPLETE.sql

# 或者直接导入
mysql -u root -p < D:\PVF_WEB\doc\DEPLOY_COMPLETE.sql
```

### 步骤2: 修改后端配置
编辑 `my-project-backend\src\main\resources\application.properties`:
```properties
spring.datasource.url=jdbc:mysql://localhost:3306/pvfforecast?useSSL=false&serverTimezone=UTC
spring.datasource.username=root
spring.datasource.password=你的密码
server.port=8080
```

### 步骤3: 打包后端
```cmd
cd my-project-backend
mvnw.cmd clean package -DskipTests
```
生成文件: `target\my-project-backend-0.0.1-SNAPSHOT.jar`

### 步骤4: 修改前端配置
创建 `my-project-frontend\.env.production`:
```
VITE_APP_BASE_API=http://localhost:8080
```

### 步骤5: 打包前端
```cmd
cd my-project-frontend
npm install
npm run build
```
生成目录: `dist\`

### 步骤6: 部署运行

#### 方式A: 分离部署(推荐)
```cmd
# 1. 启动后端
cd my-project-backend\target
java -jar my-project-backend-0.0.1-SNAPSHOT.jar

# 2. 使用Nginx部署前端
# 将 dist 目录内容复制到 nginx\html\
# 修改 nginx.conf:
server {
    listen 80;
    location / {
        root html;
        try_files $uri $uri/ /index.html;
    }
    location /api {
        proxy_pass http://localhost:8080;
    }
}
# 启动nginx
nginx.exe
```

#### 方式B: 合并部署
```cmd
# 将前端打包文件复制到后端
xcopy /E /I my-project-frontend\dist\* my-project-backend\src\main\resources\static\

# 重新打包后端
cd my-project-backend
mvnw.cmd clean package -DskipTests

# 运行
java -jar target\my-project-backend-0.0.1-SNAPSHOT.jar

# 访问: http://localhost:8080
```

### 步骤7: 创建Windows服务(可选)
创建 `start.bat`:
```batch
@echo off
cd /d %~dp0
java -jar my-project-backend-0.0.1-SNAPSHOT.jar
pause
```

---

## Ubuntu 24.04部署

### 前置要求
```bash
# 更新系统
sudo apt update && sudo apt upgrade -y

# 安装JDK
sudo apt install openjdk-17-jdk -y

# 安装Node.js
curl -fsSL https://deb.nodesource.com/setup_18.x | sudo -E bash -
sudo apt install nodejs -y

# 安装MySQL
sudo apt install mysql-server -y

# 安装Nginx
sudo apt install nginx -y
```

### 步骤1: 数据库初始化
```bash
# 启动MySQL
sudo systemctl start mysql
sudo systemctl enable mysql

# 安全配置
sudo mysql_secure_installation

# 导入数据库
sudo mysql -u root -p < /path/to/DEPLOY_COMPLETE.sql
```

### 步骤2: 上传项目文件
```bash
# 创建项目目录
sudo mkdir -p /opt/pvf-web
cd /opt/pvf-web

# 上传项目文件(使用scp或其他方式)
# scp -r my-project-backend user@server:/opt/pvf-web/
# scp -r my-project-frontend user@server:/opt/pvf-web/
```

### 步骤3: 修改后端配置
```bash
vi /opt/pvf-web/my-project-backend/src/main/resources/application.properties
```
```properties
spring.datasource.url=jdbc:mysql://localhost:3306/pvfforecast?useSSL=false&serverTimezone=UTC
spring.datasource.username=root
spring.datasource.password=你的密码
server.port=8080
```

### 步骤4: 打包后端
```bash
cd /opt/pvf-web/my-project-backend
./mvnw clean package -DskipTests
```

### 步骤5: 打包前端
```bash
cd /opt/pvf-web/my-project-frontend

# 创建生产环境配置
echo "VITE_APP_BASE_API=http://你的服务器IP:8080" > .env.production

# 安装依赖并打包
npm install
npm run build
```

### 步骤6: 配置Nginx
```bash
sudo vi /etc/nginx/sites-available/pvf-web
```
```nginx
server {
    listen 80;
    server_name 你的域名或IP;

    # 前端静态文件
    location / {
        root /opt/pvf-web/my-project-frontend/dist;
        try_files $uri $uri/ /index.html;
    }

    # 后端API代理
    location /api {
        proxy_pass http://localhost:8080;
        proxy_set_header Host $host;
        proxy_set_header X-Real-IP $remote_addr;
        proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;
    }
}
```

```bash
# 启用站点
sudo ln -s /etc/nginx/sites-available/pvf-web /etc/nginx/sites-enabled/
sudo nginx -t
sudo systemctl restart nginx
```

### 步骤7: 创建systemd服务
```bash
sudo vi /etc/systemd/system/pvf-backend.service
```
```ini
[Unit]
Description=PVF Web Backend Service
After=network.target mysql.service

[Service]
Type=simple
User=root
WorkingDirectory=/opt/pvf-web/my-project-backend
ExecStart=/usr/bin/java -jar /opt/pvf-web/my-project-backend/target/my-project-backend-0.0.1-SNAPSHOT.jar
Restart=on-failure
RestartSec=10

[Install]
WantedBy=multi-user.target
```

```bash
# 启动服务
sudo systemctl daemon-reload
sudo systemctl start pvf-backend
sudo systemctl enable pvf-backend

# 查看状态
sudo systemctl status pvf-backend

# 查看日志
sudo journalctl -u pvf-backend -f
```

### 步骤8: 防火墙配置
```bash
# 开放端口
sudo ufw allow 80/tcp
sudo ufw allow 8080/tcp
sudo ufw enable
```

---

## 数据库表清单

### 系统管理表 (3张)
1. `sys_user` - 用户表
2. `sys_role_permission` - 角色权限表
3. `sys_menu` - 菜单表

### 场站管理表 (1张)
4. `station_basic_info` - 场站基本信息表

### 配置文件表 (3张)
5. `config_fmeteorandpower` - 气象功率配置表
6. `config_ftpdownloadfiles` - FTP下载配置表
7. `config_https2sqltable` - HTTP到SQL配置表

### 前端数据表 (7张)
8. `front_cal_paras` - 计算参数表
9. `front_measure_weather` - 实测天气数据表
10. `front_measure_power` - 实测功率数据表
11. `front_forecast_weather` - 预测天气数据表
12. `front_forecast_ultrashortpower` - 超短期功率预测表
13. `extreme_weather_forecast` - 极端天气预测表
14. `extreme_weather_measure` - 极端天气实测表

### 评估数据表 (24张 - 按季节分表)
15-18. `eval_measure_power_[season]` - 实测功率评估表(春夏秋冬)
19-22. `eval_measure_weather_[season]` - 实测天气评估表(春夏秋冬)
23-26. `eval_forecast_weather_[season]` - 预测天气评估表(春夏秋冬)
27-30. `eval_sysA_forecast_power_[season]` - 系统A预测功率评估表(春夏秋冬)
31-34. `eval_sysB_forecast_power_[season]` - 系统B预测功率评估表(春夏秋冬)

### 仿真平台表 (6张)
35. `simulation_run` - 仿真运行记录表
36. `scenario_template` - 场景模板表
37. `scenario_parameter` - 场景参数表
38. `event_type` - 事件类型表
39. `event_parameter` - 事件参数表
40. `event_instance` - 事件实例表

**总计: 40张表**

---

## 验证部署

### 1. 检查数据库
```sql
USE pvfforecast;
SHOW TABLES;
-- 应该看到40张表

SELECT * FROM sys_user;
-- 应该有admin用户
```

### 2. 检查后端
```bash
# Windows
netstat -ano | findstr :8080

# Ubuntu
sudo netstat -tlnp | grep 8080

# 测试API
curl http://localhost:8080/api/menu/list
```

### 3. 访问前端
浏览器访问: `http://服务器IP`
- 用户名: admin
- 密码: admin123

---

## 常见问题

### 1. 数据库连接失败
- 检查MySQL是否启动
- 检查用户名密码是否正确
- 检查防火墙是否开放3306端口

### 2. 后端启动失败
- 检查JDK版本是否17+
- 检查端口8080是否被占用
- 查看日志文件

### 3. 前端无法访问后端
- 检查CORS配置
- 检查Nginx代理配置
- 检查后端是否正常运行

### 4. 表不存在错误
- 确认已执行DEPLOY_COMPLETE.sql
- 检查数据库名称是否为pvfforecast
- 检查表名大小写(Linux区分大小写)

---

## 快速部署脚本

### Windows快速部署
创建 `deploy-windows.bat`:
```batch
@echo off
echo ========== PVF Web 快速部署 ==========

echo [1/5] 初始化数据库...
mysql -u root -p < doc\DEPLOY_COMPLETE.sql

echo [2/5] 打包后端...
cd my-project-backend
call mvnw.cmd clean package -DskipTests
cd ..

echo [3/5] 打包前端...
cd my-project-frontend
call npm install
call npm run build
cd ..

echo [4/5] 复制前端文件到后端...
xcopy /E /I /Y my-project-frontend\dist\* my-project-backend\src\main\resources\static\

echo [5/5] 重新打包后端...
cd my-project-backend
call mvnw.cmd clean package -DskipTests
cd ..

echo ========== 部署完成 ==========
echo 运行命令: java -jar my-project-backend\target\my-project-backend-0.0.1-SNAPSHOT.jar
pause
```

### Ubuntu快速部署
创建 `deploy-ubuntu.sh`:
```bash
#!/bin/bash
echo "========== PVF Web 快速部署 =========="

echo "[1/5] 初始化数据库..."
sudo mysql -u root -p < doc/DEPLOY_COMPLETE.sql

echo "[2/5] 打包后端..."
cd my-project-backend
./mvnw clean package -DskipTests
cd ..

echo "[3/5] 打包前端..."
cd my-project-frontend
npm install
npm run build
cd ..

echo "[4/5] 配置Nginx..."
sudo cp my-project-frontend/dist/* /var/www/html/ -r

echo "[5/5] 启动服务..."
sudo systemctl restart pvf-backend
sudo systemctl restart nginx

echo "========== 部署完成 =========="
echo "访问: http://$(hostname -I | awk '{print $1}')"
```

---

## 联系支持
如有问题，请查看日志文件或联系技术支持。
