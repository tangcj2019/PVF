#include "db_mysql_mng.h"
#include <QSqlQueryModel>
#include <QVariant>
#include <QThread>
#include <QJsonObject>
#include "config_manager.h"
#include "QCoreApplication"

// Batch 1: Implement constructor, destructor and basic configuration methods
// This batch includes core lifecycle management and configuration handling

db_mysql_mng::db_mysql_mng(QObject *parent)
    : QObject(parent)
    , m_autoRunning(false)
    , m_logger(nullptr)
{
    try {
        // Initialize member variables from db_manager
        m_dbhost = "";
        m_dbport = "";
        m_dbname = "";
        m_dbuser = "";
        m_dbpassword = "";
        m_connname = "";
        m_autoRunModule = "";

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_initialization", "step", "1/1");
        }
        qDebug() << "db_mysql_mng initialized";
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "constructor_exception", "error", e.what());
        }
        qCritical() << "db_mysql_mng constructor exception:" << e.what();
        emit errorOccurred(QString("db_mysql_mng constructor exception: %1").arg(e.what()));
    }
}

db_mysql_mng::~db_mysql_mng()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_destruction", "step", "1/4");
        }

        // Step 1: Clean up all temporary connections
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "cleanup_temporary_connections", "step", "2/4");
        }
        closeAllTemporaryConnections();

        // Step 2: Close persistent connections
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "close_persistent_connection", "step", "3/4");
        }
        closeConnection(PersistentConnection);
        closeConnection(TemporaryConnection);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "complete_destruction", "step", "4/4");
        }
        qDebug() << "db_mysql_mng destroyed";
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "destructor_exception", "error", e.what());
        }
        qCritical() << "db_mysql_mng destructor exception:" << e.what();
    }
}

// Configuration management methods copied from db_manager
void db_mysql_mng::setConfig(const db_config &config)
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
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                     "config_updated", "config_details", msg);
    }
    
    emit configChanged(config);
}

db_config db_mysql_mng::getConfig() const
{
    return m_config;
}

bool db_mysql_mng::saveGlobalConfig(const db_config &config)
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

db_config db_mysql_mng::loadGlobalConfig()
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

// Logger management methods
void db_mysql_mng::setLogger(std::shared_ptr<Logger> logger)
{
    m_logger = logger;
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "logger_injected", "step", "1/1");
    }
}



// Auto-run status methods
void db_mysql_mng::setAutoRunning(bool running, const QString& moduleName)
{
    m_autoRunning = running;
    m_autoRunModule = moduleName;
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "autorun_status_changed", "status", running ? "started" : "stopped");
    }
    
    emit autoRunStatusChanged(running, moduleName);
}

bool db_mysql_mng::isAutoRunning() const
{
    return m_autoRunning;
}
// Batch 2: Implement basic database operations and connection management
// This batch includes connection setup, teardown and basic query execution

void db_mysql_mng::initDB(const QString &connName)
{
    try {
        m_connname = connName;
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "database_initialized", "connection_name", connName);
        }
        qDebug() << "Database initialized with connection name:" << connName;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "initdb_exception", "error", e.what());
        }
        qCritical() << "initDB exception:" << e.what();
        emit errorOccurred(QString("initDB exception: %1").arg(e.what()));
    }
}

