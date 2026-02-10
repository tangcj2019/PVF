1.main界面修改



![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612942087031.png)



1.参照calc_preliminary_power_dlg.ui 美化界面
2.修改mainwindow导航条名称及点击后响应界面修改 
 第一部分为 调试步骤界面

  1 调试步骤界面 debug_steps_dlg
  2.ftp下载预测气象文件和写入数据表界面  load_forecast_weather_dlg
  3.http获取实采数据和处理数据表界面    load_measure_data_dlg
  4 计算-预测气象-可用气象数据和写入数据库界面(设置参数，单步计算) calc_used_weather_dlg
  5 计算-可用气象-初步功率数据和写入数据库界面 calc_preliminary_dlg
  6 计算-评估气象和写入数据表界面 calc_evaluation_weather_dlg
  7 计算-评估功率和处理数据表界面 calc_evaluation_power_dlg
  8 计算-评估指标调试界面        calc_evaluate_dlg
  9 调度上传配置和调试界面       dispatch_upload_dlg

分割符
  第二部分为 系统设置界面
  1 系统配置界面      config_sys_dlg
  2 计算参数配置界面    config_calc_paras_dlg
  3 数据表检查界面     check_hisdbtables_dlg




.ui,.cpp .h都是完整输出



  第一部分为 调试步骤界面



1 调试步骤界面 


debug_steps_dlg



![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612942978037.png)































2.ftp下载预测气象文件和写入数据表界面  



![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612943606532.png)



load_forecast_weather_dlg

修改 load_forecast_weather_dlg的3个文件
1.ui界面参照calc_preliminary_power_dlg做界面优化
2.界面修改
2.1在自动下载第2次时间下面增加2个按钮,自动运行和停止自动运行，按钮宽度为1/6，居中
控件需要响应相应的事件，给出完整的.cpp和.h文件





 3.http获取实采数据和处理数据表界面    

load_measure_data_dlg

![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612793512416.png)



##  4 计算-预测气象-可用气象数据和写入数据库界面










calc_used_weather_dlg





![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612948258060.png)







  5 计算-可用气象-初步功率数据和写入数据库界面 calc_preliminary_dlg





![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_1761279550121.png)















#   6 计算-评估气象和写入数据表界面 calc_evaluation_weather_dlg



![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_1761294543225.png)



















  7 计算-评估功率和处理数据表界面 calc_evaluation_power_dlg



![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612795905728.png)



















  8 计算-评估指标调试界面     

calc_evaluate_dlg

![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612945856665.png)















##   









### 



请用QT完成... 名为： calc_evaluate_dlg，



1.参照上传的calc_preliminary_power_dlg文件帮我写一个类似的UI界面的.ui文件，.cpp .h文件，用于实现的评估指标计算的功能 
2.参照上传的indicatorcalculator类文件实现指标计算的功能











1.文件命名全为小写加下划线，类名和文件名一致，成员变量为m*开头，界面的类以后缀*dlg 命名：动词缩写*名词*类别，分.cpp和.h 
2..ui是可以designer编辑的，界面上所有控件都响应事件消息，美化风格参照上传的calc_preliminary_power_dlg.ui文件 
3 .cpp和.h文件中，除给用户看到的文字外，不用中文，用英文，注释用英文。
4.函数添加 try,catch ，调试信息要QDebug 和QMessageBox，







4 界面布局







1. 页面分上中下布局;初始值为：上:占1/5,中间占3/5，下占1/5,可鼠标拖动调整大小。

1.上 用来配置本模块的运行方式，自动运行还是手动运行 1.1 自动运行 开始日期时间，时间控件；自动运行 结束日期时间，时间控件； 按钮： 启动自动运行，停止自动运行，

2.中间分2列布局，宽度初始值为等距，可随鼠标拖动更改宽度大小

2.1第一列气象指标评估计算
2.2.1起始日期时间：时间控件，结束日期时间：时间控件；气象数据类型：下拉菜单（为以下10种）；按钮，执行计算 currenttime_weathers["airpressure"] = "airpressure"; // 气压（表注释：气压） currenttime_weathers["humidity"] = "humidity"; // 湿度（表注释：湿度） currenttime_weathers["radiation"] = "radiation"; // 辐射（表注释：辐射） currenttime_weathers["radiation_fz"] = "radiation_fz"; // 法直辐射（附加维度，表中无显式注释） currenttime_weathers["scatter"] = "scatter"; // 散射（表注释：散射） currenttime_weathers["temperature"] = "temperature"; // 温度（表注释：温度） currenttime_weathers["winddirection"] = "winddirection";// 风向（表注释：风向） currenttime_weathers["windspeed"] = "windspeed"; // 风速（表注释：风速） currenttime_weathers["cloundcover"] = "cloundcover"; // 云量（表注释：云量） currenttime_weathers["cloundcover"] = "rainfall"; // 降雨量（表注释：降雨量）



2.2第二列功率指标评估计算
2.2.1起始日期时间：时间控件，结束日期时间：时间控件；气象数据类型：按钮，执行计算



 // B.1 完整率计算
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

根据下面代码变量，把变量罗列出来，中文显示变量名，对话框对应输入值，按钮点击后实现对应变量的设定操作 //1. 最大误差阈值，超过此值需要修正 double d_maxError_rmse_capacitybased; double d_maxError_rmse_powerbased; double d_maxError_mae; double d_maxError_accuracy_capacitybased; double d_maxError_accuracy_powerbased;

//2. 学习率，控制修正幅度 double m_learningRate;

所有控件响应相应的事件消息。

3.底部，第一行：按钮，保存配置，读取配置。 保存配置用于保存本页面上控件的值， 读取配置用于读取本地配置文件并填充界面相应控件值。 第二行：日志显示框。

1. 配置文件与页面同名，json格式











































  2.9 调度上传配置和调试界面       dispatch_upload_dlg

![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612802595843.png)



3.系统设置界面

1 系统配置界面      config_sys_dlg

![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_176129463622.png)


  2计算参数配置界面    config_calc_paras_dlg

![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612809327868.png)







  3数据表检查界面     

check_hisdbtables_dlg

![img](D:\QtPrj\debugpvf_tool\doc\main界面修改.assets\企业微信截图_17612946813056.png)









参照上传的calc_preliminary_power_dlg文件帮我写一个类似的UI界面的，用于实现的数据库表检查功能的 
1.生成check_hisdbtables_dlg.ui文件，check_hisdbtables_dlg.cpp，check_hisdbtables_dlg .h文件，
 2.ui文件界面美化风格参照上传的calc_preliminary_power_dlg.ui文件 
3 .cpp和.h文件中，除给用户看到的文字外，不用中文，用英文，注释用英文，成员变量为m_开头； 
4.函数添加 try,catch ，调试信息要QDebug 和QMessageBox， 
5.页面布局如下：







\1. 页面分上中下布局;初始值为：上:占1/5,中间占3/5，下占1/5,可鼠标拖动调整大小。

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

   \1. forecast_power 表名称：对应forecast_power更改输入库框，可输入多组值，forecast_power类表名更改按钮，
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
\4. 配置文件与页面同名，json格式



2.表的类型分5大类，每类中再分类, 按表名包含字段分的类别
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
3.操作检查表是否存在，不存在创建，，每张表的结构为上传sql附件中的文件
4.这个类的成员函数包括如下：
  bool checkallTables();                    //检查本系统所有表结构（5种）
  bool checkfpowerTables();                //检查预测模块所用表结构(1,3,4)
 5.每种表结构的检查函数的入参都是一个QStringList tablenames,检查不止一张表。

 









