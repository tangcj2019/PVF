# 1.项目构建与命名



```.pro
debugpvf_tool/                          # 项目根目录
│
├── main.cpp                            # 程序主入口文件，负责创建和显示主窗口
├── mainwindow.cpp                      # 主窗口的实现文件
├── mainwindow.h                        # 主窗口的头文件
├── mainwindow.ui                       # 主窗口的界面设计文件
│
├── debugpvf_tool.pro                   # qmake 项目文件，定义项目配置和构建规则
│
├── src/                                # 【源文件目录】存放所有 .cpp 实现文件
│   │
│   ├── core_data_model.cpp             # 核心数据模型的实现，定义天气、功率等数据结构
│   ├── core_calculation_engine.cpp     # 核心计算引擎的实现，负责功率预测算法
│   ├── db_manager.cpp                  # 数据库管理基类的实现，提供通用数据库操作接口
│   ├── db_mysql_mng.cpp                # MySQL 数据库管理器的具体实现
│   ├── core_config_manager.cpp         # 核心配置管理器的实现，负责读写配置文件
│   │
│   ├── main_dlg.cpp                    # (可能已废弃或作为子模块) 主对话框实现
│   ├── debug_steps_dlg.cpp             # 调试步骤流程界面的实现
│   ├── load_forecast_weather_dlg.cpp   # 预测气象数据载入界面的实现
│   ├── load_measure_data_dlg.cpp       # 实采数据载入界面的实现
│   ├── calc_used_weather_dlg.cpp       # "可用气象"计算调试界面的实现
│   ├── calc_preliminary_power_dlg.cpp  # "初步功率"计算调试界面的实现
│   ├── calc_evaluation_weather_dlg.cpp # "评估气象"计算调试界面的实现
│   ├── calc_evaluation_power_dlg.cpp   # "评估功率"计算调试界面的实现
│   ├── dispatch_upload_dlg.cpp         # 调度上传界面的实现
│   │
│   ├── config_sys_dlg.cpp              # 系统设置主界面的实现
│   ├── config_database_dlg.cpp         # 数据库配置界面的实现
│   ├── config_weather_calcparam_dlg.cpp # 气象计算参数配置界面的实现
│   ├── config_power_calcparam_dlg.cpp  # 功率计算参数配置界面的实现
│   ├── config_evaluation_calcparam_dlg.cpp # 评估计算参数配置界面的实现
│   │
│   ├── util_file.cpp                   # 文件操作工具类的实现
│   └── util_plot.cpp                   # 绘图工具类的实现 (可能用于Qt Charts)
│
├── include/                            # 【头文件目录】存放所有 .h 声明文件
│   │
│   ├── core_data_model.h               # 核心数据模型的声明
│   ├── core_calculation_engine.h       # 核心计算引擎的声明
│   ├── db_manager.h                    # 数据库管理基类的声明
│   ├── db_mysql_mng.h                  # MySQL 数据库管理器的声明
│   ├── config_manager.h                # 核心配置管理器的声明
│   │
│   ├── main_dlg.h                      # 主对话框的声明
│   ├── debug_steps_dlg.h               # 调试步骤流程界面的声明
│   ├── load_forecast_weather_dlg.h     # 预测气象数据载入界面的声明
│   ├── load_measure_data_dlg.h         # 实采数据载入界面的声明
│   ├── calc_used_weather_dlg.h         # "可用气象"计算调试界面的声明
│   ├── calc_preliminary_power_dlg.h    # "初步功率"计算调试界面的声明
│   ├── calc_evaluation_weather_dlg.h   # "评估气象"计算调试界面的声明
│   ├── calc_evaluation_power_dlg.h     # "评估功率"计算调试界面的声明
│   ├── dispatch_upload_dlg.h           # 调度上传界面的声明
│   │
│   ├── config_sys_dlg.h                # 系统设置主界面的声明
│   ├── config_database_dlg.h           # 数据库配置界面的声明
│   ├── config_weather_calcparam_dlg.h  # 气象计算参数配置界面的声明
│   ├── config_power_calcparam_dlg.h    # 功率计算参数配置界面的声明
│   ├── config_evaluation_calcparam_dlg.h # 评估计算参数配置界面的声明
│   │
│   ├── file_util.h                     # 文件操作工具类的声明
│   └── plot_util.h                     # 绘图工具类的声明
│
├── ui/                                 # 【界面文件目录】存放所有 .ui 文件
│   │
│   ├── mainwindow.ui                   # 主窗口的界面布局文件
│   ├── main_dlg.ui                     # 主对话框的界面布局文件
│   ├── debug_steps_dlg.ui              # 调试步骤流程界面的布局文件
│   ├── load_forecast_weather_dlg.ui    # 预测气象数据载入界面的布局文件
│   ├── load_measure_data_dlg.ui        # 实采数据载入界面的布局文件
│   ├── calc_used_weather_dlg.ui        # "可用气象"计算调试界面的布局文件
│   ├── calc_preliminary_power_dlg.ui   # "初步功率"计算调试界面的布局文件
│   ├── calc_evaluation_weather_dlg.ui  # "评估气象"计算调试界面的布局文件
│   ├── calc_evaluation_power_dlg.ui    # "评估功率"计算调试界面的布局文件
│   ├── dispatch_upload_dlg.ui          # 调度上传界面的布局文件
│   │
│   ├── config_sys_dlg.ui               # 系统设置主界面的布局文件
│   ├── config_database_dlg.ui          # 数据库配置界面的布局文件
│   ├── config_weather_calcparam_dlg.ui # 气象计算参数配置界面的布局文件
│   ├── config_power_calcparam_dlg.ui   # 功率计算参数配置界面的布局文件
│   └── config_evaluation_calcparam_dlg.ui # 评估计算参数配置界面的布局文件
│
└── resources/                          # 【资源文件目录】
    │
    └── resources.qrc                   # Qt 资源集合文件，用于编译图片、图标等资源到程序中
    # 此目录下通常还会有一个 icons/ 或 images/ 子目录来存放实际的图片文件


```