void db_mysql_mng::closeDB()
{
    try {
        if (m_db.isOpen()) {
            m_db.close();
            emit connectionStatusChanged(false, TemporaryConnection);
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                             "database_closed", "step", "1/1");
            }
            qDebug() << "Database connection closed";
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "closedb_exception", "error", e.what());
        }
        qCritical() << "closeDB exception:" << e.what();
        emit errorOccurred(QString("closeDB exception: %1").arg(e.what()));
    }
}
void db_mysql_mng::setQuery()
{
    try {

        if (m_db.isOpen())
        {            m_query = QSqlQuery(m_db);
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                         "setquery_exception", "error", e.what());
        }
        qCritical() << "setQuery exception:" << e.what();
        emit errorOccurred(QString("setQuery exception: %1").arg(e.what()));
    }
}
bool db_mysql_mng::validateConnection(const QSqlDatabase &db)
{
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery testQuery("SELECT 1", db);
    return testQuery.exec() && testQuery.next() && testQuery.value(0).toInt() == 1;
}
bool db_mysql_mng::executeQuery(const QString &sql)
{
    try {
        if (!m_db.isOpen() || !validateConnection(m_db))
        {
                    qWarning() << "Database connection lost, attempting to reconnect...";
                    if (!connectDB(TemporaryConnection))
                    {
                        if (m_logger)
                        {
                            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                                         "reconnection_failed", "error", "Failed to reconnect");
                        }
                        return false;
                    }
                }








        setQuery();
        bool result = m_query.exec(sql);
        if (!result) {
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                             "query_execution_failed", "error", m_query.lastError().text());
            }
            qCritical() << "Query execution failed:" << m_query.lastError().text();
            emit errorOccurred(QString("Query execution failed: %1").arg(m_query.lastError().text()));
        } else
        {
           /* if (m_logger)
            {
                m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                             "query_executed_successfully", "step", "1/1");
            }*/
        }
        return result;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "executequery_exception", "error", e.what());
        }
        qCritical() << "executeQuery exception:" << e.what();
        emit errorOccurred(QString("executeQuery exception: %1").arg(e.what()));
        return false;
    }
}

bool db_mysql_mng::processData(const QString &station, const QDateTime &startTime,
                              const QDateTime &endTime, const QString &tableName,
                              const QString &processingMethod)
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_data_processing", "station", station);
        }

        qDebug() << "Processing data for station:" << station
                 << "Table:" << tableName
                 << "Method:" << processingMethod
                 << "From:" << startTime.toString("yyyy-MM-dd hh:mm:ss")
                 << "To:" << endTime.toString("yyyy-MM-dd hh:mm:ss");

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "complete_data_processing", "step", "1/1");
        }

        return true;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "processdata_exception", "error", e.what());
        }
        qCritical() << "processData exception:" << e.what();
        emit errorOccurred(QString("processData exception: %1").arg(e.what()));
        return false;
    }
}

void db_mysql_mng::cleanupAllConnections()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_cleanup_all_connections", "step", "1/3");
        }

        // Clean up all temporary connections
        closeAllTemporaryConnections();

        // Close main connections
        closeConnection(PersistentConnection);
        closeConnection(TemporaryConnection);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "complete_cleanup_all_connections", "step", "3/3");
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "cleanup_exception", "error", e.what());
        }
        qCritical() << "cleanupAllConnections exception:" << e.what();
    }
}

void db_mysql_mng::closeAllTemporaryConnections()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_close_all_temporary", "step", "1/2");
        }

        QList<QString> connectionNames = m_temporaryConnections.keys();
        for (const QString &connectionName : connectionNames) {
            closeTemporaryConnection(connectionName);
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "complete_close_all_temporary", "step", "2/2");
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "close_all_temporary_exception", "error", e.what());
        }
        qCritical() << "closeAllTemporaryConnections exception:" << e.what();
    }
}
// Batch 3: Implement core connection management methods
// This batch includes connection setup, teardown and status checking

QString db_mysql_mng::generateConnectionName(ConnectionType type)
{
    if (type == PersistentConnection) {
        return "mysql_persistent_connection";
    } else {
        return QString("mysql_temp_connection_%1").arg(QDateTime::currentMSecsSinceEpoch());
    }
}

