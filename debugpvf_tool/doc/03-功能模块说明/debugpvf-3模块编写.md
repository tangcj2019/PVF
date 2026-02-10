项目计划



| 序号 | 任务块                   | 子任务                       | 用时（天） |      |      |
| ---- | ------------------------ | ---------------------------- | ---------- | ---- | ---- |
|      | 立项                     |                              | 1          |      |      |
|      | 框架搭建                 |                              | 1          |      |      |
|      | 主界面编写               | 主界面和主界面上的控件类实现 | 1          |      |      |
|      |                          | 创建各子界面                 | 1          |      |      |
|      | 1.处理预测数据表模块编写 | 界面及界面控件响应类实现     | 1          |      |      |
|      |                          | 系统自动运行态流程编写       |            |      |      |
|      |                          | 处理参数配置类表编写         |            |      |      |
|      |                          | 处理超短期功率预测类表编写   |            |      |      |
|      |                          | 处理短期功率预测类表编写     |            |      |      |
|      |                          | 处理预测气象类表编写         |            |      |      |
|      |                          | 处理理论气象类表编写         |            |      |      |
|      |                          | 处理理论功率类表编写         |            |      |      |
|      |                          | 处理功能-去重                |            |      |      |
|      |                          | 处理功能-补数据-计算         |            |      |      |
|      |                          | 处理功能-补数据-仿真         |            |      |      |
|      | 2.处理实采数据表模块编写 |                              |            |      |      |
|      |                          |                              |            |      |      |
|      |                          |                              |            |      |      |
|      |                          |                              |            |      |      |
|      |                          |                              |            |      |      |





































模块命名与划分

1.我要用qt实现一组模块运行和补mysql数据库模块的类， 帮我起对应的类名和函数名，全小写，动词在前，名词在后，三段,成员变量为m_开头
  1.模块划分为
    1 预测计算运行和补数据模块，使用表2.1 ，2.2，2.3,2.4
     runfill_fmeteoryandpower
    2 获取实采数据和补数据模块，使用表2.2 ，
     runfill_measure
    3 评估计算和补数据模块，使用表 2.1 ，2.2，2.3,2.4， 2.5 
     runfill_evaluate

2.表的类型分6大类，每类中再分类, 按表名包含字段分的类别
2.1计算参数及更新系数
 2.1.1 calpara
 2.1.2 fit1_weather
 2.1.3 fit2_power
 2.1.4 fit3_k3
2.2实测表
  2.2.1 measure_power
  2.2.2 measure_dj
  2.2.3 measure_kjrl
  2.2.4 measure_nbqzt
  2.2.5 measure_weather
  2.2.6 measure_power_15
2.3预测表
  2.3.1forecast_power
  2.3.2forecast_weather
  2.3.3forecast_ultrashortpower
2.4理论值表
  2.4.1theory_power
  2.4.2theory_weather
  2.4.3theory_ultrashortpower
2.5评估表
  2.5.1evaluate_power
  2.5.2evaluate_weather
2.6仿真类表 以simulation 或者attr开头
 2.6.1


结果：


2.



# 1 预测计算运行和补数据模块



runfill_fmeteoryandpower

模块中要实现的功能有如下

​    1.模块基础信息 ：
​       1.1数据库配置      config_db()
​       1.2本模块参数配置： config_calparas()

​    2  数据库
​       2.1数据库驱动类： 
​       2.2数据库表检测类：
​       2.3数据库表操作      

​     2.3.1.数据表操作 补数据功能：
​            1.1入参为：
​              1.11起始，截止日期；
​              1.12补数据的方式：
​              a)参数计算，
​              b)数据模拟器生成，
​              c)其它，
​             d)这个是可以扩展的。

​              1.13补数据表名,多个；

   2.3.2.数据表操作 去重

3.自动运行功能：
  3.1每天在指定时间开始运行某个函数 。
  3.2程序启动后，设定时间周期，比如1分钟运行一次某个函数。



