#include "calc_preliminary_power_dlg.h"
#include "ui_calc_preliminary_power_dlg.h"
#include "config_manager.h"
#include "db_manager.h"
#include "db_mysql_mng.h"
#include "logger.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>
#include <QMessageBox>
#include <QCloseEvent>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
//第一部分：构造函数、析构函数和初始配置
calc_preliminary_power_dlg::calc_preliminary_power_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::calc_preliminary_power_dlg)
    , m_physical_model()  // Stack object initialization
    , m_dbManager(nullptr)
    , m_autoRunTimer(nullptr)
    , m_autoRunning(false)
    , m_moduleName("calc_preliminary_power")
    , m_logger(Logger::getInstance())  // Get global logger instance
{
    m_ui->setupUi(this);
    
    // First try to load database configuration from global
    loadInitialDatabaseConfig();
    
    setup_ui();
    setup_connections();
    load_config();
    update_member_variables();
    
    // Execute configuration tests
  //  test_database_config_load();
    //test_ui_config_load();
}

calc_preliminary_power_dlg::~calc_preliminary_power_dlg()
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

void calc_preliminary_power_dlg::loadInitialDatabaseConfig()
{
    log_test_step("load_initial_database_config", 3, 1, "start_config_loading", 
                 "calc_preliminary_power_dlg", "loadinitialdatabaseconfig", 
                 "step", "1/3");
    
    // Try to get database manager from parent window
    /*MainWindow* mainWindow = qobject_cast<MainWindow*>(parent());
    if (mainWindow) {
        // Assume MainWindow has method to get database manager
        // m_dbManager = mainWindow->getDatabaseManager();
        log_test_step("load_initial_database_config", 3, 2, "get_manager_from_parent", 
                     "calc_preliminary_power_dlg", "loadinitialdatabaseconfig", 
                     "parent_window", mainWindow ? "found" : "not_found");
    }*/
    
    // If manager not obtained, load global configuration
    if (!m_dbManager) {
        m_currentDbConfig = db_manager::loadGlobalConfig();
        log_test_step("load_initial_database_config", 3, 3, "load_global_config_fallback", 
                     "calc_preliminary_power_dlg", "loadglobalconfig", 
                     "config_host", m_currentDbConfig.host);
    } else {
        m_currentDbConfig = m_dbManager->getConfig();
        log_test_step("load_initial_database_config", 3, 3, "get_config_from_manager", 
                     "calc_preliminary_power_dlg", "getconfig", 
                     "config_host", m_currentDbConfig.host);
    }
}

void calc_preliminary_power_dlg::log_test_step(const QString& test_name, int total_steps, int current_step, 
                                              const QString& step_name, const QString& class_name,
                                              const QString& function_name, const QString& variable_name,
                                              const QString& variable_value)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-mm-dd hh:mm:ss");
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


//第二部分：数据库配置管理
// Third part (Database Configuration Management)

void calc_preliminary_power_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    // Connect database signals
    if (m_dbManager) {
        m_runfill.setDatabaseManager(m_dbManager);
        connect(m_dbManager.get(), &db_mysql_mng::connectionStatusChanged,
                this, &calc_preliminary_power_dlg::onDatabaseConnectionChanged);
        connect(m_dbManager.get(), &db_mysql_mng::autoRunStatusChanged,
                this, &calc_preliminary_power_dlg::onAutoRunStatusChanged);
        
        // Update current configuration
        m_currentDbConfig = m_dbManager->getConfig();
        

    }

    append_log("Database manager injected successfully");
}

void calc_preliminary_power_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    log_test_step("test_database_config_update", 3, 1, "receive_new_config", 
                 "calc_preliminary_power_dlg", "updatedatabaseconfig", 
                 "config_received", "true");
    
    append_log("Receiving new database configuration");
    
    // Update local database manager configuration
    if (m_dbManager) {
        m_dbManager->setConfig(newConfig);
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_manager_config", 
                     "calc_preliminary_power_dlg", "updatedatabaseconfig", 
                     "manager_updated", "true");
        
        // If auto run is in progress, reconnect persistent connection
        if (m_autoRunning ) {
            m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
            if (!m_dbManager->connectDB(db_mysql_mng::PersistentConnection)) {
                append_log("Failed to reconnect persistent connection with new configuration");
                stop_auto_run();
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "calc_preliminary_power_dlg", "updatedatabaseconfig", 
                             "reconnect_result", "failed");
            } else {
                append_log("Persistent connection reconnected with new configuration");
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "calc_preliminary_power_dlg", "updatedatabaseconfig", 
                             "reconnect_result", "success");
            }
        } else {
            log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                         "calc_preliminary_power_dlg", "updatedatabaseconfig", 
                         "reconnect_result", "not_needed");
        }
    } else {
        // If no database manager, only update local configuration
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_local_config", 
                     "calc_preliminary_power_dlg", "updatedatabaseconfig", 
                     "local_config_updated", "true");
        log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                     "calc_preliminary_power_dlg", "updatedatabaseconfig", 
                     "reconnect_result", "no_manager");
    }
}

void calc_preliminary_power_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    QString connType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";
    append_log(QString("Database %1 connection %2").arg(connType).arg(status));
    
    // Update operation button status
    if (type == db_mysql_mng::TemporaryConnection) {
        set_operations_enabled(connected);
    }
}

void calc_preliminary_power_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    // Only care about auto run status changes of other modules (optional)
    if (moduleName != m_moduleName) {
        append_log(QString("Auto run %1 in %2").arg(running ? "started" : "stopped").arg(moduleName));
    }
}




void calc_preliminary_power_dlg::update_member_variables()
{
    // Update auto run datetime variables
    m_auto_run_start_datetime = m_ui->auto_run_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_auto_run_end_datetime = m_ui->auto_run_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");

    // Update power and weather datetime variables
    m_power_start_datetime = m_ui->power_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_power_end_datetime = m_ui->power_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_weather_start_datetime = m_ui->weather_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_weather_end_datetime = m_ui->weather_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");

    // Update other member variables (existing code)
    m_short_power_tables = m_ui->short_power_tables->text();
    m_ultrashort_power_tables = m_ui->ultrashort_power_tables->text();
    m_theoretical_power_tables = m_ui->theoretical_power_tables->text();
    m_weather_forecast_tables = m_ui->weather_forecast_tables->text();
    m_theoretical_weather_tables = m_ui->theoretical_weather_tables->text();
    m_short_power_algorithm = m_ui->short_power_algorithm->currentText();
    m_ultrashort_power_algorithm = m_ui->ultrashort_power_algorithm->currentText();
    m_theoretical_power_algorithm = m_ui->theoretical_power_algorithm->currentText();
    m_weather_forecast_algorithm = m_ui->weather_forecast_algorithm->currentText();
    m_theoretical_weather_algorithm = m_ui->theoretical_weather_algorithm->currentText();
    m_short_power_base = m_ui->short_power_base->text();
    m_ultrashort_power_base = m_ui->ultrashort_power_base->text();
    m_theoretical_power_base = m_ui->theoretical_power_base->text();
    m_weather_forecast_base = m_ui->weather_forecast_base->text();
    m_theoretical_weather_base = m_ui->theoretical_weather_base->text();


    // Remove: m_run_mode = m_ui->run_mode_combo->currentText();
}