bool db_mysql_mng::setupDatabaseConnection(QSqlDatabase &db, ConnectionType type)
{
    QString connectionName = generateConnectionName(type);

    if (db.isOpen())
    {
        db.close();
    }
    qDebug() << "Available drivers:" << QSqlDatabase::drivers();
    qDebug() << "Plugin paths:" << QCoreApplication::libraryPaths();

    qDebug()<<"db_mysql_mng setupDatabaseConnection start";
     db = QSqlDatabase::addDatabase("QMYSQL");
  //  db1 = QSqlDatabase::addDatabase("QMYSQL", connectionName);
  /*  db.setHostName(m_dbhost);
    db.setPort(m_dbport.toInt());
    db.setDatabaseName(m_dbname);
    db.setUserName(m_dbuser);
    db.setPassword(m_dbpassword);*/
     db.setHostName("192.168.9.73");
        db.setPort(3306);
        db.setDatabaseName("pvfforecast");
        db.setUserName("root");
        db.setPassword("INT@4001093999");
    /* db.setHostName("127.0.0.1");
        db.setPort(3306);
        db.setDatabaseName("mysql");
        db.setUserName("root");
        db.setPassword("INT@4001093999");*/
    qDebug()<<"db_mysql_mng setupDatabaseConnection end";

  //  db.setConnectOptions("MYSQL_OPT_CONNECT_TIMEOUT=60;MYSQL_OPT_READ_TIMEOUT=60;MYSQL_OPT_WRITE_TIMEOUT=60");

    if (!db.open())
    {
        QString error = db.lastError().text();
        QString connType = (type == PersistentConnection) ? "Persistent" : "Temporary";
        
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "connection_failed", "connection_type", connType);
        }
        
        emit errorOccurred(QString("MySQL %1 connection failed: %2").arg(connType).arg(error));
        return false;
    }
    else
    {
        qDebug()<<"db_mysql_mng ok";
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                         "connection_failed", "connection_type", "OK");
        }
    }
	// 新增：为兼容性设置 m_db
    if (type == TemporaryConnection) {
        m_db = db;  // 将临时连接赋值给 m_db 保持兼容
    }

    QString connType = (type == PersistentConnection) ? "Persistent" : "Temporary";
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "connection_established", "connection_type", connType);
    }
    
    qDebug() << "MySQL" << connType << "connection established:" << connectionName;
    emit connectionStatusChanged(true, type);

    return true;
}

void db_mysql_mng::cleanupConnection(QSqlDatabase &db)
{
    if (db.isOpen()) {
        QString connectionName = db.connectionName();
        db.close();
        QSqlDatabase::removeDatabase(connectionName);
        
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "connection_cleaned", "connection_name", connectionName);
        }
        
        qDebug() << "MySQL connection closed:" << connectionName;
    }
}

bool db_mysql_mng::connectDB(ConnectionType type)
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_connect_db", "connection_type", 
                         type == PersistentConnection ? "Persistent" : "Temporary");
        }

        bool result = false;
        if (type == PersistentConnection) {
            result = setupDatabaseConnection(m_persistentDb, type);
        } else {
            result = setupDatabaseConnection(m_temporaryDb, type);
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "complete_connect_db", "result", result ? "success" : "failed");
        }

        return result;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "connectdb_exception", "error", e.what());
        }
        qCritical() << "connectDB exception:" << e.what();
        emit errorOccurred(QString("connectDB exception: %1").arg(e.what()));
        return false;
    }
}

void db_mysql_mng::closeConnection(ConnectionType type)
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_close_connection", "connection_type", 
                         type == PersistentConnection ? "Persistent" : "Temporary");
        }

        if (type == PersistentConnection) {
            cleanupConnection(m_persistentDb);
            emit connectionStatusChanged(false, PersistentConnection);
        } else {
            cleanupConnection(m_temporaryDb);
            emit connectionStatusChanged(false, TemporaryConnection);
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "complete_close_connection", "step", "1/1");
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "closeconnection_exception", "error", e.what());
        }
        qCritical() << "closeConnection exception:" << e.what();
        emit errorOccurred(QString("closeConnection exception: %1").arg(e.what()));
    }
}

