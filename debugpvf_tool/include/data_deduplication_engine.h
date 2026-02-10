#ifndef DATA_DEDUPLICATION_ENGINE_H
#define DATA_DEDUPLICATION_ENGINE_H

#include <QObject>
#include <QSqlDatabase>
#include <QStringList>
#include <QMap>
#include <QDateTime>
#include "table_schema.h"

class DataDeduplicationEngine : public QObject
{
    Q_OBJECT

public:
    explicit DataDeduplicationEngine(QSqlDatabase db, QObject *parent = nullptr);
    ~DataDeduplicationEngine();

    // Core deduplication functions
    bool deduplicateTable(const QString& tableName);
    bool deduplicateTables(const QStringList& tableNames);
    bool deduplicateByTimeRange(const QString& tableName, 
                               const QDateTime& startTime, 
                               const QDateTime& endTime);

    // Analysis functions
    int analyzeDuplicateCount(const QString& tableName);
    QMap<QString, int> analyzeAllTablesDuplicateCount();
    QString generateDuplicateReport(const QString& tableName);

    // Batch operations
    bool deduplicateMeasureTables();
    bool deduplicateForecastTables();
    bool deduplicateAllTables();

    // Configuration
    void setDeduplicationStrategy(const QString& strategy);
    void setBatchSize(int size);

signals:
    void deduplicationProgress(const QString& tableName, int current, int total, int removedCount);
    void deduplicationFinished(bool success, const QString& tableName, int removedCount);
    void analysisComplete(const QMap<QString, int>& duplicateStats);
    void errorOccurred(const QString& errorMessage);

private:
    QSqlDatabase m_db;
    TableSchemaManager& m_schemaManager;
    QString m_deduplicationStrategy;
    int m_batchSize;

    bool executeDeduplicationSql(const QString& sql, const QString& tableName);
    QString buildTimeRangeDeduplicationSql(const QString& tableName, 
                                          const QDateTime& startTime, 
                                          const QDateTime& endTime);
    QString buildAdvancedDeduplicationSql(const QString& tableName);
    bool validateDeduplicationResult(const QString& tableName);
    int getTableRecordCount(const QString& tableName);
};

#endif // DATA_DEDUPLICATION_ENGINE_H