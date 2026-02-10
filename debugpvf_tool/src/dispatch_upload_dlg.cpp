#include "dispatch_upload_dlg.h"
#include "ui_dispatch_upload_dlg.h"
#include "config_manager.h"
#include "db_mysql_mng.h"
#include "db_manager.h"
#include "logger.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>
#include <QTextStream>
#include <QMessageBox>
#include <QCloseEvent>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QSqlQueryModel>

// Part 1: Constructor, destructor and initial configuration
dispatch_upload_dlg::dispatch_upload_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::dispatch_upload_dlg)
    , m_dbManager(nullptr)
    , m_databaseConnected(false)
    , m_autoRunTimer(nullptr)
    , m_autoRunning(false)
    , m_moduleName("dispatch_upload")
    , m_logger(Logger::getInstance())
    , m_tableMeasurePower("measure_power")        // 默认表名
    , m_tableForecastWeather("forecast_weather")     // 默认表名
    , m_tableForecastPower("forecast_power")   // 默认表名
    , m_tableForecastUltraShort("forecast_ultrashortpower")
    , m_stationId("INT")              // 默认电站ID
{
    m_ui->setupUi(this);
    
    // First try to load database configuration from global
    loadInitialDatabaseConfig();
    
    setup_ui();
    setup_connections();
    load_config();
    update_member_variables();
    
    append_log("Dispatch upload system initialization completed");
}

dispatch_upload_dlg::~dispatch_upload_dlg()
{
    // If auto run is still active, stop it first
    if (m_autoRunning) {
        stop_auto_run();
    }
    
    // Close temporary connection
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
    }
    
    // Clean up timer
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
        delete m_autoRunTimer;
    }
    
    delete m_ui;
}

void dispatch_upload_dlg::loadInitialDatabaseConfig()
{
    log_test_step("load_initial_database_config", 3, 1, "start_config_loading", 
                 "dispatch_upload_dlg", "loadInitialDatabaseConfig", 
                 "step", "1/3");
    
    if (!m_dbManager) {
        m_currentDbConfig = db_manager::loadGlobalConfig();
        log_test_step("load_initial_database_config", 3, 3, "load_global_config_fallback", 
                     "dispatch_upload_dlg", "loadGlobalConfig", 
                     "config_host", m_currentDbConfig.host);
    } else {
        m_currentDbConfig = m_dbManager->getConfig();
        log_test_step("load_initial_database_config", 3, 3, "get_config_from_manager", 
                     "dispatch_upload_dlg", "getConfig", 
                     "config_host", m_currentDbConfig.host);
    }
}

void dispatch_upload_dlg::setup_ui()
{
    log_test_step("setup_ui", 6, 1, "start_ui_setup",
                 "dispatch_upload_dlg", "setup_ui",
                 "step", "1/6");

    resize(1200, 900);
    setMinimumSize(1200, 900);

    // Set main splitter ratio (top: 1/5, middle: 3/5, bottom: 1/5)
    setup_splitter_ratios();

    // Initialize datetime controls
    QDateTime now = QDateTime::currentDateTime();
    m_ui->execution_date->setDateTime(now);
    
    // Initialize auto run datetime controls
    m_ui->auto_start_time->setDateTime(now);
    m_ui->auto_end_time->setDateTime(now.addDays(1));

    log_test_step("setup_ui", 6, 3, "initialize_datetime_controls",
                 "dispatch_upload_dlg", "setup_ui",
                 "datetime_controls_initialized", "true");

    // Initialize auto run timer
    m_autoRunTimer = new QTimer(this);
    connect(m_autoRunTimer, &QTimer::timeout, this, &dispatch_upload_dlg::on_auto_run_timeout);

    log_test_step("setup_ui", 6, 5, "initialize_auto_run_timer",
                 "dispatch_upload_dlg", "setup_ui",
                 "auto_run_timer_initialized", "true");

    append_log("Dispatch upload system UI initialization completed");

    log_test_step("setup_ui", 6, 6, "ui_setup_complete",
                 "dispatch_upload_dlg", "setup_ui",
                 "setup_result", "success");
}
void dispatch_upload_dlg::setup_splitter_ratios()
{
    // 只设置主splitter，UI中只有main_splitter
    int total_height = height();
    QList<int> main_sizes;
    main_sizes << total_height / 5 << total_height * 3 / 5 << total_height / 5;
    m_ui->main_splitter->setSizes(main_sizes);
}
/*void dispatch_upload_dlg::setup_splitter_ratios()
{
    // Set main vertical splitter ratio (top: 1/5, middle: 3/5, bottom: 1/5)
    int total_height = height();
    QList<int> main_sizes;
    main_sizes << total_height / 5 << total_height * 3 / 5 << total_height / 5;
    m_ui->main_splitter->setSizes(main_sizes);

    // Set middle horizontal splitter ratio (three equal columns)
    int total_width = width();
    QList<int> middle_sizes;
    middle_sizes << total_width / 3 << total_width / 3 << total_width / 3;
    m_ui->middle_splitter->setSizes(middle_sizes);

    // Set file generation splitter ratio (two equal columns)
    QList<int> file_sizes;
    file_sizes << total_width / 2 << total_width / 2;
    m_ui->file_splitter->setSizes(file_sizes);
}*/


// Part 2: Database configuration management and auto run
void dispatch_upload_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    // Connect database signals
    if (m_dbManager) {
        connect(m_dbManager.get(), &db_mysql_mng::connectionStatusChanged,
                this, &dispatch_upload_dlg::onDatabaseConnectionChanged);
        connect(m_dbManager.get(), &db_mysql_mng::autoRunStatusChanged,
                this, &dispatch_upload_dlg::onAutoRunStatusChanged);
        
        // Update current configuration
        m_currentDbConfig = m_dbManager->getConfig();
    }

    append_log("Database manager injected successfully");
}

void dispatch_upload_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    log_test_step("test_database_config_update", 3, 1, "receive_new_config", 
                 "dispatch_upload_dlg", "updateDatabaseConfig", 
                 "config_received", "true");
    
    append_log("Receiving new database configuration");
    
    // Update local database manager configuration
    if (m_dbManager) {
        m_dbManager->setConfig(newConfig);
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_manager_config", 
                     "dispatch_upload_dlg", "updateDatabaseConfig", 
                     "manager_updated", "true");
        
        // If auto run is in progress, reconnect persistent connection
        if (m_autoRunning) {
            m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
            if (!m_dbManager->connectDB(db_mysql_mng::PersistentConnection)) {
                append_log("Failed to reconnect persistent connection with new configuration");
                stop_auto_run();
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "dispatch_upload_dlg", "updateDatabaseConfig", 
                             "reconnect_result", "failed");
            } else {
                append_log("Persistent connection reconnected with new configuration");
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "dispatch_upload_dlg", "updateDatabaseConfig", 
                             "reconnect_result", "success");
            }
        } else {
            log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                         "dispatch_upload_dlg", "updateDatabaseConfig", 
                         "reconnect_result", "not_needed");
        }
    } else {
        // If no database manager, only update local configuration
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_local_config", 
                     "dispatch_upload_dlg", "updateDatabaseConfig", 
                     "local_config_updated", "true");
        log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                     "dispatch_upload_dlg", "updateDatabaseConfig", 
                     "reconnect_result", "no_manager");
    }
}

void dispatch_upload_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    m_databaseConnected = connected;
    updateDatabaseStatusUI();

    QString connType = (type == db_mysql_mng::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";
    append_log(QString("Database %1 connection %2").arg(connType).arg(status));
    
    // Update operation button status
    if (type == db_mysql_mng::TemporaryConnection) {
        set_operations_enabled(connected);
    }
}

void dispatch_upload_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    // Only care about auto run status changes of other modules (optional)
    if (moduleName != m_moduleName) {
        append_log(QString("Auto run %1 in %2").arg(running ? "started" : "stopped").arg(moduleName));
    }
}

bool dispatch_upload_dlg::initializeDatabaseConnection()
{
    if (!m_dbManager) {
        append_log("❌ Database manager not available");
        return false;
    }

    if (!m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        if (!m_dbManager->connectDB(db_mysql_mng::TemporaryConnection)) {
            append_log("❌ Failed to connect to database");
            return false;
        }
    }

    return true;
}

void dispatch_upload_dlg::cleanupDatabaseConnection()
{
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
    }
}

bool dispatch_upload_dlg::testDatabaseConnection()
{
    if (!m_dbManager) {
        append_log("❌ Database manager not available for testing");
        return false;
    }

    append_log("🔍 Testing database connection...");

    if (m_dbManager->connectDB(db_mysql_mng::TemporaryConnection)) {
        append_log("✅ Database connection test successful");
        return true;
    } else {
        append_log("❌ Database connection test failed");
        return false;
    }
}

void dispatch_upload_dlg::updateDatabaseStatusUI()
{
    QString status = m_databaseConnected ? "✅ Database Connected" : "❌ Database Disconnected";
    // You can update a status label here if needed
}

bool dispatch_upload_dlg::check_database_connection(db_mysql_mng::ConnectionType type)
{
    if (!m_dbManager) {
        append_log("Database manager not initialized");
        return false;
    }
    
    if (!m_dbManager->isConnected(type)) {
        append_log(QString("%1 database connection not available, attempting to connect...")
                  .arg(type == db_mysql_mng::PersistentConnection ? "Persistent" : "Temporary"));
        
        if (!m_dbManager->connectDB(type)) {
            append_log("Database connection failed");
            return false;
        }
    }
    
    return true;
}

void dispatch_upload_dlg::set_operations_enabled(bool enabled)
{
    m_ui->yesterday_capacity_execute->setEnabled(enabled);
    m_ui->weather_24h_execute->setEnabled(enabled);
    m_ui->weather_72h_execute->setEnabled(enabled);
    m_ui->ultrashort_power_execute->setEnabled(enabled);
    m_ui->short_power_execute->setEnabled(enabled);
    m_ui->medium_power_execute->setEnabled(enabled);

    m_ui->start_auto_run_btn->setEnabled(enabled);
}





void dispatch_upload_dlg::auto_save_config()
{
    static QTimer* auto_save_timer = nullptr;
    if (!auto_save_timer) {
        auto_save_timer = new QTimer(this);
        auto_save_timer->setSingleShot(true);
        connect(auto_save_timer, &QTimer::timeout, this, &dispatch_upload_dlg::save_config);
    }
    
    // Restart timer, auto save after 2 seconds of inactivity
    auto_save_timer->start(2000);
}

void dispatch_upload_dlg::on_save_config_clicked()
{
    update_member_variables();
    save_config();
    append_log("Configuration saved successfully");
}

void dispatch_upload_dlg::on_load_config_clicked()
{
    load_config();
    update_member_variables();
    append_log("Configuration loaded successfully");
}

void dispatch_upload_dlg::on_save_config_bottom_clicked()
{
    on_save_config_clicked();
}

void dispatch_upload_dlg::on_load_config_bottom_clicked()
{
    on_load_config_clicked();
}

void dispatch_upload_dlg::on_test_connection_btn_clicked()
{
    append_log("🔍 Testing connection to dispatch center...");
  //  if (test_connection()) {
    //    append_log("✅ Connection test successful");
    //} else {
      //  append_log("❌ Connection test failed");
    //}
}



// Part 5: Auto run and control change handling
void dispatch_upload_dlg::on_auto_run_clicked()
{
    log_test_step("test_button_auto_run", 5, 1, "button_clicked", 
                 "dispatch_upload_dlg", "on_auto_run_clicked", 
                 "button_name", "auto_run_btn");
    
    if (m_autoRunning) {
        append_log("Auto run is already started");
        log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status", 
                     "dispatch_upload_dlg", "on_auto_run_clicked", 
                     "already_running", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "dispatch_upload_dlg", "on_auto_run_clicked", 
                     "final_status", "already_running");
        return;
    }
    
    log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status", 
                 "dispatch_upload_dlg", "on_auto_run_clicked", 
                 "already_running", "false");
    
    update_member_variables();
    log_test_step("test_button_auto_run", 5, 3, "update_variables", 
                 "dispatch_upload_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting auto run with persistent database connection");
    
    // Start auto run using persistent connection
    if (check_database_connection(db_mysql_mng::PersistentConnection)) {
        start_auto_run();
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run", 
                     "dispatch_upload_dlg", "start_auto_run", 
                     "auto_run_started", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "dispatch_upload_dlg", "on_auto_run_clicked", 
                     "final_status", "running");
    } else {
        append_log("Failed to start auto run - persistent database connection failed");
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run", 
                     "dispatch_upload_dlg", "start_auto_run", 
                     "auto_run_started", "false");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "dispatch_upload_dlg", "on_auto_run_clicked", 
                     "final_status", "failed");
    }
}

void dispatch_upload_dlg::on_stop_auto_run_clicked()
{
    log_test_step("test_button_stop_auto_run", 4, 1, "button_clicked", 
                 "dispatch_upload_dlg", "on_stop_auto_run_clicked", 
                 "button_name", "stop_auto_run_btn");
    
    if (!m_autoRunning) {
        append_log("Auto run is not running");
        log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                     "dispatch_upload_dlg", "on_stop_auto_run_clicked", 
                     "currently_running", "false");
        log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                     "dispatch_upload_dlg", "on_stop_auto_run_clicked", 
                     "final_status", "already_stopped");
        return;
    }
    
    log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                 "dispatch_upload_dlg", "on_stop_auto_run_clicked", 
                 "currently_running", "true");
    
    append_log("Stopping auto run and closing persistent connection");
    stop_auto_run();
    
    log_test_step("test_button_stop_auto_run", 4, 3, "stop_auto_run", 
                 "dispatch_upload_dlg", "stop_auto_run", 
                 "auto_run_stopped", "true");
    log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                 "dispatch_upload_dlg", "on_stop_auto_run_clicked", 
                 "final_status", "stopped");
}

void dispatch_upload_dlg::start_auto_run()
{
    m_autoRunning = true;
    m_ui->start_auto_run_btn->setEnabled(true);
    m_ui->stop_auto_run_btn->setEnabled(true);
    
    // Set auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(true, m_moduleName);
    }
    
    // Start timer, execute every 5 minutes
    m_autoRunTimer->start(5 * 60 * 1000);
    
    // Execute immediately once
    QTimer::singleShot(1000, this, &dispatch_upload_dlg::execute_auto_run_tasks);
    
    append_log("Auto run started successfully with persistent connection");
}

void dispatch_upload_dlg::stop_auto_run()
{
    m_autoRunning = false;
    
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
    }

    m_ui->start_auto_run_btn->setEnabled(true);
    m_ui->stop_auto_run_btn->setEnabled(false);
    
    // Clear auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(false, m_moduleName);
    }
    
    // Close persistent connection
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
    }
    
    append_log("Auto run stopped and persistent connection closed");
}

void dispatch_upload_dlg::on_auto_run_timeout()
{
    if (m_autoRunning) {
        execute_auto_run_tasks();
    }
}

void dispatch_upload_dlg::execute_auto_run_tasks()
{
    if (!m_autoRunning) return;
    
    append_log("Executing auto run tasks...");
    
    // Check if persistent connection is still valid
    if (!check_database_connection(db_mysql_mng::PersistentConnection)) {
        append_log("Persistent connection lost, stopping auto run");
        stop_auto_run();
        return;
    }
    
    // Execute automatic file generation tasks based on current time
    try {
        QDateTime now = QDateTime::currentDateTime();
        QDate execution_date = now.date();
        
        // Check each file type and generate if it's time
        QTime current_time = now.time();
        
        // Yesterday capacity (8:00)
        if (current_time >= QTime(7, 59) && current_time <= QTime(8, 1)) {
            QString output_dir = m_ui->yesterday_capacity_dir->text();
            if (!output_dir.isEmpty()) {
                generate_yesterday_capacity_file(output_dir, now);
            }
        }
        
        // Weather 24h (9:00)
        if (current_time >= QTime(8, 59) && current_time <= QTime(9, 1)) {
            QString output_dir = m_ui->weather_24h_dir->text();
            if (!output_dir.isEmpty()) {
                generate_weather_24h_file(output_dir, now);
            }
        }
        
        // Weather 72h (10:00)
        if (current_time >= QTime(9, 59) && current_time <= QTime(10, 1)) {
            QString output_dir = m_ui->weather_72h_dir->text();
            if (!output_dir.isEmpty()) {
                generate_weather_72h_file(output_dir, now);
            }
        }
        
        // Ultra-short power (11:00)
        if (current_time >= QTime(10, 59) && current_time <= QTime(11, 1)) {
            QString output_dir = m_ui->ultrashort_power_dir->text();
            if (!output_dir.isEmpty()) {
                generate_ultrashort_power_file(output_dir, now);
            }
        }
        
        // Short power (14:00 and 16:00)
        if ((current_time >= QTime(13, 59) && current_time <= QTime(14, 1)) ||
            (current_time >= QTime(15, 59) && current_time <= QTime(16, 1))) {
            QString output_dir = m_ui->short_power_dir->text();
            if (!output_dir.isEmpty()) {
                generate_short_power_file(output_dir, now, now.addSecs(7200)); // 2 hours later
            }
        }
        
        // Medium power (9:30 and 15:30)
        if ((current_time >= QTime(9, 29) && current_time <= QTime(9, 31)) ||
            (current_time >= QTime(15, 29) && current_time <= QTime(15, 31))) {
            QString output_dir = m_ui->medium_power_dir->text();
            if (!output_dir.isEmpty()) {
                generate_medium_power_file(output_dir, now, now.addSecs(21600)); // 6 hours later
            }
        }
        
        append_log("Auto run tasks completed successfully");
        
    } catch (const std::exception& e) {
        append_log(QString("Auto run task error: %1").arg(e.what()));
    }
}