# 2.主界面





1.MainWindow界面设计：分.cpp和.h文件
  1.1 默认大小为1000*800，可随鼠标拖拽改变大小，有最大最小还原功能，保持最后一次拖拽大小
  1.2页面分左右布局，左边为导航条，右边为页面显示区，默认左边为页面整个宽度的1/3，或者固定值，一般桌面程序导航条怎么设计，这就怎么设计。中间分隔线可以左右拖拽，调整左右页面的宽度。
 1.3导航条上有14个菜单项，
    1.调试步骤流程界面，点击后右侧显示debug_steps_dlg
    2.预测气象数据载入界面，点击后右侧显示load_forecast_weather_dlg
    3.实采数据载入界面，点击后右侧显示load_measure_data_dlg
    4."可用气象"计算调试界面 ,点击后右侧显示lcalc_used_weather_dlg
    5."初步功率"计算调试界面，点击后右侧显示calc_preliminary_power_dlg
    6."评估气象"计算调试界面，点击后右侧显示calc_evaluation_weather_dlg
    7."评估功率"计算调试界面，点击后右侧显示calc_evaluation_power_dlg
    8.调度上传界面 ,点击后右侧显示dispatch_upload_dlg
9.分割符号
   10.系统设置主界面，点击后右侧显示config_sys_dlg
    11.数据库配置界面 ,点击后右侧显示config_database_dlg
    12.气象计算参数配置界面，点击后右侧显示config_weather_calcparam_dlg
    13.功率计算参数配置界面，点击后右侧显示config_power_calcparam_dlg
    14.评估计算参数配置界面，点击后右侧显示config_evaluation_calcparam_dlg



3.2.调试步骤界面 

###    2.1.预测气象数据载入及入数据库界面 



   load_forecast_weather_dlg

 页面分上中下布局;初始值为：上:占1/5,中间占3/5，下占1/5,可鼠标拖动调整大小。


1.上：用来配置本模块的运行方式，定时运行还是手动运行。
1.1第一行，文字：运行模式；下拉菜单，用于点选运行模式（自动下载1次，自行下载2次，手动，其它）；
     文字：自动下载第1次时间：输入框，用于输入运行第1次自动下载的时间；
     文字：自动下载第2次时间：输入框，用于输入运行第2次自动下载的时间；

2.中间：分左右布局，大小初始化时平均分，可拖动变大小
    2.1 中间左侧：用于配置FTP下载的所有参数并执行下载
     2.1.1第一行，ftp下载的所有参数，如服务器地址，端口号，用户名，密码
     2.1.2第二行，ftp下载的文件存储路径，由用户点选配置并用
     2.1.3第三行，ftp下载的文件名拼接（前缀，中间，后缀）由对话框输入
     2.1.4第四行，ftp批量下载的日期输入框，起始时间日期，结束时间日期，
     2.1.5第五行，ftp批量执行按钮，点击ftp批量下载执行后：批量下载服务器上的文件到本地。
    2.2中间右侧：为批量把ftp下载的文件写入预测气象数据表中
      2.2.1第1行：起始时间和日期，结束时间和日期，
      2.2.2第2行：预测气象数据入库表名：输入框，手动输入 可输入多个
      2.2.5第3行：写入数据库操作按钮，点击此按钮后，读取ftp下载的文件存储路径下，按照ftp下载的文件名拼接规则的文件，解析文件（暂时不写），数据值写入表中。
       文件的个数为查询的起始日期到结束日期的文件个数。
       存入的表名一般为forecast_weather,front_forecast_weather 包含字符forecast_weather
       根据`forecast_time`判断表中是否已经存过了，如果存过了不存。

  3.底部，第一行：按钮，保存配置，读取配置。
       保存配置用于保存本页面上控件的值，
       读取配置用于读取本地配置文件并填充界面相应控件值。
       第二行：日志显示框。
\4. 配置文件与页面同名，json格式

