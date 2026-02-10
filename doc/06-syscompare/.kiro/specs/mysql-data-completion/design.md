# 设计文档

## 概述

MySQL数据补全系统是一个智能化的数据分析和补偿工具，专门为光伏功率预测对比实验的季节性数据表提供完整性保障。系统通过分析数据缺口、执行跨年数据补偿、生成详细报告和验证数据完整性，确保实验数据的准确性和完整性。

## 架构

系统采用模块化设计，包含以下核心组件：

```mermaid
graph TB
    A[数据分析模块] --> B[补偿策略模块]
    B --> C[SQL生成模块]
    C --> D[执行引擎]
    D --> E[验证模块]
    E --> F[报告生成模块]
    
    G[配置管理] --> A
    G --> B
    G --> C
    
    H[数据库连接] --> A
    H --> D
    H --> E
```

### 核心架构原则

1. **模块化设计**: 每个功能模块独立，便于维护和扩展
2. **数据驱动**: 基于实际数据状态动态生成补偿策略
3. **安全优先**: 使用ON DUPLICATE KEY UPDATE防止数据冲突
4. **可追溯性**: 详细记录所有操作和结果

## 组件和接口

### 1. 数据分析模块 (DataAnalyzer)

**职责**: 分析季节表数据完整性，识别数据缺口

**核心功能**:
- 计算预期数据条数（基于15分钟间隔）
- 识别缺失的时间段
- 生成数据缺口报告

**接口**:
```sql
-- 分析单个表的数据完整性
FUNCTION analyze_table_completeness(
    table_name VARCHAR(100),
    start_date DATE,
    end_date DATE
) RETURNS TABLE (
    expected_count INT,
    actual_count INT,
    missing_count INT,
    missing_periods TEXT
);
```

### 2. 补偿策略模块 (CompensationStrategy)

**职责**: 确定数据补偿的具体策略和源数据

**核心策略**:
- **直接复制**: 从front_measure_power表复制相同日期数据
- **跨年补偿**: 使用其他年份相同日期数据，调整年份
- **冬季特殊处理**: 处理跨年的冬季数据（11月-次年2月）

**接口**:
```sql
-- 生成补偿数据的查询策略
FUNCTION generate_compensation_strategy(
    target_table VARCHAR(100),
    missing_start_date DATETIME,
    missing_end_date DATETIME
) RETURNS TABLE (
    source_query TEXT,
    compensation_type ENUM('direct', 'cross_year'),
    year_adjustment INT
);
```

### 3. SQL生成模块 (SQLGenerator)

**职责**: 根据补偿策略生成可执行的SQL脚本

**核心功能**:
- 生成INSERT INTO ... SELECT语句
- 添加ON DUPLICATE KEY UPDATE子句
- 包含详细的中文注释
- 处理不同表结构的字段映射

**接口**:
```sql
-- 生成数据补偿的SQL脚本
FUNCTION generate_compensation_sql(
    target_table VARCHAR(100),
    compensation_strategies JSON
) RETURNS TEXT;
```

### 4. 执行引擎 (ExecutionEngine)

**职责**: 执行生成的SQL脚本并监控执行过程

**核心功能**:
- 批量执行SQL语句
- 提供执行进度反馈
- 错误处理和回滚机制
- 执行日志记录

### 5. 验证模块 (ValidationModule)

**职责**: 验证数据补偿后的完整性

**核心功能**:
- 重新检查所有目标表
- 比较补偿前后的数据统计
- 识别剩余的数据缺口
- 生成验证报告

**接口**:
```sql
-- 验证表数据完整性
FUNCTION validate_table_completeness(
    table_name VARCHAR(100)
) RETURNS TABLE (
    validation_status ENUM('complete', 'incomplete'),
    remaining_gaps TEXT,
    completion_percentage DECIMAL(5,2)
);
```

### 6. 报告生成模块 (ReportGenerator)

**职责**: 生成中文格式的分析和验证报告

**核心功能**:
- 数据缺口分析报告
- 补偿操作执行报告
- 验证结果汇总报告
- 操作统计和建议

## 数据模型

### 季节表结构

基于现有的表结构，系统支持以下类型的季节表：

#### 实测功率表 (eval_measure_power_*)
```sql
CREATE TABLE eval_measure_power_spring_0211_0531 (
    curtime DATETIME PRIMARY KEY,
    total_p DECIMAL(10,3),
    total_e DECIMAL(10,3),
    total_kjrl DECIMAL(10,3),
    NBQ1_test_total_e DECIMAL(10,3),
    NBQ1_test_total_kjrl DECIMAL(10,3),
    NBQ1_test_total_p DECIMAL(10,3),
    NBQ2_test_total_e DECIMAL(10,3),
    NBQ2_test_total_kjrl DECIMAL(10,3),
    NBQ2_test_total_p DECIMAL(10,3),
    station_id VARCHAR(50)
);
```

#### 实测气象表 (eval_measure_weather_*)
```sql
CREATE TABLE eval_measure_weather_spring_0211_0531 (
    curtime DATETIME PRIMARY KEY,
    -- 气象数据字段
    temperature DECIMAL(5,2),
    humidity DECIMAL(5,2),
    wind_speed DECIMAL(5,2),
    solar_radiation DECIMAL(8,2),
    station_id VARCHAR(50)
);
```

