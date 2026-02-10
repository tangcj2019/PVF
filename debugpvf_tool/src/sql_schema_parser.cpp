#include "sql_schema_parser.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QDebug>

SqlSchemaParser::SqlSchemaParser(QObject* parent) 
    : QObject(parent)
{
}

TableSchema SqlSchemaParser::parseSqlContent(const QString& sqlContent, const QString& fileName) {
    try {
        QString cleanSql = cleanSqlStatement(sqlContent);
        
        QString tableName = extractTableName(cleanSql);
        if (tableName.isEmpty()) {
            QString errorMsg = QString("Could not extract table name from file: %1").arg(fileName);
            qWarning() << errorMsg;
            emit errorOccurred(errorMsg);
            return TableSchema();
        }
        
        QStringList columns = extractColumnNames(cleanSql);
        QStringList constraints = extractUniqueConstraints(cleanSql);
        QString timeField = detectTimeField(columns);
        QString tableType = detectTableType(tableName);
        
        qInfo() << "Successfully parsed SQL file:" << fileName << "Table:" << tableName;
        
        return TableSchema(tableName, cleanSql, columns, constraints, timeField, tableType);
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::parseSqlContent exception:" << e.what();
        emit errorOccurred(QString("Exception parsing SQL content: %1").arg(e.what()));
        return TableSchema();
    }
}

QMap<QString, TableSchema> SqlSchemaParser::parseSqlDirectory(const QString& directoryPath) {
    QMap<QString, TableSchema> schemas;
    
    try {
        QStringList sqlFiles = findSqlFiles(directoryPath);
        if (sqlFiles.isEmpty()) {
            QString errorMsg = "No SQL files found in directory: " + directoryPath;
            qWarning() << errorMsg;
            emit errorOccurred(errorMsg);
            return schemas;
        }
        
        int totalFiles = sqlFiles.size();
        int currentFile = 0;
        
        qInfo() << "Starting to parse" << totalFiles << "SQL files from directory:" << directoryPath;
        
        foreach (const QString& filePath, sqlFiles) {
            currentFile++;
            QFile file(filePath);
            
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                QString errorMsg = "Cannot open file: " + filePath;
                qWarning() << errorMsg;
                emit errorOccurred(errorMsg);
                continue;
            }
            
            QTextStream in(&file);
            QString sqlContent = in.readAll();
            file.close();
            
            QString fileName = QFileInfo(filePath).fileName();
            emit parsingProgress(currentFile, totalFiles, fileName);
            
            TableSchema schema = parseSqlContent(sqlContent, fileName);
            if (schema.isValid()) {
                schemas[schema.tableName] = schema;
                qDebug() << "Added schema for table:" << schema.tableName;
            }
        }
        
        qInfo() << "Finished parsing SQL directory. Successfully loaded" << schemas.size() << "tables";
        emit parsingFinished(!schemas.isEmpty(), schemas.size());
        return schemas;
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::parseSqlDirectory exception:" << e.what();
        emit errorOccurred(QString("Exception parsing SQL directory: %1").arg(e.what()));
        return QMap<QString, TableSchema>();
    }
}

QStringList SqlSchemaParser::findSqlFiles(const QString& directoryPath) {
    QStringList sqlFiles;
    
    try {
        QDir directory(directoryPath);
        
        if (!directory.exists()) {
            qWarning() << "SQL directory does not exist:" << directoryPath;
            return sqlFiles;
        }
        
        QStringList filters;
        filters << "*.sql";
        
        QFileInfoList files = directory.entryInfoList(filters, QDir::Files | QDir::NoDotAndDotDot);
        
        foreach (const QFileInfo& fileInfo, files) {
            sqlFiles << fileInfo.absoluteFilePath();
        }
        
        qInfo() << "Found" << sqlFiles.size() << "SQL files in directory:" << directoryPath;
        return sqlFiles;
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::findSqlFiles exception:" << e.what();
        return QStringList();
    }
}