// Part 5: New slot functions for auto run datetime controls
void calc_preliminary_power_dlg::on_auto_run_start_datetime_changed(const QDateTime &datetime)
{
    m_auto_run_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Auto run start time updated: %1").arg(m_auto_run_start_datetime));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_auto_run_end_datetime_changed(const QDateTime &datetime)
{
    m_auto_run_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Auto run end time updated: %1").arg(m_auto_run_end_datetime));
    auto_save_config();
}

void calc_preliminary_power_dlg::setup_ui()
{
    log_test_step("setup_ui", 6, 1, "start_ui_setup",
                 "calc_preliminary_power_dlg", "setup_ui",
                 "step", "1/6");

    resize(1200, 900);
    setMinimumSize(1200, 900);

    // Set main splitter ratio
    QList<int> main_sizes;
    main_sizes << height() / 8 << height() * 5 / 8 << height() / 4;
    m_ui->main_splitter->setSizes(main_sizes);

    // Set 3-column layout ratio (power: 2/3, weather: 1/3)
    QList<int> config_sizes;
    config_sizes << width() * 2 / 3 << width() / 3;
    m_ui->config_splitter->setSizes(config_sizes);

    // Set power splitter ratio (short/ultrashort: 1/2, theoretical: 1/2)
    QList<int> power_sizes;
    power_sizes << width() / 2 << width() / 2;
    m_ui->power_splitter->setSizes(power_sizes);

    log_test_step("setup_ui", 6, 2, "set_splitter_sizes",
                 "calc_preliminary_power_dlg", "setup_ui",
                 "splitter_configured", "true");

    // Initialize datetime controls
    QDateTime now = QDateTime::currentDateTime();
    m_ui->power_start_datetime->setDateTime(now);
    m_ui->power_end_datetime->setDateTime(now.addDays(1));
    m_ui->weather_start_datetime->setDateTime(now);
    m_ui->weather_end_datetime->setDateTime(now.addDays(1));

    // Initialize auto run datetime controls
    m_ui->auto_run_start_datetime->setDateTime(now);
    m_ui->auto_run_end_datetime->setDateTime(now.addDays(1));

    log_test_step("setup_ui", 6, 3, "initialize_datetime_controls",
                 "calc_preliminary_power_dlg", "setup_ui",
                 "datetime_controls_initialized", "true");

    // Set data completion algorithm combo boxes
    QStringList algorithms = {"cal_sysA","cal_sysB","Physical Model Generator","calc_param", "Linear Interpolation", "Historical Average", "Machine Learning Prediction"};
    m_ui->short_power_algorithm->addItems(algorithms);
    m_ui->ultrashort_power_algorithm->addItems(algorithms);
    m_ui->theoretical_power_algorithm->addItems(algorithms);
    m_ui->weather_forecast_algorithm->addItems(algorithms);
    m_ui->theoretical_weather_algorithm->addItems(algorithms);

    log_test_step("setup_ui", 6, 4, "initialize_combo_boxes",
                 "calc_preliminary_power_dlg", "setup_ui",
                 "combo_boxes_initialized", "true");

    // Initialize auto run timer
    m_autoRunTimer = new QTimer(this);
    connect(m_autoRunTimer, &QTimer::timeout, this, &calc_preliminary_power_dlg::on_auto_run_timeout);

    log_test_step("setup_ui", 6, 5, "initialize_auto_run_timer",
                 "calc_preliminary_power_dlg", "setup_ui",
                 "auto_run_timer_initialized", "true");

    append_log("Preliminary power calculation debug interface initialization completed");

    log_test_step("setup_ui", 6, 6, "ui_setup_complete",
                 "calc_preliminary_power_dlg", "setup_ui",
                 "setup_result", "success");
}

void calc_preliminary_power_dlg::setup_connections()
{
    log_test_step("setup_connections", 9, 1, "start_connection_setup",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "step", "1/9");

    // Configuration buttons
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_load_config_clicked);

    log_test_step("setup_connections", 9, 2, "connect_config_buttons",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "config_buttons_connected", "true");

    // Auto run datetime controls
    connect(m_ui->auto_run_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_preliminary_power_dlg::on_auto_run_start_datetime_changed);
    connect(m_ui->auto_run_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_preliminary_power_dlg::on_auto_run_end_datetime_changed);

    log_test_step("setup_connections", 9, 3, "connect_auto_run_datetime",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "auto_run_datetime_connected", "true");

    // Execute buttons
    connect(m_ui->short_power_execute, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_short_power_execute_clicked);
    connect(m_ui->ultrashort_power_execute, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_ultrashort_power_execute_clicked);
    connect(m_ui->theoretical_power_execute, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_theoretical_power_execute_clicked);
    connect(m_ui->weather_forecast_execute, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_weather_forecast_execute_clicked);
    connect(m_ui->theoretical_weather_execute, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_theoretical_weather_execute_clicked);

    log_test_step("setup_connections", 9, 4, "connect_execute_buttons",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "execute_buttons_connected", "true");

    // Auto run and deduplication buttons
    connect(m_ui->auto_run_btn, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_auto_run_clicked);
    connect(m_ui->stop_auto_run_btn, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_stop_auto_run_clicked);
    connect(m_ui->short_power_dedup, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_short_power_dedup_clicked);
    connect(m_ui->ultrashort_power_dedup, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_ultrashort_power_dedup_clicked);
    connect(m_ui->theoretical_power_dedup, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_theoretical_power_dedup_clicked);
    connect(m_ui->weather_forecast_dedup, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_weather_forecast_dedup_clicked);
    connect(m_ui->theoretical_weather_dedup, &QPushButton::clicked, this, &calc_preliminary_power_dlg::on_theoretical_weather_dedup_clicked);

    log_test_step("setup_connections", 9, 5, "connect_auto_run_dedup_buttons",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "auto_run_dedup_buttons_connected", "true");


    log_test_step("setup_connections", 9, 6, "connect_default_buttons",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "default_buttons_connected", "true");

    // Power and weather datetime controls
    connect(m_ui->power_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_preliminary_power_dlg::on_power_start_datetime_changed);
    connect(m_ui->power_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_preliminary_power_dlg::on_power_end_datetime_changed);
    connect(m_ui->weather_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_preliminary_power_dlg::on_weather_start_datetime_changed);
    connect(m_ui->weather_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_preliminary_power_dlg::on_weather_end_datetime_changed);

    log_test_step("setup_connections", 9, 7, "connect_power_weather_datetime",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "power_weather_datetime_connected", "true");

    // Table name inputs and other controls (existing connections)
    // ... existing table name and algorithm connections ...

    log_test_step("setup_connections", 9, 8, "connect_input_controls",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "input_controls_connected", "true");

    append_log("All signal-slot connections established successfully");

    log_test_step("setup_connections", 9, 9, "connections_complete",
                 "calc_preliminary_power_dlg", "setup_connections",
                 "setup_result", "success");
}



