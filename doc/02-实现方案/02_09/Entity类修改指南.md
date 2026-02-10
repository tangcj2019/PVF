# Entity类修改指南

## 数据库管理功能完成

### 已完成内容
1. ✅ entity-tables.json已从数据库导出（126张表）
2. ✅ DatabaseManageController已修改为读取JSON文件
3. ✅ 前端DatabaseManage.vue已实现表格显示和批量操作
4. ✅ 批量创建表、批量添加字段功能已实现

### 使用说明

**entity-tables.json的作用：**
- 这是标准配置文件，定义了程序应该使用的表结构
- 程序启动时读取此文件，对比数据库实际表结构
- 文件位置：`my-project-backend/src/main/resources/entity-tables.json`

**操作流程：**
1. 启动后端服务
2. 打开"数据库管理与配置"页面
3. 点击"检查差异"按钮
4. 查看缺少的表和字段差异
5. 选择需要操作的项，批量创建或添加

### 下一步：修改Entity类

**你需要手动修改的Entity类：**

根据entity-tables.json中的字段定义，对比现有Entity类，补充缺少的字段。

**示例（以front_measure_power为例）：**

entity-tables.json中的定义：
```json
"front_measure_power": [
  "id", "curtime", "total_p", "total_e", "total_kjrl",
  "NBQ1_test_total_e", "NBQ1_test_total_kjrl", "NBQ1_test_total_p",
  "NBQ2_test_total_e", "NBQ2_test_total_kjrl", "NBQ2_test_total_p",
  "station_id", "data_source", "source_date"
]
```

如果你的FrontMeasurePower.java只有：
```java
private Long id;
private LocalDateTime curtime;
private BigDecimal totalP;
private String stationId;
```

需要补充：
```java
private BigDecimal totalE;
private BigDecimal totalKjrl;
private BigDecimal nbq1TestTotalE;
private BigDecimal nbq1TestTotalKjrl;
private BigDecimal nbq1TestTotalP;
private BigDecimal nbq2TestTotalE;
private BigDecimal nbq2TestTotalKjrl;
private BigDecimal nbq2TestTotalP;
private Integer dataSource;
private LocalDate sourceDate;
```

**字段命名规则：**
- 数据库：snake_case（如total_p）
- Java：camelCase（如totalP）
- 自动映射：MyBatis会自动转换

### 批量操作数据库（可选）

如果需要让数据库符合配置文件：

1. **创建缺失的表**
   - 在"缺少的表"表格中选择要创建的表
   - 点击"批量创建"按钮
   - 查看操作日志

2. **添加缺失的字段**
   - 在"字段差异"表格中选择要修改的表
   - 点击"批量添加字段"按钮
   - 查看操作日志

**注意：**
- 批量操作会直接修改数据库
- 建议先备份数据库
- 字段类型是简单推断的，可能需要手动调整

### 数据库表统计

从pvfforecast_2026_0209.sql提取的126张表：
- PVF_前缀：6张（旧系统表）
- attr_前缀：8张（属性追踪表）
- cal_paras：1张（计算参数）
- config_前缀：6张（配置表，3张新+3张old）
- data_前缀：3张（数据质量管理）
- eval_前缀：37张（评估数据，按季节和系统分）
- evaluate_前缀：8张（评估汇总）
- event_前缀：4张（事件管理）
- fit_前缀：3张（拟合数据）
- forecast_前缀：3张（预测数据）
- front_前缀：23张（前端数据）
- measure_前缀：7张（实测数据）
- scenario_前缀：3张（场景模板）
- similar_day_前缀：2张（相似日）
- simulation_前缀：5张（仿真平台）
- station_前缀：3张（场站信息）
- sys_前缀：3张（系统管理）
- theory_前缀：3张（理论数据）
- 其他：7张

### 建议

1. **优先修改常用表的Entity类**：
   - front_measure_power
   - front_measure_weather
   - front_forecast_power
   - front_forecast_weather
   - station_basic_info
   - sys_user, sys_menu, sys_role_permission

2. **不常用的表可以暂时不改**：
   - PVF_前缀的旧表
   - attr_前缀的追踪表
   - 评估表（eval_前缀）可以按需修改

3. **使用"检查差异"功能验证**：
   - 修改完Entity类后
   - 更新entity-tables.json
   - 重启后端
   - 点击"检查差异"查看是否还有遗漏

## 总结

- entity-tables.json：126张表的完整字段定义（从数据库导出）
- 你的任务：根据JSON文件修改Entity类，补充缺少的字段
- 批量操作：可选，用于让数据库符合配置文件
- 验证工具：使用"检查差异"功能验证修改结果
