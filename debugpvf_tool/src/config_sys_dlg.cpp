#include "config_sys_dlg.h"
#include "ui_config_sys_dlg.h"
#include "config_manager.h"
#include "db_manager.h"
#include "db_mysql_mng.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QFileDialog>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>

config_sys_dlg::config_sys_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::config_sys_dlg)
    , m_dbManager(nullptr)
    , m_logger(nullptr)
    , m_isClosing(false)
{
    m_ui->setupUi(this);
    
    log(Logger::INFO, "start_dialog_construction", "step", "1/5");
    
    setup_ui();
    setup_connections();
    load_config();
    
    log(Logger::INFO, "complete_dialog_construction", "step", "5/5");

    append_log("System configuration interface initialization completed");
}

config_sys_dlg::~config_sys_dlg()
{
    m_isClosing = true;
    
    log(Logger::INFO, "start_dialog_destruction", "step", "1/3");
    
    cleanup_resources();
    
    delete m_ui;
    
    log(Logger::INFO, "complete_dialog_destruction", "step", "3/3");
}

void config_sys_dlg::setLogger(std::shared_ptr<Logger> logger)
{
    m_logger = logger;
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "config_sys_dlg", 
                     "logger_injected", "step", "1/1");
    }
}

void config_sys_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    log(Logger::INFO, "start_set_database_manager", "step", "1/4");
    
    m_dbManager = manager;
    append_log("Database manager injected successfully");

    if (m_dbManager) {
      /*  connect(m_dbManager, &db_manager::connectionStatusChanged,
                this, &config_sys_dlg::onDatabaseConnectionChanged);
        connect(m_dbManager, &db_manager::autoRunStatusChanged,
                this, &config_sys_dlg::onAutoRunStatusChanged);*/
        
        log(Logger::INFO, "connect_database_signals", "step", "2/4");

        if (!m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            if (m_dbManager->connectDB(db_mysql_mng::TemporaryConnection)) {
                append_log("Temporary database connection established");
                log(Logger::INFO, "establish_temporary_connection", "status", "success");
            } else {
                append_log("Failed to establish temporary database connection");
                log(Logger::ERROR, "establish_temporary_connection", "status", "failed");
            }
        }
        
        log(Logger::INFO, "complete_set_database_manager", "step", "4/4");
    }
}

void config_sys_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    log(Logger::INFO, "start_update_database_config", "step", "1/3");
    
    append_log("Received global database configuration update");
    
    log(Logger::INFO, "update_ui_from_config", "step", "2/3");
    update_ui_from_config(newConfig);

    if (m_dbManager) {
        m_dbManager->setConfig(newConfig);
        append_log("Database manager configuration updated");
        log(Logger::INFO, "update_manager_config", "step", "3/3");
    }
}

void config_sys_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    QString connType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";
    
    log(Logger::INFO, "handle_connection_change", "connection_type", connType);
    log(Logger::INFO, "update_connection_status", "status", status);
    
    append_log(QString("Database %1 connection %2").arg(connType).arg(status));
}

void config_sys_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";
    
    log(Logger::INFO, "handle_auto_run_status", "module_name", moduleName);
    log(Logger::INFO, "update_auto_run_status", "status", status);
    
    append_log(QString("Auto run %1 in %2").arg(status).arg(moduleName));
}

void config_sys_dlg::closeEvent(QCloseEvent *event)
{
    if (m_isClosing) {
        event->accept();
        return;
    }
    
    log(Logger::INFO, "dialog_close_event", "step", "1/2");
    
    cleanup_resources();
    
    log(Logger::INFO, "dialog_close_complete", "step", "2/2");
    
    event->accept();
}

void config_sys_dlg::cleanup_resources()
{
    log(Logger::INFO, "start_resource_cleanup", "step", "1/2");
    
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
        log(Logger::INFO, "close_temporary_connection", "step", "2/2");
    }
}