4.自动运行功能部分是否要创建单独线程处理，为什么？

给每个功能的实现函数起名字名，全小写，动词在前，名词在后，三段
成员变量以m_开头




结果：



以下是头文件，帮我实现.cpp文件的内容





















 2.1遍历每个表名

  2.2遍历日期范围内的每一天

  2.3检查是否已存在数据（避免重复）

  2.4刷新计算参数

  2.5获取气象数据

  2.6计算辐照度

  2.7 计算并存储功率数据

3.数据模拟器流程：

  1.1使用物理模型生成器生成模拟数据

  1.2应用正弦波模型生成日间功率曲线

  1.3 夜间功率为0











```
1.runfill_fmeteorandpower  *m_prunfill_fmeteorandpower = new  runfill_fmeteorandpower();
m_prunfill_fmeteorandpower.init();//读取配置文件，并初始化所有参数
```





## 1.功能


![img](https://i-blog.csdnimg.cn/direct/984b68a0c7244582955a24dcb187e541.png)![点击并拖拽以移动](data:image/gif;base64,R0lGODlhAQABAPABAP///wAAACH5BAEKAAAALAAAAAABAAEAAAICRAEAOw==)

![img](https://i-blog.csdnimg.cn/direct/6c565b25aaca4c40b575da573ee03efe.png)![点击并拖拽以移动](data:image/gif;base64,R0lGODlhAQABAPABAP///wAAACH5BAEKAAAALAAAAAABAAEAAAICRAEAOw==)编辑






编辑



界面修改

1. deepseek中 改代码
   calc_preliminary_power_dlg 对与上传的3个文件做如下修改：

1.界面上添加
1.1.添加按钮，在运行模式的下一行添加此2个按钮 自动运行和停止自动运行，并添加 鼠标单击 响应函数
1.2.添加按钮，在执行短期功率补数据按钮后，添加按钮短期功率表去重数据，并添加 鼠标单击 响应函数
1.3.在 执行超短期功率补数据 按钮 后，添加按钮 短期功率表去重数据，并添加 鼠标单击 响应函数
1.4.在 执行理论短期功率补数据 按钮后，添加按钮 理论短期功率去重数据，并添加 鼠标单击 响应函数
1.5.在 执行理论预测气象补数据 按钮后，添加按钮 理论预测气象去重数据，并添加 鼠标单击 响应函数
1.6.在 执行理论气象补数据 按钮后，添加按钮 理论气象去重数据，并添加 鼠标单击 响应函数



2.添加的内容除界面上显示的为中文外，其余都用英文UTF-8编码
3.修改.ui文件做界面美化







1ui界面做如下修改
1.中间布局 
  1.1把站点参数配合和计算参数配置算成一行
  1.2把功率预测补数据和气象预测补数据算成另一行，
这2行之间高度可以通过鼠标拖拽修改高度

2.设置QPushButton，QlineEdit，QComboBox  QDateTimeEdit  QLabel类控件高度初始值为30











2.豆包中对比文件

1.对比上传的2个文件夹内容
2.修改.ui文件做界面美化





3.在QTCreatore中重新编译运行

1.ui文件修改
1.1修改自动运行和停止自动运行按钮宽度，按钮初始宽度为页面宽度1/4，位置居中，大小可随鼠标拖动。
1.2下方分左右布局，初始大小均分，可随鼠标拖拽改变大小
    1.2.1左边 站点参数配置
      第1行，为站点名称及输入框，输小
      第2行，为装机容量及输入框
      第3行，为最大效率及输入框
      第4行，为装机容量及输入框
      发生改变时保存至配置文件。

   1.2.2 右边 计算参数配置
      第1行，文字：气象计算参数
      第2行，按钮 ：恢复默认值；响应鼠标单击操作；宽度为能显示文字大小，居中
      第3行，文字：功率计算参数
      第4行，按钮 ：恢复默认值；响应鼠标单击操作；宽度为能显示文字大小，居中
1.3.功率预测补数据框内的所有输入框高度和按钮的高度为现在的2倍，现在字符显示不全
1.4.气象预测补数据框内的所有输入框高度和按钮的高度为现在的2倍，现在字符显示不全
1.5 整个页面初始化大小可以变大点。



2.


























## 2.包含的文件





## 3.被调用







## 4.数据库





 使用表2.1 ，2.2，2.3,2.4
     



# 2 获取实采数据和补数据模块

runfill_measure



## 1.功能

![img](D:\QtPrj\debugpvf_tool\doc\debugpvf-fultrashortpower.assets\企业微信截图_17612048462157.png)



界面修改

1. deepseek中 改代码
   load_measure_data_dlg 对与上传的3个文件做如下修改：

1.界面上添加
1.1.添加按钮，在运行模式的下一行添加2个按钮 自动运行和停止自动运行，并添加相应的 鼠标单击 响应函数
    自动运行和停止自动运行按钮宽度，按钮初始宽度为页面宽度1/4，位置居中，大小可随鼠标拖动。

1.2 中间分左右布局，初始大小均分，可随鼠标拖拽改变大小
    1.2.1左边 实采逆变器补数据
      第1行，开始日期时间：对应输入时间框；
      第2行，结束日期时间：对应输入时间框；
      第3行，逆变器状态表名：对应的输入框；基础数据：对应的输入框；
      第4行，补数据算法：下拉菜单枚举；(实测值——上一条，物理模拟器)
      第5行，添加2个按钮：1.执行逆变器状态补数据 ，2.执行逆变器状态去重数据，分别添加响应鼠标单击事件

​      第6行，实测功率表名：对应的输入框；基础数据：对应的输入框；
​      第7行，补数据算法：下拉菜单枚举；(实测值——上一条，物理模拟器)
|     第8行，添加2个按钮：1.执行实测功率补数据 ，2.执行实测功率去重数据，分别添加响应鼠标单击事件

​      第9行，开机容量表名：对应的输入框；基础数据：对应的输入框；
​      第10行，补数据算法：下拉菜单枚举；(实测值——上一条，物理模拟器)
​      第11行，添加2个按钮：1.执行开机容量补数据 ，2.执行开机容量去重数据，分别添加响应鼠标单击事件

​      第12行，计算总和表名：对应的输入框；基础数据：对应的输入框；
​      第13行，补数据算法：下拉菜单枚举；(实测值——上一条，物理模拟器)
​      第14行，添加2个按钮：1.执行计算总和补数据 ，2.执行计算总和去重数据，分别添加响应鼠标单击事件

​      

   1.2.2 右边 实采气象补数据
      第1行，开始日期时间：对应输入时间框；
      第2行，结束日期时间：对应输入时间框；
      第3行，实采气象表名：对应的输入框；基础数据：对应的输入框；
      第4行，补数据算法：下拉菜单枚举；(实测值——上一条，物理模拟器)
      第5行，添加2个按钮：1.执行实采气象补数据 ，2.执行实采气象去重数据，分别添加响应鼠标单击事件
1.3 对应的输入框，输入为多组值，用,隔开。

1.4美化界面，字大小要显示全， 整个页面初始化大小可以变大点。

1.5新生成的.cpp .h文件UTF-8编码，界面上的字符为中文，其余全为英文。

1.6 文件比较长，但每个文件需输出完整信息，不可以省略。











2.豆包中对比文件

1.对比上传的2个文件夹内容
2.修改.ui文件做界面美化





3.在QTCreatore中重新编译运行



## 2.包含的文件





## 3.被调用







## 4.数据库







# 3 评估计算和补数据模块









​     runfill_evaluate







## 1.功能

![img](D:\QtPrj\debugpvf_tool\doc\debugpvf-fultrashortpower.assets\企业微信截图_17612089332610.png)



界面修改

1. deepseek中 改代码
   calc_evaluation_power_dlg 对与上传的3个文件做如下修改：

1.界面上添加
1.1.添加按钮，在运行模式的下一行添加2个按钮 自动运行和停止自动运行，并添加相应的 鼠标单击 响应函数
    自动运行和停止自动运行按钮宽度，按钮初始宽度为页面宽度1/4，位置居中，大小可随鼠标拖动。

1.2 中间分左右布局，初始大小均分，可随鼠标拖拽改变大小
    1.2.1左边 评估预测功率补数据
      第1行，开始日期时间：对应输入时间框；
      第2行，结束日期时间：对应输入时间框；
      第3行，评估预测功率表名：对应的输入框；基础数据：对应的输入框；
      第4行，补数据算法：对应的输入框；
      第5行，添加2个按钮：1.评估预测功率表补数据 ，2.评估预测功率表去重数据，分别添加响应鼠标单击事件  

​      

   1.2.2 右边 评估预测气象补数据
      第1行，开始日期时间：对应输入时间框；
      第2行，结束日期时间：对应输入时间框；
      第3行，实采气象表名：对应的输入框；基础数据：对应的输入框；
      第4行，补数据算法：对应的输入框；
      第5行，添加2个按钮：1.评估预测气象补数据 ，2.评估预测气象去重数据，分别添加响应鼠标单击事件

1.3 对应的输入框，输入为多组值，用,隔开。

1.4 参照 calc_preliminary_power_dlg.ui 美化界面，

1.5新生成的.cpp .h文件UTF-8编码，界面上的字符为中文，其余全为英文。

1.6 文件比较长，但每个文件需输出完整信息，不可以省略。





2.豆包中对比文件

1.对比上传的2个文件夹内容
2.修改.ui文件做界面美化





3.在QTCreatore中重新编译运行





## 2.包含的文件





## 3.被调用







## 4.数据库







使用表 2.1 ，2.2，2.3,2.4， 2.5 



使用表2.2 ，
     runfill_measure

















​    2 预测计算运行和补数据模块，使用表2.1 ，2.2，2.3,2.4
​     runfill_fmeteoryandpower
 1.模块划分为
​    1 预测计算运行和补数据模块，使用表2.1 ，2.2，2.3,2.4
​     runfill_fmeteoryandpower

3 每个模块类要包括4大类功能
    3.1 模块基础信息 ：数据库配置，本模块参数配置
    3.2 数据库结构类: 已经有mysqlchecker
    3.3 数据库表操作，
      3.3.1 检查表，
      3.3.2 日期时间段内的补数据入参为：
          a)起始，截止日期；
          b)补数据的方式；
          c)补数据表名,多个；
      3.3.3 补数据的方式为 ：
           a)参数计算，
           b)数据模拟器生成，
           c)其它，
           这个是可以扩展的。
      3.3.4 去重







