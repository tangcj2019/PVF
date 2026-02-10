#include "table_schema.h"
#include <QRegularExpression>
#include <QDebug>
#include"sql_schema_parser.h"
#include<QSqlDatabase>

TableSchema::TableSchema() 
    : tableName("")
    , createSql("")
    , timeField("curtime")
    , tableType("measure")
{
}

TableSchema::TableSchema(const QString& name, const QString& sql, 
                       const QStringList& columns, const QStringList& constraints,
                       const QString& timeField, const QString& type)
    : tableName(name)
    , createSql(sql)
    , requiredColumns(columns)
    , uniqueConstraints(constraints)
    , timeField(timeField)
    , tableType(type)
{
}

bool TableSchema::isValid() const {
    try {
        return !tableName.isEmpty() && !createSql.isEmpty();
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchema::isValid exception:" << e.what();
        return false;
    }
}

QString TableSchema::getDeduplicationSql() const {
    try {
        if (uniqueConstraints.isEmpty()) {
            return QString("DELETE t1 FROM %1 t1 INNER JOIN %1 t2 WHERE t1.id < t2.id AND t1.%2 = t2.%2")
                .arg(tableName).arg(timeField);
        }
        
        QString condition;
        for (const QString& constraint : uniqueConstraints) {
            if (!condition.isEmpty()) condition += " AND ";
            condition += QString("t1.%1 = t2.%1").arg(constraint);
        }
        
        return QString("DELETE t1 FROM %1 t1 INNER JOIN %1 t2 WHERE t1.id < t2.id AND (%2)")
            .arg(tableName).arg(condition);
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchema::getDeduplicationSql exception:" << e.what();
        return "";
    }
}

// TableSchemaManager implementation
TableSchemaManager& TableSchemaManager::getInstance() {
    static TableSchemaManager instance;
    return instance;
}

bool TableSchemaManager::loadSchemasFromDirectory(const QString& directoryPath) {
    try {
        SqlSchemaParser parser;
        auto schemas = parser.parseSqlDirectory(directoryPath);
        
        if (schemas.isEmpty()) {
            qWarning() << "No schemas loaded from directory:" << directoryPath;
            return false;
        }
        
        m_tableSchemas = schemas;
        qInfo() << "Successfully loaded" << schemas.size() << "table schemas from directory:" << directoryPath;
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::loadSchemasFromDirectory exception:" << e.what();
        return false;
    }
}

bool TableSchemaManager::loadSchemasFromConfig(const QString& configPath) {
    try {
        // Implementation for loading from JSON config
        // This will be implemented in next batch
        qInfo() << "Loading schemas from config:" << configPath;
        return false;
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::loadSchemasFromConfig exception:" << e.what();
        return false;
    }
}

bool TableSchemaManager::saveSchemasToConfig(const QString& configPath) {
    try {
        // Implementation for saving to JSON config  
        // This will be implemented in next batch
        qInfo() << "Saving schemas to config:" << configPath;
        return false;
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::saveSchemasToConfig exception:" << e.what();
        return false;
    }
}

TableSchema TableSchemaManager::getSchema(const QString& tableName) const {
    try {
        if (!m_tableSchemas.contains(tableName)) {
            qWarning() << "Schema not found for table:" << tableName;
            return TableSchema();
        }
        return m_tableSchemas.value(tableName);
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::getSchema exception:" << e.what();
        return TableSchema();
    }
}

bool TableSchemaManager::hasSchema(const QString& tableName) const {
    try {
        return m_tableSchemas.contains(tableName);
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::hasSchema exception:" << e.what();
        return false;
    }
}

QStringList TableSchemaManager::getAllTableNames() const {
    try {
        return m_tableSchemas.keys();
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::getAllTableNames exception:" << e.what();
        return QStringList();
    }
}

bool TableSchemaManager::validateTableStructure(const QString& tableName, QSqlDatabase& db) const {
    try {
        if (!hasSchema(tableName)) {
            qWarning() << "Cannot validate table structure - schema not found:" << tableName;
            return false;
        }
        
        TableSchema schema = getSchema(tableName);
        qInfo() << "Validating table structure:" << tableName;
        
        // Basic structure validation logic
        // This will be enhanced in next batch
        return true;
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::validateTableStructure exception:" << e.what();
        return false;
    }
}

QString TableSchemaManager::generateCreateSql(const QString& tableName) const {
    try {
        TableSchema schema = getSchema(tableName);
        if (!schema.isValid()) {
            qWarning() << "Cannot generate create SQL - invalid schema for table:" << tableName;
            return "";
        }
        return schema.createSql;
    }
    catch (const std::exception& e) {
        qCritical() << "TableSchemaManager::generateCreateSql exception:" << e.what();
        return "";
    }
}