// Date/time change handlers
void dispatch_upload_dlg::on_execution_date_changed(const QDateTime &datetime)
{
    m_execution_date = datetime.toString("yyyy-MM-dd");
    append_log(QString("Execution date updated: %1").arg(m_execution_date));
    auto_save_config();
}

void dispatch_upload_dlg::on_auto_run_start_datetime_changed(const QDateTime &datetime)
{
    m_auto_run_start_datetime = datetime.toString("yyyy-MM-dd HH:mm:ss");
    append_log(QString("Auto run start time updated: %1").arg(m_auto_run_start_datetime));
    auto_save_config();
}

void dispatch_upload_dlg::on_auto_run_end_datetime_changed(const QDateTime &datetime)
{
    m_auto_run_end_datetime = datetime.toString("yyyy-MM-dd HH:mm:ss");
    append_log(QString("Auto run end time updated: %1").arg(m_auto_run_end_datetime));
    auto_save_config();
}

// File generation time change handlers
void dispatch_upload_dlg::on_yesterday_capacity_time_changed(const QDateTime &datetime)
{
    m_yesterday_capacity_time = datetime.toString("HH:mm:ss");
    append_log(QString("Yesterday capacity generation time updated: %1").arg(m_yesterday_capacity_time));
    auto_save_config();
}

void dispatch_upload_dlg::on_weather_24h_time_changed(const QDateTime &datetime)
{
    m_weather_24h_time = datetime.toString("HH:mm:ss");
    append_log(QString("24h weather forecast generation time updated: %1").arg(m_weather_24h_time));
    auto_save_config();
}

void dispatch_upload_dlg::on_weather_72h_time_changed(const QDateTime &datetime)
{
    m_weather_72h_time = datetime.toString("HH:mm:ss");
    append_log(QString("72h weather forecast generation time updated: %1").arg(m_weather_72h_time));
    auto_save_config();
}

void dispatch_upload_dlg::on_ultrashort_power_time_changed(const QDateTime &datetime)
{
    m_ultrashort_power_time = datetime.toString("HH:mm:ss");
    append_log(QString("Ultra-short term power forecast generation time updated: %1").arg(m_ultrashort_power_time));
    auto_save_config();
}

void dispatch_upload_dlg::on_short_power_time1_changed(const QDateTime &datetime)
{
    m_short_power_time1 = datetime.toString("HH:mm:ss");
    append_log(QString("Short term power forecast generation time 1 updated: %1").arg(m_short_power_time1));
    auto_save_config();
}

void dispatch_upload_dlg::on_short_power_time2_changed(const QDateTime &datetime)
{
    m_short_power_time2 = datetime.toString("HH:mm:ss");
    append_log(QString("Short term power forecast generation time 2 updated: %1").arg(m_short_power_time2));
    auto_save_config();
}

void dispatch_upload_dlg::on_medium_power_time1_changed(const QDateTime &datetime)
{
    m_medium_power_time1 = datetime.toString("HH:mm:ss");
    append_log(QString("Medium term power forecast generation time 1 updated: %1").arg(m_medium_power_time1));
    auto_save_config();
}

void dispatch_upload_dlg::on_medium_power_time2_changed(const QDateTime &datetime)
{
    m_medium_power_time2 = datetime.toString("HH:mm:ss");
    append_log(QString("Medium term power forecast generation time 2 updated: %1").arg(m_medium_power_time2));
    auto_save_config();
}

// Directory change handlers
void dispatch_upload_dlg::on_yesterday_capacity_dir_changed()
{
    m_yesterday_capacity_dir = m_ui->yesterday_capacity_dir->text();
    append_log(QString("Yesterday capacity output directory updated: %1").arg(m_yesterday_capacity_dir));
    auto_save_config();
}

void dispatch_upload_dlg::on_weather_24h_dir_changed()
{
    m_weather_24h_dir = m_ui->weather_24h_dir->text();
    append_log(QString("24h weather forecast output directory updated: %1").arg(m_weather_24h_dir));
    auto_save_config();
}

void dispatch_upload_dlg::on_weather_72h_dir_changed()
{
    m_weather_72h_dir = m_ui->weather_72h_dir->text();
    append_log(QString("72h weather forecast output directory updated: %1").arg(m_weather_72h_dir));
    auto_save_config();
}

void dispatch_upload_dlg::on_ultrashort_power_dir_changed()
{
    m_ultrashort_power_dir = m_ui->ultrashort_power_dir->text();
    append_log(QString("Ultra-short term power forecast output directory updated: %1").arg(m_ultrashort_power_dir));
    auto_save_config();
}

void dispatch_upload_dlg::on_short_power_dir_changed()
{
    m_short_power_dir = m_ui->short_power_dir->text();
    append_log(QString("Short term power forecast output directory updated: %1").arg(m_short_power_dir));
    auto_save_config();
}

void dispatch_upload_dlg::on_medium_power_dir_changed()
{
    m_medium_power_dir = m_ui->medium_power_dir->text();
    append_log(QString("Medium term power forecast output directory updated: %1").arg(m_medium_power_dir));
    auto_save_config();
}

// Dispatch center parameter change handlers
void dispatch_upload_dlg::on_center_name_changed()
{
    m_center_name = m_ui->center_name->text();
    append_log(QString("Center name updated: %1").arg(m_center_name));
    auto_save_config();
}

void dispatch_upload_dlg::on_center_code_changed()
{
    m_center_code = m_ui->center_code->text();
    append_log(QString("Center code updated: %1").arg(m_center_code));
    auto_save_config();
}

void dispatch_upload_dlg::on_upload_protocol_changed()
{
    m_upload_protocol = m_ui->upload_protocol->text();
    append_log(QString("Upload protocol updated: %1").arg(m_upload_protocol));
    auto_save_config();
}

void dispatch_upload_dlg::on_server_address_changed()
{
    m_server_address = m_ui->server_address->text();
    append_log(QString("Server address updated: %1").arg(m_server_address));
    auto_save_config();
}

void dispatch_upload_dlg::on_server_port_changed()
{
    m_server_port = m_ui->server_port->text();
    append_log(QString("Server port updated: %1").arg(m_server_port));
    auto_save_config();
}

void dispatch_upload_dlg::on_username_changed()
{
    m_username = m_ui->username->text();
    append_log(QString("Username updated: %1").arg(m_username));
    auto_save_config();
}

void dispatch_upload_dlg::on_password_changed()
{
    m_password = m_ui->password->text();
    append_log("Password updated");
    auto_save_config();
}

void dispatch_upload_dlg::on_remote_path_changed()
{
    m_remote_path = m_ui->remote_path->text();
    append_log(QString("Remote path updated: %1").arg(m_remote_path));
    auto_save_config();
}

void dispatch_upload_dlg::on_retry_count_changed()
{
    m_retry_count = m_ui->retry_count->text();
    append_log(QString("Retry count updated: %1").arg(m_retry_count));
    auto_save_config();
}

void dispatch_upload_dlg::on_timeout_changed()
{
    m_timeout = m_ui->timeout->text();
    append_log(QString("Timeout updated: %1").arg(m_timeout));
    auto_save_config();
}

// Database operation methods
bool dispatch_upload_dlg::saveUploadConfigToDatabase()
{
    if (!initializeDatabaseConnection()) {
        return false;
    }

    try {
        bool success = true;

        // Here you can implement database saving logic
        // For example:
        // QString query = "REPLACE INTO upload_config (config_key, config_value, config_group) VALUES (?, ?, ?)";
        // success = success && m_dbManager->executeQuery(query, {"execution_date", m_execution_date, "general"});
        // success = success && m_dbManager->executeQuery(query, {"yesterday_capacity_dir", m_yesterday_capacity_dir, "file_generation"});
        // etc.

        if (success) {
            append_log("Configuration saved to database successfully");
            logUploadOperation("save_config", "success");
            return true;
        } else {
            append_log("Failed to save configuration to database");
            logUploadOperation("save_config", "failed", "Database save error");
            return false;
        }
    }
    catch (const std::exception& e) {
        append_log(QString("Database error while saving config: %1").arg(e.what()));
        logUploadOperation("save_config", "failed", QString("Error: %1").arg(e.what()));
        return false;
    }
}

bool dispatch_upload_dlg::loadUploadConfigFromDatabase()
{
    if (!initializeDatabaseConnection()) {
        return false;
    }

    try {
        bool success = true;

        // Here you can implement database loading logic
        // For example:
        // QString value = m_dbManager->getValue("SELECT config_value FROM upload_config WHERE config_key = 'execution_date' AND config_group = 'general'");
        // if (!value.isEmpty()) {
        //     QDateTime dt = QDateTime::fromString(value, "yyyy-MM-dd");
        //     if (dt.isValid()) m_ui->execution_date->setDateTime(dt);
        // }
        // etc.

        if (success) {
            logUploadOperation("load_config", "success");
        } else {
            logUploadOperation("load_config", "failed", "Database load error");
        }

        return success;
    }
    catch (const std::exception& e) {
        append_log("Error loading upload config from database: " + QString(e.what()));
        logUploadOperation("load_config", "failed", QString("Error: %1").arg(e.what()));
        return false;
    }
}

bool dispatch_upload_dlg::logUploadOperation(const QString &operation, const QString &status, const QString &details)
{
    if (!initializeDatabaseConnection()) {
        return false;
    }

    try {
        // Here you can implement database logging logic
        // For example:
        // QString query = "INSERT INTO upload_logs (operation, status, details, timestamp) VALUES (?, ?, ?, NOW())";
        // return m_dbManager->executeQuery(query, {operation, status, details});
        
        append_log(QString("Operation logged: %1 - %2 - %3").arg(operation, status, details));
        return true;
    }
    catch (const std::exception& e) {
        append_log("Error logging upload operation: " + QString(e.what()));
        return false;
    }
}

bool dispatch_upload_dlg::saveUploadHistory(const QString &file_type, const QString &file_path, const QDateTime &generate_time, bool success)
{
    if (!initializeDatabaseConnection()) {
        return false;
    }

    try {
        // Here you can implement upload history saving logic
        // For example:
        // QString query = "INSERT INTO upload_history (file_type, file_path, generate_time, status, timestamp) VALUES (?, ?, ?, ?, NOW())";
        // QString status = success ? "success" : "failed";
        // return m_dbManager->executeQuery(query, {file_type, file_path, generate_time.toString("yyyy-MM-dd HH:mm:ss"), status});
        
        QString status = success ? "success" : "failed";
        append_log(QString("Upload history saved: %1 - %2 - %3").arg(file_type, file_path, status));
        return true;
    }
    catch (const std::exception& e) {
        append_log("Error saving upload history: " + QString(e.what()));
        return false;
    }
}

// Logging methods
void dispatch_upload_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp).arg(message));
    
    // Also use Logger to record
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "dispatch_upload_dlg", 
                     "append_log_message", "message", message);
    }
}

void dispatch_upload_dlg::log_test_step(const QString& test_name, int total_steps, int current_step, 
                                      const QString& step_name, const QString& class_name,
                                      const QString& function_name, const QString& variable_name,
                                      const QString& variable_value)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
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
    
    // Use Logger class to record
    if (m_logger) {
        m_logger->log(Logger::INFO, function_name, class_name, step_name, variable_name, variable_value);
    }
}


// 备选方案：直接使用 QSqlQuery 执行查询
/*bool dispatch_upload_dlg::executeDatabaseQuery(const QString& query, std::function<void(const QMap<QString, QVariant>&)> processRow)
{
    if (!m_dbManager) {
        append_log("❌ Database manager not available");
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        append_log("❌ Database connection not available");
        return false;
    }

    try {
        // 直接使用 QSqlQuery 执行查询
        QSqlQuery sqlQuery(m_dbManager->m_temporaryDb);
        if (!sqlQuery.exec(query)) {
            append_log("❌ Query execution failed: " + sqlQuery.lastError().text());
            return false;
        }

        int recordCount = 0;
        while (sqlQuery.next()) {
            recordCount++;
            QMap<QString, QVariant> rowData;

            // 获取查询结果的元数据
            QSqlRecord record = sqlQuery.record();
            for (int i = 0; i < record.count(); ++i) {
                QString fieldName = record.fieldName(i);
                QVariant value = sqlQuery.value(i);
                rowData[fieldName] = value;
            }

            processRow(rowData);
        }

        append_log(QString("🔍 Query returned %1 records").arg(recordCount));
        return true;
    }
    catch (const std::exception& e) {
        append_log("❌ Database query error: " + QString(e.what()));
        return false;
    }
}*/
// 添加数值格式化辅助函数
QString dispatch_upload_dlg::formatDoubleValue(const QString& value, int precision)
{
    bool ok;
    double num = value.toDouble(&ok);
    if (ok) {
        return QString::number(num, 'f', precision);
    }
    return "0.00";
}