# 4.计算参数设置界面



## 1.功能



![img](D:\QtPrj\debugpvf_tool\doc\debugpvf-fultrashortpower.assets\企业微信截图_17612146892908.png)



















参照上传的文件帮我写一个类似的UI界面的.ui文件，.cpp .h文件，只是实现的计算参数配置工功能
类名
cal_paras_dlg
界面布局跟参考文件一样
1.上
2.中间分3列布局，宽度初始值为等距
2.1第一列为计算辐照度参数 前面是参数名，后面是对应输入框
   //辐照度计算类引用参数      从表cal_paras中,由配置文件配置
    QString m_cal_ill_m_φ;
    QString m_cal_ill_m_longitude;
    QString m_cal_ill_m_pvmoduleβ;
    QString m_cal_ill_m_pvmoduleγ;
    QString m_cal_ill_m_h;
    QString m_cal_ill_m_γ;
    QString m_cal_ill_m_θz;
    QString m_cal_ill_m_Θ;
    QString m_cal_ill_m_δ;
    QString m_cal_ill_m_ω;
    QString m_cal_ill_m_dayyear;
    QString m_cal_ill_m_ai;
    QString m_cal_ill_m_bif;
    QString m_cal_ill_m_Hi;
    QString m_cal_ill_m_A;
    QString m_cal_ill_m_a;
    QString m_cal_ill_m_b;
    QString m_cal_ill_m_c;
    QString m_cal_ill_m_fn_1;
    QString m_cal_ill_m_fn_2;
    QString m_cal_ill_m_fn_3;
    QString m_cal_ill_type;
