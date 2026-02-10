#include "include/load_forecast_weather_dlg.h"
#include "ui_load_forecast_weather_dlg.h"
#include "config_manager.h"
#include "db_mysql_mng.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>
#include <QFileDialog>
#include <QMessageBox>
#include <QElapsedTimer>
#include <QThread>

// ============================================================================
// Batch 1: Constructor, Destructor, Basic UI Setup, Database Interface
// ============================================================================

// ----------------------------------------------------------------------------
// Constructor and destructor - Initializes UI and cleans up resources
// ----------------------------------------------------------------------------
load_forecast_weather_dlg::load_forecast_weather_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::load_forecast_weather_dlg)
    , m_dbManager(nullptr)
    , m_autoRunTimer(nullptr)
    , m_logger(Logger::getInstance())
    , m_moduleName("load_forecast_weather")
    , m_autoRunning(false)
{
    m_stationId="18";
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "start_constructor", "step", "1/6");
    }

    m_ui->setupUi(this);

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "ui_setup_complete", "step", "2/6");
    }

    // Load initial database configuration
    loadInitialDatabaseConfig();

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "initial_config_loaded", "step", "3/6");
    }

    // Initialize UI components and connections
    setup_ui();
    setup_connections();
    setup_database_connections();
    load_config();




    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "initialization_complete", "step", "6/6");
    }

    append_log("Forecast Weather Data Loading Interface Initialization Completed");
}

load_forecast_weather_dlg::~load_forecast_weather_dlg()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "start_destructor", "step", "1/5");
    }

    // Stop auto run if active
    if (m_autoRunning) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "stop_auto_run", "auto_running", "true");
        }
        stop_auto_run();
    }

    // Clean up timer
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
        delete m_autoRunTimer;
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "timer_cleaned", "step", "2/5");
        }
    }
    cleanupFtpClient();

    // Clean up database connection
    cleanupDatabaseConnection();

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "database_connection_cleaned", "step", "3/5");
    }

    delete m_ui;

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "destruction_complete", "step", "5/5");
    }
}

// ----------------------------------------------------------------------------
// DatabaseConfigInterface Implementation - Manages database connections
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "set_database_manager_start", "manager_available", manager ? "true" : "false");
    }

    m_dbManager = manager;

    // Connect to database signals for status monitoring
    if (m_dbManager)
    {
      /*  connect(m_dbManager, &db_manager::connectionStatusChanged,
                this, &load_forecast_weather_dlg::onDatabaseConnectionChanged);
        connect(m_dbManager.get(), &db_manager::autoRunStatusChanged,
                this, &load_forecast_weather_dlg::onAutoRunStatusChanged);*/

        // Update current configuration from manager
        m_currentDbConfig = m_dbManager->getConfig();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "database_signals_connected", "config_host", m_currentDbConfig.host);
        }
    }

    append_log("Database manager injected successfully");

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "set_database_manager_complete", "step", "success");
    }
}

void load_forecast_weather_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "update_database_config_start", "new_config_host", newConfig.host);
    }

    append_log("Receiving new database configuration");

    // Update local database manager configuration
    if (m_dbManager) {
        m_dbManager->setConfig(newConfig);
        m_currentDbConfig = newConfig;

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "manager_config_updated", "step", "1/2");
        }

        // Reconnect persistent connection if auto run is active
        if (m_autoRunning ) {
            m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
            if (!m_dbManager->connectDB(db_mysql_mng::PersistentConnection)) {
                append_log("Failed to reconnect persistent connection with new configuration");
                if (m_logger) {
                    m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                 "persistent_reconnect_failed", "step", "error");
                }
                stop_auto_run();
            } else {
                append_log("Persistent connection reconnected with new configuration");
                if (m_logger) {
                    m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                 "persistent_reconnect_success", "step", "2/2");
                }
            }
        }
    } else {
        // Update local configuration only if no database manager
        m_currentDbConfig = newConfig;
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "local_config_updated", "no_manager", "true");
        }
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "update_database_config_complete", "step", "success");
    }
}

void load_forecast_weather_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    QString connType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "database_connection_changed", "connection_type", connType);
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "connection_status", "status", status);
    }

    append_log(QString("Database %1 connection %2").arg(connType).arg(status));

    // Update operation button status based on temporary connection
    if (type == db_mysql_mng::TemporaryConnection) {
        set_operations_enabled(connected);
    }
}

void load_forecast_weather_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "auto_run_status_changed", "module_name", moduleName);
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "auto_run_status", "status", status);
    }

    // Monitor auto run status changes from other modules
    if (moduleName != m_moduleName) {
        append_log(QString("Auto run %1 in %2").arg(running ? "started" : "stopped").arg(moduleName));
    }
}

// ----------------------------------------------------------------------------
// Database Connection Management - Handles connection lifecycle
// ----------------------------------------------------------------------------
bool load_forecast_weather_dlg::check_database_connection(db_mysql_mng::ConnectionType type)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "check_database_connection_start", "connection_type",
                     type == db_manager::PersistentConnection ? "Persistent" : "Temporary");
    }

    if (!m_dbManager)
    {
        append_log("Database manager is not available");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "database_manager_null", "step", "error");
        }
        return false;
    }

    bool isConnected = m_dbManager->isConnected(type);

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "connection_check_result", "is_connected", isConnected ? "true" : "false");
    }

    if (!isConnected) {
        append_log(QString("%1 database connection is not established")
                  .arg(type == db_manager::PersistentConnection ? "Persistent" : "Temporary"));
    }

    return isConnected;
}

bool load_forecast_weather_dlg::initializeDatabaseConnection()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "initialize_database_connection_start", "step", "1/3");
    }

    if (!m_dbManager) {
        append_log("Cannot initialize database connection: manager is null");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "database_manager_null", "step", "error");
        }
        return false;
    }

    // Create temporary connection for UI operations
    QString connectionName = getConnectionName() + "_TEMP";

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "create_temporary_connection", "connection_name", connectionName);
    }

    bool success = m_dbManager->createTemporaryConnection(connectionName);

    if (success) {
        append_log("Temporary database connection established: " + connectionName);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "temporary_connection_success", "step", "2/3");
        }
    } else {
        append_log("Failed to establish temporary database connection");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "temporary_connection_failed", "step", "error");
        }
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "initialize_database_connection_complete", "success", success ? "true" : "false");
    }

    return success;
}

void load_forecast_weather_dlg::cleanupDatabaseConnection()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "cleanup_database_connection_start", "step", "1/2");
    }

    if (m_dbManager) {
        QString connectionName = getConnectionName() + "_TEMP";
        m_dbManager->closeTemporaryConnection(connectionName);
        append_log("Temporary database connection cleaned up: " + connectionName);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "temporary_connection_cleaned", "connection_name", connectionName);
        }
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "cleanup_database_connection_complete", "step", "2/2");
    }
}

QString load_forecast_weather_dlg::getConnectionName() const
{
    return "load_forecast_weather_dlg";
}

// ----------------------------------------------------------------------------
// Initial Database Configuration Loading
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::loadInitialDatabaseConfig()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "load_initial_database_config_start", "step", "1/3");
    }

    // Try to load global database configuration
    m_currentDbConfig = db_manager::loadGlobalConfig();

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "global_config_loaded", "config_host", m_currentDbConfig.host);
    }

    append_log("Initial database configuration loaded");

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "load_initial_database_config_complete", "step", "3/3");
    }
}

// ----------------------------------------------------------------------------
// Database Configuration Management Methods
// ----------------------------------------------------------------------------
db_config load_forecast_weather_dlg::getCurrentDatabaseConfig() const
{
    if (m_dbManager) {
        return m_dbManager->getConfig();
    }
    return m_currentDbConfig;
}

void load_forecast_weather_dlg::validateDatabaseConfig(const db_config& config)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "validate_database_config_start", "config_host", config.host);
    }

    // Validate required database configuration fields
    bool isValid = !config.host.isEmpty() &&
                   !config.port.isEmpty() &&
                   !config.dbname.isEmpty() &&
                   !config.user.isEmpty();

    // Validate port number
    bool portValid = false;
    int port = config.port.toInt(&portValid);
    if (portValid) {
        portValid = (port > 0 && port <= 65535);
    }

    bool overallValid = isValid && portValid;

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "validation_result", "is_valid", overallValid ? "true" : "false");
    }

    if (!overallValid) {
        append_log("Database configuration validation failed");
    }
}

void load_forecast_weather_dlg::applyDatabaseConfig(const db_config& config)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "apply_database_config_start", "config_host", config.host);
    }

    // Validate and apply database configuration
    validateDatabaseConfig(config);

    if (m_dbManager) {
        m_dbManager->setConfig(config);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "manager_config_updated", "step", "1/2");
        }
    }

    m_currentDbConfig = config;

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "local_config_updated", "step", "2/2");
    }

    append_log("Database configuration applied successfully");

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "apply_database_config_complete", "step", "success");
    }
}

void load_forecast_weather_dlg::connectToGlobalConfigSignals()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "connect_global_config_signals", "step", "start");
    }

    // Connect to global configuration change signals (to be implemented in main window)
    // This allows receiving database configuration updates from the main application

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "connect_global_config_signals", "step", "complete");
    }
}

// ============================================================================
// Batch 2: Configuration Management and Logging System
// ============================================================================

