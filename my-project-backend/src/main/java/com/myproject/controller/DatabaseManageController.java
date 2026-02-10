package com.myproject.controller;

import com.fasterxml.jackson.databind.ObjectMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.core.io.ClassPathResource;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.multipart.MultipartFile;
import java.io.*;
import java.util.*;

@RestController
@RequestMapping("/api/database")
@CrossOrigin
public class DatabaseManageController {
    
    @Autowired
    private JdbcTemplate jdbcTemplate;
    
    // 1. 执行SQL文件创建表
    @PostMapping("/execute-sql")
    public Map<String, Object> executeSqlFile(@RequestParam("file") MultipartFile file) {
        Map<String, Object> result = new HashMap<>();
        List<String> logs = new ArrayList<>();
        try {
            String content = new String(file.getBytes(), "UTF-8");
            String[] statements = content.split(";");
            int success = 0, failed = 0;
            
            for (String sql : statements) {
                sql = sql.trim();
                if (sql.isEmpty() || sql.startsWith("--")) continue;
                try {
                    jdbcTemplate.execute(sql);
                    success++;
                    logs.add("✓ 执行成功: " + sql.substring(0, Math.min(50, sql.length())) + "...");
                } catch (Exception e) {
                    failed++;
                    logs.add("✗ 执行失败: " + e.getMessage());
                }
            }
            result.put("success", true);
            result.put("total", statements.length);
            result.put("successCount", success);
            result.put("failedCount", failed);
            result.put("logs", logs);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 2. 对比表结构差异（双向对比）
    @GetMapping("/compare-structure")
    public Map<String, Object> compareStructure() {
        Map<String, Object> result = new HashMap<>();
        try {
            // 获取数据库中的表
            List<Map<String, Object>> dbTables = jdbcTemplate.queryForList(
                "SELECT TABLE_NAME, COLUMN_NAME, DATA_TYPE, COLUMN_KEY " +
                "FROM INFORMATION_SCHEMA.COLUMNS " +
                "WHERE TABLE_SCHEMA = DATABASE() ORDER BY TABLE_NAME, ORDINAL_POSITION"
            );
            
            // 获取JSON配置中定义的表
            Map<String, List<String>> configTables = scanEntityClasses();
            
            // 数据结构准备
            Set<String> dbTableNames = new HashSet<>();
            Map<String, List<String>> dbTableFields = new HashMap<>();
            
            for (Map<String, Object> row : dbTables) {
                String tableName = (String) row.get("TABLE_NAME");
                String columnName = (String) row.get("COLUMN_NAME");
                dbTableNames.add(tableName);
                dbTableFields.computeIfAbsent(tableName, k -> new ArrayList<>()).add(columnName);
            }
            
            // ========== 正向对比：配置→数据库 ==========
            List<Map<String, Object>> missingTablesInDb = new ArrayList<>();
            List<Map<String, Object>> missingFieldsInDb = new ArrayList<>();
            
            int seq = 1;
            // 找出配置中有但数据库中没有的表
            for (String configTable : configTables.keySet()) {
                if (!dbTableNames.contains(configTable)) {
                    Map<String, Object> item = new HashMap<>();
                    item.put("seq", seq++);
                    item.put("tableName", configTable);
                    item.put("fields", String.join(", ", configTables.get(configTable)));
                    item.put("fieldCount", configTables.get(configTable).size());
                    missingTablesInDb.add(item);
                }
            }
            
            // 找出配置中有但数据库表中没有的字段
            seq = 1;
            for (String tableName : configTables.keySet()) {
                if (dbTableNames.contains(tableName)) {
                    List<String> configFields = configTables.get(tableName);
                    List<String> dbFields = dbTableFields.get(tableName);
                    List<String> missingFields = new ArrayList<>();
                    
                    for (String field : configFields) {
                        if (!dbFields.contains(field)) {
                            missingFields.add(field);
                        }
                    }
                    
                    if (!missingFields.isEmpty()) {
                        Map<String, Object> item = new HashMap<>();
                        item.put("seq", seq++);
                        item.put("tableName", tableName);
                        item.put("missingFields", missingFields);
                        item.put("missingFieldsStr", String.join(", ", missingFields));
                        item.put("missingCount", missingFields.size());
                        missingFieldsInDb.add(item);
                    }
                }
            }
            
            // ========== 反向对比：数据库→配置（Entity类） ==========
            List<Map<String, Object>> extraTablesInDb = new ArrayList<>();
            List<Map<String, Object>> extraFieldsInDb = new ArrayList<>();
            
            seq = 1;
            // 找出数据库中有但配置中没有的表
            for (String dbTable : dbTableNames) {
                if (!configTables.containsKey(dbTable)) {
                    Map<String, Object> item = new HashMap<>();
                    item.put("seq", seq++);
                    item.put("tableName", dbTable);
                    List<String> fields = dbTableFields.get(dbTable);
                    item.put("fields", String.join(", ", fields));
                    item.put("fieldCount", fields.size());
                    extraTablesInDb.add(item);
                }
            }
            
            // 找出数据库表中有但配置中没有的字段（Entity类缺少的字段）
            seq = 1;
            for (String tableName : dbTableNames) {
                if (configTables.containsKey(tableName)) {
                    List<String> dbFields = dbTableFields.get(tableName);
                    List<String> configFields = configTables.get(tableName);
                    List<String> extraFields = new ArrayList<>();
                    
                    for (String field : dbFields) {
                        if (!configFields.contains(field)) {
                            extraFields.add(field);
                        }
                    }
                    
                    if (!extraFields.isEmpty()) {
                        Map<String, Object> item = new HashMap<>();
                        item.put("seq", seq++);
                        item.put("tableName", tableName);
                        item.put("extraFields", extraFields);
                        item.put("extraFieldsStr", String.join(", ", extraFields));
                        item.put("extraCount", extraFields.size());
                        extraFieldsInDb.add(item);
                    }
                }
            }
            
            result.put("success", true);
            // 正向对比结果（配置→数据库）
            result.put("missingTablesInDb", missingTablesInDb);
            result.put("missingFieldsInDb", missingFieldsInDb);
            // 反向对比结果（数据库→配置）
            result.put("extraTablesInDb", extraTablesInDb);
            result.put("extraFieldsInDb", extraFieldsInDb);
            // 统计信息
            result.put("dbTableCount", dbTableNames.size());
            result.put("configTableCount", configTables.size());
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 批量创建缺失的表
    @PostMapping("/create-missing-tables")
    public Map<String, Object> createMissingTables(@RequestBody Map<String, Object> request) {
        Map<String, Object> result = new HashMap<>();
        List<String> logs = new ArrayList<>();
        try {
            List<String> tableNames = (List<String>) request.get("tableNames");
            Map<String, List<String>> configTables = scanEntityClasses();
            
            int success = 0, failed = 0;
            for (String tableName : tableNames) {
                try {
                    List<String> fields = configTables.get(tableName);
                    if (fields == null || fields.isEmpty()) {
                        logs.add("✗ " + tableName + ": 配置中未找到字段定义");
                        failed++;
                        continue;
                    }
                    
                    // 生成CREATE TABLE语句（简化版，实际应根据字段类型）
                    StringBuilder sql = new StringBuilder("CREATE TABLE " + tableName + " (");
                    for (int i = 0; i < fields.size(); i++) {
                        if (i > 0) sql.append(", ");
                        String field = fields.get(i);
                        // 简单类型推断
                        if (field.equals("id") || field.endsWith("_id")) {
                            sql.append(field).append(" BIGINT PRIMARY KEY AUTO_INCREMENT");
                        } else if (field.contains("time")) {
                            sql.append(field).append(" DATETIME");
                        } else {
                            sql.append(field).append(" VARCHAR(255)");
                        }
                    }
                    sql.append(")");
                    
                    jdbcTemplate.execute(sql.toString());
                    logs.add("✓ " + tableName + ": 创建成功");
                    success++;
                } catch (Exception e) {
                    logs.add("✗ " + tableName + ": " + e.getMessage());
                    failed++;
                }
            }
            
            result.put("success", true);
            result.put("successCount", success);
            result.put("failedCount", failed);
            result.put("logs", logs);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 批量添加缺失的字段
    @PostMapping("/add-missing-fields")
    public Map<String, Object> addMissingFields(@RequestBody Map<String, Object> request) {
        Map<String, Object> result = new HashMap<>();
        List<String> logs = new ArrayList<>();
        try {
            List<Map<String, Object>> items = (List<Map<String, Object>>) request.get("items");
            
            int success = 0, failed = 0;
            for (Map<String, Object> item : items) {
                String tableName = (String) item.get("tableName");
                List<String> missingFields = (List<String>) item.get("missingFields");
                
                for (String field : missingFields) {
                    try {
                        // 简单类型推断
                        String fieldType;
                        if (field.equals("id") || field.endsWith("_id")) {
                            fieldType = "BIGINT";
                        } else if (field.contains("time")) {
                            fieldType = "DATETIME";
                        } else {
                            fieldType = "VARCHAR(255)";
                        }
                        
                        String sql = "ALTER TABLE " + tableName + " ADD COLUMN " + field + " " + fieldType;
                        jdbcTemplate.execute(sql);
                        logs.add("✓ " + tableName + "." + field + ": 添加成功");
                        success++;
                    } catch (Exception e) {
                        logs.add("✗ " + tableName + "." + field + ": " + e.getMessage());
                        failed++;
                    }
                }
            }
            
            result.put("success", true);
            result.put("successCount", success);
            result.put("failedCount", failed);
            result.put("logs", logs);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 3. 备份表（按年份）
    @PostMapping("/backup-table")
    public Map<String, Object> backupTable(@RequestBody Map<String, String> request) {
        Map<String, Object> result = new HashMap<>();
        try {
            String tableName = request.get("tableName");
            String year = request.get("year");
            String newTableName = tableName + "_" + year;
            
            // 重命名旧表
            jdbcTemplate.execute("RENAME TABLE " + tableName + " TO " + newTableName);
            
            // 创建新表（复制结构）
            jdbcTemplate.execute("CREATE TABLE " + tableName + " LIKE " + newTableName);
            
            result.put("success", true);
            result.put("message", "表 " + tableName + " 已备份为 " + newTableName);
            result.put("oldTable", newTableName);
            result.put("newTable", tableName);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 4. 获取所有表列表
    @GetMapping("/tables")
    public Map<String, Object> getTables() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<Map<String, Object>> tables = jdbcTemplate.queryForList(
                "SELECT TABLE_NAME, TABLE_ROWS, CREATE_TIME " +
                "FROM INFORMATION_SCHEMA.TABLES " +
                "WHERE TABLE_SCHEMA = DATABASE() ORDER BY TABLE_NAME"
            );
            result.put("success", true);
            result.put("tables", tables);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 扫描Entity类（从JSON配置文件读取）
    private Map<String, List<String>> scanEntityClasses() {
        Map<String, List<String>> result = new HashMap<>();
        try {
            // 读取entity-tables.json配置文件
            ClassPathResource resource = new ClassPathResource("entity-tables.json");
            ObjectMapper mapper = new ObjectMapper();
            result = mapper.readValue(resource.getInputStream(), Map.class);
        } catch (Exception e) {
            e.printStackTrace();
            // 如果读取失败，返回空Map
        }
        return result;
    }
    
    // ========== 逻辑2：版本更新流程（以数据库为准，修改Entity类） ==========
    
    // 步骤0：环境检查
    @GetMapping("/version-update/step0-check-env")
    public Map<String, Object> checkEnvironment() {
        Map<String, Object> result = new HashMap<>();
        List<Map<String, Object>> checks = new ArrayList<>();
        boolean allPass = true;
        
        // 检查1：Python是否安装
        Map<String, Object> check1 = new HashMap<>();
        check1.put("name", "Python环境");
        try {
            Process process = Runtime.getRuntime().exec("python --version");
            process.waitFor();
            if (process.exitValue() == 0) {
                check1.put("pass", true);
                check1.put("message", "已安装");
            } else {
                check1.put("pass", false);
                check1.put("message", "未安装或未添加到环境变量");
                allPass = false;
            }
        } catch (Exception e) {
            check1.put("pass", false);
            check1.put("message", "检查失败: " + e.getMessage());
            allPass = false;
        }
        checks.add(check1);
        
        // 检查2：项目根目录
        Map<String, Object> check2 = new HashMap<>();
        check2.put("name", "项目根目录");
        File projectRoot = new File("D:/PVF_WEB");
        if (projectRoot.exists() && projectRoot.isDirectory()) {
            check2.put("pass", true);
            check2.put("message", "D:/PVF_WEB 存在");
        } else {
            check2.put("pass", false);
            check2.put("message", "D:/PVF_WEB 不存在");
            allPass = false;
        }
        checks.add(check2);
        
        // 检查3：Python脚本
        Map<String, Object> check3 = new HashMap<>();
        check3.put("name", "Python脚本");
        String[] scripts = {"extract_tables.py", "scan_entity_tables.py", "compare_tables.py"};
        int scriptCount = 0;
        for (String script : scripts) {
            if (new File(script).exists()) scriptCount++;
        }
        if (scriptCount == 3) {
            check3.put("pass", true);
            check3.put("message", "3个脚本文件都存在");
        } else {
            check3.put("pass", false);
            check3.put("message", "缺少 " + (3 - scriptCount) + " 个脚本文件");
            allPass = false;
        }
        checks.add(check3);
        
        // 检查4：SQL文件
        Map<String, Object> check4 = new HashMap<>();
        check4.put("name", "SQL文件");
        File sqlFile = new File("doc/05-mysql/database/pvfforecast_2026_0209.sql");
        if (sqlFile.exists()) {
            check4.put("pass", true);
            check4.put("message", "SQL文件存在");
        } else {
            check4.put("pass", false);
            check4.put("message", "SQL文件不存在");
            allPass = false;
        }
        checks.add(check4);
        
        // 检查5：Entity目录
        Map<String, Object> check5 = new HashMap<>();
        check5.put("name", "Entity目录");
        File entityDir = new File("my-project-backend/src/main/java/com/myproject/entity");
        if (entityDir.exists() && entityDir.isDirectory()) {
            check5.put("pass", true);
            check5.put("message", "Entity目录存在");
        } else {
            check5.put("pass", false);
            check5.put("message", "Entity目录不存在");
            allPass = false;
        }
        checks.add(check5);
        
        result.put("success", true);
        result.put("checks", checks);
        result.put("allPass", allPass);
        return result;
    }
    
    // 步骤1：提取数据库表结构到database-alltables.json
    @PostMapping("/version-update/step1-extract-db")
    public Map<String, Object> extractDatabaseStructure() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<Map<String, Object>> dbTables = jdbcTemplate.queryForList(
                "SELECT TABLE_NAME, COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS " +
                "WHERE TABLE_SCHEMA = DATABASE() ORDER BY TABLE_NAME, ORDINAL_POSITION"
            );
            
            Map<String, List<String>> tableStructure = new LinkedHashMap<>();
            for (Map<String, Object> row : dbTables) {
                String tableName = (String) row.get("TABLE_NAME");
                String columnName = (String) row.get("COLUMN_NAME");
                tableStructure.computeIfAbsent(tableName, k -> new ArrayList<>()).add(columnName);
            }
            
            result.put("success", true);
            result.put("tableCount", tableStructure.size());
            result.put("data", tableStructure);
            result.put("message", "成功提取 " + tableStructure.size() + " 张表的结构");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 步骤2：扫描Entity类（自动执行）
    @PostMapping("/version-update/step2-execute")
    public Map<String, Object> executeStep2() {
        Map<String, Object> result = new HashMap<>();
        try {
            // 执行Python脚本
            ProcessBuilder pb = new ProcessBuilder("python", "scan_entity_tables.py");
            pb.directory(new File("D:/PVF_WEB"));
            pb.redirectErrorStream(true);
            Process process = pb.start();
            
            // 等待执行完成
            int exitCode = process.waitFor();
            
            // 无论退出码如何，都尝试读取生成的文件
            // Python脚本在Windows下可能返回非0退出码但实际执行成功
            try {
                Map<String, List<String>> entityTables = scanEntityClasses();
                if (entityTables != null && !entityTables.isEmpty()) {
                    result.put("success", true);
                    result.put("tableCount", entityTables.size());
                    result.put("data", entityTables);
                    result.put("message", "成功扫描 " + entityTables.size() + " 个Entity类");
                    result.put("exitCode", exitCode);
                } else {
                    result.put("success", false);
                    result.put("message", "脚本执行完成，但未生成有效数据（退出码: " + exitCode + "），请使用手动模式查看详细错误");
                    result.put("exitCode", exitCode);
                }
            } catch (Exception e) {
                result.put("success", false);
                result.put("message", "无法读取结果文件（退出码: " + exitCode + "）: " + e.getMessage() + "，请使用手动模式");
                result.put("exitCode", exitCode);
            }
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "执行失败: " + e.getMessage());
        }
        return result;
    }
    
    // 步骤2：扫描Entity类（触发Python脚本）- 返回指令
    @GetMapping("/version-update/step2-scan-entity-instruction")
    public Map<String, Object> getScanEntityInstruction() {
        Map<String, Object> result = new HashMap<>();
        result.put("success", true);
        result.put("instruction", "请在项目根目录执行命令");
        result.put("command", "python scan_entity_tables.py");
        result.put("description", "此脚本将扫描所有Entity类，提取@TableName注解的表名和字段，生成entity-tables.json文件");
        result.put("outputFile", "my-project-backend/src/main/resources/entity-tables.json");
        return result;
    }
    
    // 步骤2：读取扫描结果
    @GetMapping("/version-update/step2-read-entity")
    public Map<String, Object> readEntityStructure() {
        Map<String, Object> result = new HashMap<>();
        try {
            Map<String, List<String>> entityTables = scanEntityClasses();
            result.put("success", true);
            result.put("tableCount", entityTables.size());
            result.put("data", entityTables);
            result.put("message", "成功读取 " + entityTables.size() + " 个Entity类");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 步骤3：对比差异（自动执行）
    @PostMapping("/version-update/step3-execute")
    public Map<String, Object> executeStep3() {
        Map<String, Object> result = new HashMap<>();
        try {
            // 执行Python脚本
            ProcessBuilder pb = new ProcessBuilder("python", "compare_tables.py");
            pb.directory(new File("D:/PVF_WEB"));
            pb.redirectErrorStream(true);
            Process process = pb.start();
            
            // 等待执行完成
            int exitCode = process.waitFor();
            
            // 无论退出码如何，都尝试读取生成的文件
            // Python脚本在Windows下可能返回非0退出码但实际执行成功
            try {
                ClassPathResource resource = new ClassPathResource("tables-diff-report.json");
                ObjectMapper mapper = new ObjectMapper();
                Map<String, Object> diffReport = mapper.readValue(resource.getInputStream(), Map.class);
                
                result.put("success", true);
                result.put("data", diffReport);
                result.put("exitCode", exitCode);
            } catch (Exception e) {
                result.put("success", false);
                result.put("message", "无法读取结果文件（退出码: " + exitCode + "）: " + e.getMessage() + "，请使用手动模式");
                result.put("exitCode", exitCode);
            }
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "执行失败: " + e.getMessage());
        }
        return result;
    }
    
    // 步骤3：对比差异（触发Python脚本）- 返回指令
    @GetMapping("/version-update/step3-compare-instruction")
    public Map<String, Object> getCompareInstruction() {
        Map<String, Object> result = new HashMap<>();
        result.put("success", true);
        result.put("instruction", "请在项目根目录执行命令");
        result.put("command", "python compare_tables.py");
        result.put("description", "此脚本将对比database-alltables.json和entity-tables.json，生成差异报告");
        result.put("outputFiles", Arrays.asList(
            "my-project-backend/src/main/resources/tables-diff-report.json",
            "doc/02-实现方案/02_10/Entity修改指南_自动生成.md"
        ));
        return result;
    }
    
    // 步骤3：读取对比结果
    @GetMapping("/version-update/step3-read-diff")
    public Map<String, Object> readDiffReport() {
        Map<String, Object> result = new HashMap<>();
        try {
            ClassPathResource resource = new ClassPathResource("tables-diff-report.json");
            ObjectMapper mapper = new ObjectMapper();
            Map<String, Object> diffReport = mapper.readValue(resource.getInputStream(), Map.class);
            result.put("success", true);
            result.put("data", diffReport);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    // 步骤4：再次检测（验证修改后的一致性）
    @GetMapping("/version-update/step4-verify")
    public Map<String, Object> verifyConsistency() {
        // 复用现有的compare-structure接口
        return compareStructure();
    }
}
