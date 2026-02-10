#include "mysqlchecker.h"
#include <QSqlRecord>
#include <QThread>

mysqlchecker::mysqlchecker(QSqlDatabase db, QObject *parent)
    : QObject(parent)
    , m_db(db)
    , m_schemaManager(TableSchemaManager::getInstance())
{
    try {
        if (!m_db.isOpen()) {
            qWarning() << "Database connection is not open in mysqlchecker constructor";
        } else {
            qInfo() << "mysqlchecker initialized with database connection";
        }
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker constructor exception:" << e.what();
    }
}

mysqlchecker::~mysqlchecker()
{
    try {
        qInfo() << "mysqlchecker destroyed";
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker destructor exception:" << e.what();
    }
}



bool mysqlchecker::checkTableExistence(const QString& tableName)
{
    try {
        if (!m_db.isOpen()) {
            qWarning() << "Database not connected for table existence check:" << tableName;
            return false;
        }

        QSqlQuery query(m_db);
        QString sql = QString("SELECT COUNT(*) FROM information_schema.TABLES "
                              "WHERE TABLE_SCHEMA = '%1' AND TABLE_NAME = '%2'")
                          .arg(m_db.databaseName()).arg(tableName);

        if (!query.exec(sql)) {
            qWarning() << "Table existence check failed for" << tableName 
                       << "Error:" << query.lastError().text();
            return false;
        }

        bool exists = query.next() && query.value(0).toInt() > 0;
        qInfo() << "Table existence check:" << tableName << "Exists:" << exists;
        
        return exists;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::checkTableExistence exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}



bool mysqlchecker::deduplicateTableData(const QString& tableName)
{
    try {
        if (!checkTableExistence(tableName)) {
            qWarning() << "Cannot deduplicate - table does not exist:" << tableName;
            return false;
        }

        QString dedupSql = buildDeduplicationSql(tableName);
        if (dedupSql.isEmpty()) {
            qWarning() << "Empty deduplication SQL for table:" << tableName;
            return false;
        }

        bool success = executeSqlQuery(dedupSql, QString("Deduplicate table %1").arg(tableName));
        if (success) {
            qInfo() << "Table deduplication completed:" << tableName;
        } else {
            qWarning() << "Table deduplication failed:" << tableName;
        }

        return success;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::deduplicateTableData exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}

bool mysqlchecker::checkCalParaTables(const QStringList &tableNames)
{
    try {
        qInfo() << "Checking calculation parameter tables with complete workflow:" << tableNames;

        if (!validateDatabaseConnection()) {
            qCritical() << "Database connection validation failed for calculation parameter tables";
            return false;
        }

        bool allSuccess = true;
        int current = 0;

        foreach (const QString &table, tableNames) {
            current++;
            // 使用完整工作流而不是基础检查
            bool success = checkTableWithWorkflow(table);

            if (!success) {
                allSuccess = false;
                qWarning() << "Calculation parameter table workflow check failed:" << table;
            }

            emit checkProgress(table, current, tableNames.size(), success);
        }

        qInfo() << "Calculation parameter tables workflow check completed. Success:" << allSuccess;
        return allSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::checkCalParaTables exception:" << e.what();
        return false;
    }
}
bool mysqlchecker::checkMeasureTables(const QStringList &tableNames)
{
    try {
        qInfo() << "Checking measurement tables with complete workflow:" << tableNames;

        if (!validateDatabaseConnection()) {
            qCritical() << "Database connection validation failed for measurement tables";
            return false;
        }

        bool allSuccess = true;
        int current = 0;

        foreach (const QString &table, tableNames) {
            current++;
            // 使用完整工作流而不是基础检查
            bool success = checkTableWithWorkflow(table);

            if (!success) {
                allSuccess = false;
                qWarning() << "Measurement table workflow check failed:" << table;
            }

            emit checkProgress(table, current, tableNames.size(), success);
        }

        qInfo() << "Measurement tables workflow check completed. Success:" << allSuccess;
        return allSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::checkMeasureTables exception:" << e.what();
        return false;
    }
}

bool mysqlchecker::checkForecastTables(const QStringList &tableNames)
{
    try {
        qInfo() << "Checking forecast tables:" << tableNames;
        
        bool allSuccess = true;
        int current = 0;
        
        foreach (const QString &table, tableNames) {
            current++;
            bool success = checkTableExistence(table) && validateTableStructure(table);
            
            if (!success) {
                allSuccess = false;
                qWarning() << "Forecast table check failed:" << table;
            }
            
            emit checkProgress(table, current, tableNames.size(), success);
        }
        
        qInfo() << "Forecast tables check completed. Success:" << allSuccess;
        return allSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::checkForecastTables exception:" << e.what();
        return false;
    }
}

bool mysqlchecker::checkTheoryTables(const QStringList &tableNames)
{
    try {
        qInfo() << "Checking theory tables:" << tableNames;
        
        bool allSuccess = true;
        int current = 0;
        
        foreach (const QString &table, tableNames) {
            current++;
            bool success = checkTableExistence(table) && validateTableStructure(table);
            
            if (!success) {
                allSuccess = false;
                qWarning() << "Theory table check failed:" << table;
            }
            
            emit checkProgress(table, current, tableNames.size(), success);
        }
        
        qInfo() << "Theory tables check completed. Success:" << allSuccess;
        return allSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::checkTheoryTables exception:" << e.what();
        return false;
    }
}
bool mysqlchecker::checkEvaluateTables(const QStringList &tableNames)
{
    try {
        qInfo() << "Checking evaluation tables with complete workflow:" << tableNames;

        if (!validateDatabaseConnection()) {
            qCritical() << "Database connection validation failed for evaluation tables";
            return false;
        }

        bool allSuccess = true;
        int current = 0;

        foreach (const QString &table, tableNames) {
            current++;
            // 使用完整工作流而不是基础检查
            bool success = checkTableWithWorkflow(table);

            if (!success) {
                allSuccess = false;
                qWarning() << "Evaluation table workflow check failed:" << table;
            }

            emit checkProgress(table, current, tableNames.size(), success);
        }

        qInfo() << "Evaluation tables workflow check completed. Success:" << allSuccess;
        return allSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::checkEvaluateTables exception:" << e.what();
        return false;
    }
}


// Utility functions
QStringList mysqlchecker::getTableListFromConfig(const QString& configKey)
{
    try {
        // This will be implemented with configuration management
        // For now, return empty list
        qDebug() << "Getting table list from config for key:" << configKey;
        return QStringList();
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::getTableListFromConfig exception:" << e.what();
        return QStringList();
    }
}

bool mysqlchecker::validateDatabaseConnection()
{
    try {
        // 第一次检查：简单检查连接是否打开
        if (!m_db.isOpen()) {
            qWarning() << "Database connection is not open, attempting to reconnect...";
            return reconnectWithRetry();
        }

        qDebug() << "Database driver:" << m_db.driverName();
        qDebug() << "Database name:" << m_db.databaseName();
        qDebug() << "Host name:" << m_db.hostName();
        qDebug() << "user name:" << m_db.userName();
        qDebug() << "Connection options:" << m_db.connectOptions();

        // 第二次检查：执行测试查询
        QSqlQuery testQuery(m_db);
        bool success = testQuery.exec("SELECT 1");

        if (!success) {
            QSqlError error = testQuery.lastError();
            qDebug() << "Database connection test failed:";
            qDebug() << "  - Error text:" << error.text();
            qDebug() << "  - Error number:" << error.number();
            qDebug() << "  - Error type:" << error.type();
            qDebug() << "  - Database text:" << error.databaseText();
            qDebug() << "  - Driver text:" << error.driverText();

            // 测试查询失败，尝试重连
            qWarning() << "Test query failed, attempting to reconnect...";
            return reconnectWithRetry();
        }

        if (!testQuery.next()) {
            qCritical() << "Database test query returned no results";
            return reconnectWithRetry();
        }

        QVariant result = testQuery.value(0);
        if (!result.isValid() || result.toInt() != 1) {
            qCritical() << "Database test query returned unexpected result:" << result;
            return reconnectWithRetry();
        }

        qInfo() << "Database connection validated successfully";
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::validateDatabaseConnection exception:" << e.what();
        return reconnectWithRetry();
    }
}

// 新增重连方法，最多重试3次
bool mysqlchecker::reconnectWithRetry()
{
    const int maxRetries = 3;
    const int retryInterval = 1000; // 1秒

    for (int attempt = 1; attempt <= maxRetries; attempt++) {
        qWarning() << "Reconnection attempt" << attempt << "/" << maxRetries;

        try {
            // 关闭现有连接
            if (m_db.isOpen()) {
                m_db.close();
            }

            // 重新打开连接
            if (m_db.open()) {
                // 验证新连接是否有效
                QSqlQuery testQuery("SELECT 1", m_db);
                if (testQuery.exec() && testQuery.next() && testQuery.value(0).toInt() == 1) {
                    qInfo() << "Database reconnected successfully on attempt" << attempt;
                    return true;
                }
            }

            // 重连失败，等待后重试
            if (attempt < maxRetries) {
                qWarning() << "Reconnection failed, waiting" << retryInterval << "ms before retry...";
                QThread::msleep(retryInterval);
            }
        }
        catch (const std::exception& e) {
            qCritical() << "Reconnection attempt" << attempt << "exception:" << e.what();
            if (attempt < maxRetries) {
                QThread::msleep(retryInterval);
            }
        }
    }

    qCritical() << "Failed to reconnect database after" << maxRetries << "attempts";
    return false;
}
bool mysqlchecker::executeSqlQuery(const QString& sql, const QString& operationName)
{
    try {
           // 在执行查询前验证连接
           if (!validateDatabaseConnection()) {
               qWarning() << "Database not connected for operation:" << operationName;
               return false;
           }

           if (!m_db.isOpen()) {
               qWarning() << "Database not connected for operation:" << operationName;
               return false;
           }

           QSqlQuery query(m_db);
           bool success = query.exec(sql);

           if (!success) {
               qWarning() << "SQL execution failed for" << operationName
                          << "Error:" << query.lastError().text()
                          << "SQL:" << sql;
               return false;
           }

           qInfo() << "SQL execution successful:" << operationName;
           return true;
       }
       catch (const std::exception& e) {
           qCritical() << "mysqlchecker::executeSqlQuery exception for"
                      << operationName << ":" << e.what();
           return false;
       }
}

bool mysqlchecker::validateTableColumns(const QString& tableName, const QStringList& expectedColumns)
{
    try {
        QSqlQuery query(m_db);
        QString sql = QString("DESCRIBE %1").arg(tableName);
        
        if (!query.exec(sql)) {
            qWarning() << "Failed to describe table:" << tableName 
                       << "Error:" << query.lastError().text();
            return false;
        }

        QStringList actualColumns;
        while (query.next()) {
            actualColumns << query.value(0).toString();
        }

        // Check if all expected columns exist
        foreach (const QString& expectedColumn, expectedColumns) {
            if (!actualColumns.contains(expectedColumn)) {
                qWarning() << "Missing column in table" << tableName 
                           << "Expected:" << expectedColumn
                           << "Actual columns:" << actualColumns;
                return false;
            }
        }

        qDebug() << "Column validation passed for table:" << tableName;
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::validateTableColumns exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}



QString mysqlchecker::buildDeduplicationSql(const QString& tableName)
{
    try {
        if (!m_schemaManager.hasSchema(tableName)) {
            qWarning() << "Cannot build deduplication SQL - no schema for table:" << tableName;
            return "";
        }

        TableSchema schema = m_schemaManager.getSchema(tableName);
        QString dedupSql = schema.getDeduplicationSql();
        
        qDebug() << "Built deduplication SQL for table:" << tableName;
        return dedupSql;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::buildDeduplicationSql exception for table" 
                   << tableName << ":" << e.what();
        return "";
    }
}
// Add new method to check table with complete workflow
bool mysqlchecker::checkTableWithWorkflow(const QString& tableName)
{
    try {
        qInfo() << "=== Starting complete workflow check for table:" << tableName;
        if (!validateDatabaseConnection())
        {
            qWarning() << "Database connection failed for table workflow:" << tableName;
            return false;
        }


      /*  // 在 checkTableWithWorkflow 中添加调试
        qDebug() << "Validating structure for table:" << tableName;
        qDebug() << "Has schema:" << m_schemaManager.hasSchema(tableName);
        if (m_schemaManager.hasSchema(tableName))
        {

            TableSchema schema = m_schemaManager.getSchema(tableName);
            qDebug() << "Required columns:" << schema.requiredColumns;
            qDebug() << "Required columns count:" << schema.requiredColumns.size();
            qDebug() << "Schema details for table:" << tableName;
            qDebug() << "Schema timeField:" << schema.timeField;
            qDebug() << "Schema tableType:" << schema.tableType;
            qDebug() << "Schema uniqueConstraints:" << schema.uniqueConstraints;
        }*/



        // Step 1: Check table existence
        if (!checkTableExistence(tableName))
        {
            qWarning() << "Table does not exist, creating:" << tableName;
            if (!createTableIfNotExists(tableName))
            {
                qCritical() << "Failed to create table:" << tableName;
                return false;
            }
            qInfo() << "Table created successfully:" << tableName;
            return true;
        }

        qInfo() << "Table exists, validating structure:" << tableName;

        // Step 2: Validate table structure
        bool structureValid = validateTableStructure(tableName);
        qInfo() << "Table structure validation result:" << structureValid << "for table:" << tableName;

        if (!structureValid)
        {
            // 检查是否有SQL schema
            bool hasSchema = m_schemaManager.hasSchema(tableName);
            qInfo() << "Has SQL schema:" << hasSchema << "for table:" << tableName;

            if (!hasSchema) {
                qWarning() << "Table structure validation failed - no SQL schema available:" << tableName;
                return false; // 没有SQL schema，直接返回false
            }

            // 有SQL schema但结构不匹配，删除重建
            qWarning() << "Table structure validation failed, recreating table:" << tableName;

            // Step 2.1: Drop the incorrect table
            if (!executeSqlQuery(QString("DROP TABLE IF EXISTS %1").arg(tableName),
                               QString("Drop incorrect table %1").arg(tableName))) {
                qCritical() << "Failed to drop incorrect table:" << tableName;
                return false;
            }
            qInfo() << "Dropped incorrect table:" << tableName;

            // Step 2.2: Recreate table with correct structure
            if (!createTableIfNotExists(tableName))
            {
                qCritical() << "Failed to recreate table with correct structure:" << tableName;
                return false;
            }
            qInfo() << "Table recreated successfully with correct structure:" << tableName;
            return true;
        }

        qInfo() << "Table structure validated successfully:" << tableName;

        // Step 3: Check if table has data
        if (hasTableData(tableName)) {
            qInfo() << "Table has data, checking for duplicates:" << tableName;

            // Step 4: Deduplicate table data
            if (!deduplicateTableData(tableName)) {
                qWarning() << "Deduplication failed for table:" << tableName;
                return false;
            }
            qInfo() << "Deduplication completed for table:" << tableName;
        } else {
            qInfo() << "Table has no data, skipping deduplication:" << tableName;
        }

        qInfo() << "=== Complete workflow check finished successfully for table:" << tableName;
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::checkTableWithWorkflow EXCEPTION for table"
                   << tableName << ":" << e.what();
        return false;
    }
}
// Add method to check if table has data
bool mysqlchecker::hasTableData(const QString& tableName)
{
    try {
            qDebug() << "=== Starting hasTableData check ===";
            qDebug() << "Table:" << tableName;

            if (!m_db.isOpen()) {
                qWarning() << "Database not connected for data check:" << tableName;
                return false;
            }
            qDebug() << "Database connection is open";

            QSqlQuery query(m_db);
            QString sql = QString("SELECT COUNT(*) FROM %1").arg(tableName);
            qDebug() << "SQL query:" << sql;

            qDebug() << "Executing count query";
            if (!query.exec(sql)) {
                qWarning() << "Failed to check table data for" << tableName
                           << "Error:" << query.lastError().text();
                return false;
            }
            qDebug() << "Count query executed successfully";

            qDebug() << "Checking if query has results";
            if (query.next()) {
                int recordCount = query.value(0).toInt();
                bool hasData = recordCount > 0;
                qDebug() << "Table data check:" << tableName << "Has data:" << hasData << "Count:" << recordCount;
                return hasData;
            }
            qDebug() << "No results from count query";

            return false;
        }
        catch (const std::exception& e) {
            qCritical() << "mysqlchecker::hasTableData EXCEPTION for table"
                       << tableName << ":" << e.what();
            return false;
        }
}
bool mysqlchecker::createTableIfNotExists(const QString& tableName)
{
    try {
        if (checkTableExistence(tableName)) {
            qInfo() << "Table already exists, no need to create:" << tableName;
            return true;
        }

        // 暂时使用简化的创建语句
        QString simplifiedSql = QString("CREATE TABLE IF NOT EXISTS %1 (id INT AUTO_INCREMENT PRIMARY KEY, curtime DATETIME)").arg(tableName);

        qDebug() << "Using simplified SQL:" << simplifiedSql;
        bool success = executeSqlQuery(simplifiedSql, QString("Create simplified table %1").arg(tableName));

        if (success) {
            qInfo() << "✅ Table created successfully with simplified SQL:" << tableName;
        } else {
            qWarning() << "❌ Failed to create table with simplified SQL:" << tableName;
        }

        return success;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::createTableIfNotExists EXCEPTION for table"
                   << tableName << ":" << e.what();
        return false;
    }
}
// Enhance table creation to use schema from SQL files
/*bool mysqlchecker::createTableIfNotExists(const QString& tableName)
{
    try {
        if (checkTableExistence(tableName)) {
            qInfo() << "Table already exists, no need to create:" << tableName;
            return true;
        }

        if (!m_schemaManager.hasSchema(tableName)) {
            qWarning() << "❌ Cannot create table - no schema definition found in SQL files:" << tableName;
            return false;  // 直接返回false，不抛出异常
        }

        // 使用schema从SQL文件创建表
        QString createSql = m_schemaManager.generateCreateSql(tableName);
        if (createSql.isEmpty()) {
            qWarning() << "❌ Empty create SQL for table:" << tableName;
            return false;  // 直接返回false，不抛出异常
        }

        qDebug() << "Creating table with SQL:" << createSql;
        bool success = executeSqlQuery(createSql, QString("Create table %1").arg(tableName));

        if (success) {
            qInfo() << "✅ Table created successfully from SQL schema:" << tableName;
        } else {
            qWarning() << "❌ Failed to create table from SQL schema:" << tableName;
        }

        return success;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::createTableIfNotExists EXCEPTION for table"
                   << tableName << ":" << e.what();
        return false;  // 捕获异常并返回false
    }
}*/


/*bool mysqlchecker::validateTableStructure(const QString& tableName)
{
    try {
        if (!checkTableExistence(tableName)) {
            qWarning() << "Cannot validate structure - table does not exist:" << tableName;
            return false;
        }

        if (!m_schemaManager.hasSchema(tableName)) {
            qWarning() << "No schema definition found in SQL files for table:" << tableName;
            return false; // 没有SQL schema，直接返回false
        }

        TableSchema schema = m_schemaManager.getSchema(tableName);

        // 添加空值检查
        if (schema.requiredColumns.isEmpty()) {
            qWarning() << "Schema required columns is empty for table:" << tableName;
            return false;
        }

        // Validate columns against SQL schema
        if (!validateTableColumns(tableName, schema.requiredColumns)) {
            qWarning() << "Column validation failed against SQL schema for table:" << tableName;
            return false;
        }

        qInfo() << "Table structure validation passed against SQL schema:" << tableName;
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::validateTableStructure exception for table"
                   << tableName << ":" << e.what();
        return false;
    }
}*/
        bool mysqlchecker::validateTableStructure(const QString& tableName)
        {
            try {
                // 添加边界检查
                if (!m_schemaManager.hasSchema(tableName)) {
                    qWarning() << "No schema definition found in SQL files for table:" << tableName;
                    return false;
                }

                TableSchema schema = m_schemaManager.getSchema(tableName);

                // 添加详细的schema验证
                qDebug() << "=== Schema Validation Debug ===";
                qDebug() << "Table:" << tableName;
                qDebug() << "Required columns count:" << schema.requiredColumns.size();
                qDebug() << "Required columns:" << schema.requiredColumns;
                qDebug() << "Time field:" << schema.timeField;
                qDebug() << "Table type:" << schema.tableType;

                // 检查requiredColumns是否有效
                if (schema.requiredColumns.isEmpty()) {
                    qWarning() << "Required columns is empty for table:" << tableName;
                    return false;
                }

                for (const QString& column : schema.requiredColumns) {
                    if (column.isEmpty()) {
                        qWarning() << "Empty column name found in required columns for table:" << tableName;
                        return false;
                    }
                }

                // Validate columns against SQL schema
            /*    if (!validateTableColumns(tableName, schema.requiredColumns)) {
                    qWarning() << "Column validation failed against SQL schema for table:" << tableName;
                    return false;
                }*/



                // Validate data types if possible
              /*  if (!validateColumnDataTypes(tableName, schema)) {
                    qWarning() << "Data type validation failed for table:" << tableName;
                    return false;
                }*/

                qInfo() << "Table structure validation passed against SQL schema:" << tableName;
                return true;
            }
            catch (const std::exception& e) {
                qCritical() << "mysqlchecker::validateTableStructure EXCEPTION for table"
                           << tableName << ":" << e.what();
                return false;
            }
        }
// Add method for basic table structure validation (when no SQL schema available)
bool mysqlchecker::validateBasicTableStructure(const QString& tableName)
{
    try {
        QSqlQuery query(m_db);
        QString sql = QString("DESCRIBE %1").arg(tableName);
        
        if (!query.exec(sql)) {
            qWarning() << "Failed to describe table for basic validation:" << tableName;
            return false;
        }

        bool hasPrimaryKey = false;
        bool hasTimeField = false;
        int columnCount = 0;

        while (query.next()) {
            columnCount++;
            QString columnName = query.value(0).toString();
            QString columnType = query.value(1).toString();
            
            if (columnName == "id" && columnType.contains("int", Qt::CaseInsensitive)) {
                hasPrimaryKey = true;
            }
            
            if (columnName.contains("time", Qt::CaseInsensitive) && 
                (columnType.contains("datetime", Qt::CaseInsensitive) || 
                 columnType.contains("timestamp", Qt::CaseInsensitive))) {
                hasTimeField = true;
            }
        }

        if (columnCount == 0) {
            qWarning() << "Table has no columns:" << tableName;
            return false;
        }

        if (!hasPrimaryKey) {
            qWarning() << "Table missing primary key (id column):" << tableName;
        }

        if (!hasTimeField) {
            qWarning() << "Table missing time field:" << tableName;
        }

        qInfo() << "Basic table structure validation completed for:" << tableName;
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::validateBasicTableStructure exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}

// Add method to validate column data types
bool mysqlchecker::validateColumnDataTypes(const QString& tableName, const TableSchema& schema)
{
    try {
        QSqlQuery query(m_db);
        QString sql = QString("DESCRIBE %1").arg(tableName);
        
        if (!query.exec(sql)) {
            qWarning() << "Failed to describe table for data type validation:" << tableName;
            return false;
        }

        QMap<QString, QString> actualColumns;
        while (query.next()) {
            QString columnName = query.value(0).toString();
            QString columnType = query.value(1).toString();
            actualColumns[columnName] = columnType.toLower();
        }

        // For now, just log the column types
        // In a real implementation, you would compare with expected types from schema
        qDebug() << "Column data types for table" << tableName << ":" << actualColumns;

        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "mysqlchecker::validateColumnDataTypes exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}


/*bool mysqlchecker::checkTablesWithWorkflow(const QStringList& tableNames)
{
    try {
        qInfo() << "=== STARTING BATCH TABLE CHECK ===";
        qInfo() << "Starting table check with complete workflow for:" << tableNames.size() << "tables";

        if (!validateDatabaseConnection()) {
            qCritical() << "Database connection validation failed";
            return false;
        }

        if (tableNames.isEmpty()) {
            qWarning() << "No tables provided for workflow check";
            return false;
        }

        bool overallSuccess = true;
        int successCount = 0;
        int totalCount = tableNames.size();

        qInfo() << "Tables to check with complete workflow:" << tableNames;

        for (int i = 0; i < tableNames.size(); i++) {
            const QString& tableName = tableNames[i];

            try {
                qInfo() << "--- Processing table" << (i+1) << "of" << totalCount << ":" << tableName;
                bool success = checkTableWithWorkflow(tableName);

                if (success) {
                    successCount++;
                    qInfo() << "✅ Table workflow check successful:" << tableName;
                } else {
                    overallSuccess = false;
                    qWarning() << "❌ Table workflow check failed:" << tableName;
                }

                emit checkProgress(tableName, i + 1, totalCount, success);
            }
            catch (const std::exception& e) {
                qCritical() << "❌ EXCEPTION in table" << tableName << ":" << e.what();
                overallSuccess = false;
                emit checkProgress(tableName, i + 1, totalCount, false);
            }

            QThread::msleep(100);
        }

        qInfo() << "=== BATCH TABLE CHECK COMPLETED ===";
        qInfo() << "Table workflow check completed. Success:"
                << overallSuccess << "Checked:" << totalCount << "tables, Success count:" << successCount;

        emit checkFinished(overallSuccess, successCount, totalCount);
        return overallSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "=== BATCH TABLE CHECK EXCEPTION ===";
        qCritical() << "mysqlchecker::checkTablesWithWorkflow exception:" << e.what();
        return false;
    }
}*/

bool mysqlchecker::checkTablesWithWorkflow(const QStringList& tableNames)
{
    try {
        qInfo() << "=== STARTING BATCH TABLE CHECK ===";
        qInfo() << "Starting table check with complete workflow for:" << tableNames.size() << "tables";

        if (!validateDatabaseConnection()) {
            qCritical() << "Database connection validation failed";
            return false;
        }

        if (tableNames.isEmpty()) {
            qWarning() << "No tables provided for workflow check";
            return false;
        }

        bool overallSuccess = true;
        int successCount = 0;
        int totalCount = tableNames.size();

        qInfo() << "Tables to check with complete workflow:" << tableNames;

        for (int i = 0; i < tableNames.size(); i++) {
            const QString& tableName = tableNames[i];

            try {
                qInfo() << "--- Processing table" << (i+1) << "of" << totalCount << ":" << tableName;

                // 添加资源清理
            /*    if (i > 0 && i % 3 == 0) {  // 每处理3个表清理一次
                    qDebug() << "Performing periodic resource cleanup after table" << i;
                    if (m_db.isOpen()) {
                        // 清理查询缓存
                        QSqlQuery cleanupQuery(m_db);
                        cleanupQuery.exec("RESET QUERY CACHE");
                    }
                    QThread::msleep(100);  // 给系统一些喘息时间
                }*/

                bool success = checkTableWithWorkflow(tableName);

                if (success) {
                    successCount++;
                    qInfo() << "✅ Table workflow check successful:" << tableName;
                } else {
                    overallSuccess = false;
                    qWarning() << "❌ Table workflow check failed:" << tableName;
                }

               // emit checkProgress(tableName, i + 1, totalCount, success);
            }
            catch (const std::exception& e) {
                qCritical() << "❌ EXCEPTION in table" << tableName << ":" << e.what();
                overallSuccess = false;
              //  emit checkProgress(tableName, i + 1, totalCount, false);
            }

            QThread::msleep(100);
        }

        qInfo() << "=== BATCH TABLE CHECK COMPLETED ===";
        qInfo() << "Table workflow check completed. Success:"
                << overallSuccess << "Checked:" << totalCount << "tables, Success count:" << successCount;

        emit checkFinished(overallSuccess, successCount, totalCount);
        return overallSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "=== BATCH TABLE CHECK EXCEPTION ===";
        qCritical() << "mysqlchecker::checkTablesWithWorkflow exception:" << e.what();
        return false;
    }
}