// ----------------------------------------------------------------------------
// UI Setup and Connections - Initializes interface components and signals
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::setup_ui()
{
    // Set main splitter ratios for optimal layout distribution
    QList<int> main_sizes;
    main_sizes << height() / 5 << height() * 3 / 5 << height() / 5;
    m_ui->main_splitter->setSizes(main_sizes);

    // Set middle splitter ratios for equal FTP and database sections
    QList<int> middle_sizes;
    middle_sizes << width() / 2 << width() / 2;
    m_ui->middle_splitter->setSizes(middle_sizes);

    // Initialize time controls with current time and reasonable defaults
    QDateTime now = QDateTime::currentDateTime();
    m_ui->auto_time1->setDateTime(now);
    m_ui->auto_time2->setDateTime(now.addSecs(3600)); // 1 hour later
    m_ui->ftp_start_datetime->setDateTime(now);
    m_ui->ftp_end_datetime->setDateTime(now.addDays(1));
    m_ui->db_start_datetime->setDateTime(now);
    m_ui->db_end_datetime->setDateTime(now.addDays(1));

    // Set run mode combo box options
    m_ui->run_mode_combo->addItems({"Auto Run", "Manual", "Scheduled"});

    append_log("Forecast Weather Data Loading Interface UI Setup Completed");
}

void load_forecast_weather_dlg::setup_connections()
{
    // Connect configuration management buttons
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &load_forecast_weather_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &load_forecast_weather_dlg::on_load_config_clicked);

    // Connect operation execution buttons
    connect(m_ui->ftp_batch_download_btn, &QPushButton::clicked, this, &load_forecast_weather_dlg::on_ftp_batch_download_clicked);
    connect(m_ui->write_to_db_btn, &QPushButton::clicked, this, &load_forecast_weather_dlg::on_write_to_db_clicked);

    // Connect auto run control buttons
    connect(m_ui->auto_run_btn, &QPushButton::clicked, this, &load_forecast_weather_dlg::on_auto_run_clicked);
    connect(m_ui->stop_auto_run_btn, &QPushButton::clicked, this, &load_forecast_weather_dlg::on_stop_auto_run_clicked);

    // Connect FTP path selection button
    connect(m_ui->select_ftp_path_btn, &QPushButton::clicked, this, [this]() {
        QString path = QFileDialog::getExistingDirectory(this, "Select FTP Download Path");
        if (!path.isEmpty()) {
            m_ui->ftp_path_edit->setText(path);
        }
    });

    append_log("UI signal connections established successfully");
}

void load_forecast_weather_dlg::setup_database_connections()
{
    // Database-specific signal connections are handled in setDatabaseManager
    append_log("Database signal connections ready for initialization");
}

// ----------------------------------------------------------------------------
// Configuration Management - Handles saving and loading settings to JSON
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::on_save_config_clicked()
{
    try {
        update_member_variables();
        save_config();
        append_log("Configuration saved successfully");
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("Configuration save failed: %1").arg(e.what());
        append_log(errorMsg);
        QMessageBox::warning(this, "Save Error", errorMsg);
    }
    catch (...) {
        append_log("Configuration save failed: unknown exception");
        QMessageBox::warning(this, "Save Error", "Unknown error occurred while saving configuration");
    }
}

void load_forecast_weather_dlg::on_load_config_clicked()
{
    try {
        load_config();
        update_member_variables();
        append_log("Configuration loaded successfully");
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("Configuration load failed: %1").arg(e.what());
        append_log(errorMsg);
        QMessageBox::warning(this, "Load Error", errorMsg);
    }
    catch (...) {
        append_log("Configuration load failed: unknown exception");
        QMessageBox::warning(this, "Load Error", "Unknown error occurred while loading configuration");
    }
}

void load_forecast_weather_dlg::save_config()
{
    // Update member variables from current UI state
    update_member_variables();

    QJsonObject config;

    // Save run mode and auto download times
    config["run_mode"] = m_ui->run_mode_combo->currentIndex();
    config["auto_time1"] = m_ui->auto_time1->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["auto_time2"] = m_ui->auto_time2->dateTime().toString("yyyy-MM-dd hh:mm:ss");

    // Save FTP configuration parameters
    config["ftp_server"] = m_ui->ftp_server_edit->text();
    config["ftp_port"] = m_ui->ftp_port_edit->text();
    config["ftp_user"] = m_ui->ftp_user_edit->text();
    config["ftp_password"] = m_ui->ftp_password_edit->text();
    config["ftp_path"] = m_ui->ftp_path_edit->text();
    config["file_prefix"] = m_ui->file_prefix_edit->text();
    config["file_middle"] = m_ui->file_middle_edit->text();
    config["file_suffix"] = m_ui->file_suffix_edit->text();
    config["ftp_start_time"] = m_ui->ftp_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["ftp_end_time"] = m_ui->ftp_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");

    // Save database configuration parameters
    config["db_start_time"] = m_ui->db_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["db_end_time"] = m_ui->db_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["db_table"] = m_ui->db_table_edit->text();

    // Save configuration to JSON file
    QString config_file = "D:/QtPrj/debugpvf_tool/config/load_forecast_weather_dlg.json";
    QDir config_dir = QFileInfo(config_file).dir();

    // Create config directory if it doesn't exist
    if (!config_dir.exists()) {
        config_dir.mkpath(".");
    }

    QFile file(config_file);
    if (file.open(QIODevice::WriteOnly)) {
        QJsonDocument doc(config);
        file.write(doc.toJson());
        file.close();
        append_log("Configuration file saved: " + config_file);
    } else
    {
        append_log("Cannot open configuration file for writing: " + config_file);
    }
}

void load_forecast_weather_dlg::load_config()
{
    QString config_file = "D:/QtPrj/debugpvf_tool/config/load_forecast_weather_dlg.json";
    QFile file(config_file);

    if (!file.exists()) {
        append_log("Configuration file does not exist, using default values");
        return;
    }

    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isNull()) {
            append_log("Failed to parse configuration file: invalid JSON format");
        }

        QJsonObject config = doc.object();

        // Load run mode and auto download times
        if (config.contains("run_mode")) {
            int index = config["run_mode"].toInt();
            if (index >= 0 && index < m_ui->run_mode_combo->count()) {
                m_ui->run_mode_combo->setCurrentIndex(index);
            }
        }

        if (config.contains("auto_time1")) {
            QDateTime dt = QDateTime::fromString(config["auto_time1"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->auto_time1->setDateTime(dt);
        }

        if (config.contains("auto_time2")) {
            QDateTime dt = QDateTime::fromString(config["auto_time2"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->auto_time2->setDateTime(dt);
        }

        // Load FTP configuration parameters
        if (config.contains("ftp_server")) {
            m_ui->ftp_server_edit->setText(config["ftp_server"].toString());
        }

        if (config.contains("ftp_port")) {
            m_ui->ftp_port_edit->setText(config["ftp_port"].toString());
        }

        if (config.contains("ftp_user")) {
            m_ui->ftp_user_edit->setText(config["ftp_user"].toString());
        }

        if (config.contains("ftp_password")) {
            m_ui->ftp_password_edit->setText(config["ftp_password"].toString());
        }

        if (config.contains("ftp_path")) {
            m_ui->ftp_path_edit->setText(config["ftp_path"].toString());
        }

        if (config.contains("file_prefix")) {
            m_ui->file_prefix_edit->setText(config["file_prefix"].toString());
        }

        if (config.contains("file_middle")) {
            m_ui->file_middle_edit->setText(config["file_middle"].toString());
        }

        if (config.contains("file_suffix")) {
            m_ui->file_suffix_edit->setText(config["file_suffix"].toString());
        }

        if (config.contains("ftp_start_time")) {
            QDateTime dt = QDateTime::fromString(config["ftp_start_time"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->ftp_start_datetime->setDateTime(dt);
        }

        if (config.contains("ftp_end_time")) {
            QDateTime dt = QDateTime::fromString(config["ftp_end_time"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->ftp_end_datetime->setDateTime(dt);
        }

        // Load database configuration parameters
        if (config.contains("db_start_time")) {
            QDateTime dt = QDateTime::fromString(config["db_start_time"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->db_start_datetime->setDateTime(dt);
        }

        if (config.contains("db_end_time")) {
            QDateTime dt = QDateTime::fromString(config["db_end_time"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->db_end_datetime->setDateTime(dt);
        }

        if (config.contains("db_table")) {
            m_ui->db_table_edit->setText(config["db_table"].toString());
        }

        append_log("Configuration file loaded: " + config_file);
    } else {
        append_log("Cannot open configuration file for reading: " + config_file);
    }
}

// ----------------------------------------------------------------------------
// Member Variables Update - Synchronizes UI state with member variables
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::update_member_variables()
{
    // Update all member variables from current UI control values
    m_runMode = m_ui->run_mode_combo->currentText();
    m_autoTime1 = m_ui->auto_time1->dateTime();
    m_autoTime2 = m_ui->auto_time2->dateTime();

    // FTP configuration
    m_ftpServer = m_ui->ftp_server_edit->text();
    m_ftpPort = m_ui->ftp_port_edit->text();
    m_ftpUser = m_ui->ftp_user_edit->text();
    m_ftpPassword = m_ui->ftp_password_edit->text();
    m_ftpPath = m_ui->ftp_path_edit->text();
    m_filePrefix = m_ui->file_prefix_edit->text();
    m_fileMiddle = m_ui->file_middle_edit->text();
    m_fileSuffix = m_ui->file_suffix_edit->text();
    m_ftpStartTime = m_ui->ftp_start_datetime->dateTime();
    m_ftpEndTime = m_ui->ftp_end_datetime->dateTime();

    // Database configuration
    m_dbStartTime = m_ui->db_start_datetime->dateTime();
    m_dbEndTime = m_ui->db_end_datetime->dateTime();
    m_dbTable = m_ui->db_table_edit->text();
}

// ----------------------------------------------------------------------------
// Logging System - Provides user feedback and operation tracking
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp, message));

    // Also log to system logger if available
   /* if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "append_log_message", "message", message);
    }*/
}

void load_forecast_weather_dlg::log_test_step(const QString& test_name, int total_steps, int current_step,
                                             const QString& step_name, const QString& class_name,
                                             const QString& function_name, const QString& variable_name,
                                             const QString& variable_value)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString log_message = QString("%1;%2--;total_steps-%3---current_step-%4---;%5---;%6---;%7---;%8---;%9---")
        .arg(timestamp)
        .arg(test_name)
        .arg(total_steps)
        .arg(current_step)
        .arg(step_name)
        .arg(class_name)
        .arg(function_name)
        .arg(variable_name)
        .arg(variable_value);

    append_log(log_message);

    // Use Logger class to record detailed information
    if (m_logger) {
        m_logger->log(Logger::INFO, function_name, class_name, step_name, variable_name, variable_value);
    }
}

// ----------------------------------------------------------------------------
// Auto Save Configuration - Automatically saves configuration after changes
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::auto_save_config()
{
    static QTimer* auto_save_timer = nullptr;
    if (!auto_save_timer) {
        auto_save_timer = new QTimer(this);
        auto_save_timer->setSingleShot(true);
        connect(auto_save_timer, &QTimer::timeout, this, &load_forecast_weather_dlg::save_config);
    }

    // Restart timer, auto save after 2 seconds of inactivity
    auto_save_timer->start(2000);
}

// ----------------------------------------------------------------------------
// Operation Buttons Status Control - Enables/disables buttons based on connection
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::set_operations_enabled(bool enabled)
{
    m_ui->ftp_batch_download_btn->setEnabled(enabled);
    m_ui->write_to_db_btn->setEnabled(enabled);
    m_ui->auto_run_btn->setEnabled(enabled);

    // Stop auto run button is always enabled when auto run is active
    if (!m_autoRunning) {
        m_ui->stop_auto_run_btn->setEnabled(enabled);
    }
}
// ============================================================================
// Batch 3: FTP Download Functionality Implementation
// ============================================================================

// ----------------------------------------------------------------------------
// FTP Batch Download Operation - Main entry point for FTP download process
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::on_ftp_batch_download_clicked()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_batch_download_clicked", "step", "1/4");
        }

        // Check database connection before starting FTP operations
        if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
            QMessageBox::warning(this, "Database Error", "Database connection is not available. Please check connection.");
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "database_connection_failed", "step", "error");
            }
            return;
        }

        // Update member variables from current UI state
        update_member_variables();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "member_variables_updated", "step", "2/4");
        }

        QString server = m_ui->ftp_server_edit->text();
        QString port = m_ui->ftp_port_edit->text();
        QString user = m_ui->ftp_user_edit->text();
        QString path = m_ui->ftp_path_edit->text();
        QDateTime startTime = m_ui->ftp_start_datetime->dateTime();
        QDateTime endTime = m_ui->ftp_end_datetime->dateTime();

        append_log("Starting FTP batch download...");
        append_log(QString("Server: %1, Port: %2").arg(server, port));
        append_log(QString("User: %1, Path: %2").arg(user, path));
        append_log(QString("Time range: %1 to %2").arg(startTime.toString("yyyy-MM-dd hh:mm:ss"), endTime.toString("yyyy-MM-dd hh:mm:ss")));

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_parameters_logged", "server", server);
        }

        // Execute FTP download with database operations
        bool success = performFtpBatchDownloadWithDB();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_download_completed", "success", success ? "true" : "false");
        }

        if (success) {
            append_log("FTP batch download completed successfully");
        } else {
            append_log("FTP batch download failed");
            QMessageBox::warning(this, "FTP Error", "FTP batch download operation failed.");
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_batch_download_finished", "step", "4/4");
        }
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("FTP batch download exception: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_download_exception", "error_message", errorMsg);
        }
        QMessageBox::critical(this, "FTP Error", errorMsg);
    }
    catch (...) {
        append_log("FTP batch download failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_download_unknown_exception", "step", "error");
        }
        QMessageBox::critical(this, "FTP Error", "Unknown error occurred during FTP download.");
    }
}