// Fifth part (Configuration Button Functions)
void calc_preliminary_power_dlg::on_save_config_clicked()
{

    
    update_member_variables();
    save_config();

    append_log("Configuration saved successfully");
}

void calc_preliminary_power_dlg::on_load_config_clicked()
{

    
    load_config();
    update_member_variables();

    append_log("Configuration loaded successfully");
}

void calc_preliminary_power_dlg::save_config()
{
    update_member_variables();
    
    QJsonObject config;
    // Save auto run datetime parameters
        config["auto_run_start_datetime"] = m_auto_run_start_datetime;
        config["auto_run_end_datetime"] = m_auto_run_end_datetime;
    // Save time parameters
    config["power_start_datetime"] = m_power_start_datetime;
    config["power_end_datetime"] = m_power_end_datetime;
    config["weather_start_datetime"] = m_weather_start_datetime;
    config["weather_end_datetime"] = m_weather_end_datetime;
    
    // Save table names
    config["short_power_tables"] = m_short_power_tables;
    config["ultrashort_power_tables"] = m_ultrashort_power_tables;
    config["theoretical_power_tables"] = m_theoretical_power_tables;
    config["weather_forecast_tables"] = m_weather_forecast_tables;
    config["theoretical_weather_tables"] = m_theoretical_weather_tables;
    
    // Save algorithm selections
    config["short_power_algorithm"] = m_short_power_algorithm;
    config["ultrashort_power_algorithm"] = m_ultrashort_power_algorithm;
    config["theoretical_power_algorithm"] = m_theoretical_power_algorithm;
    config["weather_forecast_algorithm"] = m_weather_forecast_algorithm;
    config["theoretical_weather_algorithm"] = m_theoretical_weather_algorithm;
    
    // Save base values
    config["short_power_base"] = m_short_power_base;
    config["ultrashort_power_base"] = m_ultrashort_power_base;
    config["theoretical_power_base"] = m_theoretical_power_base;
    config["weather_forecast_base"] = m_weather_forecast_base;
    config["theoretical_weather_base"] = m_theoretical_weather_base;
    
    // Save station parameters
    config["station_name"] = m_station_name;
    config["station_capacity"] = m_station_capacity;
    config["max_efficiency"] = m_max_efficiency;
    config["longitude"] = m_longitude;
    config["latitude"] = m_latitude;
    config["run_mode"] = m_run_mode;
    
    // Save to file
    QString config_file = "D:/QtPrj/debugpvf_tool/config/calc_preliminary_power_config.json";
    QDir config_dir = QFileInfo(config_file).dir();
    if (!config_dir.exists()) {
        config_dir.mkpath(".");
    }
    
    QFile file(config_file);
    if (file.open(QIODevice::WriteOnly)) {
        QJsonDocument doc(config);
        file.write(doc.toJson());
        file.close();
        append_log("Configuration saved successfully");
    } else {
        append_log("Failed to save configuration");
    }
}

