#ifndef DB_MANAGER_H
#define DB_MANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QMap>
#include <QDebug>
#include <memory>
#include "logger.h"

/*struct db_config {
    QString host;
    QString port;
    QString dbname;
    QString user;
    QString password;
    QString db_type;
};*/

class db_manager : public QObject
{
    Q_OBJECT

public:
    enum ConnectionType {
        PersistentConnection,
        TemporaryConnection
    };

    explicit db_manager(QObject *parent = nullptr);
    virtual ~db_manager();

    // Database configuration management
    void setConfig(const db_config &config);
    db_config getConfig() const;

    static bool saveGlobalConfig(const db_config &config);
    static db_config loadGlobalConfig();

    // Database operations
    virtual void initDB(const QString &connName);
    virtual void closeDB();
    virtual bool connectDB(ConnectionType type = TemporaryConnection) = 0;
    virtual void closeConnection(ConnectionType type = TemporaryConnection);
    virtual bool isConnected(ConnectionType type = TemporaryConnection) const;
    virtual void setQuery();
    virtual bool executeQuery(const QString &sql);
    virtual void cleanupAllConnections() = 0;  // 纯虚函数，要求子类实现完整清理

    bool processData(const QString &station, const QDateTime &startTime,
                     const QDateTime &endTime, const QString &tableName,
                     const QString& processingMethod);

    void setAutoRunning(bool running, const QString& moduleName = "");
    bool isAutoRunning() const;

    // Logging injection with smart pointer
    void setLogger(std::shared_ptr<Logger> logger);
    void log(Logger::LogType type, const QString& step,
             const QString& variableName = "", const QString& variableValue = "");

public:
    QSqlDatabase m_db;
    QSqlQuery m_query;
    QString m_dbhost, m_dbport, m_dbname, m_dbuser, m_dbpassword, m_connname;
    db_config m_config;


    bool m_autoRunning;
    QString m_autoRunModule;
    std::shared_ptr<Logger> m_logger;  // 智能指针管理Logger

signals:
    void errorOccurred(const QString &error);
    void connectionStatusChanged(bool connected, ConnectionType type);
    void configChanged(const db_config &newConfig);
    void globalDatabaseConfigChanged(const db_config &newConfig);
    void autoRunStatusChanged(bool running, const QString& moduleName);
};

#endif // DB_MANAGER_H