根据上面的变量，在界面上写的是对应的参数中文名    

   第一列最后一行2个按钮，设置，设定为默认值 ，


2.2第二列为计算功率参数 前面是参数名，后面是对应输入框
    QString m_cal_power_DEFAULT_INI_m_count;
    QString m_cal_power_DEFAULT_Illuminationuse;
    QString m_cal_power_DEFAULT_AGING_LOSS;
    QString m_cal_power_DEFAULT_MISMATCH_LOSS;
    QString m_cal_power_DEFAULT_DUST_LOSS;
    QString m_cal_power_DEFAULT_LINE_LOSS;
    QString m_cal_power_DEFAULT_STATION_LOSS;
    QString m_cal_power_DEFAULT_INI_f_n1;
    QString m_cal_power_DEFAULT_INI_f_n2;
    QString m_cal_power_DEFAULT_INI_f_n3;
    QString m_cal_power_DEFAULT_INI_f_A;
    QString m_cal_power_DEFAULT_INI_f_Ta;
    QString m_cal_power_DEFAULT_INI_f_Tw;
    QString m_cal_power_DEFAULT_ratedPower;      
    QString m_cal_power_DEFAULT_moduleCount;     
    QString m_cal_power_DEFAULT_inverterEfficiency;  
     

根据上面的变量，在界面上写的是对应的参数中文名    

   第二列最后一行2个按钮，设置，设定为默认值