bool db_mysql_mng::isConnected(ConnectionType type) const
{
    try {
        bool connected = false;
        if (type == PersistentConnection) {
            connected = m_persistentDb.isOpen();
        } else {
            connected = m_temporaryDb.isOpen();
        }

        if (m_logger) {
            m_logger->log(Logger::DEBUG, __FUNCTION__, "db_mysql_mng", 
                         "check_connection_status", "connected", connected ? "true" : "false");
        }

        return connected;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "isconnected_exception", "error", e.what());
        }
        qCritical() << "isConnected exception:" << e.what();
        return false;
    }
}

bool db_mysql_mng::createTemporaryConnection(const QString &connectionName)
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_create_temporary", "connection_name", connectionName);
        }

        if (m_temporaryConnections.contains(connectionName)) {
            cleanupConnection(m_temporaryConnections[connectionName]);
            m_temporaryConnections.remove(connectionName);
        }

        QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL", connectionName);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "start_create_temporary", "addDatabase(QMYSQL, connectionName);", connectionName);
        }
        db.setHostName(m_dbhost);
        db.setPort(m_dbport.toInt());
        db.setDatabaseName(m_dbname);
        db.setUserName(m_dbuser);
        db.setPassword(m_dbpassword);

        db.setConnectOptions("MYSQL_OPT_CONNECT_TIMEOUT=3;MYSQL_OPT_READ_TIMEOUT=30;MYSQL_OPT_WRITE_TIMEOUT=30");

        if (!db.open()) {
            QString error = db.lastError().text();
            
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                             "temporary_connection_failed", "error", error);
            }
            
            emit errorOccurred(QString("Temporary connection '%1' failed: %2").arg(connectionName).arg(error));
            QSqlDatabase::removeDatabase(connectionName);
            return false;
        }

        m_temporaryConnections[connectionName] = db;
        
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "temporary_connection_created", "connection_name", connectionName);
        }
        
        qDebug() << "Temporary connection established:" << connectionName;
        return true;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "create_temporary_exception", "error", e.what());
        }
        qCritical() << "createTemporaryConnection exception:" << e.what();
        emit errorOccurred(QString("createTemporaryConnection exception: %1").arg(e.what()));
        return false;
    }
}

void db_mysql_mng::closeTemporaryConnection(const QString &connectionName)
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "start_close_temporary", "connection_name", connectionName);
        }

        if (m_temporaryConnections.contains(connectionName)) {
            cleanupConnection(m_temporaryConnections[connectionName]);
            m_temporaryConnections.remove(connectionName);
            
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                             "temporary_connection_closed", "connection_name", connectionName);
            }
            
            qDebug() << "Temporary connection closed:" << connectionName;
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "close_temporary_exception", "error", e.what());
        }
        qCritical() << "closeTemporaryConnection exception:" << e.what();
        emit errorOccurred(QString("closeTemporaryConnection exception: %1").arg(e.what()));
    }
}

bool db_mysql_mng::isConnected(const QString &connectionName) const
{
    try {
        bool connected = false;
        if (m_temporaryConnections.contains(connectionName)) {
            connected = m_temporaryConnections[connectionName].isOpen();
        }

        if (m_logger) {
            m_logger->log(Logger::DEBUG, __FUNCTION__, "db_mysql_mng", 
                         "check_temporary_connection", "connected", connected ? "true" : "false");
        }

        return connected;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "isconnected_name_exception", "error", e.what());
        }
        qCritical() << "isConnected exception:" << e.what();
        return false;
    }
}
// Batch 4: Implement MySQL specific advanced operations
// This batch includes batch queries, table operations and business data methods