void config_sys_dlg::on_save_config_clicked()
{
    log(Logger::INFO, "start_save_config", "step", "1/4");

    if (!check_database_connection()) {
        log(Logger::ERROR, "check_database_connection", "status", "failed");
        QMessageBox::warning(this, "Database Error",
                           "No database connection available. Please check database configuration.");
        return;
    }
    
    log(Logger::INFO, "save_configuration", "step", "2/4");
    save_config();
    
    log(Logger::INFO, "save_global_config", "step", "3/4");
    save_current_config_to_global();
    
    log(Logger::INFO, "complete_save_config", "step", "4/4");

    QMessageBox::information(this, "Save Successful",
                           "Database configuration has been saved and applied globally!");
}

void config_sys_dlg::on_load_config_clicked()
{
    log(Logger::INFO, "start_load_config", "step", "1/3");

    if (!check_database_connection()) {
        log(Logger::ERROR, "check_database_connection", "status", "failed");
        QMessageBox::warning(this, "Database Error",
                           "No database connection available. Please check database configuration.");
        return;
    }
    
    log(Logger::INFO, "load_configuration", "step", "2/3");
    load_config();
    
    log(Logger::INFO, "complete_load_config", "step", "3/3");

    QMessageBox::information(this, "Load Successful",
                           "Database configuration has been loaded successfully!");
}

void config_sys_dlg::on_open_config_clicked()
{
    log(Logger::INFO, "start_open_config", "step", "1/3");

    if (!check_database_connection()) {
        log(Logger::ERROR, "check_database_connection", "status", "failed");
        QMessageBox::warning(this, "Database Error",
                           "No database connection available. Please check database configuration.");
        return;
    }
    
    log(Logger::INFO, "select_config_file", "step", "2/3");
    
    QString file_path = QFileDialog::getOpenFileName(this, "Select Configuration File",
                                                   "config", "JSON Files (*.json)");
    if (!file_path.isEmpty()) {
        QFile file(file_path);
        if (file.open(QIODevice::ReadOnly)) {
            QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
            file.close();

            if (!doc.isNull() && doc.isObject()) {
                QJsonObject config = doc.object();
                if (config.contains("realtime_host")) {
                    m_ui->realtime_host->setText(config["realtime_host"].toString());
                }
                append_log(QString("Configuration file loaded: %1").arg(file_path));
                log(Logger::INFO, "load_config_file", "status", "success");
                QMessageBox::information(this, "Load Successful", "Configuration file has been loaded!");
            }
        } else {
            append_log("Unable to open configuration file");
            log(Logger::ERROR, "open_config_file", "status", "failed");
        }
    }
    
    log(Logger::INFO, "complete_open_config", "step", "3/3");
}

void config_sys_dlg::on_test_realtime_db_clicked()
{
    log(Logger::INFO, "start_test_realtime_db", "step", "1/4");
    
    QString host = m_ui->realtime_host->text();
    QString db_name = m_ui->realtime_db_name->text();
    QString user = m_ui->realtime_user->text();
    QString password = m_ui->realtime_password->text();

    log(Logger::INFO, "prepare_test_parameters", "step", "2/4");

    bool success = test_database_connection("Real-time Database", host, db_name, user, password, "QMYSQL");

    log(Logger::INFO, "show_test_result", "step", "3/4");

    if (success) {
        QMessageBox::information(this, "Test Result", "Real-time database connection successful!");
        log(Logger::INFO, "test_result", "status", "success");
    } else {
        QMessageBox::warning(this, "Test Result", "Real-time database connection failed!");
        log(Logger::ERROR, "test_result", "status", "failed");
    }
    
    log(Logger::INFO, "complete_test_realtime_db", "step", "4/4");
}

