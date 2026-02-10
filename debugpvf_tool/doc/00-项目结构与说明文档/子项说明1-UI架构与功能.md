# 子项说明1 - UI 架构与功能模块

## 1. MainWindow 侧边导航架构
程序主界面由左侧导航栏和右侧内容区组成。导航栏分为两个主要部分：

### 第一部分：调试步骤流程
1.  **调试步骤界面 (`debug_steps_dlg`)**: 展示整体调试流程。
2.  **气象下载与入库 (`load_forecast_weather_dlg`)**: 支持 FTP 下载预测气象文件并解析入库。
3.  **实采数据处理 (`load_measure_data_dlg`)**: 通过 HTTP 获取实采数据并处理相关表。
4.  **预测气象-可用气象计算 (`calc_used_weather_dlg`)**: 预测气象到可用气象的转换调试。
5.  **可用气象-初步功率计算 (`calc_preliminary_power_dlg`)**: 核心补数据模块，支持物理模型生成器。
6.  **评估气象入库 (`calc_evaluation_weather_dlg`)**: 处理评估用的气象数据。
7.  **评估功率处理 (`calc_evaluation_power_dlg`)**: 处理评估用的功率数据。
8.  **评估指标计算 (`calc_evaluate_dlg`)**: 计算均方根误差、准确率等指标。
9.  **调度上传调试 (`dispatch_upload_dlg`)**: 模拟上报数据的生成与上传。

### 第二部分：系统设置
10. **系统配置 (`config_sys_dlg`)**: 程序全局运行参数设置。
11. **计算参数配置 (`config_calc_paras_dlg`)**: 各类算法所需的物理参数（如组件效率、损耗等）。
12. **数据库配置 (`config_database_dlg`)**: 实时/历史数据库连接配置（MySQL/SQL Server）。
13. **数据表检查 (`check_hisdbtables_dlg`)**: 自动化检查项目所需的 5 大类数据库表结构，缺失时自动创建。

## 2. 核心模块详解：初步功率计算 (`calc_preliminary_power_dlg`)
该模块是项目的核心调试点，主要功能包括：
*   **短期/超短期补数据**: 支持通过“参数计算”或“数据模拟器”补全缺失的功率数据。
*   **物理模型数据生成器**:
    *   根据经纬度计算日出日落。
    *   使用正弦波模型（Sine Wave）模拟白天的功率曲线。
    *   根据用户输入的基础值动态生成 80%-120% 范围内的随机波动数据。
*   **自动化运行**: 支持设置起始/结束日期，一键批量补全。

## 3. 核心模块详解：数据表检查 (`check_hisdbtables_dlg`)
负责维护系统 30 余张数据库表的完整性：
*   **计算参数表**: `cal_paras`, `fit1_weather`, `fit2_power`, `fit3_k3` 等。
*   **实测数据表**: `measure_power`, `measure_weather`, `measure_nbqzt` 等。
*   **预测数据表**: `forecast_power`, `forecast_weather` 等。
*   **仿真与特性表**: 以 `simulation_` 或 `attr_` 开头的表。
