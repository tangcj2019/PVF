#include "db_manager.h"
#include "config_manager.h"

db_manager::db_manager(QObject *parent) : QObject(parent)
{
    try {
        // Initialize member variables
        m_dbhost = "";
        m_dbport = "";
        m_dbname = "";
        m_dbuser = "";
        m_dbpassword = "";
        m_connname = "";
        m_autoRunning = false;
        m_autoRunModule = "";
        m_logger = nullptr;  // 初始化为nullptr

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                         "constructor_completed", "step", "1/1");
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                         "constructor_exception", "error", e.what());
        }
        qCritical() << "db_manager constructor exception:" << e.what();
        emit errorOccurred(QString("db_manager constructor exception: %1").arg(e.what()));
    }
}

db_manager::~db_manager()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                         "start_destruction", "step", "1/3");
        }

        closeDB();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                         "complete_destruction", "step", "3/3");
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                         "destructor_exception", "error", e.what());
        }
        qCritical() << "db_manager destructor exception:" << e.what();
    }
}

void db_manager::setLogger(std::shared_ptr<Logger> logger)
{
    m_logger = logger;
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                     "logger_injected", "step", "1/1");
    }
}

void db_manager::log(Logger::LogType type, const QString& step,
                    const QString& variableName, const QString& variableValue)
{
    if (m_logger) {
        m_logger->log(type, __FUNCTION__, "db_manager", step, variableName, variableValue);
    }
}

void db_manager::setConfig(const db_config &config)
{
    m_config = config;
    m_dbhost = config.host;
    m_dbport = config.port;
    m_dbname = config.dbname;
    m_dbuser = config.user;
    m_dbpassword = config.password;

      QString msg = QString("host=%1, port=%2, dbname=%3, user=%4, password=%5")
                        .arg(config.host)
                        .arg(config.port)
                        .arg(config.dbname)
                        .arg(config.user)
                        .arg(config.password);

    if (m_logger) {
           m_logger->log(Logger::INFO, __FUNCTION__, "db_manager",
                        "config_updated", "config_details", msg);
    }
}

db_config db_manager::getConfig() const
{
    return m_config;
}

bool db_manager::saveGlobalConfig(const db_config &config)
{
    try {
        QJsonObject configObj;
        configObj["host"] = config.host;
        configObj["port"] = config.port;
        configObj["dbname"] = config.dbname;
        configObj["user"] = config.user;
        configObj["password"] = config.password;
        configObj["db_type"] = config.db_type;

        return ConfigManager::saveConfig("database_config", configObj);
    }
    catch (const std::exception &e) {
        qCritical() << "saveGlobalConfig exception:" << e.what();
        return false;
    }
}

db_config db_manager::loadGlobalConfig()
{
    db_config config;
    try {
        QJsonObject configObj = ConfigManager::loadConfig("config_sys_dlg");

        if (configObj.isEmpty()) {
            // Return default config if no saved config found
            config.host = "192.168.9.73";
            config.port = "3306";
            config.dbname = "pvfforecast";
            config.user = "root";
            config.password = "INT@4001093999";
            config.db_type = "MySQL";
            return config;
        }

        config.host = configObj.value("host").toString("192.168.9.73");
        config.port = configObj.value("port").toString("3306");
        config.dbname = configObj.value("dbname").toString("pvfforecast");
        config.user = configObj.value("user").toString("root");
        config.password = configObj.value("password").toString("INT@4001093999");
        config.db_type = configObj.value("db_type").toString("MySQL");

        return config;
    }
    catch (const std::exception &e) {
        qCritical() << "loadGlobalConfig exception:" << e.what();
        // Return default config on error
        config.host = "192.168.9.73";
        config.port = "3306";
        config.dbname = "pvfforecast";
        config.user = "root";
        config.password = "INT@4001093999";
        config.db_type = "MySQL";
        return config;
    }
}

void db_manager::initDB(const QString &connName)
{
    try {
        m_connname = connName;
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                         "database_initialized", "connection_name", connName);
        }
        qDebug() << "Database initialized with connection name:" << connName;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                         "initdb_exception", "error", e.what());
        }
        qCritical() << "initDB exception:" << e.what();
        emit errorOccurred(QString("initDB exception: %1").arg(e.what()));
    }
}

void db_manager::closeDB()
{
    try {
        if (m_db.isOpen()) {
            m_db.close();
            emit connectionStatusChanged(false, TemporaryConnection);
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                             "database_closed", "step", "1/1");
            }
            qDebug() << "Database connection closed";
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                         "closedb_exception", "error", e.what());
        }
        qCritical() << "closeDB exception:" << e.what();
        emit errorOccurred(QString("closeDB exception: %1").arg(e.what()));
    }
}

void db_manager::closeConnection(ConnectionType type)
{
    closeDB();
}

bool db_manager::isConnected(ConnectionType type) const
{
    try {
        return m_db.isOpen();
    }
    catch (const std::exception &e) {
        qCritical() << "isConnected exception:" << e.what();
        return false;
    }
}

void db_manager::setQuery()
{
    try {
        if (m_db.isOpen()) {
            m_query = QSqlQuery(m_db);
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                         "setquery_exception", "error", e.what());
        }
        qCritical() << "setQuery exception:" << e.what();
        emit errorOccurred(QString("setQuery exception: %1").arg(e.what()));
    }
}

bool db_manager::executeQuery(const QString &sql)
{
    try {
        if (!m_db.isOpen()) {
            if (m_logger) {
                m_logger->log(Logger::WARNING, __FUNCTION__, "db_manager", 
                             "database_not_open", "step", "1/1");
            }
            qWarning() << "Database is not open";
            return false;
        }

        setQuery();
        bool result = m_query.exec(sql);
        if (!result) {
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                             "query_execution_failed", "error", m_query.lastError().text());
            }
            qCritical() << "Query execution failed:" << m_query.lastError().text();
            emit errorOccurred(QString("Query execution failed: %1").arg(m_query.lastError().text()));
        } else {
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                             "query_executed_successfully", "step", "1/1");
            }
        }
        return result;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                         "executequery_exception", "error", e.what());
        }
        qCritical() << "executeQuery exception:" << e.what();
        emit errorOccurred(QString("executeQuery exception: %1").arg(e.what()));
        return false;
    }
}

bool db_manager::processData(const QString &station, const QDateTime &startTime,
                            const QDateTime &endTime, const QString &tableName,
                            const QString &processingMethod)
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                         "start_data_processing", "station", station);
        }

        qDebug() << "Processing data for station:" << station
                 << "Table:" << tableName
                 << "Method:" << processingMethod
                 << "From:" << startTime.toString("yyyy-MM-dd hh:mm:ss")
                 << "To:" << endTime.toString("yyyy-MM-dd hh:mm:ss");

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                         "complete_data_processing", "step", "1/1");
        }

        return true;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_manager", 
                         "processdata_exception", "error", e.what());
        }
        qCritical() << "processData exception:" << e.what();
        emit errorOccurred(QString("processData exception: %1").arg(e.what()));
        return false;
    }
}

void db_manager::setAutoRunning(bool running, const QString& moduleName)
{
    m_autoRunning = running;
    m_autoRunModule = moduleName;
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_manager", 
                     "autorun_status_changed", "status", running ? "started" : "stopped");
    }
    
    emit autoRunStatusChanged(running, moduleName);
}

bool db_manager::isAutoRunning() const
{
    return m_autoRunning;
}
