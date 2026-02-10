#include "data_deduplication_engine.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include<QThread>

DataDeduplicationEngine::DataDeduplicationEngine(QSqlDatabase db, QObject *parent)
    : QObject(parent)
    , m_db(db)
    , m_schemaManager(TableSchemaManager::getInstance())
    , m_deduplicationStrategy("standard")
    , m_batchSize(1000)
{
    try {
        if (!m_db.isOpen()) {
            qWarning() << "Database connection is not open in DataDeduplicationEngine constructor";
        } else {
            qInfo() << "DataDeduplicationEngine initialized with standard strategy";
        }
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine constructor exception:" << e.what();
    }
}

DataDeduplicationEngine::~DataDeduplicationEngine()
{
    try {
        qInfo() << "DataDeduplicationEngine destroyed";
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine destructor exception:" << e.what();
    }
}

bool DataDeduplicationEngine::deduplicateTable(const QString& tableName)
{
    try {
        qInfo() << "Starting deduplication for table:" << tableName;

        if (!m_db.isOpen()) {
            qCritical() << "Database not connected for deduplication:" << tableName;
            return false;
        }

        if (!m_schemaManager.hasSchema(tableName)) {
            qWarning() << "No schema definition found for table:" << tableName;
            return false;
        }

        // Analyze duplicates before deduplication
        int duplicateCount = analyzeDuplicateCount(tableName);
        if (duplicateCount == 0) {
            qInfo() << "No duplicates found in table:" << tableName;
            emit deduplicationFinished(true, tableName, 0);
            return true;
        }

        qInfo() << "Found" << duplicateCount << "potential duplicates in table:" << tableName;

        // Build and execute deduplication SQL
        QString dedupSql;
        if (m_deduplicationStrategy == "advanced") {
            dedupSql = buildAdvancedDeduplicationSql(tableName);
        } else {
            TableSchema schema = m_schemaManager.getSchema(tableName);
            dedupSql = schema.getDeduplicationSql();
        }

        if (dedupSql.isEmpty()) {
            qWarning() << "Empty deduplication SQL for table:" << tableName;
            return false;
        }

        bool success = executeDeduplicationSql(dedupSql, tableName);
        if (success) {
            qInfo() << "Deduplication completed successfully for table:" << tableName;
            emit deduplicationFinished(true, tableName, duplicateCount);
        } else {
            qWarning() << "Deduplication failed for table:" << tableName;
            emit deduplicationFinished(false, tableName, 0);
        }

        return success;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::deduplicateTable exception for table" 
                   << tableName << ":" << e.what();
        emit errorOccurred(QString("Exception deduplicating table %1: %2").arg(tableName).arg(e.what()));
        return false;
    }
}

bool DataDeduplicationEngine::deduplicateTables(const QStringList& tableNames)
{
    try {
        qInfo() << "Starting batch deduplication for" << tableNames.size() << "tables";

        if (tableNames.isEmpty()) {
            qWarning() << "No tables specified for deduplication";
            return false;
        }

        bool overallSuccess = true;
        int current = 0;
        int total = tableNames.size();

        foreach (const QString& tableName, tableNames) {
            current++;
            
            bool success = deduplicateTable(tableName);
            if (!success) {
                overallSuccess = false;
                qWarning() << "Deduplication failed for table:" << tableName;
            }

            emit deduplicationProgress(tableName, current, total, success ? 1 : 0);
            
            // Small delay to prevent database overload
            QThread::msleep(100);
        }

        qInfo() << "Batch deduplication completed. Overall success:" << overallSuccess;
        return overallSuccess;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::deduplicateTables exception:" << e.what();
        emit errorOccurred(QString("Exception in batch deduplication: %1").arg(e.what()));
        return false;
    }
}