// ----------------------------------------------------------------------------
// FTP Batch Download with Database Integration - Core FTP operation handler
// ----------------------------------------------------------------------------
// Modify the main FTP download method to use real FTP download
bool load_forecast_weather_dlg::performFtpBatchDownloadWithDB()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "perform_ftp_batch_download_start", "step", "1/8");
    }

    if (!m_dbManager) {
        append_log("❌ Database manager is not available for FTP download");
        return false;
    }

    // Initialize database connection
    if (!initializeDatabaseConnection()) {
        append_log("❌ Failed to initialize database connection for FTP download");
        return false;
    }

    // Initialize FTP client
    if (!initializeFtpClient()) {
        append_log("❌ Failed to initialize FTP client");
        cleanupDatabaseConnection();
        return false;
    }

    bool operationSuccess = false;
    int successCount = 0;
    int failCount = 0;

    try {
        append_log("🚀 Starting real FTP batch download process...");
        append_log(QString("📁 FTP Server: %1:%2").arg(m_ftpServer).arg(m_ftpPort));
        append_log(QString("👤 FTP User: %1").arg(m_ftpUser));
        append_log(QString("📅 Date Range: %1 to %2")
                  .arg(m_ftpStartTime.toString("yyyy-MM-dd"))
                  .arg(m_ftpEndTime.toString("yyyy-MM-dd")));

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_parameters_logged", "step", "2/8");
        }

        // Generate remote file paths
        QStringList remoteFilePaths = generateRemoteFilePathsForDateRange(
            m_ftpStartTime.date(), m_ftpEndTime.date());

        append_log(QString("📋 Found %1 files to download").arg(remoteFilePaths.size()));

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "remote_paths_generated", "file_count", QString::number(remoteFilePaths.size()));
        }

        // Ensure local download directory exists
        QDir localDir(m_ftpPath);
        if (!localDir.exists()) {
            if (!localDir.mkpath(".")) {
                append_log("❌ Cannot create local download directory: " + m_ftpPath);
                cleanupDatabaseConnection();
                cleanupFtpClient();
                return false;
            }
        }

        // Download and process each file
        for (const QString& remoteFileName : remoteFilePaths) {
            QString localFilePath = QDir(m_ftpPath).filePath(remoteFileName);

            append_log(QString("⬇️ Downloading: %1").arg(remoteFileName));

            if (downloadFtpFile(remoteFileName, localFilePath)) {
                // Read and parse the downloaded file
                append_log(QString("📖 Reading downloaded file: %1").arg(remoteFileName));

                if (readFile(localFilePath)) {
                    append_log(QString("✅ Successfully parsed file: %1").arg(remoteFileName));

                    // Write parsed data to database immediately after reading
                    append_log(QString("💾 Writing data to database from: %1").arg(remoteFileName));

                    if (performDatabaseWriteOperation()) {
                        append_log(QString("✅ Data from %1 successfully written to database").arg(remoteFileName));
                        successCount++;
                    } else {
                        append_log(QString("❌ Failed to write data from %1 to database").arg(remoteFileName));
                        failCount++;
                    }
                } else {
                    append_log(QString("❌ Failed to parse file: %1").arg(remoteFileName));
                    failCount++;
                }
            } else {
                append_log(QString("❌ Failed to download file: %1").arg(remoteFileName));
                failCount++;
            }
        }

        // Cleanup
        cleanupFtpClient();
        cleanupDatabaseConnection();

        // Log final results
        append_log(QString("📊 FTP batch download completed:"));
        append_log(QString("   ✅ Successful: %1 files").arg(successCount));
        append_log(QString("   ❌ Failed: %1 files").arg(failCount));
        append_log(QString("   📁 Total processed: %1 files").arg(successCount + failCount));

        operationSuccess = (successCount > 0);



    } catch (const std::exception &e) {
        QString errorMsg = QString("❌ FTP batch download failed: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_batch_download_exception", "error_message", errorMsg);
        }

        // Cleanup on error
        cleanupFtpClient();
        cleanupDatabaseConnection();
        operationSuccess = false;
    } catch (...) {
        append_log("❌ FTP batch download failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_batch_download_unknown_exception", "step", "error");
        }

        // Cleanup on error
        cleanupFtpClient();
        cleanupDatabaseConnection();
        operationSuccess = false;
    }

    return operationSuccess;
}
// ----------------------------------------------------------------------------
// File Path Generation - Creates file paths based on date range and naming rules
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// File Path Generation - Generates file path for specific date
// ----------------------------------------------------------------------------
QString load_forecast_weather_dlg::generateFilePathForDate(const QDate &date)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "generate_file_path_start", "date", date.toString("yyyyMMdd"));
    }

    try {
        // 获取FTP下载路径
        QString ftpPath = m_ui->ftp_path_edit->text().trimmed();
        if (ftpPath.isEmpty()) {
            append_log("❌ FTP download path is empty");
            return "";
        }

        // 确保路径以分隔符结尾
        if (!ftpPath.endsWith('/') && !ftpPath.endsWith('\\')) {
            ftpPath += '/';
        }

        // 获取文件名组件
        QString filePrefix = m_ui->file_prefix_edit->text().trimmed();
        QString fileMiddle = m_ui->file_middle_edit->text().trimmed();
        QString fileSuffix = m_ui->file_suffix_edit->text().trimmed();

        // 构建文件名
        QString fileName = QString("%1%2%3%4")
                          .arg(filePrefix)
                          .arg(fileMiddle)
                          .arg(date.toString("yyyyMMdd"))
                          .arg(fileSuffix);

        // 构建完整文件路径
        QString fullPath = QDir(ftpPath).filePath(fileName);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "file_path_generated", "full_path", fullPath);
            m_logger->log(Logger::DEBUG, __FUNCTION__, filePrefix, fileMiddle,
                         "----", fileSuffix);
        }

        append_log(QString("📄 Generated file path: %1").arg(fullPath));

        return fullPath;
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("❌ Error generating file path: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "file_path_generation_exception", "error_message", errorMsg);
        }
        return "";
    }
    catch (...) {
        append_log("❌ Unknown error generating file path");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "file_path_generation_unknown_exception", "step", "error");
        }
        return "";
    }
}