bool db_mysql_mng::executeBatchQuery(const QString &sql, const QVariantList &params)
{
    QSqlDatabase* targetDb = &m_temporaryDb;

    if (!targetDb->isOpen() && m_persistentDb.isOpen()) {
        targetDb = &m_persistentDb;
    }

    if (!targetDb->isOpen()) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "no_database_connection", "step", "1/1");
        }
        emit errorOccurred("No database connection available for batch query");
        return false;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "start_execute_batch_query", "params_count", QString::number(params.size()));
    }

    QSqlQuery query(*targetDb);
    query.prepare(sql);

    for (const QVariant &param : params) {
        query.addBindValue(param);
    }

    if (!query.exec()) {
        QString error = query.lastError().text();
        
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "batch_query_failed", "error", error);
        }
        
        emit errorOccurred(QString("Batch query execution failed: %1").arg(error));
        return false;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "batch_query_success", "step", "1/1");
    }

    return true;
}

QSqlQueryModel* db_mysql_mng::executeQueryModel(const QString &sql)
{
    QSqlDatabase* targetDb = &m_temporaryDb;

    if (!targetDb->isOpen() && m_persistentDb.isOpen()) {
        targetDb = &m_persistentDb;
    }

    if (!targetDb->isOpen()) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "no_database_connection_model", "step", "1/1");
        }
        emit errorOccurred("No database connection available for query model");
        return nullptr;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "start_execute_query_model", "step", "1/1");
    }

    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(sql, *targetDb);

    if (model->lastError().isValid()) {
        QString error = model->lastError().text();
        
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "query_model_failed", "error", error);
        }
        
        emit errorOccurred(QString("Query model error: %1").arg(model->lastError().text()));
        delete model;
        return nullptr;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "query_model_success", "step", "1/1");
    }

    return model;
}

bool db_mysql_mng::createTableIfNotExists(const QString &tableName, const QString &schema)
{
    if (!m_temporaryDb.isOpen() && !m_persistentDb.isOpen()) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "no_database_connection_table", "step", "1/1");
        }
        emit errorOccurred("No database connection available for table creation");
        return false;
    }

    QSqlDatabase* targetDb = m_temporaryDb.isOpen() ? &m_temporaryDb : &m_persistentDb;

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                     "start_create_table_check", "table_name", tableName);
    }

    QString checkSql = QString("SHOW TABLES LIKE '%1'").arg(tableName);
    QSqlQuery checkQuery(*targetDb);
    if (!checkQuery.exec(checkSql)) {
        QString error = checkQuery.lastError().text();
        
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                         "table_existence_check_failed", "error", error);
        }
        
        emit errorOccurred(QString("Table existence check failed: %1").arg(checkQuery.lastError().text()));
        return false;
    }

    if (!checkQuery.next()) {
        QSqlQuery createQuery(*targetDb);
        if (!createQuery.exec(schema)) {
            QString error = createQuery.lastError().text();
            
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng", 
                             "table_creation_failed", "error", error);
            }
            
            emit errorOccurred(QString("Table creation failed: %1").arg(createQuery.lastError().text()));
            return false;
        }
        
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "table_created", "table_name", tableName);
        }
        
        qDebug() << "Table created:" << tableName;
    } else {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng", 
                         "table_already_exists", "table_name", tableName);
        }
    }

    return true;
}

// Batch 5: Implement data deduplication and testing functionality

bool db_mysql_mng::isForecastTable(const QString &tableName) const
{
    return tableName.contains("forecast", Qt::CaseInsensitive);
}

QString db_mysql_mng::getTimeFieldForTable(const QString &tableName) const
{
    if (isForecastTable(tableName)) {
        return "forecast_time";
    } else {
        return "curtime";
    }
}

QString db_mysql_mng::buildDeduplicationSQL(const QString &tableName) const
{
    QString timeField = getTimeFieldForTable(tableName);

    // MySQL deduplication SQL - keep the latest record for duplicates
    QString sql = QString(
        "DELETE t1 FROM %1 t1 "
        "INNER JOIN %1 t2 "
        "WHERE t1.id < t2.id AND t1.%2 = t2.%2"
    ).arg(tableName).arg(timeField);

    return sql;
}