5.数据库表格式如下
CREATE TABLE `forecast_weather`  (
 `id` int NOT NULL AUTO_INCREMENT,
 `forecast_time` datetime NULL DEFAULT NULL,
 `data_time` datetime NULL DEFAULT NULL,
 `temperature` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `inverter_tem` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `airpressure` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `humidity` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `winddirection` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `windspeed` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `rainfall` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `cloudcover` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `radiation` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `radiation_coe1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `weather_coe1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `model_coe1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `inuse_capacity` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `scatter` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `normalright` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `radiation_fz` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
 PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 384306 CHARACT







6.ftp下载

ftp://192.144.163.213 用户名: njytl 密码：njytl123



|      | ftp                      | teamview              | 联系人             |
| ---- | ------------------------ | --------------------- | ------------------ |
| 固镇 | 81.70.160.225            | 1344199910：          | 石工： 15155539457 |
|      | njytl1：njytl123         |                       |                    |
|      | INTDYTH                  |                       |                    |
| 申鑫 |                          | 155723932：4001093999 | 张 ：15150511523   |
|      | njytl2：njytl123         |                       |                    |
|      | INTLYZB                  |                       |                    |
|      | ftp.horizonenergy.com.cn |                       |                    |
|      | 联系人：13506222465      |                       |                    |

load_forecast_weather_dlg

#### 1.模块配置

2025/10/20 7:30

2025/10/20 19:30



#### 2.FTP下载参数配置

81.70.160.225
21
njytl1
njytl123
D:/QtPrj/debugpvf_tool/download_files
INTDYTH-
sun-
08.txt,20.txt

2025/10/20 10:48

2025/10/21 10:48



#### 3.写入数据库参数配置



2025/10/20 10:48
forecast_weather,front_forecast_weather



























### 2.2.实采数据载入及入数据库调试界面 



 页面分上中下布局;初始值为：上:占1/5,中间占3/5，下占1/5,可鼠标拖动调整大小。


1.上：用来配置本模块的运行方式，定时运行还是手动运行。
  1.1第一行，文字：运行模式；下拉菜单，用于点选运行模式（自动运行，手动，其它）；

  1.1第二行，文字：httpAPI参数配置；后面是HTTP需要用的参数及控件输入框。 

2.中间：分左右布局，大小初始化时平均分，可拖动变大小
    2.1 中间左侧：获取逆变器实采数据入数据库表
     2.1.1第一行，功率补数据日期时间，时间控件
     2.1.1第二行，逆变器状态 对应数据表名 输入框 可输入多个表名  执行按钮
     2.1.2第三行，实测功率   对应数据表名 输入框 可输入多个表名  执行按钮
     2.1.3第四行，开机容量   对应数据表名 输入框，可输入多个表名  执行按钮
     2.1.4第五行，电机      对应数据表名 输入框，可输入多个表名  执行按钮
     2.1.5第六行，计算总和  对应数据库表名 输入框，可输入多个表名  执行按钮
     2.1.6点击执行按钮执行对应的表操作，具体为用“功率补数据日期时间”，补对应表的数据，值为当前时间的下一个15分钟值。

​    2.2中间右侧：
​     2.2.1第一行，气象补数据日期时间，时间控件
​     2.2.2第二行，实测气象数据 对应数据表名 输入框 可输入多个表名  执行按钮
​     2.2.3点击执行按钮执行对应的表操作，具体为用“气象补数据日期时间”，补对应表的数据，值为当前时间的下一个15分钟值。

  

3.底部，第一行：按钮，保存配置，读取配置。
       保存配置用于保存本页面上控件的值，
       读取配置用于读取本地配置文件并填充界面相应控件值。
       第二行：日志显示框。

4. 配置文件与页面同名，json格式

   

   5.数据表格式示例
   CREATE TABLE `measure_dj`  (
     `id` int NULL DEFAULT NULL,
     `curtime` datetime NULL DEFAULT NULL,
     `powervalue` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
     `station_id` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL
   ) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;



CREATE TABLE `measure_kjrl`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT CURRENT_TIMESTAMP,
  `NBQ1capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ2capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ3capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ5capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ7capacity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 216707 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

CREATE TABLE `measure_nbqzt`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT CURRENT_TIMESTAMP,
  `NBQ1State` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ3State` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `NBQ5State` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 216714 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

CREATE TABLE `measure_power`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT NULL,
  `total_p` varchar(250) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `total_e` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `total_kjrl` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;



CREATE TABLE `measure_weather`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `curtime` datetime NULL DEFAULT CURRENT_TIMESTAMP,
  `airpressure` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '气压',
  `humidity` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '湿度',
  `radiation` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '辐射',
  `radiation_fz` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `scatter` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '散射',
  `temperature` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '温度',
  `winddirection` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '风向',
  `windspeed` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL COMMENT '风速',
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 58793 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;













###   2.3计算-气象-可用气象调试界面 

















###   2.4计算-可用气象-初步功率界面 



页面分上中下布局;初始值为：上:占1/5,中间占3/5，下占1/5,可鼠标拖动调整大小。


1.上：用来配置本模块的运行方式，定时运行还是手动运行。
  1.1第一行，文字：运行模式；下拉菜单，用于点选运行模式（自动运行，手动，其它）；
  1.2第二行，参数配置：电站装机容量，最大辐照度综合效率，经度，纬度，输入框和文字

  

2.中间：分左右布局，大小初始化时平均分，可拖动变大小
    2.1 中间左侧：
     2.1.1第1行，预测功率补数据  开始日期时间，时间控件，结束日期时间  时间控件
     2.1.2第2行，短期功率预测   对应数据表名 输入框 可输入多个表名；
     2.1.3第3行，短期功率补数据方式：下拉菜单点选补数据的算法； 短期功率基础值：输入对话框
     2.1.4第4行，按钮：执行短期功率补数据

​     2.1.5第5行，超短期功率预测   对应数据表名 输入框 可输入多个表名；
​     2.1.6第6行，超短期功率补数据方式：下拉菜单点选补数据的算法； 超短期功率基础值：输入对话框
​     2.1.6第7行，按钮：执行短期功率补数据

​     2.1.1第6行， 补数据方式：下拉菜单点选补数据的算法；  
​     2.1.1第7行， 基础值：输入对话框；执行按钮
​     2.1.3第四行，理论功率预测   对应数据表名 输入框，可输入多个表名；
补数据方式：下拉菜单点选补数据的算法；  
​     基础值：输入对话框；执行按钮

​      

3.底部，第一行：按钮，保存配置，读取配置。
       保存配置用于保存本页面上控件的值，
       读取配置用于读取本地配置文件并填充界面相应控件值。
       第二行：日志显示框。

配置文件与页面同名，json格式



5。补数据方式：其中一种叫物理模型数据生成器，这个物理模型数据生成器是一个独立的类。分.cpp和.h

  5.1 预测功率数据生成规则：
     5.1.1确定白天时段，`data_time` < 日出 或 `data_time` > 日落 功率值为0
     5.1.2构建日间正玄波：
         在白天时段，我们将时间映射到一个 [0, π] 的区间。
          normalized_time = (data_time - sunrise_time) / (sunset_time - sunrise_time) * π    
然后计算正弦值：sine_factor = sin(normalized_time)。这个 sine_factor 的值在 (0, 1) 之间，在正午时分达到峰值。
    5.1.3 要输入一个基础值，上下限为此值的80%-120%



5.2预测气象数据值规则：

​    5.2.1确定白天时段，`data_time` < 日出 或 `data_time` > 日落 气象值为0
​    5.2.2构建日间正玄波：
​         在白天时段，我们将时间映射到一个 [0, π] 的区间。
​          normalized_time = (data_time - sunrise_time) / (sunset_time - sunrise_time) * π    
然后计算正弦值：sine_factor = sin(normalized_time)。这个 sine_factor 的值在 (0, 1) 之间，在正午时分达到峰值。
​    5.2.3 每种气象数据根据气象物理意义设定上下限，且有一组基础值。

​    

##### 2.4.1点击：执行短期功率补数据按钮



1.上传的是我程序的部分代码
calc_preliminary_power_dlg 为 一个操作数据库表的界面
pvpowercalculator 为 计算功率的类
irradiancecalculator 为计算辐照度的类

在点击calc_preliminary_power_dlg



点击：执行短期功率补数据按钮：完成如下的任务
1.获取短期功率补数据的参数：
  短期功率补数据起始日期时间：控件 开始日期时间 格式化为QTime(0,0,0) 如QDateTime  startDate(QDate(2025, 4, 28), QTime(0, 0, 0));

  短期功率补数据结束日期时间：控件 结束日期时间 格式化为QTime(0,0,0) 如QDateTime  endDate(QDate(2025, 5, 28), QTime(0, 0, 0));

  短期功率补数据对应数据表名，多个： 为控件 短期功率预测   对应数据表名的值，以逗号隔开，是多个值。
  

  短期功率补数据方式为：参数计算，数据模拟器，其它
  

2.当选择为参数计算时，伪代码如下：

  帮我先分析梳理伪代码的流程，再写代码  

```
void insertdatas_short_powers(const QDateTime& startDate,const QDateTime& endDate,tablenames多个，const QString& station_id)
{
     QString strmsg,sql;
      try {
         // 1.计算需要插入的总天数
         int totalDays = startDate.daysTo(endDate) + 1;
         if (totalDays <= 0)
         {
             strmsg = "Invalid date range";
             LogManager::logCMN(strmsg, LogSeverity::Info);
             return ;
         }
        //2.遍历每张表
         for（tablenames ）
          {
           //3.遍历每一天
          QDateTime forecastdateTime = startDate;
          for (int day = 0; day < totalDays; ++day)
          {
                 // 设置forecast_time为当前日期的00:00:00
                 if (!insertdatas_short_power(forecastdateTime,每个表名称,station_id))
                 {
                        return ;
                 }
                forecastdateTime = forecastdateTime.addDays(1);
         }
         }
      }

  catch (const std::exception& e) {

      QString strmsg = "Exception in CSU_fmeteorandpower::insertdatas_cal ";
      strmsg +=e.what();
      LogManager::logCMN(strmsg,LogSeverity::Info);
       return ;

  }
  catch (...) {
      QString strmsg = "Unknown exception in CSU_fmeteorandpower::insertdatas_cal ";
      LogManager::logCMN(strmsg,LogSeverity::Info);
       return ;

  }

 }


void insertdatas_short_powers(const QDateTime forecastTime,const QString& tablename，const QString& station_id)
{
    QString strmsg,sql;
     try {

        if (m_mysqldb.m_db.isOpen())
        { 
          if(!preFPower_cal(forecastTime,tablename，m_station_id))
          {
            freshtableCalparas();            //刷新参数
            if(getFweather_cal(forecastTime,tablename，m_station_id))                     //3.获取预测气象数据m_radiationDBValues
            {
                getFcoe_cal(m_station_id);
                calFradiation_cal(forecastTime,m_cal_ill_type);           //2.计算辐照度数据  m_radiationUseValues
                calandstoreFPower_cal(forecastTime，tablename);     //9.存储预测功率的
            }
          }
        }
        else
        {
            // 数据库未打开的日志提示
            strmsg = "-----insertForecastPower- db not open";
            LogManager::logCMN(strmsg, LogSeverity::Info);
            return false;
        }
        return true;

    }
    catch (const std::exception& e) {

        QString strmsg = "Exception in CSU_fmeteorandpower::insertForecastPower_cal ";
        strmsg +=e.what();
        LogManager::logCMN(strmsg,LogSeverity::Info);
         return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in CSU_fmeteorandpower::insertForecastPower_cal ";
        LogManager::logCMN(strmsg,LogSeverity::Info);
         return false;

    }
    return true;
}

}