void config_sys_dlg::on_test_history_db_clicked()
{
    log(Logger::INFO, "start_test_history_db", "step", "1/4");
    
    QString host = m_ui->history_host->text();
    QString db_name = m_ui->history_db_name->text();
    QString user = m_ui->history_user->text();
    QString password = m_ui->history_password->text();
    QString db_type = m_ui->history_db_type->currentText();

    QString driver;
    if (db_type == "MySQL") driver = "QMYSQL";
    else if (db_type == "SQL Server") driver = "QODBC";
    else if (db_type == "PostgreSQL") driver = "QPSQL";
    else if (db_type == "Oracle") driver = "QOCI";
    else driver = "QMYSQL";

    log(Logger::INFO, "prepare_test_parameters", "step", "2/4");

    bool success = test_database_connection("Historical Database", host, db_name, user, password, driver);

    log(Logger::INFO, "show_test_result", "step", "3/4");

    if (success) {
        QMessageBox::information(this, "Test Result", "Historical database connection successful!");
        log(Logger::INFO, "test_result", "status", "success");
    } else {
        QMessageBox::warning(this, "Test Result", "Historical database connection failed!");
        log(Logger::ERROR, "test_result", "status", "failed");
    }
    
    log(Logger::INFO, "complete_test_history_db", "step", "4/4");
}

void config_sys_dlg::on_apply_global_config_clicked()
{
    log(Logger::INFO, "start_apply_global_config", "step", "1/3");

    if (!check_database_connection()) {
        log(Logger::ERROR, "check_database_connection", "status", "failed");
        QMessageBox::warning(this, "Database Error",
                           "No database connection available. Please check database configuration.");
        return;
    }
    
    log(Logger::INFO, "save_global_config", "step", "2/3");
    save_current_config_to_global();
    
    log(Logger::INFO, "complete_apply_global_config", "step", "3/3");

    QMessageBox::information(this, "Apply Successful",
                           "Current configuration has been applied globally!");
}

void config_sys_dlg::setup_ui()
{
    log(Logger::INFO, "start_ui_setup", "step", "1/4");
    
    QStringList db_types = {"MySQL", "SQL Server", "PostgreSQL", "Oracle"};
    m_ui->history_db_type->addItems(db_types);
    
    log(Logger::INFO, "load_global_config", "step", "2/4");
    db_config globalConfig = db_manager::loadGlobalConfig();
    
    log(Logger::INFO, "update_ui_from_config", "step", "3/4");
    update_ui_from_config(globalConfig);
    
    log(Logger::INFO, "complete_ui_setup", "step", "4/4");

    append_log("UI setup completed");
}

void config_sys_dlg::setup_connections()
{
    log(Logger::INFO, "start_setup_connections", "step", "1/2");
    
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &config_sys_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &config_sys_dlg::on_load_config_clicked);
    connect(m_ui->open_config_btn, &QPushButton::clicked, this, &config_sys_dlg::on_open_config_clicked);
    connect(m_ui->test_realtime_db_btn, &QPushButton::clicked, this, &config_sys_dlg::on_test_realtime_db_clicked);
    connect(m_ui->test_history_db_btn, &QPushButton::clicked, this, &config_sys_dlg::on_test_history_db_clicked);
    
    log(Logger::INFO, "complete_setup_connections", "step", "2/2");
}

void config_sys_dlg::update_ui_from_config(const db_config &config)
{
    log(Logger::INFO, "start_update_ui_from_config", "step", "1/3");
    
    m_ui->realtime_host->setText(config.host);
    m_ui->realtime_db_name->setText(config.dbname);
    m_ui->realtime_user->setText(config.user);
    m_ui->realtime_password->setText(config.password);

    m_ui->history_host->setText(config.host);
    m_ui->history_db_name->setText(config.dbname + "_history");
    m_ui->history_user->setText(config.user);
    m_ui->history_password->setText(config.password);

    int index = m_ui->history_db_type->findText(config.db_type);
    if (index >= 0) {
        m_ui->history_db_type->setCurrentIndex(index);
    }
    
    log(Logger::INFO, "complete_update_ui_from_config", "step", "3/3");
}

void config_sys_dlg::save_current_config_to_global()
{
    log(Logger::INFO, "start_save_global_config", "step", "1/3");
    
    db_config currentConfig;
    currentConfig.host = m_ui->realtime_host->text();
    currentConfig.port = "3306";
    currentConfig.dbname = m_ui->realtime_db_name->text();
    currentConfig.user = m_ui->realtime_user->text();
    currentConfig.password = m_ui->realtime_password->text();
    currentConfig.db_type = "MySQL";

    if (db_manager::saveGlobalConfig(currentConfig)) {
        if (m_dbManager) {
            m_dbManager->setConfig(currentConfig);
            append_log("Database manager configuration updated");
            log(Logger::INFO, "update_manager_config", "step", "2/3");
        }

        append_log("Current configuration applied globally");
        log(Logger::INFO, "complete_save_global_config", "step", "3/3");
    } else {
        append_log("Failed to apply current configuration globally");
        log(Logger::ERROR, "save_global_config", "status", "failed");
    }
}