bool DataDeduplicationEngine::deduplicateByTimeRange(const QString& tableName, 
                                                   const QDateTime& startTime, 
                                                   const QDateTime& endTime)
{
    try {
        qInfo() << "Starting time-range deduplication for table:" << tableName
                << "Range:" << startTime.toString("yyyy-MM-dd hh:mm:ss")
                << "to" << endTime.toString("yyyy-MM-dd hh:mm:ss");

        if (!m_schemaManager.hasSchema(tableName)) {
            qWarning() << "No schema definition found for table:" << tableName;
            return false;
        }

        QString dedupSql = buildTimeRangeDeduplicationSql(tableName, startTime, endTime);
        if (dedupSql.isEmpty()) {
            qWarning() << "Empty time-range deduplication SQL for table:" << tableName;
            return false;
        }

        bool success = executeDeduplicationSql(dedupSql, tableName);
        if (success) {
            qInfo() << "Time-range deduplication completed for table:" << tableName;
        } else {
            qWarning() << "Time-range deduplication failed for table:" << tableName;
        }

        return success;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::deduplicateByTimeRange exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}

int DataDeduplicationEngine::analyzeDuplicateCount(const QString& tableName)
{
    try {
        if (!m_schemaManager.hasSchema(tableName)) {
            qWarning() << "No schema definition for duplicate analysis:" << tableName;
            return 0;
        }

        TableSchema schema = m_schemaManager.getSchema(tableName);
        QStringList constraints = schema.uniqueConstraints;
        
        if (constraints.isEmpty()) {
            qWarning() << "No unique constraints defined for duplicate analysis:" << tableName;
            return 0;
        }

        // Build analysis query
        QString condition;
        for (const QString& constraint : constraints) {
            if (!condition.isEmpty()) condition += ", ";
            condition += constraint;
        }

        QString analysisSql = QString(
            "SELECT COUNT(*) - COUNT(DISTINCT %1) as duplicate_count FROM ("
            "SELECT %1 FROM %2"
            ") as temp").arg(condition).arg(tableName);

        QSqlQuery query(m_db);
        if (!query.exec(analysisSql)) {
            qWarning() << "Duplicate analysis query failed for table:" << tableName
                       << "Error:" << query.lastError().text();
            return 0;
        }

        if (query.next()) {
            int duplicateCount = query.value(0).toInt();
            qDebug() << "Duplicate analysis for table" << tableName << ":" << duplicateCount << "duplicates";
            return duplicateCount;
        }

        return 0;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::analyzeDuplicateCount exception for table" 
                   << tableName << ":" << e.what();
        return 0;
    }
}

QMap<QString, int> DataDeduplicationEngine::analyzeAllTablesDuplicateCount()
{
    try {
        qInfo() << "Starting duplicate analysis for all tables";
        
        QMap<QString, int> duplicateStats;
        QStringList allTables = m_schemaManager.getAllTableNames();

        if (allTables.isEmpty()) {
            qWarning() << "No tables available for duplicate analysis";
            return duplicateStats;
        }

        int current = 0;
        int total = allTables.size();

        foreach (const QString& tableName, allTables) {
            current++;
            int duplicateCount = analyzeDuplicateCount(tableName);
            duplicateStats[tableName] = duplicateCount;
            
            qDebug() << "Duplicate analysis progress:" << current << "/" << total 
                     << "Table:" << tableName << "Duplicates:" << duplicateCount;
        }

        qInfo() << "Duplicate analysis completed for" << allTables.size() << "tables";
        emit analysisComplete(duplicateStats);
        return duplicateStats;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::analyzeAllTablesDuplicateCount exception:" << e.what();
        return QMap<QString, int>();
    }
}

QString DataDeduplicationEngine::generateDuplicateReport(const QString& tableName)
{
    try {
        if (!m_schemaManager.hasSchema(tableName)) {
            return QString("No schema definition for table: %1").arg(tableName);
        }

        int duplicateCount = analyzeDuplicateCount(tableName);
        int totalRecords = getTableRecordCount(tableName);
        
        TableSchema schema = m_schemaManager.getSchema(tableName);
        
        QString report = QString(
            "Duplicate Analysis Report for Table: %1\n"
            "========================================\n"
            "Total Records: %2\n"
            "Duplicate Count: %3\n"
            "Duplicate Percentage: %4%\n"
            "Time Field: %5\n"
            "Unique Constraints: %6\n"
            "Table Type: %7")
            .arg(tableName)
            .arg(totalRecords)
            .arg(duplicateCount)
            .arg(totalRecords > 0 ? (duplicateCount * 100.0 / totalRecords) : 0, 0, 'f', 2)
            .arg(schema.timeField)
            .arg(schema.uniqueConstraints.join(", "))
            .arg(schema.tableType);

        qInfo() << "Generated duplicate report for table:" << tableName;
        return report;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::generateDuplicateReport exception for table" 
                   << tableName << ":" << e.what();
        return QString("Error generating report: %1").arg(e.what());
    }
}

bool DataDeduplicationEngine::deduplicateMeasureTables()
{
    try {
        qInfo() << "Starting deduplication for all measurement tables";
        
        QStringList measureTables = {
            "measure_power", "measure_dj", "measure_kjrl",
            "measure_nbqzt", "measure_weather", "measure_power_15"
        };

        return deduplicateTables(measureTables);
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::deduplicateMeasureTables exception:" << e.what();
        return false;
    }
}

bool DataDeduplicationEngine::deduplicateForecastTables()
{
    try {
        qInfo() << "Starting deduplication for all forecast tables";
        
        QStringList forecastTables = {
            "forecast_power", "forecast_weather", "forecast_ultrashortpower"
        };

        return deduplicateTables(forecastTables);
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::deduplicateForecastTables exception:" << e.what();
        return false;
    }
}

bool DataDeduplicationEngine::deduplicateAllTables()
{
    try {
        qInfo() << "Starting deduplication for all available tables";
        
        QStringList allTables = m_schemaManager.getAllTableNames();
        if (allTables.isEmpty()) {
            qWarning() << "No tables available for deduplication";
            return false;
        }

        qInfo() << "Deduplicating" << allTables.size() << "tables";
        return deduplicateTables(allTables);
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::deduplicateAllTables exception:" << e.what();
        return false;
    }
}

void DataDeduplicationEngine::setDeduplicationStrategy(const QString& strategy)
{
    try {
        if (strategy == "standard" || strategy == "advanced") {
            m_deduplicationStrategy = strategy;
            qInfo() << "Deduplication strategy set to:" << strategy;
        } else {
            qWarning() << "Invalid deduplication strategy:" << strategy;
        }
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::setDeduplicationStrategy exception:" << e.what();
    }
}

void DataDeduplicationEngine::setBatchSize(int size)
{
    try {
        if (size > 0 && size <= 10000) {
            m_batchSize = size;
            qInfo() << "Batch size set to:" << size;
        } else {
            qWarning() << "Invalid batch size:" << size << "(must be between 1 and 10000)";
        }
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::setBatchSize exception:" << e.what();
    }
}

// Private implementation methods
bool DataDeduplicationEngine::executeDeduplicationSql(const QString& sql, const QString& tableName)
{
    try {
        QSqlQuery query(m_db);
        
        // Start transaction for data safety
        if (!m_db.transaction()) {
            qWarning() << "Failed to start transaction for deduplication:" << tableName;
            return false;
        }

        bool success = query.exec(sql);
        
        if (success) {
            int affectedRows = query.numRowsAffected();
            qInfo() << "Deduplication affected" << affectedRows << "rows in table:" << tableName;
            
            if (!m_db.commit()) {
                qWarning() << "Failed to commit deduplication transaction:" << tableName;
                return false;
            }
            
            // Validate the result
            return validateDeduplicationResult(tableName);
        } else {
            m_db.rollback();
            qWarning() << "Deduplication SQL execution failed for table:" << tableName
                       << "Error:" << query.lastError().text()
                       << "SQL:" << sql;
            return false;
        }
    }
    catch (const std::exception& e) {
        m_db.rollback();
        qCritical() << "DataDeduplicationEngine::executeDeduplicationSql exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}

QString DataDeduplicationEngine::buildTimeRangeDeduplicationSql(const QString& tableName, 
                                                               const QDateTime& startTime, 
                                                               const QDateTime& endTime)
{
    try {
        if (!m_schemaManager.hasSchema(tableName)) {
            return "";
        }

        TableSchema schema = m_schemaManager.getSchema(tableName);
        QString timeField = schema.timeField;
        
        QString baseSql = schema.getDeduplicationSql();
        QString timeCondition = QString(" AND %1 BETWEEN '%2' AND '%3'")
            .arg(timeField)
            .arg(startTime.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(endTime.toString("yyyy-MM-dd hh:mm:ss"));

        // Insert time condition into the base SQL
        baseSql.replace(" WHERE ", " WHERE " + timeCondition + " AND ");
        
        qDebug() << "Built time-range deduplication SQL for table:" << tableName;
        return baseSql;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::buildTimeRangeDeduplicationSql exception for table" 
                   << tableName << ":" << e.what();
        return "";
    }
}

QString DataDeduplicationEngine::buildAdvancedDeduplicationSql(const QString& tableName)
{
    try {
        if (!m_schemaManager.hasSchema(tableName)) {
            return "";
        }

        TableSchema schema = m_schemaManager.getSchema(tableName);
        
        // Advanced deduplication: keep the record with the highest ID for each unique combination
        QString condition;
        for (const QString& constraint : schema.uniqueConstraints) {
            if (!condition.isEmpty()) condition += ", ";
            condition += constraint;
        }

        if (condition.isEmpty()) {
            qWarning() << "No unique constraints for advanced deduplication:" << tableName;
            return "";
        }

        QString advancedSql = QString(
            "DELETE t1 FROM %1 t1 "
            "LEFT JOIN ("
            "SELECT MAX(id) as max_id, %2 FROM %1 GROUP BY %2"
            ") t2 ON t1.id = t2.max_id "
            "WHERE t2.max_id IS NULL").arg(tableName).arg(condition);

        qDebug() << "Built advanced deduplication SQL for table:" << tableName;
        return advancedSql;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::buildAdvancedDeduplicationSql exception for table" 
                   << tableName << ":" << e.what();
        return "";
    }
}

bool DataDeduplicationEngine::validateDeduplicationResult(const QString& tableName)
{
    try {
        int duplicateCount = analyzeDuplicateCount(tableName);
        if (duplicateCount > 0) {
            qWarning() << "Deduplication validation failed for table:" << tableName 
                       << "Remaining duplicates:" << duplicateCount;
            return false;
        }

        qInfo() << "Deduplication validation passed for table:" << tableName;
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::validateDeduplicationResult exception for table" 
                   << tableName << ":" << e.what();
        return false;
    }
}

int DataDeduplicationEngine::getTableRecordCount(const QString& tableName)
{
    try {
        QSqlQuery query(m_db);
        QString countSql = QString("SELECT COUNT(*) FROM %1").arg(tableName);
        
        if (!query.exec(countSql)) {
            qWarning() << "Failed to get record count for table:" << tableName;
            return 0;
        }

        if (query.next()) {
            return query.value(0).toInt();
        }

        return 0;
    }
    catch (const std::exception& e) {
        qCritical() << "DataDeduplicationEngine::getTableRecordCount exception for table" 
                   << tableName << ":" << e.what();
        return 0;
    }
}