QString SqlSchemaParser::extractTableName(const QString& sql) {
    try {
        QRegularExpression regex("CREATE TABLE(?: IF NOT EXISTS)?\\s+[`]?([^`\\s]+)[`]?", 
                                QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch match = regex.match(sql);
        
        if (match.hasMatch()) {
            QString tableName = match.captured(1).trimmed();
            qDebug() << "Extracted table name:" << tableName;
            return tableName;
        }
        
        qWarning() << "Could not extract table name from SQL";
        return "";
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::extractTableName exception:" << e.what();
        return "";
    }
}

QStringList SqlSchemaParser::extractColumnNames(const QString& sql) {
    QStringList columns;
    
    try {
        // Extract content between first parentheses
        QRegularExpression contentRegex("\\(([^;]+)\\)");
        QRegularExpressionMatch contentMatch = contentRegex.match(sql);
        
        if (!contentMatch.hasMatch()) {
            qWarning() << "Could not extract table content from SQL";
            return columns;
        }
        
        QString tableContent = contentMatch.captured(1);
        
        // Split by lines and extract column definitions
        QStringList lines = tableContent.split('\n', QString::SkipEmptyParts);
        
        foreach (const QString& line, lines) {
            QString trimmedLine = line.trimmed();
            
            // Skip constraints and keys
            if (trimmedLine.startsWith("PRIMARY KEY", Qt::CaseInsensitive) ||
                trimmedLine.startsWith("UNIQUE KEY", Qt::CaseInsensitive) ||
                trimmedLine.startsWith("KEY", Qt::CaseInsensitive) ||
                trimmedLine.startsWith("CONSTRAINT", Qt::CaseInsensitive) ||
                trimmedLine.startsWith(")")) {
                continue;
            }
            
            // Extract column name (first word before space or backtick)
            QRegularExpression columnRegex("^[`]?([^`\\s]+)[`]?\\s");
            QRegularExpressionMatch columnMatch = columnRegex.match(trimmedLine);
            
            if (columnMatch.hasMatch()) {
                QString columnName = columnMatch.captured(1).trimmed();
                if (!columnName.isEmpty() && columnName != "CREATE") {
                    columns << columnName;
                }
            }
        }
        
        qDebug() << "Extracted" << columns.size() << "columns from SQL";
        return columns;
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::extractColumnNames exception:" << e.what();
        return QStringList();
    }
}

QStringList SqlSchemaParser::extractUniqueConstraints(const QString& sql) {
    QStringList constraints;
    
    try {
        // Look for UNIQUE KEY constraints
        QRegularExpression uniqueRegex("UNIQUE KEY[^`]*[`]([^`]+)[`]", 
                                      QRegularExpression::CaseInsensitiveOption);
        
        QRegularExpressionMatchIterator iterator = uniqueRegex.globalMatch(sql);
        while (iterator.hasNext()) {
            QRegularExpressionMatch match = iterator.next();
            constraints << match.captured(1).trimmed();
        }
        
        // If no explicit unique constraints, use common time-based fields
        if (constraints.isEmpty()) {
            QStringList columns = extractColumnNames(sql);
            if (columns.contains("curtime")) {
                constraints << "curtime";
            } else if (columns.contains("forecast_time")) {
                constraints << "forecast_time";
            } else if (columns.contains("data_time")) {
                constraints << "data_time";
            }
            
            // Always include station_id if present
            if (columns.contains("station_id") && !constraints.isEmpty()) {
                constraints << "station_id";
            }
        }
        
        qDebug() << "Extracted" << constraints.size() << "unique constraints from SQL";
        return constraints;
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::extractUniqueConstraints exception:" << e.what();
        return QStringList();
    }
}

QString SqlSchemaParser::detectTimeField(const QStringList& columns) {
    try {
        // Priority order for time fields
        if (columns.contains("forecast_time")) return "forecast_time";
        if (columns.contains("data_time")) return "data_time";
        if (columns.contains("curtime")) return "curtime";
        if (columns.contains("measure_time")) return "measure_time";
        if (columns.contains("update_time")) return "update_time";
        
        // Default fallback
        return "curtime";
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::detectTimeField exception:" << e.what();
        return "curtime";
    }
}

QString SqlSchemaParser::detectTableType(const QString& tableName) {
    try {
        if (tableName.contains("forecast", Qt::CaseInsensitive)) return "forecast";
        if (tableName.contains("measure", Qt::CaseInsensitive)) return "measure";
        if (tableName.contains("theory", Qt::CaseInsensitive)) return "theory";
        if (tableName.contains("evaluate", Qt::CaseInsensitive)) return "evaluate";
        if (tableName.contains("calpara", Qt::CaseInsensitive)) return "calculation";
        if (tableName.contains("fit", Qt::CaseInsensitive)) return "coefficient";
        
        return "measure"; // default type
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::detectTableType exception:" << e.what();
        return "measure";
    }
}

QString SqlSchemaParser::cleanSqlStatement(const QString& sql) {
    try {
        QString cleaned = sql;
        
        // Remove comments
        cleaned.remove(QRegularExpression("--[^\\n]*"));
        cleaned.remove(QRegularExpression("/\\*.*?\\*/", QRegularExpression::DotMatchesEverythingOption));
        
        // Normalize whitespace
        cleaned = cleaned.simplified();
        
        // Ensure proper termination
        if (!cleaned.endsWith(';')) {
            cleaned += ';';
        }
        
        return cleaned;
    }
    catch (const std::exception& e) {
        qCritical() << "SqlSchemaParser::cleanSqlStatement exception:" << e.what();
        return sql; // Return original on error
    }
}