bool preFPower_cal(const QDateTime forecastdatetime,const QString& tablename，QString stationid)
{
     QString strmsg ,sql;
    try {
           // 查询数据库，判断是否已经存储过，返回false
           sql = QString("SELECT count(*) FROM `pvfforecast`.'%1' WHERE forecast_time ='%2'  AND station_id ='%3' ")
                          .arg(tablename)
                         .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                         .arg(stationid);
        if (!m_mysqldb.m_query.exec(sql))
        {
           // 查询执行失败（如语法错误），按“无记录”处理或报错
           strmsg = "sql=";
           strmsg +=sql;                       
           strmsg +=m_mysqldb.m_query.lastError().text();
           LogManager::logCMN(strmsg,LogSeverity::Info);
           //qDebug() << strmsg;
           return false;
       }

        // 如果有记录
        if (m_mysqldb.m_query.next())
        {

          int record_count=m_mysqldb.m_query.value("count(*)").toInt();
          if(record_count==0)
          {
              strmsg = "sql=";
              strmsg +=sql;
              strmsg +="record_count=0,未预测过";
              LogManager::logCMN(strmsg,LogSeverity::Info);
              return false;
          }
          else
          {
              strmsg = "sql=";
              strmsg +=sql;
              strmsg +="record_count=";
              strmsg +=record_count;
            //  LogManager::logCMN(strmsg,LogSeverity::Info);
              return true;
          }

        }
         
       }
    catch (const std::exception& e)
    {
           
        strmsg = "---Exception in preFPower_cal";
        strmsg +=e.what();
        LogManager::logCMN(strmsg,LogSeverity::Info);

        return false;
    }
    catch (...)
    {      
        strmsg = "---Exception in preFPower_cal";
        LogManager::logCMN(strmsg,LogSeverity::Info);
        return  false;
    }

}