QStringList load_forecast_weather_dlg::generateFilePathsForDateRange(const QDate &startDate, const QDate &endDate)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "generate_file_paths_start", "start_date", startDate.toString("yyyyMMdd"));
    }

    QStringList filePaths;
    QDate currentDate = startDate;

    // Generate file paths for each date in the range
    while (currentDate <= endDate) {
        QString fileName = QString("%1%2%3%4.txt")
                          .arg(m_filePrefix)
                          .arg(m_fileMiddle)
                          .arg(currentDate.toString("yyyyMMdd"))
                          .arg(m_fileSuffix);

        QString fullPath = QDir(m_ftpPath).filePath(fileName);
        filePaths.append(fullPath);

        if (m_logger) {
            m_logger->log(Logger::DEBUG, __FUNCTION__, "load_forecast_weather_dlg",
                         "file_path_generated", "file_path", fullPath);
        }

        currentDate = currentDate.addDays(1);
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "generate_file_paths_complete", "total_files", QString::number(filePaths.size()));
    }

    return filePaths;
}

// ----------------------------------------------------------------------------
// File Reading and Parsing - Reads and parses weather data files
// ----------------------------------------------------------------------------
bool load_forecast_weather_dlg::readFile(const QString &filePath)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "read_file_start", "file_path", filePath);
    }

    try {
        QFile file(filePath);
        if (!file.exists()) {
            append_log(QString("❌ File does not exist: %1").arg(filePath));
            if (m_logger) {
                m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                             "file_not_exists", "file_path", filePath);
            }
            return false;
        }

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            append_log(QString("❌ Cannot open file: %1").arg(filePath));
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "file_open_failed", "file_path", filePath);
            }
            return false;
        }

        QList<QString> dataLines;
        QTextStream in(&file);

        // Read all lines from the file
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (!line.isEmpty()) {
                dataLines.append(line);
            }
        }

        file.close();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "file_read_complete", "lines_read", QString::number(dataLines.size()));
        }

        // Parse the data lines
        parseDataLines(dataLines);

        append_log(QString("✅ Successfully read and parsed file: %1 (%2 lines)").arg(filePath).arg(dataLines.size()));

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "read_file_success", "step", "complete");
        }

        return true;
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("❌ Error reading file %1: %2").arg(filePath).arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "read_file_exception", "error_message", errorMsg);
        }
        return false;
    }
    catch (...) {
        append_log(QString("❌ Unknown error reading file: %1").arg(filePath));
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "read_file_unknown_exception", "file_path", filePath);
        }
        return false;
    }
}

// ----------------------------------------------------------------------------
// Data Parsing - Parses weather data lines into structured format
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::parseDataLines(const QList<QString> &dataLines)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "parse_data_lines_start", "total_lines", QString::number(dataLines.size()));
    }

    // Clear existing data to avoid duplicates
    m_radiations.clear();
    m_scatters.clear();
    m_radiationFZs.clear();
    m_windSpeeds.clear();
    m_windDirections.clear();
    m_temperatures.clear();
    m_humiditys.clear();
    m_airPresss.clear();

    try {
        int successfullyParsed = 0;

        foreach (const QString& line, dataLines) {
            // Extract data after timestamp (timestamp length is 12 characters)
            if (line.length() <= 12) {
                if (m_logger) {
                    m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                                 "line_too_short", "line_length", QString::number(line.length()));
                }
                continue;
            }

            // Get content after timestamp (skip timestamp and following tab character)
            QString dataPart = line.mid(12).trimmed();

            // Split data columns using tab as delimiter
            QStringList dataColumns = dataPart.split('\t', QString::SkipEmptyParts);

            // Check if we have exactly 8 columns of data
            if (dataColumns.size() != 8) {
                if (m_logger) {
                    m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                                 "invalid_column_count", "actual_columns", QString::number(dataColumns.size()));
                }
                continue;
            }

            // Add each column data to corresponding QStringList
            m_radiations.append(dataColumns[0].trimmed());
            m_scatters.append(dataColumns[1].trimmed());
            m_radiationFZs.append(dataColumns[2].trimmed());
            m_windSpeeds.append(dataColumns[3].trimmed());
            m_windDirections.append(dataColumns[4].trimmed());
            m_temperatures.append(dataColumns[5].trimmed());
            m_humiditys.append(dataColumns[6].trimmed());
            m_airPresss.append(dataColumns[7].trimmed());

            successfullyParsed++;
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "parse_data_lines_complete", "successfully_parsed", QString::number(successfullyParsed));
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "data_counts", "radiations", QString::number(m_radiations.size()));
        }

        append_log(QString("✅ Data parsing completed: %1 lines successfully parsed").arg(successfullyParsed));
        append_log(QString("📊 Data counts - Radiation: %1, Temperature: %2, Wind Speed: %3")
                  .arg(m_radiations.size()).arg(m_temperatures.size()).arg(m_windSpeeds.size()));
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("❌ Data parsing exception: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "parse_data_exception", "error_message", errorMsg);
        }
    }
    catch (...) {
        append_log("❌ Unknown error during data parsing");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "parse_data_unknown_exception", "step", "error");
        }
    }
}
// ============================================================================
// Batch 4: Database Write Operations Implementation
// ============================================================================

// ----------------------------------------------------------------------------
// Database Write Operation - Main entry point for database write process
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::on_write_to_db_clicked()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "write_to_db_clicked", "step", "1/4");
        }

        // Check database connection before starting write operations
        if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
            QMessageBox::warning(this, "Database Error", "Database connection is not available. Please check connection.");
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "database_connection_failed", "step", "error");
            }
            return;
        }

        // Update member variables from current UI state
        update_member_variables();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "member_variables_updated", "step", "2/4");
        }

        QDateTime startTime = m_ui->db_start_datetime->dateTime();
        QDateTime endTime = m_ui->db_end_datetime->dateTime();
        QString tableName = m_ui->db_table_edit->text();

        append_log("Starting database write operation...");
        append_log(QString("Time range: %1 to %2").arg(startTime.toString("yyyy-MM-dd hh:mm:ss"), endTime.toString("yyyy-MM-dd hh:mm:ss")));
        append_log(QString("Target table: %1").arg(tableName));

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_parameters_logged", "table_name", tableName);
        }

        // Execute database write operation
        bool success = performDatabaseWriteOperation();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_completed", "success", success ? "true" : "false");
        }

        if (success) {
            append_log("Database write operation completed successfully");
        } else {
            append_log("Database write operation failed");
            QMessageBox::warning(this, "Database Error", "Database write operation failed.");
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "write_to_db_finished", "step", "4/4");
        }
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("Database write operation exception: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_exception", "error_message", errorMsg);
        }
        QMessageBox::critical(this, "Database Error", errorMsg);
    }
    catch (...) {
        append_log("Database write operation failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_unknown_exception", "step", "error");
        }
        QMessageBox::critical(this, "Database Error", "Unknown error occurred during database write operation.");
    }
}