void calc_preliminary_power_dlg::load_config()
{
    QString config_file = "D:/QtPrj/debugpvf_tool/config/calc_preliminary_power_config.json";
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
        if (config.contains("auto_run_start_datetime"))
        {
                    QDateTime dt = QDateTime::fromString(config["auto_run_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
                    if (dt.isValid()) m_ui->auto_run_start_datetime->setDateTime(dt);
        }
        if (config.contains("auto_run_end_datetime"))
        {
                    QDateTime dt = QDateTime::fromString(config["auto_run_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
                    if (dt.isValid()) m_ui->auto_run_end_datetime->setDateTime(dt);
         }
        
        // Load time parameters
        if (config.contains("power_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["power_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->power_start_datetime->setDateTime(dt);
        }
        if (config.contains("power_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["power_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->power_end_datetime->setDateTime(dt);
        }
        if (config.contains("weather_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["weather_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->weather_start_datetime->setDateTime(dt);
        }
        if (config.contains("weather_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["weather_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->weather_end_datetime->setDateTime(dt);
        }
        
        // Load table names
        if (config.contains("short_power_tables")) 
            m_ui->short_power_tables->setText(config["short_power_tables"].toString());
        if (config.contains("ultrashort_power_tables")) 
            m_ui->ultrashort_power_tables->setText(config["ultrashort_power_tables"].toString());
        if (config.contains("theoretical_power_tables")) 
            m_ui->theoretical_power_tables->setText(config["theoretical_power_tables"].toString());
        if (config.contains("weather_forecast_tables")) 
            m_ui->weather_forecast_tables->setText(config["weather_forecast_tables"].toString());
        if (config.contains("theoretical_weather_tables")) 
            m_ui->theoretical_weather_tables->setText(config["theoretical_weather_tables"].toString());
        
        // Load algorithm selections
        if (config.contains("short_power_algorithm")) {
            QString algo = config["short_power_algorithm"].toString();
            int index = m_ui->short_power_algorithm->findText(algo);
            if (index >= 0) m_ui->short_power_algorithm->setCurrentIndex(index);
        }
        if (config.contains("ultrashort_power_algorithm")) {
            QString algo = config["ultrashort_power_algorithm"].toString();
            int index = m_ui->ultrashort_power_algorithm->findText(algo);
            if (index >= 0) m_ui->ultrashort_power_algorithm->setCurrentIndex(index);
        }
        if (config.contains("theoretical_power_algorithm")) {
            QString algo = config["theoretical_power_algorithm"].toString();
            int index = m_ui->theoretical_power_algorithm->findText(algo);
            if (index >= 0) m_ui->theoretical_power_algorithm->setCurrentIndex(index);
        }
        if (config.contains("weather_forecast_algorithm")) {
            QString algo = config["weather_forecast_algorithm"].toString();
            int index = m_ui->weather_forecast_algorithm->findText(algo);
            if (index >= 0) m_ui->weather_forecast_algorithm->setCurrentIndex(index);
        }
        if (config.contains("theoretical_weather_algorithm")) {
            QString algo = config["theoretical_weather_algorithm"].toString();
            int index = m_ui->theoretical_weather_algorithm->findText(algo);
            if (index >= 0) m_ui->theoretical_weather_algorithm->setCurrentIndex(index);
        }
        
        // Load base values
        if (config.contains("short_power_base")) 
            m_ui->short_power_base->setText(config["short_power_base"].toString());
        if (config.contains("ultrashort_power_base")) 
            m_ui->ultrashort_power_base->setText(config["ultrashort_power_base"].toString());
        if (config.contains("theoretical_power_base")) 
            m_ui->theoretical_power_base->setText(config["theoretical_power_base"].toString());
        if (config.contains("weather_forecast_base")) 
            m_ui->weather_forecast_base->setText(config["weather_forecast_base"].toString());
        if (config.contains("theoretical_weather_base")) 
            m_ui->theoretical_weather_base->setText(config["theoretical_weather_base"].toString());
        

        
        update_member_variables();
        append_log("Configuration loaded successfully");
    } else {
        append_log("Failed to load configuration file");
    }
}
//第六部分：执行按钮功能
// Sixth part (Execute Button Functions)
void calc_preliminary_power_dlg::on_short_power_execute_clicked()
{
    log_test_step("test_button_short_power", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_short_power_execute_clicked", 
                 "button_name", "short_power_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_short_power", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_short_power", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_short_power", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting short-term power data completion with temporary connection");
    
    QDateTime start_time = QDateTime::fromString(m_power_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime end_time = QDateTime::fromString(m_power_end_datetime, "yyyy-MM-dd hh:mm:ss");
    QStringList table_names = m_short_power_tables.split(",", QString::SkipEmptyParts);
    m_runfill.m_dconncurcapacity=m_short_power_base;
    m_runfill.m_cal_ill_m_latitude=m_latitude;
     m_runfill.m_cal_ill_m_longitude=m_longitude;
    bool success = m_runfill.fill_forecastpower_data(start_time, end_time, m_short_power_algorithm, table_names);
    
    log_test_step("test_button_short_power", 5, 4, "execute_fill", 
                 "calc_preliminary_power_dlg", "fill_forecastpower_data", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Short-term power data completion successful");
        log_test_step("test_button_short_power", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_short_power_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Short-term power data completion failed");
        log_test_step("test_button_short_power", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_short_power_execute_clicked", 
                     "final_result", "failed");
    }
}
void calc_preliminary_power_dlg::on_ultrashort_power_execute_clicked()
{
    log_test_step("test_button_ultrashort_power", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_ultrashort_power_execute_clicked", 
                 "button_name", "ultrashort_power_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_ultrashort_power", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_ultrashort_power", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_ultrashort_power", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting ultra-short-term power data completion with temporary connection");
    
    QDateTime start_time = QDateTime::fromString(m_power_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime end_time = QDateTime::fromString(m_power_end_datetime, "yyyy-MM-dd hh:mm:ss");
    QStringList table_names = m_ultrashort_power_tables.split(",", QString::SkipEmptyParts);
    m_runfill.m_cal_ill_m_latitude=m_latitude;
     m_runfill.m_cal_ill_m_longitude=m_longitude;
    m_runfill.m_dconncurcapacity=m_short_power_base;
    bool success = m_runfill.fill_fUltraShortPower_data(start_time, end_time, m_ultrashort_power_algorithm, table_names);
    
    log_test_step("test_button_ultrashort_power", 5, 4, "execute_fill", 
                 "calc_preliminary_power_dlg", "fill_fultrashortpower_data", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Ultra-short-term power data completion successful");
        log_test_step("test_button_ultrashort_power", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_ultrashort_power_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Ultra-short-term power data completion failed");
        log_test_step("test_button_ultrashort_power", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_ultrashort_power_execute_clicked", 
                     "final_result", "failed");
    }
}

void calc_preliminary_power_dlg::on_theoretical_power_execute_clicked()
{
    log_test_step("test_button_theoretical_power", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_theoretical_power_execute_clicked", 
                 "button_name", "theoretical_power_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_theoretical_power", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_theoretical_power", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_theoretical_power", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting theoretical power data completion with temporary connection");
    
    QDateTime start_time = QDateTime::fromString(m_power_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime end_time = QDateTime::fromString(m_power_end_datetime, "yyyy-MM-dd hh:mm:ss");
    QStringList table_names = m_theoretical_power_tables.split(",", QString::SkipEmptyParts);
    
    bool success = m_runfill.fill_theorypower_data(start_time, end_time, m_theoretical_power_algorithm, table_names);
    
    log_test_step("test_button_theoretical_power", 5, 4, "execute_fill", 
                 "calc_preliminary_power_dlg", "fill_theorypower_data", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Theoretical power data completion successful");
        log_test_step("test_button_theoretical_power", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_power_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Theoretical power data completion failed");
        log_test_step("test_button_theoretical_power", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_power_execute_clicked", 
                     "final_result", "failed");
    }
}

void calc_preliminary_power_dlg::on_weather_forecast_execute_clicked()
{
    log_test_step("test_button_weather_forecast", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_weather_forecast_execute_clicked", 
                 "button_name", "weather_forecast_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_weather_forecast", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_weather_forecast", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_weather_forecast", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting weather forecast data completion with temporary connection");
    
    QDateTime start_time = QDateTime::fromString(m_weather_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime end_time = QDateTime::fromString(m_weather_end_datetime, "yyyy-MM-dd hh:mm:ss");
    QStringList table_names = m_weather_forecast_tables.split(",", QString::SkipEmptyParts);

      m_runfill.m_temperature_base = m_weather_forecast_base;     // 使用天气预测基础值
       m_runfill.m_airpressure_base = m_weather_forecast_base;
       m_runfill.m_humidity_base = m_weather_forecast_base;
       m_runfill.m_winddirection_base = m_weather_forecast_base;
       m_runfill.m_windspeed_base = m_weather_forecast_base;
       m_runfill.m_rainfall_base = m_weather_forecast_base;
       m_runfill.m_cloudcover_base = m_weather_forecast_base;
       m_runfill.m_radiation_base = m_weather_forecast_base;

    
    bool success = m_runfill.fill_forecastweather_data(start_time, end_time, m_weather_forecast_algorithm, table_names);
    
    log_test_step("test_button_weather_forecast", 5, 4, "execute_fill", 
                 "calc_preliminary_power_dlg", "fill_forecastweather_data", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Weather forecast data completion successful");
        log_test_step("test_button_weather_forecast", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_weather_forecast_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Weather forecast data completion failed");
        log_test_step("test_button_weather_forecast", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_weather_forecast_execute_clicked", 
                     "final_result", "failed");
    }
}

void calc_preliminary_power_dlg::on_theoretical_weather_execute_clicked()
{
    log_test_step("test_button_theoretical_weather", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_theoretical_weather_execute_clicked", 
                 "button_name", "theoretical_weather_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_theoretical_weather", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_theoretical_weather", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_theoretical_weather", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting theoretical weather data completion with temporary connection");
    
    QDateTime start_time = QDateTime::fromString(m_weather_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime end_time = QDateTime::fromString(m_weather_end_datetime, "yyyy-MM-dd hh:mm:ss");
    QStringList table_names = m_theoretical_weather_tables.split(",", QString::SkipEmptyParts);
    
    bool success = m_runfill.fill_theoryweather_data(start_time, end_time, m_theoretical_weather_algorithm, table_names);
    
    log_test_step("test_button_theoretical_weather", 5, 4, "execute_fill", 
                 "calc_preliminary_power_dlg", "fill_theoryweather_data", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Theoretical weather data completion successful");
        log_test_step("test_button_theoretical_weather", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_weather_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Theoretical weather data completion failed");
        log_test_step("test_button_theoretical_weather", 5, 5, "execution_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_weather_execute_clicked", 
                     "final_result", "failed");
    }
}
//第七部分：自动运行和去重按钮
// Seventh part (Auto Run and Deduplication Buttons)
void calc_preliminary_power_dlg::on_auto_run_clicked()
{
    log_test_step("test_button_auto_run", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_auto_run_clicked", 
                 "button_name", "auto_run_btn");
    
    if (m_autoRunning) {
        append_log("Auto run is already started");
        log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status", 
                     "calc_preliminary_power_dlg", "on_auto_run_clicked", 
                     "already_running", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "calc_preliminary_power_dlg", "on_auto_run_clicked", 
                     "final_status", "already_running");
        return;
    }
    
    log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status", 
                 "calc_preliminary_power_dlg", "on_auto_run_clicked", 
                 "already_running", "false");
    
    update_member_variables();
    log_test_step("test_button_auto_run", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting auto run with persistent database connection");
    
    // Start auto run using persistent connection
    if (check_database_connection(db_mysql_mng::PersistentConnection)) {
        start_auto_run();
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run", 
                     "calc_preliminary_power_dlg", "start_auto_run", 
                     "auto_run_started", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "calc_preliminary_power_dlg", "on_auto_run_clicked", 
                     "final_status", "running");
    } else {
        append_log("Failed to start auto run - persistent database connection failed");
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run", 
                     "calc_preliminary_power_dlg", "start_auto_run", 
                     "auto_run_started", "false");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "calc_preliminary_power_dlg", "on_auto_run_clicked", 
                     "final_status", "failed");
    }
}

void calc_preliminary_power_dlg::on_stop_auto_run_clicked()
{
    log_test_step("test_button_stop_auto_run", 4, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_stop_auto_run_clicked", 
                 "button_name", "stop_auto_run_btn");
    
    if (!m_autoRunning) {
        append_log("Auto run is not running");
        log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                     "calc_preliminary_power_dlg", "on_stop_auto_run_clicked", 
                     "currently_running", "false");
        log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                     "calc_preliminary_power_dlg", "on_stop_auto_run_clicked", 
                     "final_status", "already_stopped");
        return;
    }
    
    log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                 "calc_preliminary_power_dlg", "on_stop_auto_run_clicked", 
                 "currently_running", "true");
    
    append_log("Stopping auto run and closing persistent connection");
    stop_auto_run();
    
    log_test_step("test_button_stop_auto_run", 4, 3, "stop_auto_run", 
                 "calc_preliminary_power_dlg", "stop_auto_run", 
                 "auto_run_stopped", "true");
    log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                 "calc_preliminary_power_dlg", "on_stop_auto_run_clicked", 
                 "final_status", "stopped");
}

void calc_preliminary_power_dlg::on_short_power_dedup_clicked()
{
    log_test_step("test_button_short_power_dedup", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_short_power_dedup_clicked", 
                 "button_name", "short_power_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_short_power_dedup", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_short_power_dedup", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_short_power_dedup", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    QString table_names = m_short_power_tables;
    append_log("Starting short-term power table deduplication");
    
    QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime power_start = QDateTime::fromString(m_power_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime power_end = QDateTime::fromString(m_power_end_datetime, "yyyy-MM-dd 00:00:00");
    
    for (const QString &table : tables) {
        bool success = m_runfill.duplicate_forecast_data(power_start,power_end,table.trimmed());
        log_test_step("test_button_short_power_dedup", 5, 4, "execute_dedup", 
                     "calc_preliminary_power_dlg", "duplicate_forecast_data", 
                     "dedup_result", success ? "true" : "false");
        
        if (success) {
            append_log(QString("Table %1 deduplication completed").arg(table));
        } else {
            append_log(QString("Table %1 deduplication failed").arg(table));
            all_success = false;
        }
    }
    
    if (all_success) {
        log_test_step("test_button_short_power_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_short_power_dedup_clicked", 
                     "final_result", "success");
    } else {
        log_test_step("test_button_short_power_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_short_power_dedup_clicked", 
                     "final_result", "partial_failure");
    }
}

void calc_preliminary_power_dlg::on_ultrashort_power_dedup_clicked()
{
    log_test_step("test_button_ultrashort_power_dedup", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_ultrashort_power_dedup_clicked", 
                 "button_name", "ultrashort_power_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_ultrashort_power_dedup", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_ultrashort_power_dedup", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_ultrashort_power_dedup", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    QString table_names = m_ultrashort_power_tables;
    append_log("Starting ultra-short-term power table deduplication");
    
    QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime power_start = QDateTime::fromString(m_power_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime power_end = QDateTime::fromString(m_power_end_datetime, "yyyy-MM-dd 00:00:00");

    
    for (const QString &table : tables) {
        bool success = m_runfill.duplicate_forecast_data(power_start,power_end,table.trimmed());
        log_test_step("test_button_ultrashort_power_dedup", 5, 4, "execute_dedup", 
                     "calc_preliminary_power_dlg", "duplicate_forecast_data", 
                     "dedup_result", success ? "true" : "false");
        
        if (success) {
            append_log(QString("Table %1 deduplication completed").arg(table));
        } else {
            append_log(QString("Table %1 deduplication failed").arg(table));
            all_success = false;
        }
    }
    
    if (all_success) {
        log_test_step("test_button_ultrashort_power_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_ultrashort_power_dedup_clicked", 
                     "final_result", "success");
    } else {
        log_test_step("test_button_ultrashort_power_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_ultrashort_power_dedup_clicked", 
                     "final_result", "partial_failure");
    }
}
//第八部分：剩余去重按钮
// Eighth part (Remaining Deduplication Buttons)
void calc_preliminary_power_dlg::on_theoretical_power_dedup_clicked()
{
    log_test_step("test_button_theoretical_power_dedup", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_theoretical_power_dedup_clicked", 
                 "button_name", "theoretical_power_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_theoretical_power_dedup", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_theoretical_power_dedup", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_theoretical_power_dedup", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    QString table_names = m_theoretical_power_tables;
    append_log("Starting theoretical power table deduplication");
    
    QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime power_start = QDateTime::fromString(m_power_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime power_end = QDateTime::fromString(m_power_end_datetime, "yyyy-MM-dd 00:00:00");
    
    for (const QString &table : tables) {
        bool success = m_runfill.duplicate_measure_data(power_start,power_end,table.trimmed());
        log_test_step("test_button_theoretical_power_dedup", 5, 4, "execute_dedup", 
                     "calc_preliminary_power_dlg", "duplicate_measure_data", 
                     "dedup_result", success ? "true" : "false");
        
        if (success) {
            append_log(QString("Table %1 deduplication completed").arg(table));
        } else {
            append_log(QString("Table %1 deduplication failed").arg(table));
            all_success = false;
        }
    }
    
    if (all_success) {
        log_test_step("test_button_theoretical_power_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_power_dedup_clicked", 
                     "final_result", "success");
    } else {
        log_test_step("test_button_theoretical_power_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_power_dedup_clicked", 
                     "final_result", "partial_failure");
    }
}

void calc_preliminary_power_dlg::on_weather_forecast_dedup_clicked()
{
    log_test_step("test_button_weather_forecast_dedup", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_weather_forecast_dedup_clicked", 
                 "button_name", "weather_forecast_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_weather_forecast_dedup", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_weather_forecast_dedup", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_weather_forecast_dedup", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    QString table_names = m_weather_forecast_tables;
    append_log("Starting weather forecast data deduplication");
    
    QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime weather_start = QDateTime::fromString(m_weather_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime weather_end = QDateTime::fromString(m_weather_end_datetime, "yyyy-MM-dd 00:00:00");
    
    for (const QString &table : tables) {
        bool success = m_runfill.duplicate_measure_data( weather_start,weather_end,table.trimmed());
        log_test_step("test_button_weather_forecast_dedup", 5, 4, "execute_dedup", 
                     "calc_preliminary_power_dlg", "duplicate_forecast_data", 
                     "dedup_result", success ? "true" : "false");
        
        if (success) {
            append_log(QString("Table %1 deduplication completed").arg(table));
        } else {
            append_log(QString("Table %1 deduplication failed").arg(table));
            all_success = false;
        }
    }
    
    if (all_success) {
        log_test_step("test_button_weather_forecast_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_weather_forecast_dedup_clicked", 
                     "final_result", "success");
    } else {
        log_test_step("test_button_weather_forecast_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_weather_forecast_dedup_clicked", 
                     "final_result", "partial_failure");
    }
}

void calc_preliminary_power_dlg::on_theoretical_weather_dedup_clicked()
{
    log_test_step("test_button_theoretical_weather_dedup", 5, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_theoretical_weather_dedup_clicked", 
                 "button_name", "theoretical_weather_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_theoretical_weather_dedup", 5, 2, "check_database", 
                     "calc_preliminary_power_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_theoretical_weather_dedup", 5, 2, "check_database", 
                 "calc_preliminary_power_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_theoretical_weather_dedup", 5, 3, "update_variables", 
                 "calc_preliminary_power_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    QString table_names = m_theoretical_weather_tables;
    append_log("Starting theoretical weather data deduplication");
    
    QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime weather_start = QDateTime::fromString(m_weather_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime weather_end = QDateTime::fromString(m_weather_end_datetime, "yyyy-MM-dd 00:00:00");

    
    for (const QString &table : tables) {
        bool success = m_runfill.duplicate_measure_data( weather_start,weather_end,table.trimmed());
        log_test_step("test_button_theoretical_weather_dedup", 5, 4, "execute_dedup", 
                     "calc_preliminary_power_dlg", "duplicate_measure_data", 
                     "dedup_result", success ? "true" : "false");
        
        if (success) {
            append_log(QString("Table %1 deduplication completed").arg(table));
        } else {
            append_log(QString("Table %1 deduplication failed").arg(table));
            all_success = false;
        }
    }
    
    if (all_success) {
        log_test_step("test_button_theoretical_weather_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_weather_dedup_clicked", 
                     "final_result", "success");
    } else {
        log_test_step("test_button_theoretical_weather_dedup", 5, 5, "dedup_complete", 
                     "calc_preliminary_power_dlg", "on_theoretical_weather_dedup_clicked", 
                     "final_result", "partial_failure");
    }
}
//第九部分：默认值按钮
// Ninth part (Default Value Buttons)
void calc_preliminary_power_dlg::on_weather_default_clicked()
{
    log_test_step("test_button_weather_default", 4, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_weather_default_clicked", 
                 "button_name", "weather_default_btn");
    
    // Set default weather parameters
    m_ui->weather_start_datetime->setDateTime(QDateTime::currentDateTime());
    m_ui->weather_end_datetime->setDateTime(QDateTime::currentDateTime().addDays(1));
    m_ui->weather_forecast_tables->setText("weather_forecast_table1,weather_forecast_table2");
    m_ui->weather_forecast_algorithm->setCurrentIndex(0);
    m_ui->weather_forecast_base->setText("1.0");
    m_ui->theoretical_weather_tables->setText("theoretical_weather_table1,theoretical_weather_table2");
    m_ui->theoretical_weather_algorithm->setCurrentIndex(0);
    m_ui->theoretical_weather_base->setText("1.0");
    
    log_test_step("test_button_weather_default", 4, 2, "set_default_values", 
                 "calc_preliminary_power_dlg", "on_weather_default_clicked", 
                 "defaults_set", "true");
    
    update_member_variables();
    log_test_step("test_button_weather_default", 4, 3, "update_ui_controls", 
                 "calc_preliminary_power_dlg", "on_weather_default_clicked", 
                 "ui_updated", "true");
    
    append_log("Weather parameters set to default values");
    log_test_step("test_button_weather_default", 4, 4, "defaults_applied", 
                 "calc_preliminary_power_dlg", "on_weather_default_clicked", 
                 "final_result", "success");
}

void calc_preliminary_power_dlg::on_power_default_clicked()
{
    log_test_step("test_button_power_default", 4, 1, "button_clicked", 
                 "calc_preliminary_power_dlg", "on_power_default_clicked", 
                 "button_name", "power_default_btn");
    
    // Set default power parameters
    m_ui->power_start_datetime->setDateTime(QDateTime::currentDateTime());
    m_ui->power_end_datetime->setDateTime(QDateTime::currentDateTime().addDays(1));
    m_ui->short_power_tables->setText("short_power_table1,short_power_table2");
    m_ui->short_power_algorithm->setCurrentIndex(0);
    m_ui->short_power_base->setText("1000");
    m_ui->ultrashort_power_tables->setText("ultrashort_power_table1,ultrashort_power_table2");
    m_ui->ultrashort_power_algorithm->setCurrentIndex(0);
    m_ui->ultrashort_power_base->setText("1000");
    m_ui->theoretical_power_tables->setText("theoretical_power_table1,theoretical_power_table2");
    m_ui->theoretical_power_algorithm->setCurrentIndex(0);
    m_ui->theoretical_power_base->setText("1000");
    
    log_test_step("test_button_power_default", 4, 2, "set_default_values", 
                 "calc_preliminary_power_dlg", "on_power_default_clicked", 
                 "defaults_set", "true");
    
    update_member_variables();
    log_test_step("test_button_power_default", 4, 3, "update_ui_controls", 
                 "calc_preliminary_power_dlg", "on_power_default_clicked", 
                 "ui_updated", "true");
    
    append_log("Power parameters set to default values");
    log_test_step("test_button_power_default", 4, 4, "defaults_applied", 
                 "calc_preliminary_power_dlg", "on_power_default_clicked", 
                 "final_result", "success");
}
//第十部分：控件变化处理
// Tenth part (Control Change Handling)
void calc_preliminary_power_dlg::on_power_start_datetime_changed(const QDateTime &datetime)
{
    m_power_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Power start time updated: %1").arg(m_power_start_datetime));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_power_end_datetime_changed(const QDateTime &datetime)
{
    m_power_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Power end time updated: %1").arg(m_power_end_datetime));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_weather_start_datetime_changed(const QDateTime &datetime)
{
    m_weather_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Weather start time updated: %1").arg(m_weather_start_datetime));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_weather_end_datetime_changed(const QDateTime &datetime)
{
    m_weather_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Weather end time updated: %1").arg(m_weather_end_datetime));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_short_power_tables_changed()
{
    m_short_power_tables = m_ui->short_power_tables->text();
    append_log(QString("Short-term power tables updated: %1").arg(m_short_power_tables));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_ultrashort_power_tables_changed()
{
    m_ultrashort_power_tables = m_ui->ultrashort_power_tables->text();
    append_log(QString("Ultra-short-term power tables updated: %1").arg(m_ultrashort_power_tables));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_theoretical_power_tables_changed()
{
    m_theoretical_power_tables = m_ui->theoretical_power_tables->text();
    append_log(QString("Theoretical power tables updated: %1").arg(m_theoretical_power_tables));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_weather_forecast_tables_changed()
{
    m_weather_forecast_tables = m_ui->weather_forecast_tables->text();
    append_log(QString("Weather forecast tables updated: %1").arg(m_weather_forecast_tables));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_theoretical_weather_tables_changed()
{
    m_theoretical_weather_tables = m_ui->theoretical_weather_tables->text();
    append_log(QString("Theoretical weather tables updated: %1").arg(m_theoretical_weather_tables));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_short_power_algorithm_changed(int index)
{
    m_short_power_algorithm = m_ui->short_power_algorithm->itemText(index);
    append_log(QString("Short-term power algorithm updated: %1").arg(m_short_power_algorithm));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_ultrashort_power_algorithm_changed(int index)
{
    m_ultrashort_power_algorithm = m_ui->ultrashort_power_algorithm->itemText(index);
    append_log(QString("Ultra-short-term power algorithm updated: %1").arg(m_ultrashort_power_algorithm));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_theoretical_power_algorithm_changed(int index)
{
    m_theoretical_power_algorithm = m_ui->theoretical_power_algorithm->itemText(index);
    append_log(QString("Theoretical power algorithm updated: %1").arg(m_theoretical_power_algorithm));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_weather_forecast_algorithm_changed(int index)
{
    m_weather_forecast_algorithm = m_ui->weather_forecast_algorithm->itemText(index);
    append_log(QString("Weather forecast algorithm updated: %1").arg(m_weather_forecast_algorithm));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_theoretical_weather_algorithm_changed(int index)
{
    m_theoretical_weather_algorithm = m_ui->theoretical_weather_algorithm->itemText(index);
    append_log(QString("Theoretical weather algorithm updated: %1").arg(m_theoretical_weather_algorithm));
    auto_save_config();
}
//第十一部分：基础值变化处理
// Eleventh part (Base Value Change Handling)
void calc_preliminary_power_dlg::on_short_power_base_changed()
{
    m_short_power_base = m_ui->short_power_base->text();
    append_log(QString("Short-term power base value updated: %1").arg(m_short_power_base));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_ultrashort_power_base_changed()
{
    m_ultrashort_power_base = m_ui->ultrashort_power_base->text();
    append_log(QString("Ultra-short-term power base value updated: %1").arg(m_ultrashort_power_base));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_theoretical_power_base_changed()
{
    m_theoretical_power_base = m_ui->theoretical_power_base->text();
    append_log(QString("Theoretical power base value updated: %1").arg(m_theoretical_power_base));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_weather_forecast_base_changed()
{
    m_weather_forecast_base = m_ui->weather_forecast_base->text();
    append_log(QString("Weather forecast base value updated: %1").arg(m_weather_forecast_base));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_theoretical_weather_base_changed()
{
    m_theoretical_weather_base = m_ui->theoretical_weather_base->text();
    append_log(QString("Theoretical weather base value updated: %1").arg(m_theoretical_weather_base));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_station_name_changed()
{
   // m_station_name = m_ui->station_name->text();
    append_log(QString("Station name updated: %1").arg(m_station_name));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_station_capacity_changed()
{
 //   m_station_capacity = m_ui->station_capacity->text();
    append_log(QString("Station capacity updated: %1").arg(m_station_capacity));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_max_efficiency_changed()
{
 //   m_max_efficiency = m_ui->max_efficiency->text();
    append_log(QString("Maximum efficiency updated: %1").arg(m_max_efficiency));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_longitude_changed()
{
//    m_longitude = m_ui->longitude->text();
    append_log(QString("Longitude updated: %1").arg(m_longitude));
    auto_save_config();
}

void calc_preliminary_power_dlg::on_latitude_changed()
{
 //   m_latitude = m_ui->latitude->text();
    append_log(QString("Latitude updated: %1").arg(m_latitude));
    auto_save_config();
}
//第十二部分：数据库连接和自动运行
// Twelfth part (Database Connection and Auto Run)
bool calc_preliminary_power_dlg::check_database_connection(db_mysql_mng::ConnectionType type)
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

void calc_preliminary_power_dlg::set_operations_enabled(bool enabled)
{
    m_ui->short_power_execute->setEnabled(enabled);
    m_ui->ultrashort_power_execute->setEnabled(enabled);
    m_ui->theoretical_power_execute->setEnabled(enabled);
    m_ui->weather_forecast_execute->setEnabled(enabled);
    m_ui->theoretical_weather_execute->setEnabled(enabled);
    m_ui->short_power_dedup->setEnabled(enabled);
    m_ui->ultrashort_power_dedup->setEnabled(enabled);
    m_ui->theoretical_power_dedup->setEnabled(enabled);
    m_ui->weather_forecast_dedup->setEnabled(enabled);
    m_ui->theoretical_weather_dedup->setEnabled(enabled);
}

void calc_preliminary_power_dlg::start_auto_run()
{
    m_autoRunning = true;
    m_ui->auto_run_btn->setEnabled(false);
    m_ui->stop_auto_run_btn->setEnabled(true);
    
    // Set auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(true, m_moduleName);
    }
    
    // Start timer, execute every 5 minutes
    m_autoRunTimer->start(5 * 60 * 1000);
    
    // Execute immediately once
    QTimer::singleShot(1000, this, &calc_preliminary_power_dlg::execute_auto_run_tasks);
    
    append_log("Auto run started successfully with persistent connection");
}

void calc_preliminary_power_dlg::stop_auto_run()
{
    m_autoRunning = false;
    
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
    }
    
    m_ui->auto_run_btn->setEnabled(true);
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

void calc_preliminary_power_dlg::on_auto_run_timeout()
{
    if (m_autoRunning) {
        execute_auto_run_tasks();
    }
}

void calc_preliminary_power_dlg::execute_auto_run_tasks()
{
    if (!m_autoRunning) return;
    
    append_log("Executing auto run tasks...");
    
    // Check if persistent connection is still valid
    if (!check_database_connection(db_mysql_mng::PersistentConnection)) {
        append_log("Persistent connection lost, stopping auto run");
        stop_auto_run();
        return;
    }
    
    // Execute automatic data completion tasks
    try {
        QDateTime now = QDateTime::currentDateTime();
        QDateTime startTime = now.addSecs(-3600); // Past 1 hour
        QDateTime endTime = now.addSecs(3600);    // Future 1 hour
        
        // Execute various data completion operations
        bool success1 = m_runfill.fill_forecastpower_data(startTime, endTime,
                                                         m_short_power_algorithm, 
                                                         m_short_power_tables.split(",", QString::SkipEmptyParts));
        
        bool success2 = m_runfill.fill_forecastweather_data(startTime, endTime,
                                                          m_weather_forecast_algorithm,
                                                          m_weather_forecast_tables.split(",", QString::SkipEmptyParts));
        
        if (success1 && success2) {
            append_log("Auto run tasks completed successfully");
        } else {
            append_log("Some auto run tasks failed");
        }
        
    } catch (const std::exception& e) {
        append_log(QString("Auto run task error: %1").arg(e.what()));
    }
}
//第十三部分：自动保存和日志方法
// Thirteenth part (Auto Save and Log Methods)
void calc_preliminary_power_dlg::auto_save_config()
{
    static QTimer* auto_save_timer = nullptr;
    if (!auto_save_timer) {
        auto_save_timer = new QTimer(this);
        auto_save_timer->setSingleShot(true);
        connect(auto_save_timer, &QTimer::timeout, this, &calc_preliminary_power_dlg::save_config);
    }
    
    // Restart timer, auto save after 2 seconds of inactivity
    auto_save_timer->start(2000);
}

void calc_preliminary_power_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
     m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp).arg(message));
    
    // Also use Logger to record
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "calc_preliminary_power_dlg", 
                     "append_log_message", "message", message);
    }
}



// Data deduplication functions
bool calc_preliminary_power_dlg::deduplicate_power_data(const QString &table_type, const QString &table_names)
{
    append_log(QString("Deduplicating %1 power data").arg(table_type));
    QDateTime power_start = QDateTime::fromString(m_power_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime power_end = QDateTime::fromString(m_power_end_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime weather_start = QDateTime::fromString(m_weather_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime weather_end = QDateTime::fromString(m_weather_end_datetime, "yyyy-MM-dd 00:00:00");

    QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    
    for (const QString &table : tables) {
        bool success = false;
        if (table_type.contains("short", Qt::CaseInsensitive) || 
            table_type.contains("ultrashort", Qt::CaseInsensitive)) {
            success = m_runfill.duplicate_forecast_data(power_start,power_end,table.trimmed());
        } else
        {
            success = m_runfill.duplicate_measure_data(weather_start,weather_end,table.trimmed());
        }
        
        if (!success) {
            all_success = false;
            append_log(QString("Failed to deduplicate table: %1").arg(table));
        }
    }
    
    return all_success;
}

bool calc_preliminary_power_dlg::deduplicate_weather_data(const QString &table_names)
{
    append_log("Deduplicating weather data");
    
    QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime weather_start = QDateTime::fromString(m_weather_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime weather_end = QDateTime::fromString(m_weather_end_datetime, "yyyy-MM-dd 00:00:00");
    for (const QString &table : tables) {
        bool success = m_runfill.duplicate_forecast_data(weather_start,weather_end,table.trimmed());
        if (!success) {
            all_success = false;
            append_log(QString("Failed to deduplicate table: %1").arg(table));
        }
    }
    
    return all_success;
}