2.3第三列为影响因子



   //气象影响因子   从表fit2_power中读取 由评估气象模块生成
     QString m_temperature_coe;       // 温度
     QString m_airpressure_coe;       // 气压
     QString m_humidity_coe;        // 湿度
     QString m_winddirection_coe;      // 风向
     QString m_windspeed_coe;        // 风速
     QString m_rainfall_coe;        // 降雨量
     QString m_cloudcover_coe;       // 云量
     QString m_radiation_coe;        //辐照度


    //功率影响因子         //从表fit3_k3 中读取，由评估功率模块生成
     QString m_p_coe;
     QString m_weather_coe;

根据上面的变量，在界面上写的是对应的参数中文名    

   第3列最后一行2个按钮，设置，设定为默认值用QT帮我写一个





# 5.上传调度界面



## 1.功能

![img](D:\QtPrj\debugpvf_tool\doc\debugpvf-fultrashortpower.assets\企业微信截图_17612147368614.png)










参照上传的文件帮我写一个类似的UI界面的.ui文件，.cpp .h文件，只是实现的计算参数配置工功能
类名
dispatch_upload_dlg
中间修改如下：

2.中间分2列布局，宽度初始值为等距
2.1左边生成文件配置
   2.1.1执行日期，时间控件

  2.1.1 昨日开机容量 生成文件时间，时间控件
        昨日开机容量 生成文件目录：对应输入框
        按钮：执行生成昨日开机容量文件

  2.1.2 天气预报24h  生成文件时间，时间控件
        天气预报24h 生成文件目录：对应输入框
       按钮：执行生成天气预报24h文件

  2.1.3 天气预报72h  生成文件时间，时间控件
       天气预报72h 生成文件目录：对应输入框
 按钮：执行生成天气预报72h文件

  2.1.4 超短期功率预测  生成文件时间，时间控件
        超短期功率预测 生成文件目录：对应输入框

 按钮：执行生成超短期功率预测文件
  2.1.5  短期功率预测  第1次生成文件时间，时间控件
         短期功率预测  第2次生成文件时间，时间控件
         短期功率预测 生成文件目录：对应输入框
 按钮：执行生成短期功率预测文件

  2.1.6 中期功率预测  第1次生成文件时间，时间控件
        中期功率预测  第2次生成文件时间，时间控件
         中期功率预测 生成文件目录：对应输入框
 按钮：执行生成中期功率预测文件