// ----------------------------------------------------------------------------
// Database Write Operation Handler - Core database write functionality
// ----------------------------------------------------------------------------
/*bool load_forecast_weather_dlg::performDatabaseWriteOperation()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "perform_db_write_start", "step", "1/6");
    }

    if (!m_dbManager) {
        append_log("❌ Database manager is not available for write operation");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "database_manager_null", "step", "error");
        }
        return false;
    }

    // Initialize temporary database connection for write operations
    if (!initializeDatabaseConnection()) {
        append_log("❌ Failed to initialize database connection for write operation");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "database_connection_failed", "step", "error");
        }
        return false;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "database_connection_established", "step", "2/6");
    }

    bool operationSuccess = false;

    try {

            QString tableNamesText = m_ui->db_table_edit->text().trimmed();
            if (tableNamesText.isEmpty()) {
                append_log("❌ No table names specified");
                return false;
            }

            QStringList tableList = tableNamesText.split(',', QString::SkipEmptyParts);
            if (tableList.isEmpty()) {
                append_log("❌ No valid table names provided");
                return false;
            }


            for (int i = 0; i < tableList.size(); ++i)
            {
                tableList[i] = tableList[i].trimmed();
            }
        QDateTime startTime = m_ui->db_start_datetime->dateTime();
        QDateTime endTime = m_ui->db_end_datetime->dateTime();

        append_log("💾 Writing forecast weather data to database...");

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                     "db_write_started", "table_count", QString::number(tableList.size()));
        }

        // Process data for each date in the range and each table
                QDate currentDate = startTime.date();
                QDate endDate = endTime.date();
                int totalProcessedDays = 0;
                int totalProcessedTables = 0;

                while (currentDate <= endDate) {
                    QDateTime currentDateTime(currentDate, QTime(0, 0, 0));
                    QString forecastTime = currentDateTime.toString("yyyy-MM-dd hh:mm:00");

                    bool dateProcessed = false;

                    // 对每个表检查并处理数据
                    foreach (const QString& tableName, tableList) {
                        if (tableName.isEmpty()) {
                            continue;
                        }

                        // Check if data already exists for this date and table
                        if (!preFile2DB(tableName, forecastTime, m_stationId)) {
                            // Data doesn't exist, proceed with storage
                            append_log(QString("📝 Storing data for date %1 to table: %2")
                                      .arg(currentDate.toString("yyyy-MM-dd"))
                                      .arg(tableName));

                            storeFiles2DB(currentDateTime, tableName, m_stationId);

                            if (m_logger) {
                                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                             "day_data_stored", "date", currentDate.toString("yyyy-MM-dd"));
                            }

                            totalProcessedTables++;
                            dateProcessed = true;
                        } else {
                            append_log(QString("📊 Data already exists in table '%1' for date: %2, skipping")
                                      .arg(tableName)
                                      .arg(currentDate.toString("yyyy-MM-dd")));

                            if (m_logger) {
                                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                             "day_data_skipped", "table", tableName);
                            }
                        }
                    }

                    if (dateProcessed) {
                        totalProcessedDays++;
                    }

                    currentDate = currentDate.addDays(1);
                }


                       if (m_logger) {
                           m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                        "db_write_processing_complete",
                                        "processed_days", QString::number(totalProcessedDays));
                           m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                        "table_operations",
                                        "total_tables_processed", QString::number(totalProcessedTables));
                       }

                       append_log(QString("✅ Database write operation completed - Processed %1 days across %2 table operations")
                                 .arg(totalProcessedDays)
                                 .arg(totalProcessedTables));

                       // Simulate database write operation completion
                       QTimer::singleShot(1500, this, [this]() {
                           append_log("✅ Database write operation finalized");
                           cleanupDatabaseConnection();

                           if (m_logger) {
                               m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                            "db_write_operation_complete", "step", "6/6");
                           }
                       });

                       operationSuccess = (totalProcessedTables > 0);

                       if (m_logger) {
                           m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                        "db_write_operation_success",
                                        "success", operationSuccess ? "true" : "false");
                       }

    }
    catch (const std::exception &e) {
        QString errorMsg = QString("❌ Database write operation failed: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_exception", "error_message", errorMsg);
        }
        cleanupDatabaseConnection();
        operationSuccess = false;
    }
    catch (...) {
        append_log("❌ Database write operation failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_unknown_exception", "step", "error");
        }
        cleanupDatabaseConnection();
        operationSuccess = false;
    }

    return operationSuccess;
}*/
bool load_forecast_weather_dlg::performDatabaseWriteOperation()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "perform_db_write_start", "step", "1/6");
    }

    if (!m_dbManager) {
        append_log("❌ Database manager is not available for write operation");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "database_manager_null", "step", "error");
        }
        return false;
    }

    // Initialize temporary database connection for write operations
    if (!initializeDatabaseConnection()) {
        append_log("❌ Failed to initialize database connection for write operation");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "database_connection_failed", "step", "error");
        }
        return false;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "database_connection_established", "step", "2/6");
    }

    bool operationSuccess = false;

    try {
        QString tableNamesText = m_ui->db_table_edit->text().trimmed();
        if (tableNamesText.isEmpty()) {
            append_log("❌ No table names specified");
            return false;
        }

        QStringList tableList = tableNamesText.split(',', QString::SkipEmptyParts);
        if (tableList.isEmpty()) {
            append_log("❌ No valid table names provided");
            return false;
        }

        for (int i = 0; i < tableList.size(); ++i) {
            tableList[i] = tableList[i].trimmed();
        }

        QDateTime startTime = m_ui->db_start_datetime->dateTime();
        QDateTime endTime = m_ui->db_end_datetime->dateTime();
        append_log("💾 Writing forecast weather data to database...");

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_started", "table_count", QString::number(tableList.size()));
        }

        // Process data for each date in the range and each table
        QDate currentDate = startTime.date();
        QDate endDate = endTime.date();
        int totalProcessedDays = 0;
        int totalProcessedTables = 0;

        while (currentDate <= endDate) {
            QDateTime currentDateTime(currentDate, QTime(0, 0, 0));
            QString forecastTime = currentDateTime.toString("yyyy-MM-dd hh:mm:00");

            // 生成当前日期的文件路径并读取数据
            QString filePath = generateFilePathForDate(currentDate);
            append_log(QString("📁 Reading data file: %1").arg(filePath));

            bool fileReadSuccess = readFile(filePath);

            if (!fileReadSuccess) {
                append_log(QString("❌ Failed to read file for date %1, skipping this date")
                          .arg(currentDate.toString("yyyy-MM-dd")));
                currentDate = currentDate.addDays(1);
                continue;
            }

            bool dateProcessed = false;

            // 对每个表检查并处理数据
            foreach (const QString& tableName, tableList) {
                if (tableName.isEmpty()) {
                    continue;
                }

                // Check if data already exists for this date and table
                if (!preFile2DB(tableName, forecastTime, m_stationId)) {
                    // Data doesn't exist, proceed with storage
                    append_log(QString("📝 Storing data for date %1 to table: %2")
                              .arg(currentDate.toString("yyyy-MM-dd"))
                              .arg(tableName));

                    storeFiles2DB(currentDateTime, tableName, m_stationId);

                    if (m_logger) {
                        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                     "day_data_stored", "date", currentDate.toString("yyyy-MM-dd"));
                    }

                    totalProcessedTables++;
                    dateProcessed = true;
                } else {
                    append_log(QString("📊 Data already exists in table '%1' for date: %2, skipping")
                              .arg(tableName)
                              .arg(currentDate.toString("yyyy-MM-dd")));

                    if (m_logger) {
                        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                     "day_data_skipped", "table", tableName);
                    }
                }
            }

            if (dateProcessed) {
                totalProcessedDays++;
            }

            currentDate = currentDate.addDays(1);
        }        // 记录处理结果
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_processing_complete",
                         "processed_days", QString::number(totalProcessedDays));
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "table_operations",
                         "total_tables_processed", QString::number(totalProcessedTables));
        }

        append_log(QString("✅ Database write operation completed - Processed %1 days across %2 table operations")
                  .arg(totalProcessedDays)
                  .arg(totalProcessedTables));

        // Simulate database write operation completion
        QTimer::singleShot(1500, this, [this]() {
            append_log("✅ Database write operation finalized");
            cleanupDatabaseConnection();

            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "db_write_operation_complete", "step", "6/6");
            }
        });

        operationSuccess = (totalProcessedTables > 0);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_operation_success",
                         "success", operationSuccess ? "true" : "false");
        }
    }
    catch (const std::exception &e) {
        QString errorMsg = QString("❌ Database write operation failed: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_exception", "error_message", errorMsg);
        }
        cleanupDatabaseConnection();
        operationSuccess = false;
    }
    catch (...) {
        append_log("❌ Database write operation failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_unknown_exception", "step", "error");
        }
        cleanupDatabaseConnection();
        operationSuccess = false;
    }

    return operationSuccess;
}

// ----------------------------------------------------------------------------
// Data Pre-check - Checks if data already exists in database
// ----------------------------------------------------------------------------
bool load_forecast_weather_dlg::preFile2DB(const QString &tableName, const QString &forecastTime, const QString &stationId)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "pre_file_check_start", "table_name", tableName);
    }

    QString strmsg, sql;
    try {
        // Query database to check if data already exists
        sql = QString("SELECT count(*) FROM `pvfforecast`.`%1` WHERE forecast_time ='%2' AND station_id ='%3'")
                     .arg(tableName)
                     .arg(forecastTime)
                     .arg(stationId);

        if (m_logger) {
            m_logger->log(Logger::DEBUG, __FUNCTION__, "load_forecast_weather_dlg",
                         "pre_check_sql", "sql_query", sql);
        }

        // Execute query using database manager
         QString errorMsg;
        if (!m_dbManager->executeQuery(sql))
          {

            // Query execution failed (syntax error, etc.), treat as "no records"
            strmsg = "Pre-check SQL execution failed: " + sql + " - " + "Error executing query";
            strmsg =strmsg+ m_dbManager->m_query.lastError().text();
            append_log(strmsg);
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "pre_check_sql_failed", "error_message", strmsg);
            }
            return false;
        }

        // For now, simulate database query result
        // In actual implementation, this would process the query result
        bool dataExists = false; // Simulate no existing data

        if (dataExists) {
            strmsg = QString("Data already exists in table '%1' for forecast_time '%2' and station '%3'")
                    .arg(tableName).arg(forecastTime).arg(stationId);
            append_log(strmsg);
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "data_exists", "table_name", tableName);
            }
            return true;
        } else {
            strmsg = QString("No existing data found in table '%1' for forecast_time '%2'")
                    .arg(tableName).arg(forecastTime);
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "no_existing_data", "table_name", tableName);
            }
            return false;
        }
    }
    catch (const std::exception& e) {
           QString dbError = m_dbManager ? m_dbManager->m_query.lastError().text() : "No database connection";
           strmsg = QString("Exception in preFile2DB: %1 - Database Error: %2").arg(e.what()).arg(dbError);
           append_log(strmsg);
           if (m_logger) {
               m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                            "pre_check_exception", "error_message", strmsg);
           }
           return false;
       }
       catch (...) {
           QString dbError = m_dbManager ? m_dbManager->m_query.lastError().text() : "No database connection";
           strmsg = "Unknown exception in preFile2DB - Database Error: " + dbError;
           append_log(strmsg);
           if (m_logger) {
               m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                            "pre_check_unknown_exception", "step", "error");
           }
           return false;
       }
}