bool freshtableCalparas()
{
    QString msg ;

    try {
        msg= "---freshtableCalparas()";
        LogManager::logCMN(msg, LogSeverity::Info);
        //qDebug() << msg;
        if(m_mysqldb.m_db.isOpen())
        {
            QSqlQuery query(m_mysqldb.m_db);
            QString tablename="cal_paras";
            QString sql=QString("SELECT * FROM `%1`  ORDER BY `curtime` DESC LIMIT 1").arg(tablename);
            if (!query.exec(sql))
            {
                 msg= "---freshtableCalparas() check fail:";
                 msg +=query.lastError().text();
                 LogManager::logCMN(msg, LogSeverity::Info);
                 //qDebug() << msg;
                 return false;
            }
            if (query.next())
             {
                // 从数据库读取值并赋给成员变量
                m_cal_ill_m_φ = query.value("m_cal_ill_m_φ").toString();
                m_cal_ill_m_longitude=query.value("m_cal_ill_m_longitude").toString();
                m_cal_ill_m_pvmoduleβ = query.value("m_cal_ill_m_pvmoduleβ").toString();
                m_cal_ill_m_pvmoduleγ = query.value("m_cal_ill_m_pvmoduleγ").toString();
                m_cal_ill_m_h = query.value("m_cal_ill_m_h").toString();
                m_cal_ill_m_γ = query.value("m_cal_ill_m_γ").toString();
                m_cal_ill_m_θz = query.value("m_cal_ill_m_θz").toString();
                m_cal_ill_m_Θ = query.value("m_cal_ill_m_Θ").toString();
                m_cal_ill_m_δ = query.value("m_cal_ill_m_δ").toString();
                m_cal_ill_m_ω = query.value("m_cal_ill_m_ω").toString();
                m_cal_ill_m_dayyear = query.value("m_cal_ill_m_dayyear").toString();
                m_cal_ill_m_ai = query.value("m_cal_ill_m_ai").toString();
                m_cal_ill_m_bif = query.value("m_cal_ill_m_bif").toString();
                m_cal_ill_m_Hi = query.value("m_cal_ill_m_Hi").toString();
                m_cal_ill_m_A = query.value("m_cal_ill_m_A").toString();
                m_cal_ill_m_a = query.value("m_cal_ill_m_a").toString();
                m_cal_ill_m_b = query.value("m_cal_ill_m_b").toString();
                m_cal_ill_m_c = query.value("m_cal_ill_m_c").toString();
                m_cal_ill_m_fn_1 = query.value("m_cal_ill_m_fn_1").toString();
                m_cal_ill_m_fn_2 = query.value("m_cal_ill_m_fn_2").toString();
                m_cal_ill_m_fn_3 = query.value("m_cal_ill_m_fn_3").toString();
                m_cal_ill_type = query.value("m_cal_ill_type").toString();

                m_cal_power_DEFAULT_INI_m_count = query.value("m_cal_power_DEFAULT_INI_m_count").toString();
                m_cal_power_DEFAULT_AGING_LOSS = query.value("m_cal_power_DEFAULT_AGING_LOSS").toString();
                m_cal_power_DEFAULT_MISMATCH_LOSS = query.value("m_cal_power_DEFAULT_MISMATCH_LOSS").toString();
                m_cal_power_DEFAULT_DUST_LOSS = query.value("m_cal_power_DEFAULT_DUST_LOSS").toString();
                m_cal_power_DEFAULT_LINE_LOSS = query.value("m_cal_power_DEFAULT_LINE_LOSS").toString();
                m_cal_power_DEFAULT_STATION_LOSS = query.value("m_cal_power_DEFAULT_STATION_LOSS").toString();
                m_cal_power_DEFAULT_INI_f_n1 = query.value("m_cal_power_DEFAULT_INI_f_n1").toString();
                m_cal_power_DEFAULT_INI_f_n2 = query.value("m_cal_power_DEFAULT_INI_f_n2").toString();
                m_cal_power_DEFAULT_INI_f_n3 = query.value("m_cal_power_DEFAULT_INI_f_n3").toString();
                m_cal_power_DEFAULT_INI_f_A = query.value("m_cal_power_DEFAULT_INI_f_A").toString();
                m_cal_power_DEFAULT_INI_f_Ta = query.value("m_cal_power_DEFAULT_INI_f_Ta").toString();
                m_cal_power_DEFAULT_INI_f_Tw = query.value("m_cal_power_DEFAULT_INI_f_Tw").toString();
                m_cal_power_DEFAULT_ratedPower= query.value("m_cal_power_DEFAULT_ratedPower").toString();;          // 额定功率 (W)
                m_cal_power_DEFAULT_moduleCount= query.value("m_cal_power_DEFAULT_moduleCount").toString();;         // 组件数量
                m_cal_power_DEFAULT_inverterEfficiency= query.value("m_cal_power_DEFAULT_inverterEfficiency").toString();;  // 逆变器效率 (0-1)


              
                msg= "---freshtableCalparas successful!";
                msg +=query.lastError().text();
                LogManager::logCMN(msg, LogSeverity::Info);
                //qDebug() << msg;
                return true;
             }
          }
          else
          {
            msg= "---freshtableCalparas() opendb error!";
            LogManager::logCMN(msg, LogSeverity::Info);
            //qDebug() << msg;
            return false;
          }
       }
      catch (const std::exception& e)
      {
         msg= "---freshtableCalparas() Exception=";
         msg+=e.what();
         LogManager::logCMN(msg, LogSeverity::Info);
         //qDebug() << msg;
         return false;
        }
       catch (...)
       {
          msg= "---freshtableCalparas() Unknown Exception";
          LogManager::logCMN(msg, LogSeverity::Info);
          //qDebug() << msg;
          return false;
          }
}

 
 void getFcoe_cal(QString station_id)
{
    QString strmsg ,sql;
   try {
          // 查询数据库，判断是否已经存储过，返回false
          sql = QString("SELECT * FROM `pvfforecast`.`coe_forecast` where station_id ='%1' ORDER BY `curtime` DESC LIMIT 1;  ")
                        .arg(station_id);
           if (m_mysqldb.executeQuery(sql))
          {
           QString str;
           // 如果有记录处理查询结果
       //   int i=0;
               if (m_mysqldb.m_query.next())
               {

                   str = m_mysqldb.m_query.value("temperature_coef").toString();
                   if (!str.isEmpty())
                   {
                       m_temperature_coe=str; // 温度
                   }

                   str = m_mysqldb.m_query.value("airpressure_coef").toString();
                   if (!str.isEmpty())
                   {
                       m_airpressure_coe=str;// 气压
                   }

                   str = m_mysqldb.m_query.value("humidity_coef").toString();
                   if (!str.isEmpty()) {
                       m_humidity_coe=str;// 湿度
                   }

                   str = m_mysqldb.m_query.value("winddirection_coef").toString();
                   if (!str.isEmpty()) {
                       m_winddirection_coe=str;// 风向
                   }

                   str = m_mysqldb.m_query.value("windspeed_coef").toString();
                   if (!str.isEmpty()) {
                       m_windspeed_coe=str;// 风速
                   }

            /*       str = m_mysqldb.m_query.value("rainfall_coef").toString();
                   if (!str.isEmpty()) {
                       m_rainfall_coe=str;// 降雨量
                       }

                   str = m_mysqldb.m_query.value("cloudcover_coef").toString();
                   if (!str.isEmpty())
                   {
                       m_cloudcover_coe=str; // 云量
                   }*/

                   str = m_mysqldb.m_query.value("radiation_coef").toString();
                   if (!str.isEmpty())
                   {
                       m_radiation_coe=str;//预测辐照度

                   }

               }
           }
          else
         {

              // 查询执行失败（如语法错误），按“无记录”处理或报错
              strmsg = "---sql=";
              strmsg +=sql;
              strmsg +=m_mysqldb.m_query.lastError().text();
              LogManager::logCMN(strmsg,LogSeverity::Info);
              //qDebug() << strmsg;
              return ;
        }

      }
   catch (const std::exception& e)
   {

       strmsg = "---Exception in getFcoe_cal";
       strmsg +=e.what();
       LogManager::logCMN(strmsg,LogSeverity::Info);

       return ;
   }
   catch (...)
   {
       strmsg = "---Exception in getFcoe_cal";
       LogManager::logCMN(strmsg,LogSeverity::Info);
       return  ;
   }


}
 
 
 void calFradiation_cal(const QDateTime forecastdatetime,QString cal_ill_type)
{
    QString msg;
    try {

            // 使用IrradianceCalculator类计算辐照度
                IrradianceCalculator calill;
                m_radiationUseValues.clear();

                // 设置计算参数
                calill.setLatitude(m_cal_ill_m_φ.toDouble());
                calill.setlongitude(m_cal_ill_m_longitude.toDouble());
                calill.setPVModuleTilt(m_cal_ill_m_pvmoduleβ.toDouble());
                calill.setPVModuleAzimuth(m_cal_ill_m_pvmoduleγ.toDouble());
                calill.setHeight(m_cal_ill_m_h.toDouble());
                calill.setAzimuth(m_cal_ill_m_γ.toDouble());
                calill.setZenithAngle(m_cal_ill_m_θz.toDouble());
                calill.setIncidenceAngle(m_cal_ill_m_Θ.toDouble());
                calill.setDeclination(m_cal_ill_m_δ.toDouble());
                calill.setHourAngle(m_cal_ill_m_ω.toDouble());
                calill.setDayOfYear(m_cal_ill_m_dayyear.toInt());
                calill.setAlbedo(m_cal_ill_m_ai.toDouble());
                calill.setBifacialFactor(m_cal_ill_m_bif.toDouble());
                calill.setIrradiance(m_cal_ill_m_Hi.toDouble());
                calill.setArea(m_cal_ill_m_A.toDouble());

                // 设置计算系数
                  calill.setCoefficients(
                      m_cal_ill_m_a.toDouble(),
                      m_cal_ill_m_b.toDouble(),
                      m_cal_ill_m_c.toDouble()
                  );

                  // 设置修正因子
                  calill.setCorrectionFactors(
                      m_cal_ill_m_fn_1.toDouble(),
                      m_cal_ill_m_fn_2.toDouble(),
                      m_cal_ill_m_fn_3.toDouble()
                  );
                 // QDateTime curDateTime = QDateTime::currentDateTime();
                  QDate curDate = forecastdatetime.addDays(1).date();
                  
                  double d_value=0;
                  double d_illdb=0;
                  double d_scatter=0;

                  calill.m_directRadiation=0;
                  calill.longitude=118.78;
                  calill.latitude=32.04;
                  calill.localMeridian=117; //本地子午线
                  calill.day=curDate.dayOfYear();
               
                  calill.padType=1;
                  calill.installAngle=37.22;//m_cal_ill_m_pvmoduleβ.toDouble();
                  calill.reflectance=0.5;//m_cal_ill_m_ai.toDouble();
                  calill.plateAzimuth=45;//m_cal_ill_m_pvmoduleγ.toDouble();

                     //有值用预测值
                  //  if ((m_scatters.size() >= (MAX_DAY * 96))&&(m_radiationDBValues.size()>= (MAX_DAY * 96)))
                  if (m_radiationDBValues.size()>= (MAX_DAY * 96))
                    {
                       for (int i = 0; i < 960; i++)    // 计算最多10天的日期和时间
                       {
                            d_illdb = m_radiationDBValues.at(i).toDouble();
                            if(d_illdb<0)
                            {
                                d_illdb=0;
                            }
                            d_scatter=m_scatters.at(i).toDouble();
                            if(d_scatter<0)
                            {
                                d_scatter=0;
                            }                           
                            d_value=calill.calculate(cal_ill_type,d_illdb,d_scatter);
                            if(d_value<1)
                            {
                                d_value=0;
                            }
                        //   d_value=calill.calculate(m_cal_ill_type,d_illdb,d_scatter);
                            m_radiationUseValues.append(d_illdb);
                       }
                   //    printDoubleList(m_radiationUseValues,"m_radiationUseValues");
                       if(m_radiationUseValues.size()>=960)
                       {
                           msg= "---CSU_fmeteorandpower::m_radiationUseValues==960!";
                           LogManager::logCMN(msg, LogSeverity::Info);
                       }
                       else
                       {
                           msg= "---CSU_fmeteorandpower::calFradiation m_radiationUseValues!=960";
                           LogManager::logCMN(msg, LogSeverity::Info);
                       }
                    }


            return ;
           }
        catch (const std::exception& e)
        {

            msg= "---CSU_fmeteorandpower::Exception in calirradiance:";
             msg+=e.what();
            LogManager::logCMN(msg, LogSeverity::Info);
            //qDebug() << msg;
            return ;
        }
        catch (...)
        {
            msg= "---Unknown exception in calirradiance:";
            LogManager::logCMN(msg, LogSeverity::Info);
            //qDebug() << msg;
            return ;
        }
        return ;

}
void calandstoreFPower_cal(const QDateTime forecastdateime，QString tablename)
{
     QString msg,sql;
    try {
         PowerCalculator powercal;
         powercal.m_cal_power_DEFAULT_INI_m_count=m_cal_power_DEFAULT_INI_m_count;
         powercal.m_cal_power_DEFAULT_AGING_LOSS=m_cal_power_DEFAULT_AGING_LOSS;
         powercal.m_cal_power_DEFAULT_MISMATCH_LOSS=m_cal_power_DEFAULT_MISMATCH_LOSS;
         powercal.m_cal_power_DEFAULT_DUST_LOSS=m_cal_power_DEFAULT_DUST_LOSS;
         powercal.m_cal_power_DEFAULT_LINE_LOSS=m_cal_power_DEFAULT_LINE_LOSS;
         powercal.m_cal_power_DEFAULT_STATION_LOSS=m_cal_power_DEFAULT_STATION_LOSS;
         powercal.m_cal_power_DEFAULT_INI_f_n1=m_cal_power_DEFAULT_INI_f_n1;
         powercal.m_cal_power_DEFAULT_INI_f_n2=m_cal_power_DEFAULT_INI_f_n2;
         powercal.m_cal_power_DEFAULT_INI_f_n3=m_cal_power_DEFAULT_INI_f_n3;
         powercal.m_cal_power_DEFAULT_INI_f_A=m_cal_power_DEFAULT_INI_f_A;
         powercal.m_cal_power_DEFAULT_INI_f_Ta=m_cal_power_DEFAULT_INI_f_Ta;
         powercal.m_cal_power_DEFAULT_INI_f_Tw=m_cal_power_DEFAULT_INI_f_Tw;
         powercal.m_cal_power_DEFAULT_moduleCount=m_cal_power_DEFAULT_moduleCount;         // 组件数量
         powercal.m_cal_power_DEFAULT_inverterEfficiency=m_cal_power_DEFAULT_inverterEfficiency;
         powercal.m_cal_power_DEFAULT_ratedPower=m_cal_power_DEFAULT_ratedPower;

         double d_forecastpowervalue;
         QStringList powerValues,lowerLimits,upperLimits;
         double d_radiationuse=0;
         int radiationsize=m_radiationUseValues.size();
         if(radiationsize!=960)
         {
             msg = "calandstoreFPower_cal--m_radiationUseValues!=960";
             LogManager::logCMN(msg,LogSeverity::Info);
                  return;
         }

         QDateTime dataDatetime=forecastdateime.addDays(1);
         for (int i = 0; i < 960; i++)
         {
             d_radiationuse=m_radiationUseValues.at(i);
             powercal.setdefaultParas();
             powercal.setParas2double();
             powercal.m_Illuminationuse=m_radiationUseValues.at(i);
          //   d_forecastpowervalue=powercal.calculateComprehensivePower();
             d_forecastpowervalue=powercal.calculateTheoreticalPower();
             powerValues.append(QString::number(d_forecastpowervalue,'f', 2));
             lowerLimits.append(QString::number(d_forecastpowervalue * 0.95, 'f', 2));
             upperLimits.append(QString::number(d_forecastpowervalue * 1.05, 'f', 2));
          //   qDebug() << "calandstoreFPower---i="<<i
            //           <<"---calandstoreFPower_cal="<<QString::number(d_forecastpowervalue,'f', 2);        



             sql = QString("INSERT INTO `pvfforecast`.%1 "
                  "(forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id) "
                  "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8')")
.arg(tablename)
.arg(forecastdateime.toString("yyyy-MM-dd 00:00:00"))
                  .arg(forecastdateime.toString("yyyy-MM-dd 00:00:00"))
                  .arg(dataDatetime.toString("yyyy-MM-dd hh:mm:ss"))
                  .arg("P")
                  .arg(powerValues.at(i))
                  .arg(lowerLimits.at(i))
                  .arg(upperLimits.at(i))
                  .arg(m_station_id);
             // 执行 SQL 并判断结果
             if (!m_mysqldb.executeQuery(sql))
             {
                 msg = "calandstoreFPower_cal error: " + m_mysqldb.m_query.lastError().text();
                 LogManager::logCMN(msg, LogSeverity::Info);
                 
             }
             else
             {
                 msg = "calandstoreFPower_cal successful sql= " + sql;
                 LogManager::logCMN(msg, LogSeverity::Info);
                 
             }
             dataDatetime=dataDatetime.addSecs(15 * 60);
           }
         //  printStringList(powerValues,"PowerValue");
    }
    catch (const std::exception& e)
    {

        msg= "---Exception in calandstoreFPower:";
        msg+=e.what();
        LogManager::logCMN(msg, LogSeverity::Info);
        //qDebug() << msg;
        return ;
    }
    catch (...)
    {
        msg= "---Unknown exception in calandstoreFPower:";
        LogManager::logCMN(msg, LogSeverity::Info);
        //qDebug() << msg;
        return ;
    }
        return ;

}
 
 
 
 
 
 
 