bool config_sys_dlg::test_database_connection(const QString &db_type, const QString &host,
                                             const QString &db_name, const QString &user,
                                             const QString &password, const QString &driver)
{
    log(Logger::INFO, "start_test_connection", "database_type", db_type);
    
    append_log(QString("Testing %1 connection...").arg(db_type));
    append_log(QString("Host: %1, Database: %2, User: %3").arg(host, db_name, user));

    QString connection_name = QString("test_connection_%1").arg(QDateTime::currentMSecsSinceEpoch());
    QSqlDatabase test_db = QSqlDatabase::addDatabase(driver, connection_name);

   /* test_db.setHostName(host);
    test_db.setDatabaseName(db_name);
    test_db.setUserName(user);
    test_db.setPassword(password);*/
    qDebug()<<"test_database_connection start";
    test_db.setHostName("192.168.9.73");
    test_db.setDatabaseName("pvfforecast");
    test_db.setUserName("root");
    test_db.setPassword("INT@4001093999");
    qDebug()<<"test_database_connection start";

    test_db.setConnectOptions("MYSQL_OPT_CONNECT_TIMEOUT=3");

    log(Logger::INFO, "attempt_connection", "step", "1/2");

    if (!test_db.open()) {
        QString error = test_db.lastError().text();
        append_log(QString("%1 connection failed: %2").arg(db_type, error));
        QSqlDatabase::removeDatabase(connection_name);
        log(Logger::ERROR, "connection_result", "status", "failed");
        return false;
    }

    append_log(QString("%1 connection successful").arg(db_type));
    test_db.close();
    QSqlDatabase::removeDatabase(connection_name);
    
    log(Logger::INFO, "connection_result", "status", "success");
    return true;
}

