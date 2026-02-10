#ifndef SQL_SCHEMA_PARSER_H
#define SQL_SCHEMA_PARSER_H

#include <QObject>
#include <QMap>
#include "table_schema.h"

class SqlSchemaParser : public QObject {
    Q_OBJECT

public:
    explicit SqlSchemaParser(QObject* parent = nullptr);
    
    TableSchema parseSqlContent(const QString& sqlContent, const QString& fileName);
    QMap<QString, TableSchema> parseSqlDirectory(const QString& directoryPath);
    
    QStringList findSqlFiles(const QString& directoryPath);

signals:
    void parsingProgress(int current, int total, const QString& fileName);
    void parsingFinished(bool success, int tableCount);
    void errorOccurred(const QString& errorMessage);

private:
    QString extractTableName(const QString& sql);
    QStringList extractColumnNames(const QString& sql);
    QStringList extractUniqueConstraints(const QString& sql);
    QString detectTimeField(const QStringList& columns);
    QString detectTableType(const QString& tableName);
    QString cleanSqlStatement(const QString& sql);
};

#endif // SQL_SCHEMA_PARSER_H