#ifndef DB_MYSQL_MNG_H
#define DB_MYSQL_MNG_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QSqlQueryModel>
#include <QMap>
#include <memory>
#include "logger.h"



class db_mysql_mng : public QObject
{
    Q_OBJECT

public:
    enum ConnectionType {
        PersistentConnection,
        TemporaryConnection
    };

    explicit db_mysql_mng(QObject *parent = nullptr);
    virtual ~db_mysql_mng();

    // 配置管理方法
    void setConfig(const db_config &config);
    db_config getConfig() const;
    static bool saveGlobalConfig(const db_config &config);
    static db_config loadGlobalConfig();

    bool connectDB(ConnectionType type = TemporaryConnection);
    void closeConnection(ConnectionType type = TemporaryConnection);
    bool isConnected(ConnectionType type = TemporaryConnection) const;
    void cleanupAllConnections();

    // 临时连接管理
    bool createTemporaryConnection(const QString &connectionName);
    void closeTemporaryConnection(const QString &connectionName);
    void closeAllTemporaryConnections();
    bool isConnected(const QString &connectionName) const;

    // MySQL 特定操作
    bool executeBatchQuery(const QString &sql, const QVariantList &params);
    QSqlQueryModel* executeQueryModel(const QString &sql);
    bool createTableIfNotExists(const QString &tableName, const QString &schema);
    // 数据去重方法
    bool deduplicateTable(const QString &tableName);
    bool deduplicateTables(const QStringList &tableNames);

       // 测试方法
    void testDeduplicationFunctionality();
    void testDeduplicationPerformance();
    void generateTestData(const QString &tableName, int recordCount, int duplicateRatio = 30);
    bool isForecastTable(const QString &tableName) const;
    QString getTimeFieldForTable(const QString &tableName) const;
    QString buildDeduplicationSQL(const QString &tableName) const;


    // 基础数据库操作
    void initDB(const QString &connName);
    void closeDB();
    bool executeQuery(const QString &sql);
    bool processData(const QString &station, const QDateTime &startTime,
                    const QDateTime &endTime, const QString &tableName,
                    const QString& processingMethod);
    void setQuery();

    // 自动运行状态
    void setAutoRunning(bool running, const QString& moduleName = "");
    bool isAutoRunning() const;

    // 日志管理
    void setLogger(std::shared_ptr<Logger> logger);
    void log_test_step(const QString& test_name, int total_steps, int current_step,
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name,
                      const QString& variable_value);

public:
    QSqlDatabase m_persistentDb;
    QSqlDatabase m_temporaryDb;

    QString generateConnectionName(ConnectionType type);
    bool setupDatabaseConnection(QSqlDatabase &db, ConnectionType type);
    void cleanupConnection(QSqlDatabase &db);
    bool validateConnection(const QSqlDatabase &db);

    QMap<QString, QSqlDatabase> m_temporaryConnections;
    db_config m_config;
    QString m_dbhost, m_dbport, m_dbname, m_dbuser, m_dbpassword, m_connname;
    bool m_autoRunning;
    QString m_autoRunModule;
    std::shared_ptr<Logger> m_logger;
    QSqlDatabase m_db;  
    QSqlQuery m_query;  

signals:
    // 从 db_manager 复制的信号
    void errorOccurred(const QString &error);
    void connectionStatusChanged(bool connected, ConnectionType type);
    void configChanged(const db_config &newConfig);
    void autoRunStatusChanged(bool running, const QString& moduleName);
    void globalDatabaseConfigChanged(const db_config &newConfig);
};

#endif // DB_MYSQL_MNG_H