```







2.当选择为 数据模拟器时,

   流程跟上面的一样，但是数据值是这个物理模型数据生成器造出来的，是一个独立的类。分.cpp和.h

   预测功率数据生成规则：
   2.1确定白天时段，`data_time` < 日出 或 `data_time` > 日落 功率值为0
   2.2构建日间正玄波：
         在白天时段，我们将时间映射到一个 [0, π] 的区间。
          normalized_time = (data_time - sunrise_time) / (sunset_time - sunrise_time) * π    
然后计算正弦值：sine_factor = sin(normalized_time)。这个 sine_factor 的值在 (0, 1) 之间，在正午时分达到峰值。
    2.3 要输入一个基础值，上下限为此值的80%-120%







2.4.2点击：执行超短期功率补数据按钮

1.上传的是我程序的部分代码
calc_preliminary_power_dlg 为 一个操作数据库表的界面
pvpowercalculator 为 计算功率的类文件
irradiancecalculator 为计算辐照度的类文件

sunriseset为计算日出日落的类文件


在点击calc_preliminary_power_dlg页面上的按钮：执行短期功率补数据按钮：
实现如下的功能  对于短期功率补数据的实现封装成一个类，全小写，分.cpp和.h文件；类名为：动词_名词_后缀；不要中文，UTF-8格式
1.获取短期功率补数据的参数：
  超短期功率补数据起始日期时间：控件 开始日期时间 格式化为QTime(0,0,0) 如QDateTime  startDate(QDate(2025, 4, 28), QTime(0, 0, 0));

  超短期功率补数据结束日期时间：控件 结束日期时间 格式化为QTime(0,0,0) 如QDateTime  endDate(QDate(2025, 5, 28), QTime(0, 0, 0));

  超短期功率补数据对应数据表名，多个： 为控件 短期功率预测   对应数据表名的值，以逗号隔开，是多个值。
  

  超短期功率补数据方式为：参数计算，数据模拟器，其它
  

2.当选择为参数计算时；实现一个在起始截止日期内，对于指定表名（多个）按补数据方式，插入数据的功能函数

下面的代码是插入一条数据记录的代码

2.1 帮我先分析梳理伪代码的流程，再写成代码

2.2 一天是每15分钟插入一条数据记录的了，














6.数据表格式示例CREATE TABLE `forecast_power`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `valuename` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `powervalue` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `powervalue_lowerlimit` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `powervalue_upperlimit` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 380975 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;

CREATE TABLE `forecast_shortpower`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `valuename` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `powervalue` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `powervalue_lowerlimit` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `powervalue_upperlimit` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 17 CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic;

SET FOREIGN_KEY_CHECKS = 1;

CREATE TABLE `forecast_weather`  (
  `id` int NOT NULL AUTO_INCREMENT,
  `forecast_time` datetime NULL DEFAULT NULL,
  `data_time` datetime NULL DEFAULT NULL,
  `temperature` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `inverter_tem` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `airpressure` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `humidity` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `winddirection` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `windspeed` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `rainfall` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `cloudcover` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `radiation` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `radiation_coe1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `weather_coe1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `model_coe1` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `inuse_capacity` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `scatter` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `normalright` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `radiation_fz` varchar(200) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  `station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,
  PRIMARY KEY (`id`) USING BTREE
) ENGINE = InnoDB AUTO_INCREMENT = 384306 C





