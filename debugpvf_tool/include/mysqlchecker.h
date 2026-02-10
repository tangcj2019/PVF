#ifndef MYSQLCHECKER_H
#define MYSQLCHECKER_H

#include <QObject>
#include <QSqlDatabase>
#include <QStringList>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include "table_schema.h"

class mysqlchecker : public QObject
{
    Q_OBJECT

public:
    explicit mysqlchecker(QSqlDatabase db, QObject *parent = nullptr);
    ~mysqlchecker();

    // Core table checking functions

    bool checkTableExistence(const QString& tableName);
    bool validateTableStructure(const QString& tableName);
    bool createTableIfNotExists(const QString& tableName);
    bool deduplicateTableData(const QString& tableName);

    // Module-based checking
    bool checkCalParaTables(const QStringList &tableNames);
    bool checkMeasureTables(const QStringList &tableNames);
    bool checkForecastTables(const QStringList &tableNames);
    bool checkTheoryTables(const QStringList &tableNames);
    bool checkEvaluateTables(const QStringList &tableNames);

    // Utility functions
    QStringList getTableListFromConfig(const QString& configKey);
    bool validateDatabaseConnection();




    // Add new method declarations to mysqlchecker class
public:
    // Enhanced table checking with complete workflow
    bool checkTableWithWorkflow(const QString& tableName);
    bool checkTablesWithWorkflow(const QStringList& tableNames);
    bool reconnectWithRetry();
    
    // Data management methods
    bool hasTableData(const QString& tableName);
    
    // Enhanced validation methods
    bool validateBasicTableStructure(const QString& tableName);
    bool validateColumnDataTypes(const QString& tableName, const TableSchema& schema);

private:
    // Keep existing private methods

signals:
    void checkProgress(const QString& tableName, int current, int total, bool success);
    void checkFinished(bool overallSuccess, int checkedCount, int totalCount);
    void errorOccurred(const QString& errorMessage);

private:
    QSqlDatabase m_db;
    TableSchemaManager& m_schemaManager;

    bool executeSqlQuery(const QString& sql, const QString& operationName);
    bool validateTableColumns(const QString& tableName, const QStringList& expectedColumns);
     QString buildDeduplicationSql(const QString& tableName);
};

#endif // MYSQLCHECKER_H