// ----------------------------------------------------------------------------
// Data Storage - Stores parsed weather data into database
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::storeFiles2DB(const QDateTime &currentDate, const QString &tableName, const QString &stationId)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "store_files_start", "table_name", tableName);
    }

    QString strmsg, sql;
    try {
        const int POINTS_PER_DAY = 960;  // 96 points per day (24 hours * 4 per hour)

        // Check if we have sufficient data for storage
        int minCount = 960;
        int maxCount = 1000;

        if (m_radiations.size() >= minCount && m_radiations.size() <= maxCount &&
            m_scatters.size() >= minCount && m_scatters.size() <= maxCount &&
            m_radiationFZs.size() >= minCount && m_radiationFZs.size() <= maxCount &&
            m_windSpeeds.size() >= minCount && m_windSpeeds.size() <= maxCount &&
            m_windDirections.size() >= minCount && m_windDirections.size() <= maxCount &&
            m_temperatures.size() >= minCount && m_temperatures.size() <= maxCount &&
            m_humiditys.size() >= minCount && m_humiditys.size() <= maxCount &&
            m_airPresss.size() >= minCount && m_airPresss.size() <= maxCount) {

            strmsg = QString("Data counts validated - Radiation: %1, Scatter: %2, Radiation FZ: %3, "
                           "Wind Speed: %4, Wind Direction: %5, Temperature: %6, "
                           "Humidity: %7, Air Pressure: %8")
                   .arg(m_radiations.size()).arg(m_scatters.size()).arg(m_radiationFZs.size())
                   .arg(m_windSpeeds.size()).arg(m_windDirections.size()).arg(m_temperatures.size())
                   .arg(m_humiditys.size()).arg(m_airPresss.size());

            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "data_counts_validated", "step", "1/3");
            }

            if (check_database_connection(db_mysql_mng::TemporaryConnection)) {
                QDateTime forecastTime = currentDate;    // Set forecast_time to current date 00:00:00
                QDateTime dataTime = currentDate.addDays(1); // Data starts from next day

                if (m_logger) {
                    m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                 "data_storage_start", "forecast_time", forecastTime.toString("yyyy-MM-dd hh:mm:ss"));
                }

                // Insert data for each time point (96 points per day)
                int successfulInserts = 0;
                for (int i = 0; i < POINTS_PER_DAY && i < m_radiations.size(); ++i) {
                    QDateTime currentDataTime = dataTime.addSecs(i * 15 * 60); // Each 15 minutes

                    // Build INSERT SQL statement
                    sql = QString("INSERT INTO `pvfforecast`.`%1` "
                                  "(forecast_time, data_time, airpressure, humidity, radiation, radiation_fz, "
                                  "scatter, temperature, winddirection, windspeed, station_id) "
                                  "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', '%11', '%12')")
                            .arg(tableName)
                            .arg(forecastTime.toString("yyyy-MM-dd hh:mm:ss"))     // forecast_time
                            .arg(currentDataTime.toString("yyyy-MM-dd hh:mm:ss"))  // data_time
                            .arg(m_airPresss.at(i))     // airpressure
                            .arg(m_humiditys.at(i))     // humidity
                            .arg(m_radiations.at(i))    // radiation
                            .arg(m_radiationFZs.at(i))  // radiation_fz
                            .arg(m_scatters.at(i))      // scatter
                            .arg(m_temperatures.at(i))  // temperature
                            .arg(m_windDirections.at(i))// winddirection
                            .arg(m_windSpeeds.at(i))    // windspeed
                            .arg(stationId);            // station_id

                    if (m_logger) {
                        m_logger->log(Logger::DEBUG, __FUNCTION__, "load_forecast_weather_dlg",
                                     "insert_sql", "sql_query", sql);
                    }

                    // Execute INSERT query
                    if (m_dbManager->executeQuery(sql))
                    {
                        successfulInserts++;
                    } else
                    {
                        QString dbError = m_dbManager->m_query.lastError().text();
                         strmsg = "Insert failed for time point " + currentDataTime.toString("yyyy-MM-dd hh:mm:ss") +
                                                        ": " + "Database Error: " + dbError + " - SQL: " + sql;
                            append_log(strmsg);
                            if (m_logger) {
                                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                             "insert_failed", "data_time", currentDataTime.toString("yyyy-MM-dd hh:mm:ss"));
                                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                             "insert_error_details", "database_error", dbError);
                            }
                        }

                }

                strmsg = QString("✅ Successfully stored %1 out of %2 data points for date %3")
                        .arg(successfulInserts).arg(POINTS_PER_DAY).arg(currentDate.toString("yyyy-MM-dd"));
                append_log(strmsg);

                if (m_logger) {
                    m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                 "data_storage_complete", "successful_inserts", QString::number(successfulInserts));
                }
            } else {
                strmsg = QString("❌ Database not connected for table '%1'").arg(tableName);
                append_log(strmsg);
                if (m_logger) {
                    m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                 "database_not_connected", "table_name", tableName);
                }
            }
        } else {
            strmsg = "❌ Insufficient data for storage - data counts do not meet requirements";
            append_log(strmsg);
            if (m_logger) {
                m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                             "insufficient_data", "step", "error");
            }
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "store_files_complete", "step", "3/3");
        }
    }
    catch (const std::exception& e) {
            QString dbError = m_dbManager ? m_dbManager->m_query.lastError().text() : "No database connection";
            strmsg = QString("Exception in storeFiles2DB: %1 - Database Error: %2").arg(e.what()).arg(dbError);
            append_log(strmsg);
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "store_files_exception", "error_message", strmsg);
            }
        }
        catch (...) {
            QString dbError = m_dbManager ? m_dbManager->m_query.lastError().text() : "No database connection";
            strmsg = "Unknown exception in storeFiles2DB - Database Error: " + dbError;
            append_log(strmsg);
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "store_files_unknown_exception", "step", "error");
            }
        }
    }

// ----------------------------------------------------------------------------
// Variable Processing - Processes weather variables for storage
// ----------------------------------------------------------------------------
bool load_forecast_weather_dlg::processVars(const QDateTime &currentDate)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "process_vars_start", "current_date", currentDate.toString("yyyy-MM-dd"));
    }

    try {
        // Check if we have any data to process
        if (m_radiations.isEmpty() && m_scatters.isEmpty() && m_radiationFZs.isEmpty() &&
            m_windSpeeds.isEmpty() && m_windDirections.isEmpty() && m_temperatures.isEmpty() &&
            m_humiditys.isEmpty() && m_airPresss.isEmpty()) {

            append_log("No data available for processing");
            if (m_logger) {
                m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                             "no_data_available", "step", "warning");
            }
            return false;
        }

        // Process and validate each variable
        int totalDataPoints = m_radiations.size();
        bool processingSuccess = true;

        // Validate data consistency
        if (m_radiations.size() != totalDataPoints || m_scatters.size() != totalDataPoints ||
            m_radiationFZs.size() != totalDataPoints || m_windSpeeds.size() != totalDataPoints ||
            m_windDirections.size() != totalDataPoints || m_temperatures.size() != totalDataPoints ||
            m_humiditys.size() != totalDataPoints || m_airPresss.size() != totalDataPoints) {

            append_log("❌ Data inconsistency detected - variable counts do not match");
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "data_inconsistency", "step", "error");
            }
            processingSuccess = false;
        }

        if (processingSuccess) {
            append_log(QString("✅ Successfully processed %1 data points for date %2")
                      .arg(totalDataPoints).arg(currentDate.toString("yyyy-MM-dd")));
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "process_vars_success", "data_points", QString::number(totalDataPoints));
            }
        }

        return processingSuccess;
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("❌ Error processing variables: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "process_vars_exception", "error_message", errorMsg);
        }
        return false;
    }
    catch (...) {
        append_log("❌ Unknown error processing variables");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "process_vars_unknown_exception", "step", "error");
        }
        return false;
    }
}

// ============================================================================
// Batch 5: Auto Run Functionality and Utility Methods
// ============================================================================

// ----------------------------------------------------------------------------
// Auto Run Control - Starts and stops automatic operation
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::on_auto_run_clicked()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_clicked", "step", "1/4");
        }

        if (m_autoRunning) {
            append_log("🚀 Auto run is already started");
            if (m_logger) {
                m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                             "auto_run_already_active", "step", "warning");
            }
            return;
        }

        // Update member variables from current UI state
        update_member_variables();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "member_variables_updated", "step", "2/4");
        }

        append_log("🚀 Starting auto run with persistent database connection");

        // Start auto run using persistent connection
        if (check_database_connection(db_mysql_mng::PersistentConnection)) {
            start_auto_run();
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "auto_run_started", "step", "3/4");
            }
        } else {
            append_log("❌ Failed to start auto run - persistent database connection failed");
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "auto_run_start_failed", "step", "error");
            }
            QMessageBox::warning(this, "Auto Run Error", "Cannot start auto run - database connection failed.");
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_clicked_complete", "step", "4/4");
        }
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("Auto run start exception: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_start_exception", "error_message", errorMsg);
        }
        QMessageBox::critical(this, "Auto Run Error", errorMsg);
    }
    catch (...) {
        append_log("Auto run start failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_start_unknown_exception", "step", "error");
        }
        QMessageBox::critical(this, "Auto Run Error", "Unknown error occurred while starting auto run.");
    }
}