bool db_mysql_mng::deduplicateTable(const QString &tableName)
{
    try {
        if (!isConnected(TemporaryConnection) && !isConnected(PersistentConnection)) {
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                             "no_database_connection_deduplication", "step", "1/1");
            }
            emit errorOccurred("No database connection for data deduplication");
            return false;
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "start_deduplication", "table_name", tableName);
        }

        // Check if table exists
        QSqlDatabase* targetDb = m_temporaryDb.isOpen() ? &m_temporaryDb : &m_persistentDb;
        QString checkSql = QString("SHOW TABLES LIKE '%1'").arg(tableName);
        QSqlQuery checkQuery(*targetDb);

        if (!checkQuery.exec(checkSql) || !checkQuery.next()) {
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                             "table_not_exists", "table_name", tableName);
            }
            emit errorOccurred(QString("Table %1 does not exist").arg(tableName));
            return false;
        }

        // Build and execute deduplication SQL
        QString dedupSQL = buildDeduplicationSQL(tableName);
        QSqlQuery dedupQuery(*targetDb);

        if (!dedupQuery.exec(dedupSQL)) {
            QString error = dedupQuery.lastError().text();
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                             "deduplication_failed", "error", error);
            }
            emit errorOccurred(QString("Deduplication failed for table %1: %2").arg(tableName).arg(error));
            return false;
        }

        int affectedRows = dedupQuery.numRowsAffected();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "deduplication_completed", "affected_rows", QString::number(affectedRows));
        }

        qDebug() << "Deduplication completed for table:" << tableName
                 << "Removed" << affectedRows << "duplicate records";

        return true;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                         "deduplication_exception", "error", e.what());
        }
        emit errorOccurred(QString("Deduplication exception: %1").arg(e.what()));
        return false;
    }
}

bool db_mysql_mng::deduplicateTables(const QStringList &tableNames)
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "start_batch_deduplication", "table_count", QString::number(tableNames.size()));
        }

        bool allSuccess = true;
        int successCount = 0;

        for (const QString &tableName : tableNames) {
            if (deduplicateTable(tableName)) {
                successCount++;
            } else {
                allSuccess = false;
            }
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "batch_deduplication_completed",
                         "success_count", QString::number(successCount));
        }

        qDebug() << "Batch deduplication completed:" << successCount
                 << "/" << tableNames.size() << "tables processed successfully";

        return allSuccess;
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                         "batch_deduplication_exception", "error", e.what());
        }
        emit errorOccurred(QString("Batch deduplication exception: %1").arg(e.what()));
        return false;
    }
}