###   2.5计算-评估气象界面 









###   2.6计算-评估功率界面 











###   2.7 调度上传界面 















## 3.系统设置界面 











###   3.1数据库配置界面 



  3.1左边是实时数据库配置项，
  3.2右边是历史数据库配置，历史数据库：
     历史数据库配置参数：数据库种类下拉菜单（例如，mysql,sqlserver,db 包括版本信息等）；
                       各类数据库对应的 服务器地址，数据库名，用户名，密码，
                       按钮：测试链接 
  3.3 底部：增加打开按钮，用于打开当前页面的配置文件，
    3.3.1默认路径为工作目录/config下，点击后弹出对话框用于选择配置文件路径
    3.3.2 配置文件为json格式，默认文件名为sys_config_dlg.json UTF-8格式，无中文。
    3.3.3json文件用rapidjson做解析
    3.3.4配置文件内容：界面上控件的内容。     
  3.4底部：增加保存按钮，用于把页面上的内容保存至磁盘上。





###  

###  3.2气象计算参数配置界面 









###  3.3功率计算参数配置界面 













###  

###  3.4评估计算参数配置界面 

###  

###  

###  

###  

###  

###  





5.连接mysql数据库
5.界面上中下布局，布局可随鼠标拖动调整高度。
5.1最上面占页面的1/5高，暂时显示为“光伏功率预测单步仿真”
5.2中间分横向4布局，初始为等距，可通过鼠标拖拽改变宽度。



 5.2.1第一列；第一行最上面一行文字：外网气象ftp数据下载和入数据库
       第一列第二行，文字，起始日期 ，时间控件，结束日期，时间控件，用于拼接下载文件名，下载的文件是以日期和事件为后缀的.txt文件；  文字，ftp文件下载目录： 编辑框，用于显示ftp选择下载文件存储的目录；按钮，触发后显示文件，目录，选好后显示在前面的编辑框中
      第一列第三行，ftp下载文件名拼接规则，前缀：中间，后缀 文字和输入框用于拼接下载文件的文件名
      第一列第四行，ftp下载时所需要的参数设置框
      第一列第五行，2个按钮，ftp下载按钮，解析文件入数据按钮
       ftp按钮响应事件：触发下载文件于ftp文件下载目录下
       解析文件响应事件：1.选择起始日期和结束日期内，ftp文件下载目录下的文件，
2.解析ftp文件内容。
3.存入到表forecast_weather,front_forecast_weather中。存前先判断表中是否已经存过了，如果存过了不存。





5.2.2第二列：第一行最上面一行文字：实采数据
5.2.3第三列：第一行最上面一行文字：预测数据
5.2.3.1气象-气象
5.2.3.2 气象-功率
5.2.3.3 功率
5.2.4第四列：第一行最上面一行文字：外网气象数据下载
     

5.3日志显示框
        