// 更新 generate_yesterday_capacity_file 函数
/*bool dispatch_upload_dlg::generate_yesterday_capacity_file(const QString &output_dir, const QDateTime &generate_time)
{
    QDir dir(output_dir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
    }

    // 计算昨天的日期
    QDate yesterday_date = generate_time.date().addDays(-1);
    QString filename = QString("%1%2_24Bwind_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(yesterday_date.toString("yyyyMMdd"));
    QString filepath = dir.filePath(filename);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating yesterday capacity file: " + filename);
    append_log(QString("Using table: %1, station: %2").arg(m_tableMeasurePower).arg(m_stationId));

    try {
        // 构建查询语句 - 从 measure_power 表查询昨日开机容量数据
        QString query = QString(
            "SELECT total_kjrl, total_p "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND curtime >= '%3 00:00:00' "
            "AND curtime < '%4 00:00:00' "
            "ORDER BY curtime ASC "
            "LIMIT 96"
        ).arg(m_tableMeasurePower)
         .arg(m_stationId)
         .arg(yesterday_date.toString("yyyy-MM-dd"))
         .arg(generate_time.date().toString("yyyy-MM-dd"));

        QStringList fileContent;

        // 文件头
        fileContent << QString("<WindEnergyPlan::Anhui\tdate='%1'\tcap='20.00'>")
                       .arg(yesterday_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t实际出力值\t开机容量";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row)
        {
            recordCount++;

            QString sequence = QString::number(recordCount);

            // 处理功率值 (total_p 除以 1000)
            QString powerValue = "0.00";
            if (!row["total_p"].isNull()) {
                bool ok;
                double power = row["total_p"].toString().toDouble(&ok);
                if (ok) {
                    powerValue = QString::number(power / 1000.0, 'f', 2);
                }
            }

            // 处理开机容量值
            QString kjrlValue = "0.00";
            if (!row["total_kjrl"].isNull()) {
                bool ok;
                double kjrl = row["total_kjrl"].toString().toDouble(&ok);
                if (ok) {
                    kjrlValue = QString::number(kjrl, 'f', 2);
                }
            }

            // 处理时间格式 (00:15, 00:30, ..., 24:00)
            QString timeStr;
            if (recordCount == 96) {
                timeStr = "24:00:00";
            } else {
                int totalMinutes = (recordCount - 1) * 15;
                int hours = totalMinutes / 60;
                int minutes = totalMinutes % 60;
                timeStr = QString("%1:%2:00")
                             .arg(hours, 2, 10, QLatin1Char('0'))
                             .arg(minutes, 2, 10, QLatin1Char('0'));
            }

            QString line = QString("#%1\t%2\t%3\t%4\t%5")
                              .arg(sequence)
                              .arg("蚌埠.固镇钓鱼台光伏P")
                              .arg(timeStr)
                              .arg(powerValue)
                              .arg(kjrlValue);

            fileContent << line;
        });

        if (!querySuccess) {
            append_log("❌ Failed to query yesterday capacity data");
            return false;
        }

        // 检查数据完整性
        if (recordCount != 96) {
            append_log(QString("⚠️ Data count warning: expected 96 records, got %1").arg(recordCount));
            // 这里可以根据需求决定是否继续生成文件
        }

        // 文件尾
        fileContent << "</WindEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            append_log(QString("✅ Yesterday capacity file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            logUploadOperation("yesterday_capacity", "success", filepath);
            return true;
        } else {
            append_log("❌ Failed to write file: " + filepath);
            logUploadOperation("yesterday_capacity", "failed", "File write error");
            return false;
        }
    }
    catch (const std::exception& e) {
        append_log("❌ Error generating yesterday capacity file: " + QString(e.what()));
        logUploadOperation("yesterday_capacity", "failed", QString("Exception: %1").arg(e.what()));
        return false;
    }
}


// 24小时天气预报文件生成
bool dispatch_upload_dlg::generate_weather_24h_file(const QString &output_dir, const QDateTime &generate_time)
{
    QDir dir(output_dir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
    }

    // 计算预测日期（通常是明天）
    QDate forecast_date = generate_time.date().addDays(1);
    QString filename = QString("%1%2_24nwp_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"));
    QString filepath = dir.filePath(filename);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating 24h weather forecast file: " + filename);
    append_log(QString("Using table: %1").arg(m_tableForecastWeather));

    try {
        // 构建查询语句 - 24小时气象预测数据 (96条记录，15分钟间隔)
        QString query = QString(
            "SELECT IlluminationIntensity, NormalRight, Scatter, Temperature, "
            "InverterTem, Humidity, AirPressure, WindSpeed, WindDirection "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND ForeCastTime >= '%3 00:00:00' "
            "ORDER BY ForeCastTime ASC "
            "LIMIT 96"
        ).arg(m_tableForecastWeather)
         .arg(m_stationId)
         .arg(generate_time.date().toString("yyyy-MM-dd"));

        QStringList fileContent;

        // 文件头
        fileContent << QString("<WindEnergyNwp::Anhui\tdate='%1'\tCoordinates='E117.462091,N33.04134'>")
                       .arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t总辐射\t直接辐射\t散射辐射\t环境温度\t湿度\t气压\t风速\t风向";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;

            QString sequence = QString::number(recordCount);

            // 处理时间格式 (00:15, 00:30, ..., 24:00)
            QString timeStr;
            if (recordCount == 96) {
                timeStr = "24:00:00";
            } else {
                int totalMinutes = (recordCount - 1) * 15;
                int hours = totalMinutes / 60;
                int minutes = totalMinutes % 60;
                timeStr = QString("%1:%2:00")
                             .arg(hours, 2, 10, QLatin1Char('0'))
                             .arg(minutes, 2, 10, QLatin1Char('0'));
            }

            // 提取气象数据
            QString illumination = formatDoubleValue(row["IlluminationIntensity"].toString(), 2);
            QString normalRight = formatDoubleValue(row["NormalRight"].toString(), 2);
            QString scatter = formatDoubleValue(row["Scatter"].toString(), 2);
            QString temperature = formatDoubleValue(row["Temperature"].toString(), 2);
            QString inverterTem = formatDoubleValue(row["InverterTem"].toString(), 2);
            QString humidity = formatDoubleValue(row["Humidity"].toString(), 2);
            QString airPressure = formatDoubleValue(row["AirPressure"].toString(), 2);
            QString windSpeed = formatDoubleValue(row["WindSpeed"].toString(), 1);
            QString windDirection = formatDoubleValue(row["WindDirection"].toString(), 1);

            // 湿度需要除以100（从百分比转换为小数）
            bool ok;
            double humidityValue = humidity.toDouble(&ok);
            if (ok) {
                humidity = QString::number(humidityValue * 0.01, 'f', 2);
            }

            QString line = QString("#%1\t%2\t%3\t%4\t%5\t%6\t%7\t%8\t%9\t%10\t%11")
                              .arg(sequence)
                              .arg("蚌埠.固镇钓鱼台光伏P")
                              .arg(timeStr)
                              .arg(illumination)
                              .arg(normalRight)
                              .arg(scatter)
                              .arg(temperature)
                              .arg(humidity)
                              .arg(airPressure)
                              .arg(windSpeed)
                              .arg(windDirection);

            fileContent << line;
        });

        if (!querySuccess) {
            append_log("❌ Failed to query 24h weather forecast data");
            return false;
        }

        // 检查数据完整性
        if (recordCount != 96) {
            append_log(QString("⚠️ Data count warning: expected 96 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyNwp::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            append_log(QString("✅ 24h weather forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            logUploadOperation("weather_24h", "success", filepath);
            return true;
        } else {
            append_log("❌ Failed to write 24h weather forecast file: " + filepath);
            logUploadOperation("weather_24h", "failed", "File write error");
            return false;
        }
    }
    catch (const std::exception& e) {
        append_log("❌ Error generating 24h weather forecast file: " + QString(e.what()));
        logUploadOperation("weather_24h", "failed", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

// 72小时天气预报文件生成
bool dispatch_upload_dlg::generate_weather_72h_file(const QString &output_dir, const QDateTime &generate_time)
{
    QDir dir(output_dir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
    }

    // 计算预测日期（通常是明天）
    QDate forecast_date = generate_time.date().addDays(1);
    QString filename = QString("%1%2_72nwp_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"));
    QString filepath = dir.filePath(filename);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating 72h weather forecast file: " + filename);
    append_log(QString("Using table: %1").arg(m_tableForecastWeather));

    try {
        // 构建查询语句 - 72小时气象预测数据 (288条记录，15分钟间隔)
        QString query = QString(
            "SELECT IlluminationIntensity, NormalRight, Scatter, Temperature, "
            "InverterTem, Humidity, AirPressure, WindSpeed, WindDirection "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND ForeCastTime >= '%3 00:00:00' "
            "ORDER BY ForeCastTime ASC "
            "LIMIT 288"
        ).arg(m_tableForecastWeather)
         .arg(m_stationId)
         .arg(generate_time.date().toString("yyyy-MM-dd"));

        QStringList fileContent;

        // 文件头
        fileContent << QString("<WindEnergyNwp::Anhui\tdate='%1 00:15:00'\tCoordinates='E117.462091,N33.04134'>")
                       .arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t总辐射\t直接辐射\t散射辐射\t环境温度\t湿度\t气压\t风速\t风向";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;

            QString sequence = QString::number(recordCount);

            // 72小时文件使用简单的序号作为时间
            QString timeStr = sequence;

            // 提取气象数据
            QString illumination = formatDoubleValue(row["IlluminationIntensity"].toString(), 2);
            QString normalRight = formatDoubleValue(row["NormalRight"].toString(), 2);
            QString scatter = formatDoubleValue(row["Scatter"].toString(), 2);
            QString temperature = formatDoubleValue(row["Temperature"].toString(), 2);
            QString inverterTem = formatDoubleValue(row["InverterTem"].toString(), 2);
            QString humidity = formatDoubleValue(row["Humidity"].toString(), 2);
            QString airPressure = formatDoubleValue(row["AirPressure"].toString(), 2);
            QString windSpeed = formatDoubleValue(row["WindSpeed"].toString(), 1);
            QString windDirection = formatDoubleValue(row["WindDirection"].toString(), 1);

            // 湿度需要除以100（从百分比转换为小数）
            bool ok;
            double humidityValue = humidity.toDouble(&ok);
            if (ok) {
                humidity = QString::number(humidityValue * 0.01, 'f', 2);
            }

            QString line = QString("#%1\t%2\t%3\t%4\t%5\t%6\t%7\t%8\t%9\t%10\t%11")
                              .arg(sequence)
                              .arg("蚌埠.固镇钓鱼台光伏P")
                              .arg(timeStr)
                              .arg(illumination)
                              .arg(normalRight)
                              .arg(scatter)
                              .arg(temperature)
                              .arg(humidity)
                              .arg(airPressure)
                              .arg(windSpeed)
                              .arg(windDirection);

            fileContent << line;
        });

        if (!querySuccess) {
            append_log("❌ Failed to query 72h weather forecast data");
            return false;
        }

        // 检查数据完整性
        if (recordCount != 288) {
            append_log(QString("⚠️ Data count warning: expected 288 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyNwp::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            append_log(QString("✅ 72h weather forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            logUploadOperation("weather_72h", "success", filepath);
            return true;
        } else {
            append_log("❌ Failed to write 72h weather forecast file: " + filepath);
            logUploadOperation("weather_72h", "failed", "File write error");
            return false;
        }
    }
    catch (const std::exception& e) {
        append_log("❌ Error generating 72h weather forecast file: " + QString(e.what()));
        logUploadOperation("weather_72h", "failed", QString("Exception: %1").arg(e.what()));
        return false;
    }
}
// 更新超短期功率预测文件生成函数
bool dispatch_upload_dlg::generate_ultrashort_power_file(const QString &output_dir, const QDateTime &generate_time)
{
    QDir dir(output_dir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
    }

    QString filename = QString("%1%2_4Cwind_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(generate_time.toString("yyyyMMddHHmm"));
    QString filepath = dir.filePath(filename);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating ultra-short term power forecast file: " + filename);
    append_log(QString("Using table: %1").arg(m_tableForecastUltraShort));

    try {
        // 计算预测时间（当前时间减去15分钟）
        QDateTime forecast_time = generate_time.addSecs(-15 * 60);

        // 构建查询语句 - 根据新的表结构查询超短期功率预测数据
        QString query = QString(
            "SELECT powervalue "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time = '%3' "
            "AND valuename = 'power' "  // 假设valuename为'power'表示功率值
            "ORDER BY data_time ASC "
            "LIMIT 16"
        ).arg(m_tableForecastUltraShort)
         .arg(m_stationId)
         .arg(forecast_time.toString("yyyy-MM-dd HH:mm:00"));

        QStringList fileContent;

        // 文件头
        fileContent << QString("<WinEnergyPlan::Anhui\tdate='%1'\tcap='20.00'\trunningcap='18.00'>")
                       .arg(generate_time.toString("yyyy-MM-dd HH:mm:00"));
        fileContent << "@顺序\t统一编码\t时间\t上报出力值";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;

            QString sequence = QString::number(recordCount);

            // 处理功率值 (powervalue 除以 1000)
            QString powerValue = "0.00";
            if (!row["powervalue"].isNull()) {
                bool ok;
                double power = row["powervalue"].toString().toDouble(&ok);
                if (ok) {
                    powerValue = QString::number(power / 1000.0, 'f', 2);
                }
            }

            // 超短期文件使用简单的序号作为时间
            QString timeStr = sequence;

            QString line = QString("#%1\t%2\t%3\t%4")
                              .arg(sequence)
                              .arg("蚌埠.固镇钓鱼台光伏P")
                              .arg(timeStr)
                              .arg(powerValue);

            fileContent << line;
        });

        if (!querySuccess) {
            append_log("❌ Failed to query ultra-short term power forecast data");
            return false;
        }

        // 检查数据完整性
        if (recordCount != 16) {
            append_log(QString("❌ Insufficient data: expected 16 records, got %1").arg(recordCount));
            return false;
        }

        // 文件尾
        fileContent << "</WinEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            append_log("✅ Ultra-short term power forecast file generated successfully: " + filepath);
            logUploadOperation("ultrashort_power", "success", filepath);
            return true;
        } else {
            append_log("❌ Failed to write ultra-short term power forecast file: " + filepath);
            logUploadOperation("ultrashort_power", "failed", "File write error");
            return false;
        }
    }
    catch (const std::exception& e) {
        append_log("❌ Error generating ultra-short term power forecast file: " + QString(e.what()));
        logUploadOperation("ultrashort_power", "failed", QString("Exception: %1").arg(e.what()));
        return false;
    }
}
// 短期功率预测文件生成
bool dispatch_upload_dlg::generate_short_power_file(const QString &output_dir, const QDateTime &generate_time1, const QDateTime &generate_time2)
{
    QDir dir(output_dir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
    }

    // 计算预测日期（通常是明天）
    QDate forecast_date = generate_time1.date().addDays(1);

    // 根据时间判断是上午生成还是下午生成
    QString time_suffix = "";
    if (generate_time1.time().hour() >= 12) {
        time_suffix = "_1500";  // 下午生成的文件
    }

    QString filename = QString("%1%2_72wind_%3%4.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"))
                         .arg(time_suffix);
    QString filepath = dir.filePath(filename);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating short term power forecast file: " + filename);
    append_log(QString("Using table: %1").arg(m_tableForecastPower));

    try {
        // 构建查询语句 - 短期功率预测数据 (288条记录，15分钟间隔)
        QString query = QString(
            "SELECT powervalue "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time >= '%3 00:00:00' "
            "AND valuename = 'power' "  // 假设valuename为'power'表示功率值
            "ORDER BY data_time ASC "
            "LIMIT 288"
        ).arg(m_tableForecastPower)
         .arg(m_stationId)
         .arg(generate_time1.date().toString("yyyy-MM-dd"));

        QStringList fileContent;

        // 文件头
        fileContent << QString("<WindEnergyPlan::Anhui\tdate='%1 00:15:00'\tcap='20.00'>")
                       .arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t上报出力值\t停机检修容量";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;

            QString sequence = QString::number(recordCount);

            // 处理功率值 (powervalue 除以 1000)
            QString powerValue = "0.00";
            if (!row["powervalue"].isNull()) {
                bool ok;
                double power = row["powervalue"].toString().toDouble(&ok);
                if (ok) {
                    powerValue = QString::number(power / 1000.0, 'f', 2);
                }
            }

            // 短期文件使用简单的序号作为时间
            QString timeStr = sequence;

            // 停机检修容量固定为0.00
            QString maintenanceCapacity = "0.00";

            QString line = QString("#%1\t%2\t%3\t%4\t%5")
                              .arg(sequence)
                              .arg("蚌埠.固镇钓鱼台光伏P")
                              .arg(timeStr)
                              .arg(powerValue)
                              .arg(maintenanceCapacity);

            fileContent << line;
        });

        if (!querySuccess) {
            append_log("❌ Failed to query short term power forecast data");
            return false;
        }

        // 检查数据完整性
        if (recordCount != 288) {
            append_log(QString("⚠️ Data count warning: expected 288 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            append_log(QString("✅ Short term power forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            logUploadOperation("short_power", "success", filepath);
            return true;
        } else {
            append_log("❌ Failed to write short term power forecast file: " + filepath);
            logUploadOperation("short_power", "failed", "File write error");
            return false;
        }
    }
    catch (const std::exception& e) {
        append_log("❌ Error generating short term power forecast file: " + QString(e.what()));
        logUploadOperation("short_power", "failed", QString("Exception: %1").arg(e.what()));
        return false;
    }
}
// 中期功率预测文件生成
bool dispatch_upload_dlg::generate_medium_power_file(const QString &output_dir, const QDateTime &generate_time1, const QDateTime &generate_time2)
{
    QDir dir(output_dir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
    }

    // 计算预测日期（通常是明天）
    QDate forecast_date = generate_time1.date().addDays(1);

    // 根据时间判断是上午生成还是下午生成
    QString time_suffix = "";
    if (generate_time1.time().hour() >= 12) {
        time_suffix = "_1500";  // 下午生成的文件
    } else {
        time_suffix = "_0900";  // 上午生成的文件
    }

    QString filename = QString("%1%2_240wind_%3%4.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"))
                         .arg(time_suffix);
    QString filepath = dir.filePath(filename);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating medium term power forecast file: " + filename);
    append_log(QString("Using table: %1").arg(m_tableForecastPower));

    try {
        // 构建查询语句 - 中期功率预测数据 (960条记录，15分钟间隔，10天)
        QString query = QString(
            "SELECT powervalue "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time >= '%3 00:00:00' "
            "AND valuename = 'power' "  // 假设valuename为'power'表示功率值
            "ORDER BY data_time ASC "
            "LIMIT 960"
        ).arg(m_tableForecastPower)
         .arg(m_stationId)
         .arg(generate_time1.date().toString("yyyy-MM-dd"));

        QStringList fileContent;

        // 文件头
        fileContent << QString("<WindEnergyPlan::Anhui\tdate='%1 00:15:00'\tcap='20.00'>")
                       .arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t上报出力值\t停机检修容量";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;

            QString sequence = QString::number(recordCount);

            // 处理功率值 (powervalue 除以 1000)
            QString powerValue = "0.00";
            if (!row["powervalue"].isNull()) {
                bool ok;
                double power = row["powervalue"].toString().toDouble(&ok);
                if (ok) {
                    powerValue = QString::number(power / 1000.0, 'f', 2);
                }
            }

            // 中期文件使用简单的序号作为时间
            QString timeStr = sequence;

            // 停机检修容量固定为0.00
            QString maintenanceCapacity = "0.00";

            QString line = QString("#%1\t%2\t%3\t%4\t%5")
                              .arg(sequence)
                              .arg("蚌埠.固镇钓鱼台光伏P")
                              .arg(timeStr)
                              .arg(powerValue)
                              .arg(maintenanceCapacity);

            fileContent << line;
        });

        if (!querySuccess) {
            append_log("❌ Failed to query medium term power forecast data");
            return false;
        }

        // 检查数据完整性
        if (recordCount != 960) {
            append_log(QString("⚠️ Data count warning: expected 960 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            append_log(QString("✅ Medium term power forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            logUploadOperation("medium_power", "success", filepath);
            return true;
        } else {
            append_log("❌ Failed to write medium term power forecast file: " + filepath);
            logUploadOperation("medium_power", "failed", "File write error");
            return false;
        }
    }
    catch (const std::exception& e) {
        append_log("❌ Error generating medium term power forecast file: " + QString(e.what()));
        logUploadOperation("medium_power", "failed", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

*/