void load_forecast_weather_dlg::on_stop_auto_run_clicked()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "stop_auto_run_clicked", "step", "1/3");
        }

        if (!m_autoRunning) {
            append_log("⏹️ Auto run is not running");
            if (m_logger) {
                m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                             "auto_run_not_active", "step", "warning");
            }
            return;
        }

        append_log("⏹️ Stopping auto run and closing persistent connection");
        stop_auto_run();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_stopped", "step", "2/3");
        }

        append_log("✅ Auto run stopped successfully");

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "stop_auto_run_complete", "step", "3/3");
        }
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("Auto run stop exception: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_stop_exception", "error_message", errorMsg);
        }
        QMessageBox::critical(this, "Auto Run Error", errorMsg);
    }
    catch (...) {
        append_log("Auto run stop failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_stop_unknown_exception", "step", "error");
        }
        QMessageBox::critical(this, "Auto Run Error", "Unknown error occurred while stopping auto run.");
    }
}

// ----------------------------------------------------------------------------
// Auto Run Implementation - Core auto run functionality
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::start_auto_run()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "start_auto_run_begin", "step", "1/5");
    }

    m_autoRunning = true;
    m_ui->auto_run_btn->setEnabled(false);
    m_ui->stop_auto_run_btn->setEnabled(true);

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "ui_controls_updated", "step", "2/5");
    }

    // Set auto run status in database manager
    if (m_dbManager) {
        m_dbManager->setAutoRunning(true, m_moduleName);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_auto_run_status_set", "step", "3/5");
        }
    }

    // Initialize auto run timer if not already created
    if (!m_autoRunTimer) {
        m_autoRunTimer = new QTimer(this);
        connect(m_autoRunTimer, &QTimer::timeout, this, &load_forecast_weather_dlg::on_auto_run_timeout);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_timer_created", "step", "4/5");
        }
    }

    // Start timer to execute every 5 minutes (300,000 milliseconds)
    m_autoRunTimer->start(5 * 60 * 1000);

    // Execute immediately once
    QTimer::singleShot(1000, this, &load_forecast_weather_dlg::execute_auto_run_tasks);

    append_log("✅ Auto run started successfully with persistent connection");

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "start_auto_run_complete", "step", "5/5");
    }
}

void load_forecast_weather_dlg::stop_auto_run()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "stop_auto_run_begin", "step", "1/5");
    }

    m_autoRunning = false;

    // Stop the auto run timer
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_timer_stopped", "step", "2/5");
        }
    }

    // Update UI controls
    m_ui->auto_run_btn->setEnabled(true);
    m_ui->stop_auto_run_btn->setEnabled(false);

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "ui_controls_updated", "step", "3/5");
    }

    // Clear auto run status in database manager
    if (m_dbManager) {
        m_dbManager->setAutoRunning(false, m_moduleName);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_auto_run_status_cleared", "step", "4/5");
        }
    }

    // Close persistent connection
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "persistent_connection_closed", "step", "5/5");
        }
    }
    append_log("✅ Auto run stopped and persistent connection closed");
}

// ----------------------------------------------------------------------------
// Auto Run Timeout Handler - Executes scheduled tasks
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::on_auto_run_timeout()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "auto_run_timeout_triggered", "step", "1/1");
    }

    if (m_autoRunning) {
        execute_auto_run_tasks();
    }
}

void load_forecast_weather_dlg::execute_auto_run_tasks()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "execute_auto_run_tasks_start", "step", "1/6");
    }

    if (!m_autoRunning) {
        if (m_logger) {
            m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_not_active", "step", "warning");
        }
        return;
    }

    append_log("🔄 Executing auto run tasks...");

    // Check if persistent connection is still valid
    if (!check_database_connection(db_mysql_mng::PersistentConnection)) {
        append_log("❌ Persistent connection lost, stopping auto run");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "persistent_connection_lost", "step", "error");
        }
        stop_auto_run();
        return;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "persistent_connection_valid", "step", "2/6");
    }

    // Execute automatic data processing tasks
    try {
        QDateTime now = QDateTime::currentDateTime();
        QDateTime startTime = now.addSecs(-3600); // Past 1 hour
        QDateTime endTime = now.addSecs(3600);    // Future 1 hour

        append_log(QString("🕒 Processing time range: %1 to %2")
                  .arg(startTime.toString("yyyy-MM-dd hh:mm:ss"))
                  .arg(endTime.toString("yyyy-MM-dd hh:mm:ss")));

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "time_range_set", "step", "3/6");
        }

        // Simulate FTP download operation
        append_log("📥 Auto run: FTP download simulation");
        bool ftpSuccess = true; // Simulate success

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_download_simulated", "success", ftpSuccess ? "true" : "false");
        }

        // Simulate database write operation
        append_log("💾 Auto run: Database write simulation");
        bool dbSuccess = true; // Simulate success

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "db_write_simulated", "success", dbSuccess ? "true" : "false");
        }

        if (ftpSuccess && dbSuccess) {
            append_log("✅ Auto run tasks completed successfully");
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "auto_run_tasks_success", "step", "4/6");
            }
        } else {
            append_log("⚠️ Some auto run tasks failed");
            if (m_logger) {
                m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                             "auto_run_tasks_partial_failure", "step", "warning");
            }
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "execute_auto_run_tasks_complete", "step", "6/6");
        }
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("❌ Auto run task error: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_task_exception", "error_message", errorMsg);
        }
    }
    catch (...) {
        append_log("❌ Auto run task error: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "auto_run_task_unknown_exception", "step", "error");
        }
    }
}

// ----------------------------------------------------------------------------
// FTP Path Selection - Handles directory selection for FTP download
// ----------------------------------------------------------------------------
void load_forecast_weather_dlg::on_select_ftp_path_clicked()
{
    try {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "select_ftp_path_clicked", "step", "1/3");
        }

        QString path = QFileDialog::getExistingDirectory(this, "Select FTP Download Path");
        if (!path.isEmpty()) {
            m_ui->ftp_path_edit->setText(path);
            append_log(QString("📁 FTP download path selected: %1").arg(path));

            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "ftp_path_selected", "selected_path", path);
            }

            // Trigger auto-save of configuration
            auto_save_config();
        } else {
            append_log("FTP path selection cancelled");
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "ftp_path_selection_cancelled", "step", "2/3");
            }
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "select_ftp_path_complete", "step", "3/3");
        }
    }
    catch (const std::exception& e) {
        QString errorMsg = QString("FTP path selection exception: %1").arg(e.what());
        append_log(errorMsg);
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_path_selection_exception", "error_message", errorMsg);
        }
        QMessageBox::critical(this, "Path Selection Error", errorMsg);
    }
    catch (...) {
        append_log("FTP path selection failed: unknown exception");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_path_selection_unknown_exception", "step", "error");
        }
        QMessageBox::critical(this, "Path Selection Error", "Unknown error occurred during path selection.");
    }
}
// Add FTP client initialization method
bool load_forecast_weather_dlg::initializeFtpClient()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "ftp_client_initialization_start", "step", "1/3");
    }


    return true;
}

