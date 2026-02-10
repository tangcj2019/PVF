#ifndef TABLE_SCHEMA_H
#define TABLE_SCHEMA_H

#include <QString>
#include <QStringList>
#include <QMap>
#include <QSqlDatabase>

struct TableSchema {
    QString tableName;
    QString createSql;
    QStringList requiredColumns;
    QStringList uniqueConstraints;
    QString timeField;
    QString tableType;
    
    TableSchema();
    TableSchema(const QString& name, const QString& sql, 
                const QStringList& columns, const QStringList& constraints,
                const QString& timeField, const QString& type);
    
    bool isValid() const;
    QString getDeduplicationSql() const;
};

class TableSchemaManager {
public:
    static TableSchemaManager& getInstance();
    
    bool loadSchemasFromDirectory(const QString& directoryPath);
    bool loadSchemasFromConfig(const QString& configPath);
    bool saveSchemasToConfig(const QString& configPath);
    
    TableSchema getSchema(const QString& tableName) const;
    bool hasSchema(const QString& tableName) const;
    QStringList getAllTableNames() const;
    
    bool validateTableStructure(const QString& tableName, QSqlDatabase& db) const;
    QString generateCreateSql(const QString& tableName) const;
    
private:
    TableSchemaManager() = default;
    ~TableSchemaManager() = default;
    
    QMap<QString, TableSchema> m_tableSchemas;
};

#endif // TABLE_SCHEMA_H