// Test data generation for performance testing
void db_mysql_mng::generateTestData(const QString &tableName, int recordCount, int duplicateRatio)
{
    try {
        if (!isConnected(TemporaryConnection) && !isConnected(PersistentConnection)) {
            qWarning() << "No database connection for test data generation";
            return;
        }

        QSqlDatabase* targetDb = m_temporaryDb.isOpen() ? &m_temporaryDb : &m_persistentDb;

        // Create test table if not exists
        QString timeField = getTimeFieldForTable(tableName);
        QString createSQL = QString(
            "CREATE TABLE IF NOT EXISTS %1 ("
            "id INT AUTO_INCREMENT PRIMARY KEY, "
            "%2 DATETIME, "
            "value DOUBLE)"
        ).arg(tableName).arg(timeField);

        QSqlQuery createQuery(*targetDb);
        if (!createQuery.exec(createSQL)) {
            qWarning() << "Failed to create test table:" << createQuery.lastError().text();
            return;
        }

        // Clear existing test data
        QSqlQuery clearQuery(*targetDb);
        clearQuery.exec(QString("DELETE FROM %1").arg(tableName));

        // Generate test data with duplicates
        QDateTime baseTime = QDateTime::currentDateTime();
        int duplicateCount = recordCount * duplicateRatio / 100;
        int uniqueCount = recordCount - duplicateCount;

        // Insert unique records
        for (int i = 0; i < uniqueCount; ++i) {
            QDateTime recordTime = baseTime.addSecs(i * 60);
            QString insertSQL = QString(
                "INSERT INTO %1 (%2, value) VALUES ('%3', %4)"
            ).arg(tableName).arg(timeField).arg(recordTime.toString("yyyy-MM-dd hh:mm:ss")).arg(i * 1.0);

            QSqlQuery insertQuery(*targetDb);
            insertQuery.exec(insertSQL);
        }

        // Insert duplicate records
        for (int i = 0; i < duplicateCount; ++i) {
            // Use existing time to create duplicates
            QDateTime duplicateTime = baseTime.addSecs((i % uniqueCount) * 60);
            QString insertSQL = QString(
                "INSERT INTO %1 (%2, value) VALUES ('%3', %4)"
            ).arg(tableName).arg(timeField).arg(duplicateTime.toString("yyyy-MM-dd hh:mm:ss")).arg((i + uniqueCount) * 1.0);

            QSqlQuery insertQuery(*targetDb);
            insertQuery.exec(insertSQL);
        }

        qDebug() << "Generated test data for table:" << tableName
                 << "Total records:" << recordCount
                 << "Duplicates:" << duplicateCount;
    }
    catch (const std::exception &e) {
        qWarning() << "Test data generation exception:" << e.what();
    }
}

// Functionality testing
void db_mysql_mng::testDeduplicationFunctionality()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "start_functionality_test", "step", "1/1");
        }

        // Test tables for different categories
        QStringList testTables = {
            // Forecast tables
            "forecast_power",
            "forecast_weather",
            // Measurement tables
            "measure_power",
            "measure_weather",
            // Parameter tables
            "calpara",
            "fit1_weather"
        };

        qDebug() << "=== Functionality Testing ===";

        for (const QString &tableName : testTables) {
            QString timeField = getTimeFieldForTable(tableName);
            QString sql = buildDeduplicationSQL(tableName);

            qDebug() << "Table:" << tableName;
            qDebug() << "Time Field:" << timeField;
            qDebug() << "SQL:" << sql;
            qDebug() << "---";
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "functionality_test_completed", "step", "1/1");
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                         "functionality_test_exception", "error", e.what());
        }
        qCritical() << "Functionality test exception:" << e.what();
    }
}

// Performance testing
void db_mysql_mng::testDeduplicationPerformance()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "start_performance_test", "step", "1/1");
        }

        // Test scenarios
        QVector<QPair<QString, int>> testScenarios = {
            {"forecast_power", 1000},      // Small dataset
            {"measure_power", 5000},       // Medium dataset
            {"forecast_weather", 10000},   // Large dataset
            {"measure_weather", 20000}     // Very large dataset
        };

        qDebug() << "=== Performance Testing ===";

        for (const auto &scenario : testScenarios) {
            QString tableName = scenario.first;
            int recordCount = scenario.second;

            // Generate test data
            generateTestData(tableName, recordCount, 30); // 30% duplicates

            // Measure deduplication time
            QTime timer;
            timer.start();

            bool success = deduplicateTable(tableName);

            int elapsed = timer.elapsed();

            if (success) {
                qDebug() << "Table:" << tableName
                         << "| Records:" << recordCount
                         << "| Time:" << elapsed << "ms";
            } else {
                qDebug() << "Table:" << tableName
                         << "| FAILED | Time:" << elapsed << "ms";
            }
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "db_mysql_mng",
                         "performance_test_completed", "step", "1/1");
        }
    }
    catch (const std::exception &e) {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "db_mysql_mng",
                         "performance_test_exception", "error", e.what());
        }
        qCritical() << "Performance test exception:" << e.what();
    }
}