### 季节配置

```sql
-- 季节日期范围配置
CONST SEASONAL_RANGES = {
    'spring': {
        'start': '02-11',
        'end': '05-31',
        'year': 2015
    },
    'summer': {
        'start': '06-01', 
        'end': '09-01',
        'year': 2015
    },
    'autumn': {
        'start': '09-02',
        'end': '11-25', 
        'year': 2015
    },
    'winter': {
        'start': '11-26',
        'end': '02-10',
        'start_year': 2015,
        'end_year': 2016
    }
};
```

### 数据间隔配置

```sql
-- 数据采集间隔：15分钟
CONST DATA_INTERVAL_MINUTES = 15;
CONST RECORDS_PER_HOUR = 4;
CONST RECORDS_PER_DAY = 96;
```

## 错误处理

### 错误类型和处理策略

1. **数据库连接错误**
   - 重试机制：最多3次重试
   - 错误记录：记录连接失败详情
   - 用户通知：提供清晰的错误信息

2. **表不存在错误**
   - 验证检查：执行前验证所有目标表存在
   - 错误报告：列出缺失的表名
   - 建议操作：提供建表脚本参考

3. **数据类型不匹配**
   - 字段映射：自动处理常见的类型转换
   - 验证机制：执行前验证字段兼容性
   - 错误恢复：提供数据清理建议

4. **重复数据冲突**
   - 使用ON DUPLICATE KEY UPDATE处理
   - 记录冲突统计
   - 提供冲突解决选项

### 错误恢复机制

```sql
-- 错误处理流程
BEGIN TRANSACTION;
    -- 执行数据补偿操作
    SAVEPOINT before_compensation;
    
    -- 如果发生错误，回滚到保存点
    IF ERROR_OCCURRED THEN
        ROLLBACK TO SAVEPOINT before_compensation;
        LOG_ERROR(error_details);
        RETURN error_report;
    END IF;
    
COMMIT;
```

## 正确性属性

*属性是应该在系统所有有效执行中保持为真的特征或行为——本质上是关于系统应该做什么的正式陈述。属性作为人类可读规范和机器可验证正确性保证之间的桥梁。*

### 属性1：数据分析准确性
*对于任何*季节表和日期范围，计算的预期数据条数应该等于日期范围内的天数乘以每天96条记录（15分钟间隔），且生成的分析报告应该包含表名、当前行数、预期行数和缺失数据条数
**验证需求：需求1.1, 1.4, 3.2**

### 属性2：缺口检测准确性  
*对于任何*包含已知数据缺口的季节表，系统应该能够准确识别所有缺失的时间段，并在补偿后正确报告任何剩余的缺口
**验证需求：需求1.3, 3.3**

### 属性3：数据补偿正确性
*对于任何*需要补偿的数据缺口，系统应该使用front_measure_power作为数据源，在跨年补偿时正确调整年份，并保持除时间戳外所有字段值不变
**验证需求：需求2.1, 2.2, 2.3**

### 属性4：SQL生成正确性
*对于任何*数据补偿操作，生成的SQL脚本应该语法正确、可执行，包含ON DUPLICATE KEY UPDATE子句，并正确处理不同季节的日期范围
**验证需求：需求2.4, 4.1, 4.3, 4.4**

### 属性5：验证流程完整性
*对于任何*数据补偿操作，验证过程应该检查所有目标季节表，生成包含前后对比数据的验证报告，并正确判断补偿成功或失败状态
**验证需求：需求3.1, 3.4, 3.5**

### 属性6：报告生成完整性
*对于任何*系统操作，生成的报告应该包含数据缺口分析、补偿策略和验证结果，保存到指定的mysql目录，并提供准确的汇总统计信息
**验证需求：需求5.2, 5.3, 5.4**

### 属性7：冬季跨年处理
*对于*冬季数据范围（11月26日到次年2月10日），系统应该正确处理跨年的日期计算和数据补偿逻辑
**验证需求：需求2.5**

### 属性8：季节配置正确性
*对于*所有预定义的季节（春夏秋冬），系统应该使用正确的日期范围进行数据分析和补偿操作
**验证需求：需求1.2**

## 测试策略

### 双重测试方法

**单元测试**：验证具体示例、边界情况和错误条件
- 特定日期范围的计算验证
- 冬季跨年场景的处理
- 空表和部分数据的处理
- 无效输入的错误处理
- 各季节配置的正确性验证

**属性测试**：验证所有输入的通用属性
- 数据分析计算的一致性
- 补偿操作的数据完整性
- SQL生成的语法正确性
- 验证流程的完整性覆盖

### 属性测试配置

**测试库**：使用适合SQL和数据处理的属性测试框架
**迭代次数**：每个属性测试最少100次迭代
**测试标签格式**：**功能：mysql-data-completion，属性{编号}：{属性文本}**

**测试数据生成**：
- 随机生成不同的日期范围和数据缺口
- 模拟各种表结构和数据状态
- 覆盖所有季节和年份组合
- 生成边界条件和异常情况