2.2右边 调度中心参数配置





# 6.数据库表检查界面

## 1编写命名：




请用QT完成... 名为： check_hisdbtables_dlg，

 

###  2 编写功能



参照上传的calc_preliminary_power_dlg文件帮我写一个类似的UI界面的，用于实现的数据库表检查功能的
1.生成check_hisdbtables_dlg.ui文件，check_hisdbtables_dlg.cpp，check_hisdbtables_dlg .h文件，
2.ui文件界面美化风格参照上传的calc_preliminary_power_dlg.ui文件

3 .cpp和.h文件中，除给用户看到的文字外，不用中文，用英文，注释用英文，成员变量为m_开头；
4.函数添加 try,catch ，调试信息要QDebug 和QMessageBox，

5.页面布局如下：

1. 页面分上中下布局;初始值为：上:占1/5,中间占3/5，下占1/5,可鼠标拖动调整大小。

1.上 用来配置本模块的运行方式，定时运行还是手动运行,全表检查还是分模块检查
1.1第1行，运行检查表 开始日期时间，时间控件；运行检查表 结束日期时间，时间控件；
    按钮： 启动全表自动运行检查，停止全表自动运行检查
      启动实采模块表检查，停止实采模块表检查；
      启动功率计算模块表检查，停止功率计算模块表检查；
      启动评估模块表检查，停止评估模块表检查；
      启动以simulation 开头类表检查，停止以simulation 开头表检查；
      启动以attr开头类表，停止以attr开头表检查；

2.中间分3列布局，宽度初始值为等距，可随鼠标拖动更改宽度大小
mysql数据库表中需要处理d表的类型分6大类，每类中再分类, 
2.1第1列处理表类型为： 计算参数及更新系数表和实测表
   2.1.1计算参数及更新系数表
    1 cal_paras 表名称：对应cal_paras更改输入库框，可输入多组值，fit3_k3类表名更改按钮，
    2 fit1_weather 表名称：对应fit1_weather 更改输入库框，可输入多组值，fit1_weather类表名更改按钮，
    3 fit2_power 表名称：对应fit2_power更改输入库框，可输入多组值，fit2_power类表名更改按钮，
    4 fit3_k3 表名称：对应fit3_k3更改输入库框，可输入多组值，fit3_k3类表名更改按钮，

  2.1.2 实测表
    1.measure_power 表名称：对应measure_power 更改输入库框，可输入多组值，measure_power 类表名更改按钮，
  2 measure_dj 表名称：对应 measure_dj更改输入库框，可输入多组值， measure_dj类表名更改按钮，
  3 measure_kjrl 表名称：对应measure_kjrl 更改输入库框，可输入多组值，measure_kjrl 类表名更改按钮，
  4 measure_nbqzt 表名称：对应measure_nbqzt 更改输入库框，可输入多组值，measure_nbqzt 类表名更改按钮，
  5 measure_weather 表名称：对应measure_weather更改输入库框，可输入多组值，measure_weather类表名更改按钮，
  6 measure_power_15 表名称：对应measure_power_15 更改输入库框，可输入多组值，measure_power_15 类表名更改按钮，

2.2第2列处理表类型为：预测表，理论值表，评估表
 2.2.1 预测表

1. forecast_power 表名称：对应forecast_power更改输入库框，可输入多组值，forecast_power类表名更改按钮，
      2.forecast_weather 表名称：对应forecast_weather更改输入库框，可输入多组值，forecast_weather类表名更改按钮，
      3 forecast_ultrashortpower 表名称：对应forecast_ultrashortpower更改输入库框，可输入多组值，forecast_ultrashortpower类表名更改按钮，
      2.1.4 fit3_k3 表名称：对应fit3_k3更改输入库框，可输入多组值，fit3_k3类表名更改按钮，