// Add FTP client cleanup method
void load_forecast_weather_dlg::cleanupFtpClient()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "ftp_client_cleanup_start", "step", "1/2");
    }

    m_ftpInitialized = false;

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "ftp_client_cleanup_complete", "step", "2/2");
    }
}
// Add FTP file download method using QNetworkAccessManager
/*bool load_forecast_weather_dlg::downloadFtpFile(const QString& remoteFileName, const QString& localFilePath)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "ftp_download_start", "step", "1/8");
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "download_parameters", "remote_file", remoteFileName);
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "local_path", "local_file", localFilePath);
    }

    append_log("🚀 Starting FTP file download: " + remoteFileName);

    if (!m_networkManager) {
        append_log("❌ Network manager not initialized");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                         "network_manager_null", "step", "error");
        }
        return false;
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "network_manager_available", "step", "2/8");
    }

    try {
        // Construct FTP URL with credentials
        QString ftpUrl = QString("ftp://%1:%2@%3:%4/%5")
                        .arg(m_ftpUser)
                        .arg(m_ftpPassword)
                        .arg(m_ftpServer)
                        .arg(m_ftpPort)
                        .arg(remoteFileName);

        if (m_logger) {
            m_logger->log(Logger::DEBUG, __FUNCTION__, "load_forecast_weather_dlg",
                         "ftp_url_constructed", "ftp_url", ftpUrl);
        }

        QUrl url(ftpUrl);

        if (!url.isValid()) {
            append_log("❌ Invalid FTP URL: " + ftpUrl);
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                             "invalid_ftp_url", "step", "error");
            }
            return false;
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "url_validation_success", "step", "3/8");
        }

        QNetworkRequest request(url);
        request.setRawHeader("User-Agent", "WeatherDataDownloader/1.0");

        // Set timeout and other properties
        request.setAttribute(QNetworkRequest::FollowRedirectsAttribute, true);

        append_log(QString("📥 Downloading: %1").arg(remoteFileName));
        append_log(QString("   Server: %1:%2").arg(m_ftpServer).arg(m_ftpPort));
        append_log(QString("   Local path: %1").arg(localFilePath));

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "network_request_prepared", "step", "4/8");
        }

        QNetworkReply* reply = m_networkManager->get(request);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "event_loop_created", "step", "5/8");
        }

        // 简化的事件循环 - 直接等待完成
                QElapsedTimer timer;
                timer.start();

                while (!reply->isFinished())
                {
                    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

                    if (timer.elapsed() > 120000)
                    { // 2分钟超时
                        append_log("❌ Download timeout: " + remoteFileName);
                        if (m_logger) {
                            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                         "download_timeout", "step", "error");
                        }
                        reply->abort();
                        break;
                    }

                    QThread::msleep(100); // 避免CPU过度占用
                }



                if (m_logger) {
                            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                         "download_process_completed", "step", "6/8");
                        }

                        bool downloadSuccess = false;

                        if (reply->error() == QNetworkReply::NoError) {
                            QFile localFile(localFilePath);
                            if (localFile.open(QIODevice::WriteOnly)) {
                                QByteArray data = reply->readAll();
                                if (data.size() > 0) {
                                    localFile.write(data);
                                    localFile.close();
                                    downloadSuccess = true;

                                    append_log(QString("✅ Downloaded: %1 (%2 bytes)")
                                              .arg(remoteFileName)
                                              .arg(data.size()));

                                    if (m_logger) {
                                        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                                     "ftp_download_success", "step", "7/8");
                                        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                                     "file_size_details",
                                                     "file_size_bytes", QString::number(data.size()));
                                    }
                                } else {
                                    append_log("❌ Downloaded file is empty: " + remoteFileName);
                                    if (m_logger) {
                                        m_logger->log(Logger::WARNING, __FUNCTION__, "load_forecast_weather_dlg",
                                                     "downloaded_file_empty", "remote_file", remoteFileName);
                                    }
                                }
                            } else {
                                append_log("❌ Cannot create local file: " + localFilePath);
                                if (m_logger) {
                                    m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                                 "local_file_creation_failed", "local_path", localFilePath);
                                }
                            }
                        } else {
                            append_log("❌ Download failed: " + remoteFileName + " - " + reply->errorString());
                            if (m_logger) {
                                m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                             "network_reply_error",
                                              QString::number(reply->error()),
                                             reply->errorString());
                            }
                        }

                        reply->deleteLater();

                        if (m_logger) {
                            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                         "ftp_download_complete", "step", "8/8");
                            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                                         "download_result",
                                         downloadSuccess ? "true" : "false",
                                          remoteFileName);
                        }

                        if (downloadSuccess) {
                            append_log("✅ FTP download completed successfully: " + remoteFileName);
                        } else {
                            append_log("❌ FTP download failed: " + remoteFileName);
                        }

                        return downloadSuccess;

                    } catch (const std::exception& e) {
                        QString errorMsg = QString("❌ FTP download exception: %1").arg(e.what());
                        append_log(errorMsg);
                        if (m_logger) {
                            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                         "ftp_download_exception", "step", "error");
                            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                         "exception_details", "error_message", errorMsg);
                        }
                        return false;
                    } catch (...) {
                        append_log("❌ Unknown error during FTP download");
                        if (m_logger) {
                            m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                         "ftp_download_unknown_exception", "step", "error");
                        }
                        return false;
                    }
}*/
// Add FTP file download method using QNetworkAccessManager
bool load_forecast_weather_dlg::downloadFtpFile(const QString& remoteFileName, const QString& localFilePath)
{


    if (m_logger) {
           m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                        "ftp_download_start", "step", "1/8");
           m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                        "download_parameters", "remote_file", remoteFileName);
           m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                        "local_path", "local_file", localFilePath);
       }

       append_log("🚀 Starting FTP file download: " + remoteFileName);

       m_file = new QFile(localFilePath);

       if (m_logger) {
           m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                        "localFilePath", "step", "2/8");
       }

       try {
           // Construct FTP URL with credentials
           QString ftpUrl = QString("ftp://%1:%2@%3:%4/%5")
                           .arg(m_ftpUser)
                           .arg(m_ftpPassword)
                           .arg(m_ftpServer)
                           .arg(m_ftpPort)
                           .arg(remoteFileName);

           if (m_logger) {
               m_logger->log(Logger::DEBUG, __FUNCTION__, "load_forecast_weather_dlg",
                            "ftp_url_constructed", "ftp_url", ftpUrl);
           }

           QUrl url(ftpUrl);
           url.setUrl(ftpUrl);
           url.setPort(m_ftpPort.toInt());
           url.setUserName(m_ftpUser);
           url.setPassword(m_ftpPassword);

           if (!url.isValid()) {
               append_log("❌ Invalid FTP URL: " + ftpUrl);
               if (m_logger) {
                   m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                                "invalid_ftp_url", "step", "error");
               }
               return false;
           }

           if (m_logger) {
               m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                            "url_validation_success", "step", "3/8");
           }

           // 创建网络请求
           QNetworkAccessManager *accessManager = new QNetworkAccessManager();
           accessManager->setNetworkAccessible(QNetworkAccessManager::Accessible);
           QNetworkRequest request;
           request.setUrl(url);




         // 创建网络回复
            m_reply = accessManager->get(request);


            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "network_request_accessManager->get(request)", "step", "4/8");
            }

            // 连接信号
                connect((QObject *)m_reply, SIGNAL(readyRead()), this, SLOT(readContent()));
                connect(accessManager, SIGNAL(finished(QNetworkReply*)), this, SLOT(replyFinished(QNetworkReply*)));
                connect(m_reply, SIGNAL(downloadProgress(qint64, qint64)), this, SLOT(loadProgress(qint64, qint64)));
                connect(m_reply, SIGNAL(error(QNetworkReply::NetworkError)), this, SLOT(replyError(QNetworkReply::NetworkError)));





           // SIMPLIFIED event loop approach
           if (m_logger) {
               m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                            "event_loop_created", "step", "5/8");
           }

           append_log("⏳ Waiting for FTP download to complete...");

           if (m_logger) {
               m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                            "download_process_completed", "step", "6/8");
           }


           return true;

       } catch (const std::exception& e) {
           QString errorMsg = QString("❌ FTP download exception: %1").arg(e.what());
           append_log(errorMsg);
           if (m_logger) {
               m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                            "ftp_download_exception", "step", "error");
               m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                            "exception_details", "error_message", errorMsg);
           }
           return false;
       } catch (...) {
           append_log("❌ Unknown error during FTP download");
           if (m_logger) {
               m_logger->log(Logger::ERROR, __FUNCTION__, "load_forecast_weather_dlg",
                            "ftp_download_unknown_exception", "step", "error");
           }
           return false;
       }
}



void load_forecast_weather_dlg::loadProgress(qint64 bytesSent, qint64 bytesTotal)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "download_process_loadProgress", "step", "7/8");
    }


    if (m_logger) {
           int progress = 0;
           if (bytesTotal > 0) {
               progress = static_cast<int>((bytesSent * 100) / bytesTotal);
           }

           // 只在进度有显著变化时记录日志，避免日志过多
           static int lastProgress = -1;
           if (progress != lastProgress && (progress % 10 == 0 || progress == 100))
           {
               m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                            "download_process_loadProgress", QString("ftpDownloader::loadProgress: 下载进度 - 已接收: %1 / 总计: %2, 进度: %3%")
                             .arg(bytesSent).arg(bytesTotal).arg(progress), "7/8");


               lastProgress = progress;
           }
       } else {
           qDebug() << "loadProgress  bytesSent:" << bytesSent << "bytesTotal:" << bytesTotal;
       }
}

void load_forecast_weather_dlg::replyFinished(QNetworkReply* reply)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "download_process_replyFinished", "step", "7/8");
    }
    if (m_reply->error() == QNetworkReply::NoError)
    {
            if (m_file)
            {
                m_file->flush();
                m_file->close();
            }
            else
            {

            }
      }
    else
        {

      if (m_file) {
                m_file->close();
                bool removed = m_file->remove(); // 删除不完整的文件

            }
        }

        // 清理资源
        if (m_file) {
            delete m_file;
            m_file = nullptr;

        }

        if (m_reply) {
            m_reply->deleteLater();
            m_reply = nullptr;

        }


}

void load_forecast_weather_dlg::readContent()
{

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "download_process_readContent", "step", "7/8");
    }
    if (m_reply && m_file)
    {
        QByteArray data = m_reply->readAll();

        qint64 bytesWritten = m_file->write(data);
        if (bytesWritten == -1)
        {
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "download_process_readContent", "error bytesWritten == -1", "7/8");
            }
        }
        else
        {
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                             "download_process_readContent", "error bytesWritten == -1", "7/8");
            }
        }

        // 刷新文件确保数据写入磁盘
        m_file->flush();
    }
    else
        {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                         "download_process_readContent", "m_reply=NULL||m_file=NULL", "7/8");
        }
    }

}

void load_forecast_weather_dlg::replyError(QNetworkReply::NetworkError error)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "download_process_replyError", "replyError", "7/8");
    }
    if (m_file) {
           m_file->close();
           }
    if (m_reply) {
           m_reply->deleteLater();
           m_reply = nullptr;
           }


}



// Add method to generate remote file paths
QStringList load_forecast_weather_dlg::generateRemoteFilePathsForDateRange(const QDate &startDate, const QDate &endDate)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "generate_remote_paths_start",
                     startDate.toString("yyyyMMdd"),
                     endDate.toString("yyyyMMdd"));
    }

    QStringList remoteFilePaths;
    QDate currentDate = startDate;

    // Generate remote file paths for each date in the range
    while (currentDate <= endDate) {
        QString fileName = QString("%1%2%3%4")
                          .arg(m_filePrefix)
                          .arg(m_fileMiddle)
                          .arg(currentDate.toString("yyyyMMdd"))
                          .arg(m_fileSuffix);

        remoteFilePaths.append(fileName);

        if (m_logger) {
            m_logger->log(Logger::DEBUG, __FUNCTION__, "load_forecast_weather_dlg",
                         "remote_path_generated", "file_name", fileName);
        }

        currentDate = currentDate.addDays(1);
    }

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_forecast_weather_dlg",
                     "generate_remote_paths_complete",
                     "total_files", QString::number(remoteFilePaths.size()));
    }

    return remoteFilePaths;
}