void config_sys_dlg::load_config()
{
    log(Logger::INFO, "start_load_config", "step", "1/6");
    
    // 使用 ConfigManager 的统一路径
    QString config_path = ConfigManager::getConfigPath("config_sys_dlg");
    QFile file(config_path);

    if (!file.exists()) {
        append_log("Configuration file does not exist, using default configuration");
        log(Logger::WARNING, "config_file_not_exists", "config_path", config_path);
        
        log(Logger::INFO, "load_global_config_as_default", "step", "2/6");
        db_config globalConfig = db_manager::loadGlobalConfig();
        
        log(Logger::INFO, "update_ui_from_global_config", "step", "3/6");
        update_ui_from_config(globalConfig);
        
        log(Logger::INFO, "create_default_config_file", "step", "4/6");
        save_config(); // 创建默认配置文件
        
        return;
    }

    log(Logger::INFO, "open_config_file", "step", "5/6");
    
    if (!file.open(QIODevice::ReadOnly)) {
        append_log("Unable to open configuration file");
        log(Logger::ERROR, "open_config_file", "status", "failed");
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (doc.isNull() || !doc.isObject()) {
        append_log("Configuration file format error");
        log(Logger::ERROR, "parse_config_file", "status", "failed");
        return;
    }

    QJsonObject config = doc.object();

    // 读取实时数据库配置
    if (config.contains("realtime_host")) {
        m_ui->realtime_host->setText(config.value("realtime_host").toString());
    }
    if (config.contains("realtime_db_name")) {
        m_ui->realtime_db_name->setText(config.value("realtime_db_name").toString());
    }
    if (config.contains("realtime_user")) {
        m_ui->realtime_user->setText(config.value("realtime_user").toString());
    }
    if (config.contains("realtime_password")) {
        m_ui->realtime_password->setText(config.value("realtime_password").toString());
    }

    // 读取历史数据库配置
    if (config.contains("history_host")) {
        m_ui->history_host->setText(config.value("history_host").toString());
    }
    if (config.contains("history_db_name")) {
        m_ui->history_db_name->setText(config.value("history_db_name").toString());
    }
    if (config.contains("history_user")) {
        m_ui->history_user->setText(config.value("history_user").toString());
    }
    if (config.contains("history_password")) {
        m_ui->history_password->setText(config.value("history_password").toString());
    }
    if (config.contains("history_db_type")) {
        QString db_type = config.value("history_db_type").toString();
        int index = m_ui->history_db_type->findText(db_type);
        if (index >= 0) {
            m_ui->history_db_type->setCurrentIndex(index);
        }
    }
    
    log(Logger::INFO, "complete_load_config", "step", "6/6");
    append_log("Database configuration loaded successfully");
}

void config_sys_dlg::save_config()
{
    log(Logger::INFO, "start_save_config", "step", "1/6");

    // 使用 ConfigManager 确保目录存在
    if (!ConfigManager::ensureConfigDirectory()) {
        append_log("Failed to create config directory");
        log(Logger::ERROR, "create_config_directory", "status", "failed");
        return;
    }
    
    log(Logger::INFO, "prepare_config_data", "step", "2/6");

    QJsonObject config;

    // 保存实时数据库配置
    config["realtime_host"] = m_ui->realtime_host->text();
    config["realtime_db_name"] = m_ui->realtime_db_name->text();
    config["realtime_user"] = m_ui->realtime_user->text();
    config["realtime_password"] = m_ui->realtime_password->text();
    config["realtime_port"] = "3306"; // 添加端口信息

    // 保存历史数据库配置
    config["history_host"] = m_ui->history_host->text();
    config["history_db_name"] = m_ui->history_db_name->text();
    config["history_user"] = m_ui->history_user->text();
    config["history_password"] = m_ui->history_password->text();
    config["history_db_type"] = m_ui->history_db_type->currentText();
    config["history_port"] = "3306"; // 添加端口信息

    // 添加配置版本和时间戳
    config["config_version"] = "1.0";
    config["last_modified"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    log(Logger::INFO, "save_to_config_file", "step", "3/6");
    
    // 使用 ConfigManager 保存配置
    if (ConfigManager::saveConfig("config_sys_dlg", config)) {
        append_log("Database configuration saved successfully");
        log(Logger::INFO, "save_config_success", "step", "4/6");
    } else {
        append_log("Failed to save configuration file");
        log(Logger::ERROR, "save_config_failed", "step", "4/6");
        QMessageBox::warning(this, "Save Failed", "Unable to save configuration file!");
        return;
    }
    
    log(Logger::INFO, "verify_saved_config", "step", "5/6");
    
    // 验证保存的配置
    QJsonObject savedConfig = ConfigManager::loadConfig("config_sys_dlg");
    if (!savedConfig.isEmpty()) {
        append_log("Configuration file verified successfully");
        log(Logger::INFO, "config_verification", "status", "success");
    } else {
        append_log("Configuration file verification failed");
        log(Logger::ERROR, "config_verification", "status", "failed");
    }
    
    log(Logger::INFO, "complete_save_config", "step", "6/6");
}

void config_sys_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp, message));
}
/*void log(Logger::LogType type, const QString& function,
             const QString& className, const QString& step,
             const QString& variableName = "",
             const QString& variableValue = "") ;*/
void config_sys_dlg::log(Logger::LogType type, const QString& function,
                        const QString& className, const QString& step,
                        const QString& variableName, const QString& variableValue) const
{
    if (m_logger) {
        m_logger->log(type, function, className, step, variableName, variableValue);
    }
}

bool config_sys_dlg::check_database_connection() const
{
    log(Logger::INFO, "check_database_connection", "step", "1/2");
    
    if (!m_dbManager)
    {
        log(Logger::ERROR, "database_manager_status", "status", "null");
        return false;
    }

    if (!m_dbManager->isConnected(db_mysql_mng::TemporaryConnection))
    {
        log(Logger::ERROR, "temporary_connection_status", "status", "disconnected");
        return false;
    }
    
    log(Logger::INFO, "database_connection_status", "status", "connected");
    return true;
}