2.2.2 理论值表

\1. theory_power 表名称：对应theory_power更改输入库框，可输入多组值，theory_power类表名更改按钮，
   2.theory_weather 表名称：对应theory_weather更改输入库框，可输入多组值，theory_weather类表名更改按钮，
   3 theory_ultrashortpower 表名称：对应theory_ultrashortpower更改输入库框，可输入多组值，theory_ultrashortpower类表名更改按钮，
2.2.3评估表
  1 evaluate_power 表名称：对应evaluate_power 更改输入库框，可输入多组值，evaluate_power 类表名更改按钮，
  2evaluate_weather 表名称：对应evaluate_weather更改输入库框，可输入多组值，evaluate_weather类表名更改按钮，

2.3第3列处理表类型为：仿真表
  1 以simulation 开头类表名称：对应simulation更改输入库框，可输入多组值，simulation 类表名更改按钮，
   2.以 attr开头类表名称：对应simulation更改输入库框，可输入多组值，simulation 类表名更改按钮，

所有控件响应相应的事件消息。

3.底部，第一行：按钮，保存配置，读取配置。
       保存配置用于保存本页面上控件的值，
       读取配置用于读取本地配置文件并填充界面相应控件值。
       第二行：日志显示框。

4. 配置文件与页面同名，json格式





# 7.评估指标计算界面





### 1 编写命名：




请用QT完成... 名为： calc_evaluate_dlg，

 

###  2 编写功能

1.参照上传的calc_preliminary_power_dlg文件帮我写一个类似的UI界面的.ui文件，.cpp .h文件，用于实现的评估指标计算的功能
2.参照上传的indicatorcalculator类文件实现指标计算的功能



###  3 编写规则







1.文件命名全为小写加下划线，类名和文件名一致，成员变量为m_开头，界面的类以后缀_dlg
命名：动词缩写_名词_类别，分.cpp和.h
2..ui是可以designer编辑的，界面上所有控件都响应事件消息，美化风格参照上传的calc_preliminary_power_dlg.ui文件
3 .cpp和.h文件中，除给用户看到的文字外，不用中文，用英文，注释用英文。
4.函数添加 try,catch ，调试信息要QDebug 和QMessageBox，







###  4 界面布局







1. 页面分上中下布局;初始值为：上:占1/5,中间占3/5，下占1/5,可鼠标拖动调整大小。

1.上 用来配置本模块的运行方式，自动运行还是手动运行
 1.1  自动运行 开始日期时间，时间控件；自动运行 结束日期时间，时间控件；
      按钮： 启动自动运行，停止自动运行，

2.中间分2布局，初始值为等距，可随鼠标拖动更改大小

2.1第1部分气象评估指标计算
      2.2.1起始日期时间：时间控件，结束日期时间：时间控件；气象数据类型：下拉菜单（为以下10种）；按钮，执行气象评估指标计算

​      气象数据类型参看下面代码中的变量，10种，写入到气象数据类型下拉菜单中。
​      currenttime_weathers["airpressure"] = "airpressure";   // 气压（表注释：气压）
​      currenttime_weathers["humidity"] = "humidity";      // 湿度（表注释：湿度）
​      currenttime_weathers["radiation"] = "radiation";     // 辐射（表注释：辐射）
​      currenttime_weathers["radiation_fz"] = "radiation_fz";  // 法直辐射（附加维度，表中无显式注释）
​      currenttime_weathers["scatter"] = "scatter";       // 散射（表注释：散射）
​      currenttime_weathers["temperature"] = "temperature";   // 温度（表注释：温度）
​      currenttime_weathers["winddirection"] = "winddirection";// 风向（表注释：风向）
​      currenttime_weathers["windspeed"] = "windspeed";     // 风速（表注释：风速）
​      currenttime_weathers["cloundcover"] = "cloundcover";     // 云量（表注释：云量）
​      currenttime_weathers["cloundcover"] = "rainfall";     // 降雨量（表注释：降雨量）