// 1. 增强昨日容量文件生成函数日志
bool dispatch_upload_dlg::generate_yesterday_capacity_file(const QString &output_dir, const QDateTime &generate_time)
{
    log_test_step("generate_yesterday_capacity_file", 10, 1, "function_started",
                 "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                 "output_dir", output_dir);

    QDir dir(output_dir);
    if (!dir.exists()) {
        log_test_step("generate_yesterday_capacity_file", 10, 2, "directory_not_exists",
                     "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                     "directory_status", "creating");
        if (!dir.mkpath(".")) {
            log_test_step("generate_yesterday_capacity_file", 10, 3, "directory_creation_failed",
                         "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                         "error", "Failed to create directory");
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
        log_test_step("generate_yesterday_capacity_file", 10, 3, "directory_created",
                     "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                     "directory_status", "created");
    }

    // 计算昨天的日期

    // 使用控件设置的时间，计算15分钟整点
    int minutes = generate_time.time().minute();
    int alignedMinutes = (minutes / 15) * 15;
    QDateTime query_time = QDateTime(generate_time.date(),
                           QTime(generate_time.time().hour(), alignedMinutes, 0));

    QDate yesterday_date = query_time.date().addDays(-1);


    QString filename = QString("%1%2_24Bwind_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(yesterday_date.toString("yyyyMMdd"));
    QString filepath = dir.filePath(filename);

    log_test_step("generate_yesterday_capacity_file", 10, 4, "file_info",
                 "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                 "file_path", filepath);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        log_test_step("generate_yesterday_capacity_file", 10, 5, "file_already_exists",
                     "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                     "file_status", "exists");
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating yesterday capacity file: " + filename);
    log_test_step("generate_yesterday_capacity_file", 10, 5, "file_generation_started",
                 "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                 "table_name", m_tableMeasurePower);

    try {

        // 使用控件设置的时间，计算15分钟整点
                int minutes = generate_time.time().minute();
                int alignedMinutes = (minutes / 15) * 15;
                QDateTime query_time = QDateTime(generate_time.date(),
                                                QTime(generate_time.time().hour(), alignedMinutes, 0));

                // 计算昨天的日期
                QDate yesterday_date = query_time.date().addDays(-1);




        // 构建查询语句
        QString query = QString(
            "SELECT total_kjrl, total_p "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND curtime >= '%3 00:00:00' "
            "AND curtime < '%4 00:00:00' "
            "ORDER BY curtime ASC "
            "LIMIT 96"
        ).arg(m_tableMeasurePower)
         .arg(m_stationId)
         .arg(yesterday_date.toString("yyyy-MM-dd"))
         .arg(query_time.date().toString("yyyy-MM-dd"));

        log_test_step("generate_yesterday_capacity_file", 10, 6, "query_built",
                     "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                     "query_params", QString("table=%1, station=%2, date=%3").arg(m_tableMeasurePower).arg(m_stationId).arg(yesterday_date.toString("yyyy-MM-dd")));

        QStringList fileContent;
        fileContent << QString("<WindEnergyPlan::Anhui\tdate='%1'\tcap='20.00'>").arg(yesterday_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t实际出力值\t开机容量";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;


            QString sequence = QString::number(recordCount);

                   // 处理功率值 (total_p 除以 1000)
                   QString powerValue = "0.00";
                   if (!row["total_p"].isNull()) {
                       bool ok;
                       double power = row["total_p"].toDouble(&ok);
                       if (ok) {
                           powerValue = QString::number(power / 1000.0, 'f', 2);
                       }
                   }

                   // 处理开机容量值
                   QString kjrlValue = "0.00";
                   if (!row["total_kjrl"].isNull()) {
                       bool ok;
                       double kjrl = row["total_kjrl"].toDouble(&ok);
                       if (ok) {
                           kjrlValue = QString::number(kjrl, 'f', 2);
                       }
                   }

                   // 处理时间格式 (00:15, 00:30, ..., 24:00)
                   QString timeStr;
                   if (recordCount == 96) {
                       timeStr = "24:00:00";
                   } else {
                       int totalMinutes = (recordCount - 1) * 15;
                       int hours = totalMinutes / 60;
                       int minutes = totalMinutes % 60;
                       timeStr = QString("%1:%2:00")
                                    .arg(hours, 2, 10, QLatin1Char('0'))
                                    .arg(minutes, 2, 10, QLatin1Char('0'));
                   }

                   QString line = QString("#%1\t%2\t%3\t%4\t%5")
                                     .arg(sequence)
                                     .arg("蚌埠.固镇钓鱼台光伏P")
                                     .arg(timeStr)
                                     .arg(powerValue)
                                     .arg(kjrlValue);

                   fileContent << line;









        });

        if (!querySuccess) {
            log_test_step("generate_yesterday_capacity_file", 10, 7, "query_failed",
                         "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                         "query_result", "failed");
            append_log("❌ Failed to query yesterday capacity data");
            return false;
        }

        log_test_step("generate_yesterday_capacity_file", 10, 7, "query_success",
                     "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                     "records_found", QString::number(recordCount));

        // 检查数据完整性
        if (recordCount != 96) {
            log_test_step("generate_yesterday_capacity_file", 10, 8, "data_incomplete",
                         "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                         "records_expected", "96");
            append_log(QString("⚠️ Data count warning: expected 96 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            log_test_step("generate_yesterday_capacity_file", 10, 9, "file_written",
                         "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                         "file_size", QString::number(fileContent.size()));

            append_log(QString("✅ Yesterday capacity file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            log_test_step("generate_yesterday_capacity_file", 10, 10, "function_completed",
                         "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                         "result", "success");
            return true;
        } else {
            log_test_step("generate_yesterday_capacity_file", 10, 9, "file_write_failed",
                         "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                         "error", "Failed to open file for writing");
            append_log("❌ Failed to write file: " + filepath);
            return false;
        }
    }
    catch (const std::exception& e) {
        log_test_step("generate_yesterday_capacity_file", 10, 8, "exception_occurred",
                     "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                     "exception", QString(e.what()));
        append_log("❌ Error generating yesterday capacity file: " + QString(e.what()));
        return false;
    }
}

// 2. 增强24小时天气预报文件生成函数日志
bool dispatch_upload_dlg::generate_weather_24h_file(const QString &output_dir, const QDateTime &generate_time)
{
    log_test_step("generate_weather_24h_file", 10, 1, "function_started",
                 "dispatch_upload_dlg", "generate_weather_24h_file",
                 "output_dir", output_dir);

    QDir dir(output_dir);
    if (!dir.exists()) {
        log_test_step("generate_weather_24h_file", 10, 2, "directory_not_exists",
                     "dispatch_upload_dlg", "generate_weather_24h_file",
                     "directory_status", "creating");
        if (!dir.mkpath(".")) {
            log_test_step("generate_weather_24h_file", 10, 3, "directory_creation_failed",
                         "dispatch_upload_dlg", "generate_weather_24h_file",
                         "error", "Failed to create directory");
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
        log_test_step("generate_weather_24h_file", 10, 3, "directory_created",
                     "dispatch_upload_dlg", "generate_weather_24h_file",
                     "directory_status", "created");
    }


    // 使用控件设置的时间，计算15分钟整点
           int minutes = generate_time.time().minute();
           int alignedMinutes = (minutes / 15) * 15;
           QDateTime query_time = QDateTime(generate_time.date(),
                                           QTime(generate_time.time().hour(), alignedMinutes, 0));

   // 计算预测日期（通常是明天）
   QDate forecast_date = query_time.date().addDays(1);

    QString filename = QString("%1%2_24nwp_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"));
    QString filepath = dir.filePath(filename);

    log_test_step("generate_weather_24h_file", 10, 4, "file_info",
                 "dispatch_upload_dlg", "generate_weather_24h_file",
                 "file_path", filepath);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        log_test_step("generate_weather_24h_file", 10, 5, "file_already_exists",
                     "dispatch_upload_dlg", "generate_weather_24h_file",
                     "file_status", "exists");
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating 24h weather forecast file: " + filename);
    log_test_step("generate_weather_24h_file", 10, 5, "file_generation_started",
                 "dispatch_upload_dlg", "generate_weather_24h_file",
                 "table_name", m_tableForecastWeather);

    try {
        // 构建查询语句
        QString query = QString(
            "SELECT radiation, radiation, scatter, temperature, "
            "inverter_tem, humidity, airpressure, windspeed, winddirection "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time >= '%3 00:00:00' "
            "ORDER BY forecast_time ASC "
            "LIMIT 96"
        ).arg(m_tableForecastWeather)
         .arg(m_stationId)
         .arg(generate_time.date().toString("yyyy-MM-dd"));

        log_test_step("generate_weather_24h_file", 10, 6, "query_built",
                     "dispatch_upload_dlg", "generate_weather_24h_file",
                     "query_params", QString("table=%1, station=%2").arg(m_tableForecastWeather).arg(m_stationId));

        QStringList fileContent;
        fileContent << QString("<WindEnergyNwp::Anhui\tdate='%1'\tCoordinates='E117.462091,N33.04134'>").arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t总辐射\t直接辐射\t散射辐射\t环境温度\t湿度\t气压\t风速\t风向";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;
            QString sequence = QString::number(recordCount);

                   // 处理时间格式 (00:15, 00:30, ..., 24:00)
                   QString timeStr;
                   if (recordCount == 96) {
                       timeStr = "24:00:00";
                   } else {
                       int totalMinutes = (recordCount - 1) * 15;
                       int hours = totalMinutes / 60;
                       int minutes = totalMinutes % 60;
                       timeStr = QString("%1:%2:00")
                                    .arg(hours, 2, 10, QLatin1Char('0'))
                                    .arg(minutes, 2, 10, QLatin1Char('0'));
                   }

                   // 提取气象数据并格式化
                   QString illumination = formatDoubleValue(row["radiation"].toString(), 2);
                   QString normalRight = formatDoubleValue(row["radiation"].toString(), 2); // 注意：这里两个都是radiation
                   QString scatter = formatDoubleValue(row["scatter"].toString(), 2);
                   QString temperature = formatDoubleValue(row["temperature"].toString(), 2);
                   QString inverterTem = formatDoubleValue(row["inverter_tem"].toString(), 2);
                   QString humidity = formatDoubleValue(row["humidity"].toString(), 2);
                   QString airPressure = formatDoubleValue(row["airpressure"].toString(), 2);
                   QString windSpeed = formatDoubleValue(row["windspeed"].toString(), 1);
                   QString windDirection = formatDoubleValue(row["winddirection"].toString(), 1);


                   // 湿度需要除以100（从百分比转换为小数）
                         bool ok;
                         double humidityValue = humidity.toDouble(&ok);
                         if (ok) {
                             humidity = QString::number(humidityValue * 0.01, 'f', 2);
                         }

                         QString line = QString("#%1\t%2\t%3\t%4\t%5\t%6\t%7\t%8\t%9\t%10\t%11")
                                           .arg(sequence)
                                           .arg("蚌埠.固镇钓鱼台光伏P")
                                           .arg(timeStr)
                                           .arg(illumination)
                                           .arg(normalRight)
                                           .arg(scatter)
                                           .arg(temperature)
                                           .arg(humidity)
                                           .arg(airPressure)
                                           .arg(windSpeed)
                                           .arg(windDirection);

                         fileContent << line;







        });

        if (!querySuccess) {
            log_test_step("generate_weather_24h_file", 10, 7, "query_failed",
                         "dispatch_upload_dlg", "generate_weather_24h_file",
                         "query_result", "failed");
            append_log("❌ Failed to query 24h weather forecast data");
            return false;
        }

        log_test_step("generate_weather_24h_file", 10, 7, "query_success",
                     "dispatch_upload_dlg", "generate_weather_24h_file",
                     "records_found", QString::number(recordCount));

        // 检查数据完整性
        if (recordCount != 96) {
            log_test_step("generate_weather_24h_file", 10, 8, "data_incomplete",
                         "dispatch_upload_dlg", "generate_weather_24h_file",
                         "records_expected", "96");
            append_log(QString("⚠️ Data count warning: expected 96 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyNwp::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            log_test_step("generate_weather_24h_file", 10, 9, "file_written",
                         "dispatch_upload_dlg", "generate_weather_24h_file",
                         "file_size", QString::number(fileContent.size()));

            append_log(QString("✅ 24h weather forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            log_test_step("generate_weather_24h_file", 10, 10, "function_completed",
                         "dispatch_upload_dlg", "generate_weather_24h_file",
                         "result", "success");
            return true;
        } else {
            log_test_step("generate_weather_24h_file", 10, 9, "file_write_failed",
                         "dispatch_upload_dlg", "generate_weather_24h_file",
                         "error", "Failed to open file for writing");
            append_log("❌ Failed to write 24h weather forecast file: " + filepath);
            return false;
        }
    }
    catch (const std::exception& e) {
        log_test_step("generate_weather_24h_file", 10, 8, "exception_occurred",
                     "dispatch_upload_dlg", "generate_weather_24h_file",
                     "exception", QString(e.what()));
        append_log("❌ Error generating 24h weather forecast file: " + QString(e.what()));
        return false;
    }
}

// 3. 增强72小时天气预报文件生成函数日志
bool dispatch_upload_dlg::generate_weather_72h_file(const QString &output_dir, const QDateTime &generate_time)
{
    log_test_step("generate_weather_72h_file", 10, 1, "function_started",
                 "dispatch_upload_dlg", "generate_weather_72h_file",
                 "output_dir", output_dir);

    QDir dir(output_dir);
    if (!dir.exists()) {
        log_test_step("generate_weather_72h_file", 10, 2, "directory_not_exists",
                     "dispatch_upload_dlg", "generate_weather_72h_file",
                     "directory_status", "creating");
        if (!dir.mkpath(".")) {
            log_test_step("generate_weather_72h_file", 10, 3, "directory_creation_failed",
                         "dispatch_upload_dlg", "generate_weather_72h_file",
                         "error", "Failed to create directory");
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
        log_test_step("generate_weather_72h_file", 10, 3, "directory_created",
                     "dispatch_upload_dlg", "generate_weather_72h_file",
                     "directory_status", "created");
    }

    // 计算预测日期（通常是明天）
    int minutes = generate_time.time().minute();
            int alignedMinutes = (minutes / 15) * 15;
            QDateTime query_time = QDateTime(generate_time.date(),
                                            QTime(generate_time.time().hour(), alignedMinutes, 0));

    QDate forecast_date = query_time.date().addDays(1);
    QString filename = QString("%1%2_72nwp_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"));
    QString filepath = dir.filePath(filename);

    log_test_step("generate_weather_72h_file", 10, 4, "file_info",
                 "dispatch_upload_dlg", "generate_weather_72h_file",
                 "file_path", filepath);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        log_test_step("generate_weather_72h_file", 10, 5, "file_already_exists",
                     "dispatch_upload_dlg", "generate_weather_72h_file",
                     "file_status", "exists");
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating 72h weather forecast file: " + filename);
    log_test_step("generate_weather_72h_file", 10, 5, "file_generation_started",
                 "dispatch_upload_dlg", "generate_weather_72h_file",
                 "table_name", m_tableForecastWeather);

    try {

        QString query = QString(
            "SELECT radiation, radiation, scatter, temperature, "
            "inverter_tem, humidity, airpressure, windspeed, winddirection "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time >= '%3 00:00:00' "
            "ORDER BY data_time ASC "
            "LIMIT 288"
        ).arg(m_tableForecastWeather)
         .arg(m_stationId)
         .arg(generate_time.date().toString("yyyy-MM-dd"));

        log_test_step("generate_weather_72h_file", 10, 6, "query_built",
                     "dispatch_upload_dlg", "generate_weather_72h_file",
                     "query_params", QString("table=%1, station=%2").arg(m_tableForecastWeather).arg(m_stationId));

        QStringList fileContent;
        fileContent << QString("<WindEnergyNwp::Anhui\tdate='%1 00:15:00'\tCoordinates='E117.462091,N33.04134'>").arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t总辐射\t直接辐射\t散射辐射\t环境温度\t湿度\t气压\t风速\t风向";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;

            QString sequence = QString::number(recordCount);

                   // 72小时文件使用简单的序号作为时间
                   QString timeStr = sequence;

                   // 提取气象数据并格式化
                   QString illumination = formatDoubleValue(row["radiation"].toString(), 2);
                   QString normalRight = formatDoubleValue(row["radiation"].toString(), 2); // 注意：这里两个都是radiation
                   QString scatter = formatDoubleValue(row["scatter"].toString(), 2);
                   QString temperature = formatDoubleValue(row["temperature"].toString(), 2);
                   QString inverterTem = formatDoubleValue(row["inverter_tem"].toString(), 2);
                   QString humidity = formatDoubleValue(row["humidity"].toString(), 2);
                   QString airPressure = formatDoubleValue(row["airpressure"].toString(), 2);
                   QString windSpeed = formatDoubleValue(row["windspeed"].toString(), 1);
                   QString windDirection = formatDoubleValue(row["winddirection"].toString(), 1);

                   // 湿度需要除以100（从百分比转换为小数）
                   bool ok;
                   double humidityValue = humidity.toDouble(&ok);
                   if (ok) {
                       humidity = QString::number(humidityValue * 0.01, 'f', 2);
                   }

                   QString line = QString("#%1\t%2\t%3\t%4\t%5\t%6\t%7\t%8\t%9\t%10\t%11")
                                     .arg(sequence)
                                     .arg("蚌埠.固镇钓鱼台光伏P")
                                     .arg(timeStr)
                                     .arg(illumination)
                                     .arg(normalRight)
                                     .arg(scatter)
                                     .arg(temperature)
                                     .arg(humidity)
                                     .arg(airPressure)
                                     .arg(windSpeed)
                                     .arg(windDirection);

                   fileContent << line;











        });

        if (!querySuccess) {
            log_test_step("generate_weather_72h_file", 10, 7, "query_failed",
                         "dispatch_upload_dlg", "generate_weather_72h_file",
                         "query_result", "failed");
            append_log("❌ Failed to query 72h weather forecast data");
            return false;
        }

        log_test_step("generate_weather_72h_file", 10, 7, "query_success",
                     "dispatch_upload_dlg", "generate_weather_72h_file",
                     "records_found", QString::number(recordCount));

        // 检查数据完整性
        if (recordCount != 288) {
            log_test_step("generate_weather_72h_file", 10, 8, "data_incomplete",
                         "dispatch_upload_dlg", "generate_weather_72h_file",
                         "records_expected", "288");
            append_log(QString("⚠️ Data count warning: expected 288 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyNwp::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            log_test_step("generate_weather_72h_file", 10, 9, "file_written",
                         "dispatch_upload_dlg", "generate_weather_72h_file",
                         "file_size", QString::number(fileContent.size()));

            append_log(QString("✅ 72h weather forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            log_test_step("generate_weather_72h_file", 10, 10, "function_completed",
                         "dispatch_upload_dlg", "generate_weather_72h_file",
                         "result", "success");
            return true;
        } else {
            log_test_step("generate_weather_72h_file", 10, 9, "file_write_failed",
                         "dispatch_upload_dlg", "generate_weather_72h_file",
                         "error", "Failed to open file for writing");
            append_log("❌ Failed to write 72h weather forecast file: " + filepath);
            return false;
        }
    }
    catch (const std::exception& e) {
        log_test_step("generate_weather_72h_file", 10, 8, "exception_occurred",
                     "dispatch_upload_dlg", "generate_weather_72h_file",
                     "exception", QString(e.what()));
        append_log("❌ Error generating 72h weather forecast file: " + QString(e.what()));
        return false;
    }
}

// 4. 增强超短期功率预测文件生成函数日志
bool dispatch_upload_dlg::generate_ultrashort_power_file(const QString &output_dir, const QDateTime &generate_time)
{
    log_test_step("generate_ultrashort_power_file", 10, 1, "function_started",
                 "dispatch_upload_dlg", "generate_ultrashort_power_file",
                 "output_dir", output_dir);

    QDir dir(output_dir);
    if (!dir.exists()) {
        log_test_step("generate_ultrashort_power_file", 10, 2, "directory_not_exists",
                     "dispatch_upload_dlg", "generate_ultrashort_power_file",
                     "directory_status", "creating");
        if (!dir.mkpath(".")) {
            log_test_step("generate_ultrashort_power_file", 10, 3, "directory_creation_failed",
                         "dispatch_upload_dlg", "generate_ultrashort_power_file",
                         "error", "Failed to create directory");
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
        log_test_step("generate_ultrashort_power_file", 10, 3, "directory_created",
                     "dispatch_upload_dlg", "generate_ultrashort_power_file",
                     "directory_status", "created");
    }

    QString filename = QString("%1%2_4Cwind_%3.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(generate_time.toString("yyyyMMddHHmm"));
    QString filepath = dir.filePath(filename);

    log_test_step("generate_ultrashort_power_file", 10, 4, "file_info",
                 "dispatch_upload_dlg", "generate_ultrashort_power_file",
                 "file_path", filepath);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        log_test_step("generate_ultrashort_power_file", 10, 5, "file_already_exists",
                     "dispatch_upload_dlg", "generate_ultrashort_power_file",
                     "file_status", "exists");
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating ultra-short term power forecast file: " + filename);
    log_test_step("generate_ultrashort_power_file", 10, 5, "file_generation_started",
                 "dispatch_upload_dlg", "generate_ultrashort_power_file",
                 "table_name", m_tableForecastUltraShort);

    try {
        // 计算预测时间（当前时间减去15分钟）
        int minutes = generate_time.time().minute();
                int alignedMinutes = (minutes / 15) * 15;
                QDateTime forecast_time = QDateTime(generate_time.date(),
                                                   QTime(generate_time.time().hour(), alignedMinutes, 0));
      //  QDateTime forecast_time = generate_time.addSecs(-15 * 60);

        // 构建查询语句
        QString query = QString(
            "SELECT powervalue "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time = '%3' "
            "ORDER BY data_time ASC "
            "LIMIT 16"
        ).arg(m_tableForecastUltraShort)
         .arg(m_stationId)
         .arg(forecast_time.toString("yyyy-MM-dd HH:mm:00"));

        log_test_step("generate_ultrashort_power_file", 10, 6, "query_built",
                     "dispatch_upload_dlg", "generate_ultrashort_power_file",
                     "query_params", QString("table=%1, station=%2, forecast_time=%3").arg(m_tableForecastUltraShort).arg(m_stationId).arg(forecast_time.toString("yyyy-MM-dd HH:mm:00")));

        QStringList fileContent;
        fileContent << QString("<WinEnergyPlan::Anhui\tdate='%1'\tcap='20.00'\trunningcap='18.00'>").arg(generate_time.toString("yyyy-MM-dd HH:mm:00"));
        fileContent << "@顺序\t统一编码\t时间\t上报出力值";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;
            QString sequence = QString::number(recordCount);

                   // 处理功率值 (powervalue 除以 1000)
                   QString powerValue = "0.00";
                   if (!row["powervalue"].isNull()) {
                       bool ok;
                       double power = row["powervalue"].toDouble(&ok);
                       if (ok) {
                           powerValue = QString::number(power / 1000.0, 'f', 2);
                       }
                   }

                   // 超短期文件使用简单的序号作为时间
                   QString timeStr = sequence;

                   QString line = QString("#%1\t%2\t%3\t%4")
                                     .arg(sequence)
                                     .arg("蚌埠.固镇钓鱼台光伏P")
                                     .arg(timeStr)
                                     .arg(powerValue);

                   fileContent << line;
        });

        if (!querySuccess) {
            log_test_step("generate_ultrashort_power_file", 10, 7, "query_failed",
                         "dispatch_upload_dlg", "generate_ultrashort_power_file",
                         "query_result", "failed");
            append_log("❌ Failed to query ultra-short term power forecast data");
            return false;
        }

        log_test_step("generate_ultrashort_power_file", 10, 7, "query_success",
                     "dispatch_upload_dlg", "generate_ultrashort_power_file",
                     "records_found", QString::number(recordCount));

        // 检查数据完整性
        if (recordCount != 16) {
            log_test_step("generate_ultrashort_power_file", 10, 8, "data_incomplete",
                         "dispatch_upload_dlg", "generate_ultrashort_power_file",
                         "records_expected", "16");
            append_log(QString("❌ Insufficient data: expected 16 records, got %1").arg(recordCount));
            return false;
        }

        // 文件尾
        fileContent << "</WinEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            log_test_step("generate_ultrashort_power_file", 10, 9, "file_written",
                         "dispatch_upload_dlg", "generate_ultrashort_power_file",
                         "file_size", QString::number(fileContent.size()));

            append_log("✅ Ultra-short term power forecast file generated successfully: " + filepath);
            log_test_step("generate_ultrashort_power_file", 10, 10, "function_completed",
                         "dispatch_upload_dlg", "generate_ultrashort_power_file",
                         "result", "success");
            return true;
        } else {
            log_test_step("generate_ultrashort_power_file", 10, 9, "file_write_failed",
                         "dispatch_upload_dlg", "generate_ultrashort_power_file",
                         "error", "Failed to open file for writing");
            append_log("❌ Failed to write ultra-short term power forecast file: " + filepath);
            return false;
        }
    }
    catch (const std::exception& e) {
        log_test_step("generate_ultrashort_power_file", 10, 8, "exception_occurred",
                     "dispatch_upload_dlg", "generate_ultrashort_power_file",
                     "exception", QString(e.what()));
        append_log("❌ Error generating ultra-short term power forecast file: " + QString(e.what()));
        return false;
    }
}

// 5. 增强短期功率预测文件生成函数日志
bool dispatch_upload_dlg::generate_short_power_file(const QString &output_dir, const QDateTime &generate_time1, const QDateTime &generate_time2)
{
    log_test_step("generate_short_power_file", 10, 1, "function_started",
                 "dispatch_upload_dlg", "generate_short_power_file",
                 "output_dir", output_dir);

    QDir dir(output_dir);
    if (!dir.exists()) {
        log_test_step("generate_short_power_file", 10, 2, "directory_not_exists",
                     "dispatch_upload_dlg", "generate_short_power_file",
                     "directory_status", "creating");
        if (!dir.mkpath(".")) {
            log_test_step("generate_short_power_file", 10, 3, "directory_creation_failed",
                         "dispatch_upload_dlg", "generate_short_power_file",
                         "error", "Failed to create directory");
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
        log_test_step("generate_short_power_file", 10, 3, "directory_created",
                     "dispatch_upload_dlg", "generate_short_power_file",
                     "directory_status", "created");
    }



    // 根据时间判断是上午生成还是下午生成
    QString time_suffix = "";
    if (generate_time1.time().hour() >= 12) {
        time_suffix = "_1500";
    }
    // 使用控件设置的时间，计算15分钟整点
    int minutes = generate_time1.time().minute();
    int alignedMinutes = (minutes / 15) * 15;
    QDateTime query_time = QDateTime(generate_time1.date(),
                                    QTime(generate_time1.time().hour(), alignedMinutes, 0));
    // 计算预测日期（通常是明天）
            QDate forecast_date = query_time.date().addDays(1);


    QString filename = QString("%1%2_72wind_%3%4.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"))
                         .arg(time_suffix);
    QString filepath = dir.filePath(filename);

    log_test_step("generate_short_power_file", 10, 4, "file_info",
                 "dispatch_upload_dlg", "generate_short_power_file",
                 "file_path", filepath);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        log_test_step("generate_short_power_file", 10, 5, "file_already_exists",
                     "dispatch_upload_dlg", "generate_short_power_file",
                     "file_status", "exists");
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating short term power forecast file: " + filename);
    log_test_step("generate_short_power_file", 10, 5, "file_generation_started",
                 "dispatch_upload_dlg", "generate_short_power_file",
                 "table_name", m_tableForecastPower);


    try {
        // 构建查询语句
        QString query = QString(
            "SELECT powervalue "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time >= '%3 00:00:00' "
            "ORDER BY data_time ASC "
            "LIMIT 288"
        ).arg(m_tableForecastPower)
         .arg(m_stationId)
         .arg(generate_time1.date().toString("yyyy-MM-dd"));

        log_test_step("generate_short_power_file", 10, 6, "query_built",
                     "dispatch_upload_dlg", "generate_short_power_file",
                     "query_params", QString("table=%1, station=%2").arg(m_tableForecastPower).arg(m_stationId));

        QStringList fileContent;
        fileContent << QString("<WindEnergyPlan::Anhui\tdate='%1 00:15:00'\tcap='20.00'>").arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t上报出力值\t停机检修容量";

        int recordCount = 0;


              bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
                  recordCount++;

                  QString sequence = QString::number(recordCount);

                  // 处理功率值 (powervalue 除以 1000)
                  QString powerValue = "0.00";
                  if (!row["powervalue"].isNull()) {
                      bool ok;
                      double power = row["powervalue"].toDouble(&ok);
                      if (ok) {
                          powerValue = QString::number(power / 1000.0, 'f', 2);
                      }
                  }

                  // 短期文件使用简单的序号作为时间
                  QString timeStr = sequence;

                  // 停机检修容量固定为0.00
                  QString maintenanceCapacity = "0.00";

                  QString line = QString("#%1\t%2\t%3\t%4\t%5")
                                    .arg(sequence)
                                    .arg("蚌埠.固镇钓鱼台光伏P")
                                    .arg(timeStr)
                                    .arg(powerValue)
                                    .arg(maintenanceCapacity);

                  fileContent << line;
        });

        if (!querySuccess) {
            log_test_step("generate_short_power_file", 10, 7, "query_failed",
                         "dispatch_upload_dlg", "generate_short_power_file",
                         "query_result", "failed");
            append_log("❌ Failed to query short term power forecast data");
            return false;
        }

        log_test_step("generate_short_power_file", 10, 7, "query_success",
                     "dispatch_upload_dlg", "generate_short_power_file",
                     "records_found", QString::number(recordCount));

        // 检查数据完整性
        if (recordCount != 288) {
            log_test_step("generate_short_power_file", 10, 8, "data_incomplete",
                         "dispatch_upload_dlg", "generate_short_power_file",
                         "records_expected", "288");
            append_log(QString("⚠️ Data count warning: expected 288 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            log_test_step("generate_short_power_file", 10, 9, "file_written",
                         "dispatch_upload_dlg", "generate_short_power_file",
                         "file_size", QString::number(fileContent.size()));

            append_log(QString("✅ Short term power forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            log_test_step("generate_short_power_file", 10, 10, "function_completed",
                         "dispatch_upload_dlg", "generate_short_power_file",
                         "result", "success");
            return true;
        } else {
            log_test_step("generate_short_power_file", 10, 9, "file_write_failed",
                         "dispatch_upload_dlg", "generate_short_power_file",
                         "error", "Failed to open file for writing");
            append_log("❌ Failed to write short term power forecast file: " + filepath);
            return false;
        }
    }
    catch (const std::exception& e) {
        log_test_step("generate_short_power_file", 10, 8, "exception_occurred",
                     "dispatch_upload_dlg", "generate_short_power_file",
                     "exception", QString(e.what()));
        append_log("❌ Error generating short term power forecast file: " + QString(e.what()));
        return false;
    }
}

// 6. 增强中期功率预测文件生成函数日志
bool dispatch_upload_dlg::generate_medium_power_file(const QString &output_dir, const QDateTime &generate_time1, const QDateTime &generate_time2)
{
    log_test_step("generate_medium_power_file", 10, 1, "function_started",
                 "dispatch_upload_dlg", "generate_medium_power_file",
                 "output_dir", output_dir);

    QDir dir(output_dir);
    if (!dir.exists()) {
        log_test_step("generate_medium_power_file", 10, 2, "directory_not_exists",
                     "dispatch_upload_dlg", "generate_medium_power_file",
                     "directory_status", "creating");
        if (!dir.mkpath(".")) {
            log_test_step("generate_medium_power_file", 10, 3, "directory_creation_failed",
                         "dispatch_upload_dlg", "generate_medium_power_file",
                         "error", "Failed to create directory");
            append_log("❌ Failed to create directory: " + output_dir);
            return false;
        }
        log_test_step("generate_medium_power_file", 10, 3, "directory_created",
                     "dispatch_upload_dlg", "generate_medium_power_file",
                     "directory_status", "created");
    }

    // 使用控件设置的时间，计算15分钟整点
          int minutes = generate_time1.time().minute();
          int alignedMinutes = (minutes / 15) * 15;
          QDateTime query_time = QDateTime(generate_time1.date(),
                                          QTime(generate_time1.time().hour(), alignedMinutes, 0));

          // 计算预测日期（通常是明天）
          QDate forecast_date = query_time.date().addDays(1);


    // 根据时间判断是上午生成还是下午生成
    QString time_suffix = "";
    if (generate_time1.time().hour() >= 12) {
        time_suffix = "_1500";
    } else {
        time_suffix = "_0900";
    }

    QString filename = QString("%1%2_240wind_%3%4.rb")
                         .arg(PROVINCE_NAME)
                         .arg(POWER_STATION_NAME)
                         .arg(forecast_date.toString("yyyyMMdd"))
                         .arg(time_suffix);
    QString filepath = dir.filePath(filename);

    log_test_step("generate_medium_power_file", 10, 4, "file_info",
                 "dispatch_upload_dlg", "generate_medium_power_file",
                 "file_path", filepath);

    // 检查文件是否已存在
    if (QFile::exists(filepath)) {
        log_test_step("generate_medium_power_file", 10, 5, "file_already_exists",
                     "dispatch_upload_dlg", "generate_medium_power_file",
                     "file_status", "exists");
        append_log("⚠️ File already exists: " + filepath);
        return true;
    }

    append_log("🚀 Generating medium term power forecast file: " + filename);
    log_test_step("generate_medium_power_file", 10, 5, "file_generation_started",
                 "dispatch_upload_dlg", "generate_medium_power_file",
                 "table_name", m_tableForecastPower);

    try {
        // 构建查询语句
        QString query = QString(
            "SELECT powervalue "
            "FROM %1 "
            "WHERE station_id = '%2' "
            "AND forecast_time >= '%3 00:00:00' "
            "ORDER BY data_time ASC "
            "LIMIT 960"
        ).arg(m_tableForecastPower)
         .arg(m_stationId)
         .arg(generate_time1.date().toString("yyyy-MM-dd"));

        log_test_step("generate_medium_power_file", 10, 6, "query_built",
                     "dispatch_upload_dlg", "generate_medium_power_file",
                     "query_params", QString("table=%1, station=%2").arg(m_tableForecastPower).arg(m_stationId));

        QStringList fileContent;
        fileContent << QString("<WindEnergyPlan::Anhui\tdate='%1 00:15:00'\tcap='20.00'>").arg(forecast_date.toString("yyyy-MM-dd"));
        fileContent << "@顺序\t统一编码\t时间\t上报出力值\t停机检修容量";

        int recordCount = 0;
        bool querySuccess = executeDatabaseQuery(query, [&](const QMap<QString, QVariant>& row) {
            recordCount++;
            QString sequence = QString::number(recordCount);

                 // 处理功率值 (powervalue 除以 1000)
                 QString powerValue = "0.00";
                 if (!row["powervalue"].isNull()) {
                     bool ok;
                     double power = row["powervalue"].toDouble(&ok);
                     if (ok) {
                         powerValue = QString::number(power / 1000.0, 'f', 2);
                     }
                 }

                 // 中期文件使用简单的序号作为时间
                 QString timeStr = sequence;

                 // 停机检修容量固定为0.00
                 QString maintenanceCapacity = "0.00";

                 QString line = QString("#%1\t%2\t%3\t%4\t%5")
                                   .arg(sequence)
                                   .arg("蚌埠.固镇钓鱼台光伏P")
                                   .arg(timeStr)
                                   .arg(powerValue)
                                   .arg(maintenanceCapacity);

                 fileContent << line;
        });

        if (!querySuccess) {
            log_test_step("generate_medium_power_file", 10, 7, "query_failed",
                         "dispatch_upload_dlg", "generate_medium_power_file",
                         "query_result", "failed");
            append_log("❌ Failed to query medium term power forecast data");
            return false;
        }

        log_test_step("generate_medium_power_file", 10, 7, "query_success",
                     "dispatch_upload_dlg", "generate_medium_power_file",
                     "records_found", QString::number(recordCount));

        // 检查数据完整性
        if (recordCount != 960) {
            log_test_step("generate_medium_power_file", 10, 8, "data_incomplete",
                         "dispatch_upload_dlg", "generate_medium_power_file",
                         "records_expected", "960");
            append_log(QString("⚠️ Data count warning: expected 960 records, got %1").arg(recordCount));
        }

        // 文件尾
        fileContent << "</WindEnergyPlan::Anhui>";

        // 写入文件
        QFile file(filepath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");

            for (const QString& line : fileContent) {
                out << line << "\n";
            }

            file.close();

            log_test_step("generate_medium_power_file", 10, 9, "file_written",
                         "dispatch_upload_dlg", "generate_medium_power_file",
                         "file_size", QString::number(fileContent.size()));

            append_log(QString("✅ Medium term power forecast file generated successfully: %1 (records: %2)").arg(filepath).arg(recordCount));
            log_test_step("generate_medium_power_file", 10, 10, "function_completed",
                         "dispatch_upload_dlg", "generate_medium_power_file",
                         "result", "success");
            return true;
        } else {
            log_test_step("generate_medium_power_file", 10, 9, "file_write_failed",
                         "dispatch_upload_dlg", "generate_medium_power_file",
                         "error", "Failed to open file for writing");
            append_log("❌ Failed to write medium term power forecast file: " + filepath);
            return false;
        }
    }
    catch (const std::exception& e) {
        log_test_step("generate_medium_power_file", 10, 8, "exception_occurred",
                     "dispatch_upload_dlg", "generate_medium_power_file",
                     "exception", QString(e.what()));
        append_log("❌ Error generating medium term power forecast file: " + QString(e.what()));
        return false;
    }
}




// 在 setup_connections() 函数中添加表名变化的连接
void dispatch_upload_dlg::setup_connections()
{
    log_test_step("setup_connections", 10, 1, "start_connection_setup",
                 "dispatch_upload_dlg", "setup_connections",
                 "step", "1/10");

    // Execution button connections
    connect(m_ui->yesterday_capacity_execute, &QPushButton::clicked, this, &dispatch_upload_dlg::on_yesterday_capacity_execute_clicked);
    connect(m_ui->weather_24h_execute, &QPushButton::clicked, this, &dispatch_upload_dlg::on_weather_24h_execute_clicked);
    connect(m_ui->weather_72h_execute, &QPushButton::clicked, this, &dispatch_upload_dlg::on_weather_72h_execute_clicked);
    connect(m_ui->ultrashort_power_execute, &QPushButton::clicked, this, &dispatch_upload_dlg::on_ultrashort_power_execute_clicked);
    connect(m_ui->short_power_execute, &QPushButton::clicked, this, &dispatch_upload_dlg::on_short_power_execute_clicked);
    connect(m_ui->medium_power_execute, &QPushButton::clicked, this, &dispatch_upload_dlg::on_medium_power_execute_clicked);

    log_test_step("setup_connections", 10, 2, "connect_execution_buttons",
                 "dispatch_upload_dlg", "setup_connections",
                 "execution_buttons_connected", "true");

    // Configuration button connections
    connect(m_ui->test_connection_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_test_connection_btn_clicked);
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_load_config_clicked);

    connect(m_ui->start_auto_run_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_auto_run_clicked);
    connect(m_ui->stop_auto_run_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_stop_auto_run_clicked);
    log_test_step("setup_connections", 10, 3, "connect_config_buttons",
                 "dispatch_upload_dlg", "setup_connections",
                 "config_buttons_connected", "true");

    // Auto run control connections
    connect(m_ui->stop_auto_run_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_stop_auto_run_clicked);

    log_test_step("setup_connections", 10, 4, "connect_auto_run_buttons",
                 "dispatch_upload_dlg", "setup_connections",
                 "auto_run_buttons_connected", "true");

    // Date/time change connections
    connect(m_ui->execution_date, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_execution_date_changed);

    connect(m_ui->auto_start_time, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_auto_run_start_datetime_changed);
    connect(m_ui->auto_end_time, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_auto_run_end_datetime_changed);

    // File generation time change connections
    connect(m_ui->yesterday_capacity_time, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_yesterday_capacity_time_changed);
    connect(m_ui->weather_24h_time, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_weather_24h_time_changed);
    connect(m_ui->weather_72h_time, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_weather_72h_time_changed);
    connect(m_ui->ultrashort_power_time, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_ultrashort_power_time_changed);
    connect(m_ui->short_power_time1, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_short_power_time1_changed);
    connect(m_ui->short_power_time2, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_short_power_time2_changed);
    connect(m_ui->medium_power_time1, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_medium_power_time1_changed);
    connect(m_ui->medium_power_time2, &QDateTimeEdit::dateTimeChanged, this, &dispatch_upload_dlg::on_medium_power_time2_changed);

    log_test_step("setup_connections", 10, 5, "connect_datetime_controls",
                 "dispatch_upload_dlg", "setup_connections",
                 "datetime_controls_connected", "true");

    // Directory change connections
    connect(m_ui->yesterday_capacity_dir, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_yesterday_capacity_dir_changed);
    connect(m_ui->weather_24h_dir, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_weather_24h_dir_changed);
    connect(m_ui->weather_72h_dir, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_weather_72h_dir_changed);
    connect(m_ui->ultrashort_power_dir, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_ultrashort_power_dir_changed);
    connect(m_ui->short_power_dir, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_short_power_dir_changed);
    connect(m_ui->medium_power_dir, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_medium_power_dir_changed);

    log_test_step("setup_connections", 10, 6, "connect_directory_controls",
                 "dispatch_upload_dlg", "setup_connections",
                 "directory_controls_connected", "true");

    // Table name change connections - NEW
    connect(m_ui->yesterday_capacity_table, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_yesterday_capacity_table_changed);
    connect(m_ui->weather_24h_table, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_weather_24h_table_changed);
    connect(m_ui->weather_72h_table, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_weather_72h_table_changed);
    connect(m_ui->ultrashort_power_table, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_ultrashort_power_table_changed);
    connect(m_ui->short_power_table, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_short_power_table_changed);
    connect(m_ui->medium_power_table, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_medium_power_table_changed);

    log_test_step("setup_connections", 10, 7, "connect_table_controls",
                 "dispatch_upload_dlg", "setup_connections",
                 "table_controls_connected", "true");

    // Dispatch center parameter change connections
    connect(m_ui->center_name, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_center_name_changed);
    connect(m_ui->center_code, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_center_code_changed);
    connect(m_ui->upload_protocol, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_upload_protocol_changed);
    connect(m_ui->server_address, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_server_address_changed);
    connect(m_ui->server_port, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_server_port_changed);
    connect(m_ui->username, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_username_changed);
    connect(m_ui->password, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_password_changed);
    connect(m_ui->remote_path, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_remote_path_changed);
    connect(m_ui->retry_count, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_retry_count_changed);
    connect(m_ui->timeout, &QLineEdit::textChanged, this, &dispatch_upload_dlg::on_timeout_changed);
    connect(m_ui->save_all_config_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_save_config_bottom_clicked);
    connect(m_ui->load_all_config_btn, &QPushButton::clicked, this, &dispatch_upload_dlg::on_load_config_bottom_clicked);

    log_test_step("setup_connections", 10, 8, "connect_dispatch_controls",
                 "dispatch_upload_dlg", "setup_connections",
                 "dispatch_controls_connected", "true");

    append_log("All signal-slot connections established successfully");

    log_test_step("setup_connections", 10, 9, "connections_complete",
                 "dispatch_upload_dlg", "setup_connections",
                 "setup_result", "success");
}

// 更新 update_member_variables() 函数
void dispatch_upload_dlg::update_member_variables()
{
    // Update auto run datetime variables
    m_auto_run_start_datetime = m_ui->auto_start_time->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    m_auto_run_end_datetime = m_ui->auto_end_time->dateTime().toString("yyyy-MM-dd HH:mm:ss");

    // Update execution date
    m_execution_date = m_ui->execution_date->dateTime().toString("yyyy-MM-dd");

    // Update file generation time variables
    m_yesterday_capacity_time = m_ui->yesterday_capacity_time->time().toString("HH:mm:ss");
    m_weather_24h_time = m_ui->weather_24h_time->time().toString("HH:mm:ss");
    m_weather_72h_time = m_ui->weather_72h_time->time().toString("HH:mm:ss");
    m_ultrashort_power_time = m_ui->ultrashort_power_time->time().toString("HH:mm:ss");
    m_short_power_time1 = m_ui->short_power_time1->time().toString("HH:mm:ss");
    m_short_power_time2 = m_ui->short_power_time2->time().toString("HH:mm:ss");
    m_medium_power_time1 = m_ui->medium_power_time1->time().toString("HH:mm:ss");
    m_medium_power_time2 = m_ui->medium_power_time2->time().toString("HH:mm:ss");

    // Update directory variables
    m_yesterday_capacity_dir = m_ui->yesterday_capacity_dir->text();
    m_weather_24h_dir = m_ui->weather_24h_dir->text();
    m_weather_72h_dir = m_ui->weather_72h_dir->text();
    m_ultrashort_power_dir = m_ui->ultrashort_power_dir->text();
    m_short_power_dir = m_ui->short_power_dir->text();
    m_medium_power_dir = m_ui->medium_power_dir->text();

    // Update table name variables - NEW
    m_yesterday_capacity_table = m_ui->yesterday_capacity_table->text();
    m_weather_24h_table = m_ui->weather_24h_table->text();
    m_weather_72h_table = m_ui->weather_72h_table->text();
    m_ultrashort_power_table = m_ui->ultrashort_power_table->text();
    m_short_power_table = m_ui->short_power_table->text();
    m_medium_power_table = m_ui->medium_power_table->text();

    // Update dispatch center variables
    m_center_name = m_ui->center_name->text();
    m_center_code = m_ui->center_code->text();
    m_upload_protocol = m_ui->upload_protocol->text();
    m_server_address = m_ui->server_address->text();
    m_server_port = m_ui->server_port->text();
    m_username = m_ui->username->text();
    m_password = m_ui->password->text();
    m_remote_path = m_ui->remote_path->text();
    m_retry_count = m_ui->retry_count->text();
    m_timeout = m_ui->timeout->text();
}
// 表名变化槽函数实现 - NEW
void dispatch_upload_dlg::on_yesterday_capacity_table_changed()
{
    m_yesterday_capacity_table = m_ui->yesterday_capacity_table->text();
    append_log(QString("昨日开机容量数据表名更新: %1").arg(m_yesterday_capacity_table));
    auto_save_config();
}

void dispatch_upload_dlg::on_weather_24h_table_changed()
{
    m_weather_24h_table = m_ui->weather_24h_table->text();
    append_log(QString("24h天气预报数据表名更新: %1").arg(m_weather_24h_table));
    auto_save_config();
}

void dispatch_upload_dlg::on_weather_72h_table_changed()
{
    m_weather_72h_table = m_ui->weather_72h_table->text();
    append_log(QString("72h天气预报数据表名更新: %1").arg(m_weather_72h_table));
    auto_save_config();
}

void dispatch_upload_dlg::on_ultrashort_power_table_changed()
{
    m_ultrashort_power_table = m_ui->ultrashort_power_table->text();
    append_log(QString("超短期功率预测数据表名更新: %1").arg(m_ultrashort_power_table));
    auto_save_config();
}

void dispatch_upload_dlg::on_short_power_table_changed()
{
    m_short_power_table = m_ui->short_power_table->text();
    append_log(QString("短期功率预测数据表名更新: %1").arg(m_short_power_table));
    auto_save_config();
}

void dispatch_upload_dlg::on_medium_power_table_changed()
{
    m_medium_power_table = m_ui->medium_power_table->text();
    append_log(QString("中期功率预测数据表名更新: %1").arg(m_medium_power_table));
    auto_save_config();
}
// 更新 load_config() 函数，添加表名加载
void dispatch_upload_dlg::load_config()
{
    // First try to load from database
    if (loadUploadConfigFromDatabase()) {
        append_log("Configuration loaded from database successfully");
        return;
    }

    // Fallback to file loading
    QString config_file = "D:/QtPrj/debugpvf_tool/config/dispatch_upload_config.json";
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
            append_log("Failed to parse configuration file");
            return;
        }

        QJsonObject config = doc.object();

        // Load auto run datetime parameters
        if (config.contains("auto_run_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_run_start_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->auto_start_time->setDateTime(dt);
        }
        if (config.contains("auto_run_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_run_end_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->auto_end_time->setDateTime(dt);
        }

        // Load execution date
        if (config.contains("execution_date")) {
            QDateTime dt = QDateTime::fromString(config["execution_date"].toString(), "yyyy-MM-dd");
            if (dt.isValid()) m_ui->execution_date->setDateTime(dt);
        }

        // Load file generation configuration - UPDATED with table names
        if (config.contains("yesterday_capacity_time")) {
            QTime time = QTime::fromString(config["yesterday_capacity_time"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->yesterday_capacity_time->setTime(time);
        }
        if (config.contains("yesterday_capacity_dir")) {
            m_ui->yesterday_capacity_dir->setText(config["yesterday_capacity_dir"].toString());
        }
        if (config.contains("yesterday_capacity_table")) {  // NEW
            m_ui->yesterday_capacity_table->setText(config["yesterday_capacity_table"].toString());
        }

        if (config.contains("weather_24h_time")) {
            QTime time = QTime::fromString(config["weather_24h_time"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->weather_24h_time->setTime(time);
        }
        if (config.contains("weather_24h_dir")) {
            m_ui->weather_24h_dir->setText(config["weather_24h_dir"].toString());
        }
        if (config.contains("weather_24h_table")) {  // NEW
            m_ui->weather_24h_table->setText(config["weather_24h_table"].toString());
        }

        if (config.contains("weather_72h_time")) {
            QTime time = QTime::fromString(config["weather_72h_time"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->weather_72h_time->setTime(time);
        }
        if (config.contains("weather_72h_dir")) {
            m_ui->weather_72h_dir->setText(config["weather_72h_dir"].toString());
        }
        if (config.contains("weather_72h_table")) {  // NEW
            m_ui->weather_72h_table->setText(config["weather_72h_table"].toString());
        }

        if (config.contains("ultrashort_power_time")) {
            QTime time = QTime::fromString(config["ultrashort_power_time"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->ultrashort_power_time->setTime(time);
        }
        if (config.contains("ultrashort_power_dir")) {
            m_ui->ultrashort_power_dir->setText(config["ultrashort_power_dir"].toString());
        }
        if (config.contains("ultrashort_power_table")) {  // NEW
            m_ui->ultrashort_power_table->setText(config["ultrashort_power_table"].toString());
        }

        if (config.contains("short_power_time1")) {
            QTime time = QTime::fromString(config["short_power_time1"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->short_power_time1->setTime(time);
        }
        if (config.contains("short_power_time2")) {
            QTime time = QTime::fromString(config["short_power_time2"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->short_power_time2->setTime(time);
        }
        if (config.contains("short_power_dir")) {
            m_ui->short_power_dir->setText(config["short_power_dir"].toString());
        }
        if (config.contains("short_power_table")) {  // NEW
            m_ui->short_power_table->setText(config["short_power_table"].toString());
        }

        if (config.contains("medium_power_time1")) {
            QTime time = QTime::fromString(config["medium_power_time1"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->medium_power_time1->setTime(time);
        }
        if (config.contains("medium_power_time2")) {
            QTime time = QTime::fromString(config["medium_power_time2"].toString(), "HH:mm:ss");
            if (time.isValid()) m_ui->medium_power_time2->setTime(time);
        }
        if (config.contains("medium_power_dir")) {
            m_ui->medium_power_dir->setText(config["medium_power_dir"].toString());
        }
        if (config.contains("medium_power_table")) {  // NEW
            m_ui->medium_power_table->setText(config["medium_power_table"].toString());
        }

        // Load dispatch center configuration
        if (config.contains("center_name")) {
            m_ui->center_name->setText(config["center_name"].toString());
        }
        if (config.contains("center_code")) {
            m_ui->center_code->setText(config["center_code"].toString());
        }
        if (config.contains("upload_protocol")) {
            m_ui->upload_protocol->setText(config["upload_protocol"].toString());
        }
        if (config.contains("server_address")) {
            m_ui->server_address->setText(config["server_address"].toString());
        }
        if (config.contains("server_port")) {
            m_ui->server_port->setText(config["server_port"].toString());
        }
        if (config.contains("username")) {
            m_ui->username->setText(config["username"].toString());
        }
        if (config.contains("password")) {
            m_ui->password->setText(config["password"].toString());
        }
        if (config.contains("remote_path")) {
            m_ui->remote_path->setText(config["remote_path"].toString());
        }
        if (config.contains("retry_count")) {
            m_ui->retry_count->setText(config["retry_count"].toString());
        }
        if (config.contains("timeout")) {
            m_ui->timeout->setText(config["timeout"].toString());
        }

        update_member_variables();
        append_log("Configuration loaded from file successfully");
    } else {
        append_log("Failed to load configuration file");
    }
}

// 表名处理辅助函数 - NEW
QStringList dispatch_upload_dlg::parseTableNames(const QString& tableInput)
{
    QStringList tableNames;
    if (tableInput.isEmpty()) {
        return tableNames;
    }

    // 按逗号分割并去除空格
    QStringList parts = tableInput.split(',', QString::SkipEmptyParts);
    for (const QString& part : parts) {
        QString trimmed = part.trimmed();
        if (!trimmed.isEmpty()) {
            tableNames.append(trimmed);
        }
    }

    return tableNames;
}

QString dispatch_upload_dlg::getCurrentTableForType(const QString& fileType)
{
    if (fileType == "yesterday_capacity") {
        return m_yesterday_capacity_table.isEmpty() ? m_tableMeasurePower : m_yesterday_capacity_table;
    } else if (fileType == "weather_24h" || fileType == "weather_72h") {
        return m_weather_24h_table.isEmpty() ? m_tableForecastWeather : m_weather_24h_table;
    } else if (fileType == "ultrashort_power") {
        return m_ultrashort_power_table.isEmpty() ? m_tableForecastUltraShort : m_ultrashort_power_table;
    } else if (fileType == "short_power" || fileType == "medium_power") {
        return m_short_power_table.isEmpty() ? m_tableForecastPower : m_short_power_table;
    }

    return "";
}
// 完整的 save_config() 函数
void dispatch_upload_dlg::save_config()
{
    update_member_variables();

    QJsonObject config;

    // Save auto run datetime parameters
    config["auto_run_start_datetime"] = m_auto_run_start_datetime;
    config["auto_run_end_datetime"] = m_auto_run_end_datetime;

    // Save execution date
    config["execution_date"] = m_execution_date;

    // Save file generation configuration - UPDATED with table names
    config["yesterday_capacity_time"] = m_yesterday_capacity_time;
    config["yesterday_capacity_dir"] = m_yesterday_capacity_dir;
    config["yesterday_capacity_table"] = m_yesterday_capacity_table;  // NEW

    config["weather_24h_time"] = m_weather_24h_time;
    config["weather_24h_dir"] = m_weather_24h_dir;
    config["weather_24h_table"] = m_weather_24h_table;  // NEW

    config["weather_72h_time"] = m_weather_72h_time;
    config["weather_72h_dir"] = m_weather_72h_dir;
    config["weather_72h_table"] = m_weather_72h_table;  // NEW

    config["ultrashort_power_time"] = m_ultrashort_power_time;
    config["ultrashort_power_dir"] = m_ultrashort_power_dir;
    config["ultrashort_power_table"] = m_ultrashort_power_table;  // NEW

    config["short_power_time1"] = m_short_power_time1;
    config["short_power_time2"] = m_short_power_time2;
    config["short_power_dir"] = m_short_power_dir;
    config["short_power_table"] = m_short_power_table;  // NEW

    config["medium_power_time1"] = m_medium_power_time1;
    config["medium_power_time2"] = m_medium_power_time2;
    config["medium_power_dir"] = m_medium_power_dir;
    config["medium_power_table"] = m_medium_power_table;  // NEW

    // Save dispatch center configuration
    config["center_name"] = m_center_name;
    config["center_code"] = m_center_code;
    config["upload_protocol"] = m_upload_protocol;
    config["server_address"] = m_server_address;
    config["server_port"] = m_server_port;
    config["username"] = m_username;
    config["password"] = m_password;
    config["remote_path"] = m_remote_path;
    config["retry_count"] = m_retry_count;
    config["timeout"] = m_timeout;

    // Save to file
    QString config_file = "D:/QtPrj/debugpvf_tool/config/dispatch_upload_config.json";
    QDir config_dir = QFileInfo(config_file).dir();
    if (!config_dir.exists()) {
        config_dir.mkpath(".");
    }

    QFile file(config_file);
    if (file.open(QIODevice::WriteOnly)) {
        QJsonDocument doc(config);
        file.write(doc.toJson());
        file.close();
        append_log("Configuration saved successfully to file");
    } else {
        append_log("Failed to save configuration to file");
    }

    // Also save to database
    saveUploadConfigToDatabase();
}

// 多表查询支持函数 - NEW
QString dispatch_upload_dlg::buildMultiTableQuery(const QStringList& tableNames, const QString& baseQuery)
{
    if (tableNames.isEmpty()) {
        return "";
    }

    if (tableNames.size() == 1) {
        // 单表查询
        return baseQuery.arg(tableNames.first());
    }

    // 多表 UNION 查询
    QStringList unionQueries;
    for (const QString& tableName : tableNames) {
        QString tableQuery = baseQuery.arg(tableName);
        unionQueries.append(tableQuery);
    }

    return unionQueries.join(" UNION ALL ");
}

bool dispatch_upload_dlg::executeMultiTableQuery(const QStringList& tableNames, const QString& baseQuery,
                                               std::function<void(const QMap<QString, QVariant>&)> processRow)
{
    if (tableNames.isEmpty()) {
        append_log("❌ No table names provided for multi-table query");
        return false;
    }

    if (!m_dbManager) {
        append_log("❌ Database manager not available");
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        append_log("❌ Database connection not available");
        return false;
    }

    try {
        QString finalQuery = buildMultiTableQuery(tableNames, baseQuery);
        if (finalQuery.isEmpty()) {
            append_log("❌ Failed to build multi-table query");
            return false;
        }

        append_log(QString("🔍 Executing multi-table query on tables: %1").arg(tableNames.join(", ")));

        // 直接使用 QSqlQuery 执行查询
        QSqlQuery sqlQuery(m_dbManager->m_temporaryDb);
        if (!sqlQuery.exec(finalQuery)) {
            append_log("❌ Multi-table query execution failed: " + sqlQuery.lastError().text());
            return false;
        }

        int recordCount = 0;
        while (sqlQuery.next()) {
            recordCount++;
            QMap<QString, QVariant> rowData;

            // 获取查询结果的元数据
            QSqlRecord record = sqlQuery.record();
            for (int i = 0; i < record.count(); ++i) {
                QString fieldName = record.fieldName(i);
                QVariant value = sqlQuery.value(i);
                rowData[fieldName] = value;
            }

            processRow(rowData);
        }

        append_log(QString("🔍 Multi-table query returned %1 records").arg(recordCount));
        return true;
    }
    catch (const std::exception& e) {
        append_log("❌ Multi-table database query error: " + QString(e.what()));
        return false;
    }
}

/// 增强数据库查询执行函数
bool dispatch_upload_dlg::executeDatabaseQuery(const QString& query, std::function<void(const QMap<QString, QVariant>&)> processRow)
{
    log_test_step("database_query_execution", 5, 1, "start_query",
                 "dispatch_upload_dlg", "executeDatabaseQuery",
                 "query_length", QString::number(query.length()));

    if (!m_dbManager) {
        log_test_step("database_query_execution", 5, 2, "db_manager_unavailable",
                     "dispatch_upload_dlg", "executeDatabaseQuery",
                     "error", "Database manager not available");
        append_log("❌ Database manager not available");
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("database_query_execution", 5, 2, "db_connection_failed",
                     "dispatch_upload_dlg", "executeDatabaseQuery",
                     "error", "Database connection not available");
        append_log("❌ Database connection not available");
        return false;
    }

    try {
        log_test_step("database_query_execution", 5, 3, "executing_query",
                     "dispatch_upload_dlg", "executeDatabaseQuery",
                     "query_preview", query.left(200) + "...");

        // 直接使用 QSqlQuery 执行查询
        QSqlQuery sqlQuery(m_dbManager->m_temporaryDb);
        if (!sqlQuery.exec(query)) {
            QString error = sqlQuery.lastError().text();
            log_test_step("database_query_execution", 5, 4, "query_execution_failed",
                         "dispatch_upload_dlg", "executeDatabaseQuery",
                         "error", error);
            append_log("❌ Query execution failed: " + error);
            return false;
        }

        int recordCount = 0;
        while (sqlQuery.next()) {
            recordCount++;
            QMap<QString, QVariant> rowData;

            // 获取查询结果的元数据
            QSqlRecord record = sqlQuery.record();
            for (int i = 0; i < record.count(); ++i) {
                QString fieldName = record.fieldName(i);
                QVariant value = sqlQuery.value(i);
                rowData[fieldName] = value;

                // 记录字段信息（只记录前几个字段）
                if (i < 3) {
                    log_test_step("database_query_execution", 5, 4, "field_data",
                                 "dispatch_upload_dlg", "executeDatabaseQuery",
                                 QString("field_%1").arg(fieldName), value.toString());
                }
            }

            processRow(rowData);
        }

        log_test_step("database_query_execution", 5, 5, "query_completed",
                     "dispatch_upload_dlg", "executeDatabaseQuery",
                     "records_returned", QString::number(recordCount));

        append_log(QString("🔍 Query returned %1 records").arg(recordCount));
        return true;
    }
    catch (const std::exception& e) {
        log_test_step("database_query_execution", 5, 4, "query_exception",
                     "dispatch_upload_dlg", "executeDatabaseQuery",
                     "exception", QString(e.what()));
        append_log("❌ Database query error: " + QString(e.what()));
        return false;
    }
}
// 1. 增强超短期功率预测按钮日志
void dispatch_upload_dlg::on_ultrashort_power_execute_clicked()
{
    log_test_step("ultrashort_power_generation", 8, 1, "button_clicked",
                 "dispatch_upload_dlg", "on_ultrashort_power_execute_clicked",
                 "button_name", "ultrashort_power_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("ultrashort_power_generation", 8, 2, "database_connection_failed",
                     "dispatch_upload_dlg", "check_database_connection",
                     "connection_status", "failed");
        return;
    }

    log_test_step("ultrashort_power_generation", 8, 2, "database_connection_success",
                 "dispatch_upload_dlg", "check_database_connection",
                 "connection_status", "success");

    update_member_variables();
    log_test_step("ultrashort_power_generation", 8, 3, "variables_updated",
                 "dispatch_upload_dlg", "update_member_variables",
                 "table_name", m_ultrashort_power_table);

    QString output_dir = m_ui->ultrashort_power_dir->text();
    QDateTime generate_time = QDateTime(m_ui->execution_date->date(), m_ui->ultrashort_power_time->time());

    if (output_dir.isEmpty()) {
        log_test_step("ultrashort_power_generation", 8, 4, "output_directory_empty",
                     "dispatch_upload_dlg", "on_ultrashort_power_execute_clicked",
                     "output_dir", "empty");
        append_log("❌ Error: Please set the ultra-short term power forecast file output directory first");
        logUploadOperation("ultrashort_power", "failed", "Output directory not set");
        return;
    }

    log_test_step("ultrashort_power_generation", 8, 4, "output_directory_set",
                 "dispatch_upload_dlg", "on_ultrashort_power_execute_clicked",
                 "output_dir", output_dir);

    append_log("🚀 Starting to generate ultra-short term power forecast file...");
    logUploadOperation("ultrashort_power", "started");

    log_test_step("ultrashort_power_generation", 8, 5, "start_file_generation",
                 "dispatch_upload_dlg", "generate_ultrashort_power_file",
                 "generate_time", generate_time.toString("yyyy-MM-dd HH:mm:ss"));

    bool success = generate_ultrashort_power_file(output_dir, generate_time);

    log_test_step("ultrashort_power_generation", 8, 6, "file_generation_completed",
                 "dispatch_upload_dlg", "generate_ultrashort_power_file",
                 "generation_result", success ? "success" : "failed");

    if (success) {
        append_log("✅ Ultra-short term power forecast file generated successfully");
        logUploadOperation("ultrashort_power", "success");
        saveUploadHistory("ultrashort_power", output_dir, generate_time, true);
        log_test_step("ultrashort_power_generation", 8, 7, "operation_success",
                     "dispatch_upload_dlg", "on_ultrashort_power_execute_clicked",
                     "final_result", "success");
    } else {
        append_log("❌ Ultra-short term power forecast file generation failed");
        logUploadOperation("ultrashort_power", "failed", "File generation error");
        saveUploadHistory("ultrashort_power", output_dir, generate_time, false);
        log_test_step("ultrashort_power_generation", 8, 7, "operation_failed",
                     "dispatch_upload_dlg", "on_ultrashort_power_execute_clicked",
                     "final_result", "failed");
    }

    log_test_step("ultrashort_power_generation", 8, 8, "execution_complete",
                 "dispatch_upload_dlg", "on_ultrashort_power_execute_clicked",
                 "completion_status", "finished");
}

// 2. 增强24小时天气预报按钮日志
void dispatch_upload_dlg::on_weather_24h_execute_clicked()
{
    log_test_step("weather_24h_generation", 8, 1, "button_clicked",
                 "dispatch_upload_dlg", "on_weather_24h_execute_clicked",
                 "button_name", "weather_24h_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("weather_24h_generation", 8, 2, "database_connection_failed",
                     "dispatch_upload_dlg", "check_database_connection",
                     "connection_status", "failed");
        return;
    }

    log_test_step("weather_24h_generation", 8, 2, "database_connection_success",
                 "dispatch_upload_dlg", "check_database_connection",
                 "connection_status", "success");

    update_member_variables();
    log_test_step("weather_24h_generation", 8, 3, "variables_updated",
                 "dispatch_upload_dlg", "update_member_variables",
                 "table_name", m_weather_24h_table);

    QString output_dir = m_ui->weather_24h_dir->text();
    QDateTime generate_time = QDateTime(m_ui->execution_date->date(), m_ui->weather_24h_time->time());

    if (output_dir.isEmpty()) {
        log_test_step("weather_24h_generation", 8, 4, "output_directory_empty",
                     "dispatch_upload_dlg", "on_weather_24h_execute_clicked",
                     "output_dir", "empty");
        append_log("❌ Error: Please set the 24h weather forecast file output directory first");
        logUploadOperation("weather_24h", "failed", "Output directory not set");
        return;
    }

    log_test_step("weather_24h_generation", 8, 4, "output_directory_set",
                 "dispatch_upload_dlg", "on_weather_24h_execute_clicked",
                 "output_dir", output_dir);

    append_log("🚀 Starting to generate 24h weather forecast file...");
    logUploadOperation("weather_24h", "started");

    log_test_step("weather_24h_generation", 8, 5, "start_file_generation",
                 "dispatch_upload_dlg", "generate_weather_24h_file",
                 "generate_time", generate_time.toString("yyyy-MM-dd HH:mm:ss"));

    bool success = generate_weather_24h_file(output_dir, generate_time);

    log_test_step("weather_24h_generation", 8, 6, "file_generation_completed",
                 "dispatch_upload_dlg", "generate_weather_24h_file",
                 "generation_result", success ? "success" : "failed");

    if (success) {
        append_log("✅ 24h weather forecast file generated successfully");
        logUploadOperation("weather_24h", "success");
        saveUploadHistory("weather_24h", output_dir, generate_time, true);
        log_test_step("weather_24h_generation", 8, 7, "operation_success",
                     "dispatch_upload_dlg", "on_weather_24h_execute_clicked",
                     "final_result", "success");
    } else {
        append_log("❌ 24h weather forecast file generation failed");
        logUploadOperation("weather_24h", "failed", "File generation error");
        saveUploadHistory("weather_24h", output_dir, generate_time, false);
        log_test_step("weather_24h_generation", 8, 7, "operation_failed",
                     "dispatch_upload_dlg", "on_weather_24h_execute_clicked",
                     "final_result", "failed");
    }

    log_test_step("weather_24h_generation", 8, 8, "execution_complete",
                 "dispatch_upload_dlg", "on_weather_24h_execute_clicked",
                 "completion_status", "finished");
}

// 3. 增强72小时天气预报按钮日志
void dispatch_upload_dlg::on_weather_72h_execute_clicked()
{
    log_test_step("weather_72h_generation", 8, 1, "button_clicked",
                 "dispatch_upload_dlg", "on_weather_72h_execute_clicked",
                 "button_name", "weather_72h_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("weather_72h_generation", 8, 2, "database_connection_failed",
                     "dispatch_upload_dlg", "check_database_connection",
                     "connection_status", "failed");
        return;
    }

    log_test_step("weather_72h_generation", 8, 2, "database_connection_success",
                 "dispatch_upload_dlg", "check_database_connection",
                 "connection_status", "success");

    update_member_variables();
    log_test_step("weather_72h_generation", 8, 3, "variables_updated",
                 "dispatch_upload_dlg", "update_member_variables",
                 "table_name", m_weather_72h_table);

    QString output_dir = m_ui->weather_72h_dir->text();
    QDateTime generate_time = QDateTime(m_ui->execution_date->date(), m_ui->weather_72h_time->time());

    if (output_dir.isEmpty()) {
        log_test_step("weather_72h_generation", 8, 4, "output_directory_empty",
                     "dispatch_upload_dlg", "on_weather_72h_execute_clicked",
                     "output_dir", "empty");
        append_log("❌ Error: Please set the 72h weather forecast file output directory first");
        logUploadOperation("weather_72h", "failed", "Output directory not set");
        return;
    }

    log_test_step("weather_72h_generation", 8, 4, "output_directory_set",
                 "dispatch_upload_dlg", "on_weather_72h_execute_clicked",
                 "output_dir", output_dir);

    append_log("🚀 Starting to generate 72h weather forecast file...");
    logUploadOperation("weather_72h", "started");

    log_test_step("weather_72h_generation", 8, 5, "start_file_generation",
                 "dispatch_upload_dlg", "generate_weather_72h_file",
                 "generate_time", generate_time.toString("yyyy-MM-dd HH:mm:ss"));

    bool success = generate_weather_72h_file(output_dir, generate_time);

    log_test_step("weather_72h_generation", 8, 6, "file_generation_completed",
                 "dispatch_upload_dlg", "generate_weather_72h_file",
                 "generation_result", success ? "success" : "failed");

    if (success) {
        append_log("✅ 72h weather forecast file generated successfully");
        logUploadOperation("weather_72h", "success");
        saveUploadHistory("weather_72h", output_dir, generate_time, true);
        log_test_step("weather_72h_generation", 8, 7, "operation_success",
                     "dispatch_upload_dlg", "on_weather_72h_execute_clicked",
                     "final_result", "success");
    } else {
        append_log("❌ 72h weather forecast file generation failed");
        logUploadOperation("weather_72h", "failed", "File generation error");
        saveUploadHistory("weather_72h", output_dir, generate_time, false);
        log_test_step("weather_72h_generation", 8, 7, "operation_failed",
                     "dispatch_upload_dlg", "on_weather_72h_execute_clicked",
                     "final_result", "failed");
    }

    log_test_step("weather_72h_generation", 8, 8, "execution_complete",
                 "dispatch_upload_dlg", "on_weather_72h_execute_clicked",
                 "completion_status", "finished");
}

// 4. 增强短期功率预测按钮日志
void dispatch_upload_dlg::on_short_power_execute_clicked()
{
    log_test_step("short_power_generation", 8, 1, "button_clicked",
                 "dispatch_upload_dlg", "on_short_power_execute_clicked",
                 "button_name", "short_power_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("short_power_generation", 8, 2, "database_connection_failed",
                     "dispatch_upload_dlg", "check_database_connection",
                     "connection_status", "failed");
        return;
    }

    log_test_step("short_power_generation", 8, 2, "database_connection_success",
                 "dispatch_upload_dlg", "check_database_connection",
                 "connection_status", "success");

    update_member_variables();
    log_test_step("short_power_generation", 8, 3, "variables_updated",
                 "dispatch_upload_dlg", "update_member_variables",
                 "table_name", m_short_power_table);

    QString output_dir = m_ui->short_power_dir->text();
    QDateTime generate_time1 = QDateTime(m_ui->execution_date->date(), m_ui->short_power_time1->time());
    QDateTime generate_time2 = QDateTime(m_ui->execution_date->date(), m_ui->short_power_time2->time());

    if (output_dir.isEmpty()) {
        log_test_step("short_power_generation", 8, 4, "output_directory_empty",
                     "dispatch_upload_dlg", "on_short_power_execute_clicked",
                     "output_dir", "empty");
        append_log("❌ Error: Please set the short term power forecast file output directory first");
        logUploadOperation("short_power", "failed", "Output directory not set");
        return;
    }

    log_test_step("short_power_generation", 8, 4, "output_directory_set",
                 "dispatch_upload_dlg", "on_short_power_execute_clicked",
                 "output_dir", output_dir);

    append_log("🚀 Starting to generate short term power forecast file...");
    logUploadOperation("short_power", "started");

    log_test_step("short_power_generation", 8, 5, "start_file_generation",
                 "dispatch_upload_dlg", "generate_short_power_file",
                 "generate_time1", generate_time1.toString("yyyy-MM-dd HH:mm:ss"));

    bool success = generate_short_power_file(output_dir, generate_time1, generate_time2);

    log_test_step("short_power_generation", 8, 6, "file_generation_completed",
                 "dispatch_upload_dlg", "generate_short_power_file",
                 "generation_result", success ? "success" : "failed");

    if (success) {
        append_log("✅ Short term power forecast file generated successfully");
        logUploadOperation("short_power", "success");
        saveUploadHistory("short_power", output_dir, generate_time1, true);
        log_test_step("short_power_generation", 8, 7, "operation_success",
                     "dispatch_upload_dlg", "on_short_power_execute_clicked",
                     "final_result", "success");
    } else {
        append_log("❌ Short term power forecast file generation failed");
        logUploadOperation("short_power", "failed", "File generation error");
        saveUploadHistory("short_power", output_dir, generate_time1, false);
        log_test_step("short_power_generation", 8, 7, "operation_failed",
                     "dispatch_upload_dlg", "on_short_power_execute_clicked",
                     "final_result", "failed");
    }

    log_test_step("short_power_generation", 8, 8, "execution_complete",
                 "dispatch_upload_dlg", "on_short_power_execute_clicked",
                 "completion_status", "finished");
}

// 5. 增强中期功率预测按钮日志
void dispatch_upload_dlg::on_medium_power_execute_clicked()
{
    log_test_step("medium_power_generation", 8, 1, "button_clicked",
                 "dispatch_upload_dlg", "on_medium_power_execute_clicked",
                 "button_name", "medium_power_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("medium_power_generation", 8, 2, "database_connection_failed",
                     "dispatch_upload_dlg", "check_database_connection",
                     "connection_status", "failed");
        return;
    }

    log_test_step("medium_power_generation", 8, 2, "database_connection_success",
                 "dispatch_upload_dlg", "check_database_connection",
                 "connection_status", "success");

    update_member_variables();
    log_test_step("medium_power_generation", 8, 3, "variables_updated",
                 "dispatch_upload_dlg", "update_member_variables",
                 "table_name", m_medium_power_table);

    QString output_dir = m_ui->medium_power_dir->text();
    QDateTime generate_time1 = QDateTime(m_ui->execution_date->date(), m_ui->medium_power_time1->time());
    QDateTime generate_time2 = QDateTime(m_ui->execution_date->date(), m_ui->medium_power_time2->time());

    if (output_dir.isEmpty()) {
        log_test_step("medium_power_generation", 8, 4, "output_directory_empty",
                     "dispatch_upload_dlg", "on_medium_power_execute_clicked",
                     "output_dir", "empty");
        append_log("❌ Error: Please set the medium term power forecast file output directory first");
        logUploadOperation("medium_power", "failed", "Output directory not set");
        return;
    }

    log_test_step("medium_power_generation", 8, 4, "output_directory_set",
                 "dispatch_upload_dlg", "on_medium_power_execute_clicked",
                 "output_dir", output_dir);

    append_log("🚀 Starting to generate medium term power forecast file...");
    logUploadOperation("medium_power", "started");

    log_test_step("medium_power_generation", 8, 5, "start_file_generation",
                 "dispatch_upload_dlg", "generate_medium_power_file",
                 "generate_time1", generate_time1.toString("yyyy-MM-dd HH:mm:ss"));

    bool success = generate_medium_power_file(output_dir, generate_time1, generate_time2);

    log_test_step("medium_power_generation", 8, 6, "file_generation_completed",
                 "dispatch_upload_dlg", "generate_medium_power_file",
                 "generation_result", success ? "success" : "failed");

    if (success) {
        append_log("✅ Medium term power forecast file generated successfully");
        logUploadOperation("medium_power", "success");
        saveUploadHistory("medium_power", output_dir, generate_time1, true);
        log_test_step("medium_power_generation", 8, 7, "operation_success",
                     "dispatch_upload_dlg", "on_medium_power_execute_clicked",
                     "final_result", "success");
    } else {
        append_log("❌ Medium term power forecast file generation failed");
        logUploadOperation("medium_power", "failed", "File generation error");
        saveUploadHistory("medium_power", output_dir, generate_time1, false);
        log_test_step("medium_power_generation", 8, 7, "operation_failed",
                     "dispatch_upload_dlg", "on_medium_power_execute_clicked",
                     "final_result", "failed");
    }

    log_test_step("medium_power_generation", 8, 8, "execution_complete",
                 "dispatch_upload_dlg", "on_medium_power_execute_clicked",
                 "completion_status", "finished");
}

// 6. 增强昨日容量按钮日志
void dispatch_upload_dlg::on_yesterday_capacity_execute_clicked()
{
    log_test_step("yesterday_capacity_generation", 8, 1, "button_clicked",
                 "dispatch_upload_dlg", "on_yesterday_capacity_execute_clicked",
                 "button_name", "yesterday_capacity_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("yesterday_capacity_generation", 8, 2, "database_connection_failed",
                     "dispatch_upload_dlg", "check_database_connection",
                     "connection_status", "failed");
        return;
    }

    log_test_step("yesterday_capacity_generation", 8, 2, "database_connection_success",
                 "dispatch_upload_dlg", "check_database_connection",
                 "connection_status", "success");

    update_member_variables();
    log_test_step("yesterday_capacity_generation", 8, 3, "variables_updated",
                 "dispatch_upload_dlg", "update_member_variables",
                 "table_name", m_yesterday_capacity_table);

    QString output_dir = m_ui->yesterday_capacity_dir->text();
    QDateTime generate_time = QDateTime(m_ui->execution_date->date(), m_ui->yesterday_capacity_time->time());

    if (output_dir.isEmpty()) {
        log_test_step("yesterday_capacity_generation", 8, 4, "output_directory_empty",
                     "dispatch_upload_dlg", "on_yesterday_capacity_execute_clicked",
                     "output_dir", "empty");
        append_log("❌ Error: Please set the yesterday capacity file output directory first");
        logUploadOperation("yesterday_capacity", "failed", "Output directory not set");
        return;
    }

    log_test_step("yesterday_capacity_generation", 8, 4, "output_directory_set",
                 "dispatch_upload_dlg", "on_yesterday_capacity_execute_clicked",
                 "output_dir", output_dir);

    append_log("🚀 Starting to generate yesterday capacity file...");
    logUploadOperation("yesterday_capacity", "started");

    log_test_step("yesterday_capacity_generation", 8, 5, "start_file_generation",
                 "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                 "generate_time", generate_time.toString("yyyy-MM-dd HH:mm:ss"));

    bool success = generate_yesterday_capacity_file(output_dir, generate_time);

    log_test_step("yesterday_capacity_generation", 8, 6, "file_generation_completed",
                 "dispatch_upload_dlg", "generate_yesterday_capacity_file",
                 "generation_result", success ? "success" : "failed");

    if (success) {
        append_log("✅ Yesterday capacity file generated successfully");
        logUploadOperation("yesterday_capacity", "success");
        saveUploadHistory("yesterday_capacity", output_dir, generate_time, true);
        log_test_step("yesterday_capacity_generation", 8, 7, "operation_success",
                     "dispatch_upload_dlg", "on_yesterday_capacity_execute_clicked",
                     "final_result", "success");
    } else {
        append_log("❌ Yesterday capacity file generation failed");
        logUploadOperation("yesterday_capacity", "failed", "File generation error");
        saveUploadHistory("yesterday_capacity", output_dir, generate_time, false);
        log_test_step("yesterday_capacity_generation", 8, 7, "operation_failed",
                     "dispatch_upload_dlg", "on_yesterday_capacity_execute_clicked",
                     "final_result", "failed");
    }

    log_test_step("yesterday_capacity_generation", 8, 8, "execution_complete",
                 "dispatch_upload_dlg", "on_yesterday_capacity_execute_clicked",
                 "completion_status", "finished");
}