​     点击执行后根据气象数据类型以曲线形式输出：实际值，预测值，样本均值，80%实际值,120%实际值，曲线类型可以增加也可以减少



2.2第2行开始 功率指标评估计算，
2.2.1 起始日期时间：时间控件，结束日期时间：时间控件；按钮，执行功率指标评估计算
参照下面计算函数给出指标结果展示， // B.1 完整率计算
  double completeness(const QVector<double>& currenttimePower,
            const QVector<double>& forecastPower,
            const QVector<double>& forecastShortPower,
            const QVector<double>& actualWeather,
            const QVector<double>& forecastWeather,
            int currenttimePowerNum,
            int forecastShotPowerNum,
            int forecastPowerNum,
            int actulWeatherNum,
            int forecastWeatherNum);

  // B.2.1 以开机容量为分母的均方根误差
  double rms_capacity(const QVector<double>& forecastPower,
               const QVector<double>& currenttimePower,
               const QVector<double>& capacity);

  // B.2.2 以实际功率为分母的均方根误差
  double rms_power(const QVector<double>& forecastPower,
             const QVector<double>& currenttimePower,
             const QVector<double>& capacity);

  // B.2.3 平均绝对误差
  double mae(const QVector<double>& forecastPower,
               const QVector<double>& currenttimePower,
               const QVector<double>& capacity);

  // B.2.4 相关系数
  double correlation_coefficient(const QVector<double>& forecastPower,
                 const QVector<double>& currenttimePower);

  // B.2.5 以开机容量为分母的准确率
  double accuracy_capacity(const QVector<double>& forecastPower,
              const QVector<double>& currenttimePower,
              const QVector<double>& capacity);

  // B.2.6 以实际功率为分母的准确率
  double accuracy_power(const QVector<double>& forecastPower,
             const QVector<double>& currenttimePower,
             const QVector<double>& capacity);

  // B.2.7 合格率
  double qualification_rate(const QVector<double>& forecastPower,
               const QVector<double>& currenttimePower,
               const QVector<double>& capacity);

  // B.2.8 午峰准确率
  double noon_peak_accuracy(const QVector<double>& forecastPower,
               const QVector<double>& currenttimePower);

  // B.2.9 95%分位数偏差率
  QPair<double, double> percentile_95_deviation(const QVector<double>& forecastPower,
                         const QVector<double>& currenttimePower,
                         const QVector<double>& capacity);

  // B.2.10 年度电量预测准确率
  double annual_energy_accuracy(double forecastEnergy, double actualEnergy);

  // B.2.11 可靠度
  double reliability(const QVector<double>& currenttimePower,
           const QVector<double>& lowerBound,
           const QVector<double>& upperBound);

  // B.2.12 平均带宽
  double average_bandwidth(const QVector<double>& lowerBound,
              const QVector<double>& upperBound);

  // B.2.13 分位数损失
  double quantile_loss(const QVector<double>& actualValues,
            const QVector<double>& quantileForecast,
            double quantile);



2.2.2 参数设定取

根据下面代码变量，把变量罗列出来，中文显示变量名，对话框对应输入值，按钮点击后实现对应变量的设定操作
    //1. 最大误差阈值，超过此值需要修正
    double d_maxError_rmse_capacitybased;
    double d_maxError_rmse_powerbased;
    double d_maxError_mae;
    double d_maxError_accuracy_capacitybased;
    double d_maxError_accuracy_powerbased;

  //2. 学习率，控制修正幅度
   double m_learningRate;       

所有控件响应相应的事件消息。

3.底部，第一行：按钮，保存配置，读取配置。
       保存配置用于保存本页面上控件的值，
       读取配置用于读取本地配置文件并填充界面相应控件值。
       第二行：日志显示框。

4. 配置文件与页面同名，json格式

   

   

   

   

   

   

   

   



