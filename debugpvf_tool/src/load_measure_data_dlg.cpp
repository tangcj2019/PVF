#include "load_measure_data_dlg.h"
#include "ui_load_measure_data_dlg.h"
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

// Part 1: Constructor, Destructor and Initial Configuration
load_measure_data_dlg::load_measure_data_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::load_measure_data_dlg)
    , m_physical_model()  // Stack object initialization
    , m_dbManager(nullptr)
    , m_autoRunTimer(nullptr)
    , m_autoRunning(false)
    , m_moduleName("load_measure_data")
    , m_lastWeatherDataTime(QDateTime::currentDateTime().addSecs(-900)) // 初始化为15分钟前
    , m_lastPowerDataTime(QDateTime::currentDateTime().addSecs(-900))   // 初始化为15分钟前
    , m_logger(Logger::getInstance())  // Get global logger instance
{
    m_ui->setupUi(this);
    
    // First try to load database configuration from global
    loadInitialDatabaseConfig();
    
    setup_ui();
    setup_connections();
    setup_database_connections();
    load_config();
    update_member_variables();
}

load_measure_data_dlg::~load_measure_data_dlg()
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
    // 重置时间戳，保持1分钟差距
        m_lastWeatherDataTime = QDateTime::currentDateTime().addSecs(-900);
        m_lastPowerDataTime = QDateTime::currentDateTime().addSecs(-900);
    delete m_ui;
}

void load_measure_data_dlg::loadInitialDatabaseConfig()
{
    log_test_step("load_initial_database_config", 3, 1, "start_config_loading", 
                 "load_measure_data_dlg", "loadinitialdatabaseconfig", 
                 "step", "1/3");
    
    // If manager not obtained, load global configuration
    if (!m_dbManager) {
        m_currentDbConfig = db_manager::loadGlobalConfig();
        log_test_step("load_initial_database_config", 3, 3, "load_global_config_fallback", 
                     "load_measure_data_dlg", "loadglobalconfig", 
                     "config_host", m_currentDbConfig.host);
    } else {
        m_currentDbConfig = m_dbManager->getConfig();
        log_test_step("load_initial_database_config", 3, 3, "get_config_from_manager", 
                     "load_measure_data_dlg", "getconfig", 
                     "config_host", m_currentDbConfig.host);
    }
}

void load_measure_data_dlg::log_test_step(const QString& test_name, int total_steps, int current_step, 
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
    
    // Use Logger class to record
    if (m_logger) {
        m_logger->log(Logger::INFO, function_name, class_name, step_name, variable_name, variable_value);
    }
}

void load_measure_data_dlg::update_member_variables()
{
    // 更新所有成员变量为当前控件值
    m_inverter_start_datetime = m_ui->inverter_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_inverter_end_datetime = m_ui->inverter_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_weather_start_datetime = m_ui->weather_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_weather_end_datetime = m_ui->weather_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_inverter_state_tables = m_ui->inverter_state_tables->text();
    m_measure_power_tables = m_ui->measure_power_tables->text();
    m_start_capacity_tables = m_ui->start_capacity_tables->text();
    m_calculate_sum_tables = m_ui->calculate_sum_tables->text();
    m_weather_tables = m_ui->weather_tables->text();
    m_inverter_state_algorithm = m_ui->inverter_state_algorithm->currentText();
    m_measure_power_algorithm = m_ui->measure_power_algorithm->currentText();
    m_start_capacity_algorithm = m_ui->start_capacity_algorithm->currentText();
    m_calculate_sum_algorithm = m_ui->calculate_sum_algorithm->currentText();
    m_weather_algorithm = m_ui->weather_algorithm->currentText();
    m_inverter_state_base = m_ui->inverter_state_base->text();
    m_measure_power_base = m_ui->measure_power_base->text();
    m_start_capacity_base = m_ui->start_capacity_base->text();
    m_calculate_sum_base = m_ui->calculate_sum_base->text();
    m_weather_base = m_ui->weather_base->text();
    m_station_name = "INT";
    m_station_capacity = "20";
    m_max_efficiency = "0.9";
    m_longitude = "118";
    m_latitude = "32";

    m_total_e_tables = m_ui->total_e_tables->text();
    m_total_e_algorithm = m_ui->total_e_algorithm->currentText();
    m_total_e_base = m_ui->total_e_base->text();
    m_total_p_tables = m_ui->total_p_tables->text();
    m_total_p_algorithm = m_ui->total_p_algorithm->currentText();
    m_total_p_base = m_ui->total_p_base->text();
    m_total_kjrl_tables = m_ui->total_kjrl_tables->text();
    m_total_kjrl_algorithm = m_ui->total_kjrl_algorithm->currentText();
    m_total_kjrl_base = m_ui->total_kjrl_base->text();

    // 修复：添加自动运行时间成员变量更新
    m_auto_run_start_datetime = m_ui->auto_run_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_auto_run_end_datetime = m_ui->auto_run_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_http_api = m_ui->http_api_edit->text();
}

void load_measure_data_dlg::setup_ui()
{
    log_test_step("setup_ui", 6, 1, "start_ui_setup", 
                 "load_measure_data_dlg", "setup_ui", 
                 "step", "1/6");
    
    // Set main window size
    resize(1200, 900);
    setMinimumSize(1200, 900);

    // Set main splitter ratio
    QList<int> main_sizes;
    main_sizes << height() / 8 << height() * 5 / 8 << height() / 4;
    m_ui->main_splitter->setSizes(main_sizes);

    // Set middle split ratio
    QList<int> middle_sizes;
    middle_sizes << width() / 2 << width() / 2;
    m_ui->middle_splitter->setSizes(middle_sizes);

    log_test_step("setup_ui", 6, 2, "set_splitter_sizes", 
                 "load_measure_data_dlg", "setup_ui", 
                 "splitter_configured", "true");

    // Initialize time controls
    QDateTime now = QDateTime::currentDateTime();
    m_ui->inverter_start_datetime->setDateTime(now);
    m_ui->inverter_end_datetime->setDateTime(now.addDays(1));
    m_ui->weather_start_datetime->setDateTime(now);
    m_ui->weather_end_datetime->setDateTime(now.addDays(1));

    log_test_step("setup_ui", 6, 3, "initialize_datetime_controls", 
                 "load_measure_data_dlg", "setup_ui", 
                 "datetime_controls_initialized", "true");

    // Set run mode combo box
    // 修复：正确初始化自动运行时间控件
        m_ui->auto_run_start_datetime->setDateTime(now);
        m_ui->auto_run_end_datetime->setDateTime(now.addDays(1));




    // Set data completion algorithm combo boxes
    QStringList algorithms = {"Measured Value _Previous One", "Physical Simulator"};
    m_ui->inverter_state_algorithm->addItems(algorithms);
    m_ui->measure_power_algorithm->addItems(algorithms);
    m_ui->start_capacity_algorithm->addItems(algorithms);
    m_ui->calculate_sum_algorithm->addItems(algorithms);
    m_ui->weather_algorithm->addItems(algorithms);

    m_ui->total_e_algorithm->addItems(algorithms);
        m_ui->total_p_algorithm->addItems(algorithms);
        m_ui->total_kjrl_algorithm->addItems(algorithms);
         m_ui->weather_algorithm->addItems(algorithms);

    log_test_step("setup_ui", 6, 4, "initialize_combo_boxes", 
                 "load_measure_data_dlg", "setup_ui", 
                 "combo_boxes_initialized", "true");

    // Initialize auto run timer
    m_autoRunTimer = new QTimer(this);
    connect(m_autoRunTimer, &QTimer::timeout, this, &load_measure_data_dlg::on_auto_run_timeout);

    log_test_step("setup_ui", 6, 5, "initialize_auto_run_timer", 
                 "load_measure_data_dlg", "setup_ui", 
                 "auto_run_timer_initialized", "true");

    append_log("Measured Data Loading Interface Initialization Completed");
    
    log_test_step("setup_ui", 6, 6, "ui_setup_complete", 
                 "load_measure_data_dlg", "setup_ui", 
                 "setup_result", "success");
}

void load_measure_data_dlg::setup_connections()
{
    log_test_step("setup_connections", 10, 1, "start_connection_setup", 
                 "load_measure_data_dlg", "setup_connections", 
                 "step", "1/10");
    
    // Configuration buttons
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &load_measure_data_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &load_measure_data_dlg::on_load_config_clicked);

    log_test_step("setup_connections", 10, 2, "connect_config_buttons", 
                 "load_measure_data_dlg", "setup_connections", 
                 "config_buttons_connected", "true");

    // Execute buttons
    connect(m_ui->inverter_state_execute, &QPushButton::clicked, this, &load_measure_data_dlg::on_inverter_state_execute_clicked);
    connect(m_ui->measure_power_execute, &QPushButton::clicked, this, &load_measure_data_dlg::on_measure_power_execute_clicked);
    connect(m_ui->start_capacity_execute, &QPushButton::clicked, this, &load_measure_data_dlg::on_start_capacity_execute_clicked);
    connect(m_ui->calculate_sum_execute, &QPushButton::clicked, this, &load_measure_data_dlg::on_calculate_sum_execute_clicked);
    connect(m_ui->weather_execute_btn, &QPushButton::clicked, this, &load_measure_data_dlg::on_weather_execute_clicked);

    // 新增控件的连接
    // Total E 控件
    connect(m_ui->total_e_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_total_e_tables_changed);
    connect(m_ui->total_e_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_total_e_algorithm_changed);
    connect(m_ui->total_e_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_total_e_base_changed);
    connect(m_ui->total_e_execute, &QPushButton::clicked, this, &load_measure_data_dlg::on_total_e_execute_clicked);
    connect(m_ui->total_e_dedup, &QPushButton::clicked, this, &load_measure_data_dlg::on_total_e_dedup_clicked);

    // Total P 控件
    connect(m_ui->total_p_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_total_p_tables_changed);
    connect(m_ui->total_p_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_total_p_algorithm_changed);
    connect(m_ui->total_p_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_total_p_base_changed);
    connect(m_ui->total_p_execute, &QPushButton::clicked, this, &load_measure_data_dlg::on_total_p_execute_clicked);
    connect(m_ui->total_p_dedup, &QPushButton::clicked, this, &load_measure_data_dlg::on_total_p_dedup_clicked);

    // Total KJRL 控件
    connect(m_ui->total_kjrl_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_total_kjrl_tables_changed);
    connect(m_ui->total_kjrl_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_total_kjrl_algorithm_changed);
    connect(m_ui->total_kjrl_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_total_kjrl_base_changed);
    connect(m_ui->total_kjrl_execute, &QPushButton::clicked, this, &load_measure_data_dlg::on_total_kjrl_execute_clicked);
    connect(m_ui->total_kjrl_dedup, &QPushButton::clicked, this, &load_measure_data_dlg::on_total_kjrl_dedup_clicked);
    
    log_test_step("setup_connections", 10, 3, "connect_execute_buttons", 
                 "load_measure_data_dlg", "setup_connections", 
                 "execute_buttons_connected", "true");

    // Deduplication buttons
    connect(m_ui->inverter_state_dedup, &QPushButton::clicked, this, &load_measure_data_dlg::on_inverter_state_dedup_clicked);
    connect(m_ui->measure_power_dedup, &QPushButton::clicked, this, &load_measure_data_dlg::on_measure_power_dedup_clicked);
    connect(m_ui->start_capacity_dedup, &QPushButton::clicked, this, &load_measure_data_dlg::on_start_capacity_dedup_clicked);
    connect(m_ui->calculate_sum_dedup, &QPushButton::clicked, this, &load_measure_data_dlg::on_calculate_sum_dedup_clicked);
    connect(m_ui->weather_dedup_btn, &QPushButton::clicked, this, &load_measure_data_dlg::on_weather_dedup_clicked);

    log_test_step("setup_connections", 10, 4, "connect_dedup_buttons", 
                 "load_measure_data_dlg", "setup_connections", 
                 "dedup_buttons_connected", "true");

    // Auto run buttons
    connect(m_ui->auto_run_btn, &QPushButton::clicked, this, &load_measure_data_dlg::on_auto_run_clicked);
    connect(m_ui->stop_auto_run_btn, &QPushButton::clicked, this, &load_measure_data_dlg::on_stop_auto_run_clicked);

    log_test_step("setup_connections", 10, 5, "connect_auto_run_buttons", 
                 "load_measure_data_dlg", "setup_connections", 
                 "auto_run_buttons_connected", "true");

    // DateTime controls
    connect(m_ui->inverter_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &load_measure_data_dlg::on_inverter_start_datetime_changed);
    connect(m_ui->inverter_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &load_measure_data_dlg::on_inverter_end_datetime_changed);
    connect(m_ui->weather_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &load_measure_data_dlg::on_weather_start_datetime_changed);
    connect(m_ui->weather_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &load_measure_data_dlg::on_weather_end_datetime_changed);

    // 新增自动运行时间控件连接
    connect(m_ui->auto_run_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &load_measure_data_dlg::on_auto_run_start_datetime_changed);
    connect(m_ui->auto_run_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &load_measure_data_dlg::on_auto_run_end_datetime_changed);

    log_test_step("setup_connections", 10, 6, "connect_datetime_controls", 
                 "load_measure_data_dlg", "setup_connections", 
                 "datetime_controls_connected", "true");

    // Table name inputs
    connect(m_ui->inverter_state_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_inverter_state_tables_changed);
    connect(m_ui->measure_power_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_measure_power_tables_changed);
    connect(m_ui->start_capacity_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_start_capacity_tables_changed);
    connect(m_ui->calculate_sum_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_calculate_sum_tables_changed);
    connect(m_ui->weather_tables, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_weather_tables_changed);

    // HTTP API input
    connect(m_ui->http_api_edit, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_http_api_changed);

    log_test_step("setup_connections", 10, 7, "connect_input_controls", 
                 "load_measure_data_dlg", "setup_connections", 
                 "input_controls_connected", "true");

    // Algorithm combo boxes
    connect(m_ui->inverter_state_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_inverter_state_algorithm_changed);
    connect(m_ui->measure_power_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_measure_power_algorithm_changed);
    connect(m_ui->start_capacity_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_start_capacity_algorithm_changed);
    connect(m_ui->calculate_sum_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_calculate_sum_algorithm_changed);
    connect(m_ui->weather_algorithm, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &load_measure_data_dlg::on_weather_algorithm_changed);

    log_test_step("setup_connections", 10, 8, "connect_algorithm_combos", 
                 "load_measure_data_dlg", "setup_connections", 
                 "algorithm_combos_connected", "true");

    // Base value inputs
    connect(m_ui->inverter_state_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_inverter_state_base_changed);
    connect(m_ui->measure_power_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_measure_power_base_changed);
    connect(m_ui->start_capacity_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_start_capacity_base_changed);
    connect(m_ui->calculate_sum_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_calculate_sum_base_changed);
    connect(m_ui->weather_base, &QLineEdit::textChanged, this, &load_measure_data_dlg::on_weather_base_changed);

    log_test_step("setup_connections", 10, 9, "connect_base_value_inputs", 
                 "load_measure_data_dlg", "setup_connections", 
                 "base_value_inputs_connected", "true");

    log_test_step("setup_connections", 10, 10, "connections_complete", 
                 "load_measure_data_dlg", "setup_connections", 
                 "setup_result", "success");
}

void load_measure_data_dlg::setup_database_connections()
{
    log_test_step("setup_database_connections", 2, 1, "start_database_connection_setup", 
                 "load_measure_data_dlg", "setup_database_connections", 
                 "step", "1/2");
    
    append_log("Database signal connections established");
    
    log_test_step("setup_database_connections", 2, 2, "database_connections_complete", 
                 "load_measure_data_dlg", "setup_database_connections", 
                 "setup_result", "success");
}

// Part 2: Database Configuration Management
void load_measure_data_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    // Connect database signals
    if (m_dbManager) {
        m_runfill.setDatabaseManager(m_dbManager);
        connect(m_dbManager.get(), &db_mysql_mng::connectionStatusChanged,
                this, &load_measure_data_dlg::onDatabaseConnectionChanged);
        connect(m_dbManager.get(), &db_mysql_mng::autoRunStatusChanged,
                this, &load_measure_data_dlg::onAutoRunStatusChanged);
        
        // Update current configuration
        m_currentDbConfig = m_dbManager->getConfig();
    }

    append_log("Database manager injected successfully");
}

void load_measure_data_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    log_test_step("test_database_config_update", 3, 1, "receive_new_config", 
                 "load_measure_data_dlg", "updatedatabaseconfig", 
                 "config_received", "true");
    
    append_log("Receiving new database configuration");
    
    // Update local database manager configuration
    if (m_dbManager) {
        m_dbManager->setConfig(newConfig);
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_manager_config", 
                     "load_measure_data_dlg", "updatedatabaseconfig", 
                     "manager_updated", "true");
        
        // If auto run is in progress, reconnect persistent connection
        if (m_autoRunning) {
            m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
            if (!m_dbManager->connectDB(db_mysql_mng::PersistentConnection)) {
                append_log("Failed to reconnect persistent connection with new configuration");
                stop_auto_run();
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "load_measure_data_dlg", "updatedatabaseconfig", 
                             "reconnect_result", "failed");
            } else {
                append_log("Persistent connection reconnected with new configuration");
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "load_measure_data_dlg", "updatedatabaseconfig", 
                             "reconnect_result", "success");
            }
        } else {
            log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                         "load_measure_data_dlg", "updatedatabaseconfig", 
                         "reconnect_result", "not_needed");
        }
    } else {
        // If no database manager, only update local configuration
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_local_config", 
                     "load_measure_data_dlg", "updatedatabaseconfig", 
                     "local_config_updated", "true");
        log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                     "load_measure_data_dlg", "updatedatabaseconfig", 
                     "reconnect_result", "no_manager");
    }
}

void load_measure_data_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    QString connType = (type == db_mysql_mng::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";
    append_log(QString("Database %1 connection %2").arg(connType).arg(status));
    
    // Update operation button status
    if (type == db_mysql_mng::TemporaryConnection) {
        set_operations_enabled(connected);
    }
}

void load_measure_data_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    // Only care about auto run status changes of other modules (optional)
    if (moduleName != m_moduleName) {
        append_log(QString("Auto run %1 in %2").arg(running ? "started" : "stopped").arg(moduleName));
    }
}

db_config load_measure_data_dlg::getCurrentDatabaseConfig() const
{
    if (m_dbManager) {
        return m_dbManager->getConfig();
    }
    return m_currentDbConfig;
}

void load_measure_data_dlg::validateDatabaseConfig(const db_config& config)
{
    log_test_step("validate_database_config", 4, 1, "start_validation", 
                 "load_measure_data_dlg", "validatedatabaseconfig", 
                 "config_host", config.host);
    
    // Check required fields
    bool isValid = !config.host.isEmpty() && 
                   !config.port.isEmpty() && 
                   !config.dbname.isEmpty() &&
                   !config.user.isEmpty();
    
    log_test_step("validate_database_config", 4, 2, "check_required_fields", 
                 "load_measure_data_dlg", "validatedatabaseconfig", 
                 "required_fields_valid", isValid ? "true" : "false");
    
    // Check port validity
    bool portValid = false;
    int port = config.port.toInt(&portValid);
    if (portValid) {
        portValid = (port > 0 && port <= 65535);
    }
    
    log_test_step("validate_database_config", 4, 3, "check_port_validity", 
                 "load_measure_data_dlg", "validatedatabaseconfig", 
                 "port_valid", portValid ? "true" : "false");
    
    bool overallValid = isValid && portValid;
    log_test_step("validate_database_config", 4, 4, "validation_complete", 
                 "load_measure_data_dlg", "validatedatabaseconfig", 
                 "overall_valid", overallValid ? "true" : "false");
}

void load_measure_data_dlg::applyDatabaseConfig(const db_config& config)
{
    log_test_step("apply_database_config", 3, 1, "start_apply_config", 
                 "load_measure_data_dlg", "applydatabaseconfig", 
                 "config_host", config.host);
    
    // Validate configuration
    validateDatabaseConfig(config);
    
    // Apply configuration
    if (m_dbManager) {
        m_dbManager->setConfig(config);
        log_test_step("apply_database_config", 3, 2, "update_database_manager", 
                     "load_measure_data_dlg", "applydatabaseconfig", 
                     "manager_updated", "true");
    }
    
    m_currentDbConfig = config;
    log_test_step("apply_database_config", 3, 3, "update_local_config", 
                 "load_measure_data_dlg", "applydatabaseconfig", 
                 "local_config_updated", "true");
}

bool load_measure_data_dlg::checkDatabaseConnection()
{
    if (!m_dbManager) {
        append_log("Error: Database manager is not available");
        return false;
    }

    bool isConnected = m_dbManager->isConnected(db_mysql_mng::TemporaryConnection);
    if (!isConnected) {
        append_log("Warning: Database connection is not established");
    } else {
        append_log("Success: Database connection is active");
    }
    return isConnected;
}

bool load_measure_data_dlg::initializeDatabaseConnection()
{
    if (!m_dbManager) {
        append_log("Error: Cannot initialize database connection: manager is null");
        return false;
    }
    // Create temporary connection for UI operations
    QString connectionName = getConnectionName() + "_TEMP";
    bool success = m_dbManager->createTemporaryConnection(connectionName);
    if (success) {
        append_log("Success: Temporary database connection established: " + connectionName);
    } else {
        append_log("Error: Failed to establish temporary database connection");
    }

    return success;
}

void load_measure_data_dlg::cleanupDatabaseConnection()
{
    if (m_dbManager) {
        QString connectionName = getConnectionName() + "_TEMP";
        m_dbManager->closeTemporaryConnection(connectionName);
        append_log("Cleanup: Temporary database connection cleaned up: " + connectionName);
    }
}

QString load_measure_data_dlg::getConnectionName() const
{
    return "load_measure_data_dlg";
}

bool load_measure_data_dlg::check_database_connection(db_mysql_mng::ConnectionType type)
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

void load_measure_data_dlg::set_operations_enabled(bool enabled)
{
    m_ui->inverter_state_execute->setEnabled(enabled);
    m_ui->measure_power_execute->setEnabled(enabled);
    m_ui->start_capacity_execute->setEnabled(enabled);
    m_ui->calculate_sum_execute->setEnabled(enabled);
    m_ui->weather_execute_btn->setEnabled(enabled);
    m_ui->inverter_state_dedup->setEnabled(enabled);
    m_ui->measure_power_dedup->setEnabled(enabled);
    m_ui->start_capacity_dedup->setEnabled(enabled);
    m_ui->calculate_sum_dedup->setEnabled(enabled);
    m_ui->weather_dedup_btn->setEnabled(enabled);

    m_ui->total_e_execute->setEnabled(enabled);
       m_ui->total_e_dedup->setEnabled(enabled);
       m_ui->total_p_execute->setEnabled(enabled);
       m_ui->total_p_dedup->setEnabled(enabled);
       m_ui->total_kjrl_execute->setEnabled(enabled);
       m_ui->total_kjrl_dedup->setEnabled(enabled);


}
// Part 3: Business Logic Implementation
// Total E 执行按钮
void load_measure_data_dlg::on_total_e_execute_clicked()
{
    log_test_step("test_button_total_e", 5, 1, "button_clicked",
                 "load_measure_data_dlg", "on_total_e_execute_clicked",
                 "button_name", "total_e_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_total_e", 5, 2, "check_database",
                     "load_measure_data_dlg", "check_database_connection",
                     "db_connected", "false");
        return;
    }

    log_test_step("test_button_total_e", 5, 2, "check_database",
                 "load_measure_data_dlg", "check_database_connection",
                 "db_connected", "true");

    update_member_variables();
    log_test_step("test_button_total_e", 5, 3, "update_variables",
                 "load_measure_data_dlg", "update_member_variables",
                 "variables_updated", "true");

    append_log("Starting Total E data completion with temporary connection");

    bool success = performInverterOperationWithDB("total_e", m_total_e_tables,
                                                 m_total_e_base, m_total_e_algorithm);

    log_test_step("test_button_total_e", 5, 4, "execute_fill",
                 "load_measure_data_dlg", "performInverterOperationWithDB",
                 "fill_result", success ? "true" : "false");

    if (success) {
        append_log("Total E data completion successful");
        log_test_step("test_button_total_e", 5, 5, "execution_complete",
                     "load_measure_data_dlg", "on_total_e_execute_clicked",
                     "final_result", "success");
    } else {
        append_log("Total E data completion failed");
        log_test_step("test_button_total_e", 5, 5, "execution_complete",
                     "load_measure_data_dlg", "on_total_e_execute_clicked",
                     "final_result", "failed");
    }
}

// Total E 去重按钮
void load_measure_data_dlg::on_total_e_dedup_clicked()
{
    log_test_step("test_button_total_e_dedup", 5, 1, "button_clicked",
                 "load_measure_data_dlg", "on_total_e_dedup_clicked",
                 "button_name", "total_e_dedup");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_total_e_dedup", 5, 2, "check_database",
                     "load_measure_data_dlg", "check_database_connection",
                     "db_connected", "false");
        return;
    }

    log_test_step("test_button_total_e_dedup", 5, 2, "check_database",
                 "load_measure_data_dlg", "check_database_connection",
                 "db_connected", "true");

    update_member_variables();
    log_test_step("test_button_total_e_dedup", 5, 3, "update_variables",
                 "load_measure_data_dlg", "update_member_variables",
                 "variables_updated", "true");

    append_log("Starting Total E data deduplication");

    bool success = performDedupOperationWithDB("total_e", m_total_e_tables);

    log_test_step("test_button_total_e_dedup", 5, 4, "execute_dedup",
                 "load_measure_data_dlg", "performDedupOperationWithDB",
                 "dedup_result", success ? "true" : "false");

    if (success) {
        append_log("Total E data deduplication successful");
        log_test_step("test_button_total_e_dedup", 5, 5, "dedup_complete",
                     "load_measure_data_dlg", "on_total_e_dedup_clicked",
                     "final_result", "success");
    } else {
        append_log("Total E data deduplication failed");
        log_test_step("test_button_total_e_dedup", 5, 5, "dedup_complete",
                     "load_measure_data_dlg", "on_total_e_dedup_clicked",
                     "final_result", "failed");
    }
}

// 类似的实现 Total P 和 Total KJRL 的按钮槽函数
void load_measure_data_dlg::on_total_p_execute_clicked()
{
    // 实现类似 Total E
    log_test_step("test_button_total_p", 5, 1, "button_clicked",
                 "load_measure_data_dlg", "on_total_p_execute_clicked",
                 "button_name", "total_p_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return;
    }

    update_member_variables();
    append_log("Starting Total P data completion with temporary connection");

    bool success = performInverterOperationWithDB("total_p", m_total_p_tables,
                                                 m_total_p_base, m_total_p_algorithm);

    if (success) {
        append_log("Total P data completion successful");
    } else {
        append_log("Total P data completion failed");
    }
}

void load_measure_data_dlg::on_total_p_dedup_clicked()
{
    log_test_step("test_button_total_p_dedup", 5, 1, "button_clicked",
                 "load_measure_data_dlg", "on_total_p_dedup_clicked",
                 "button_name", "total_p_dedup");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return;
    }

    update_member_variables();
    append_log("Starting Total P data deduplication");

    bool success = performDedupOperationWithDB("total_p", m_total_p_tables);

    if (success) {
        append_log("Total P data deduplication successful");
    } else {
        append_log("Total P data deduplication failed");
    }
}

void load_measure_data_dlg::on_total_kjrl_execute_clicked()
{
    log_test_step("test_button_total_kjrl", 5, 1, "button_clicked",
                 "load_measure_data_dlg", "on_total_kjrl_execute_clicked",
                 "button_name", "total_kjrl_execute");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return;
    }

    update_member_variables();
    append_log("Starting Total KJRL data completion with temporary connection");

    bool success = performInverterOperationWithDB("total_kjrl", m_total_kjrl_tables,
                                                 m_total_kjrl_base, m_total_kjrl_algorithm);

    if (success) {
        append_log("Total KJRL data completion successful");
    } else {
        append_log("Total KJRL data completion failed");
    }
}

void load_measure_data_dlg::on_total_kjrl_dedup_clicked()
{
    log_test_step("test_button_total_kjrl_dedup", 5, 1, "button_clicked",
                 "load_measure_data_dlg", "on_total_kjrl_dedup_clicked",
                 "button_name", "total_kjrl_dedup");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return;
    }

    update_member_variables();
    append_log("Starting Total KJRL data deduplication");

    bool success = performDedupOperationWithDB("total_kjrl", m_total_kjrl_tables);

    if (success) {
        append_log("Total KJRL data deduplication successful");
    } else {
        append_log("Total KJRL data deduplication failed");
    }
}
// Total E 控件值改变
void load_measure_data_dlg::on_total_e_tables_changed()
{
    m_total_e_tables = m_ui->total_e_tables->text();
    append_log(QString("Total E tables updated: %1").arg(m_total_e_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_total_e_algorithm_changed(int index)
{
    m_total_e_algorithm = m_ui->total_e_algorithm->itemText(index);
    append_log(QString("Total E algorithm updated: %1").arg(m_total_e_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_total_e_base_changed()
{
    m_total_e_base = m_ui->total_e_base->text();
    append_log(QString("Total E base value updated: %1").arg(m_total_e_base));
    auto_save_config();
}

// Total P 控件值改变
void load_measure_data_dlg::on_total_p_tables_changed()
{
    m_total_p_tables = m_ui->total_p_tables->text();
    append_log(QString("Total P tables updated: %1").arg(m_total_p_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_total_p_algorithm_changed(int index)
{
    m_total_p_algorithm = m_ui->total_p_algorithm->itemText(index);
    append_log(QString("Total P algorithm updated: %1").arg(m_total_p_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_total_p_base_changed()
{
    m_total_p_base = m_ui->total_p_base->text();
    append_log(QString("Total P base value updated: %1").arg(m_total_p_base));
    auto_save_config();
}

// Total KJRL 控件值改变
void load_measure_data_dlg::on_total_kjrl_tables_changed()
{
    m_total_kjrl_tables = m_ui->total_kjrl_tables->text();
    append_log(QString("Total KJRL tables updated: %1").arg(m_total_kjrl_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_total_kjrl_algorithm_changed(int index)
{
    m_total_kjrl_algorithm = m_ui->total_kjrl_algorithm->itemText(index);
    append_log(QString("Total KJRL algorithm updated: %1").arg(m_total_kjrl_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_total_kjrl_base_changed()
{
    m_total_kjrl_base = m_ui->total_kjrl_base->text();
    append_log(QString("Total KJRL base value updated: %1").arg(m_total_kjrl_base));
    auto_save_config();
}
// Execute button functions
void load_measure_data_dlg::on_inverter_state_execute_clicked()
{
    log_test_step("test_button_inverter_state", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_inverter_state_execute_clicked", 
                 "button_name", "inverter_state_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_inverter_state", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_inverter_state", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_inverter_state", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting inverter state data completion with temporary connection");
    
    QDateTime start_time = QDateTime::fromString(m_inverter_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime end_time = QDateTime::fromString(m_inverter_end_datetime, "yyyy-MM-dd hh:mm:ss");
    QStringList table_names = m_inverter_state_tables.split(",", QString::SkipEmptyParts);
    
    bool success = performInverterOperationWithDB("measure_nbqzt", m_inverter_state_tables,
                                                 m_inverter_state_base, m_inverter_state_algorithm);
    
    log_test_step("test_button_inverter_state", 5, 4, "execute_fill", 
                 "load_measure_data_dlg", "performInverterOperationWithDB", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Inverter state data completion successful");
        log_test_step("test_button_inverter_state", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_inverter_state_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Inverter state data completion failed");
        log_test_step("test_button_inverter_state", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_inverter_state_execute_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_measure_power_execute_clicked()
{
    log_test_step("test_button_measure_power", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_measure_power_execute_clicked", 
                 "button_name", "measure_power_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_measure_power", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_measure_power", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_measure_power", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting measure power data completion with temporary connection");
    
    bool success = performInverterOperationWithDB("measure_power_15", m_measure_power_tables,
                                                 m_measure_power_base, m_measure_power_algorithm);
    
    log_test_step("test_button_measure_power", 5, 4, "execute_fill", 
                 "load_measure_data_dlg", "performInverterOperationWithDB", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Measure power data completion successful");
        log_test_step("test_button_measure_power", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_measure_power_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Measure power data completion failed");
        log_test_step("test_button_measure_power", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_measure_power_execute_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_start_capacity_execute_clicked()
{
    log_test_step("test_button_start_capacity", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_start_capacity_execute_clicked", 
                 "button_name", "start_capacity_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_start_capacity", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_start_capacity", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_start_capacity", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting start capacity data completion with temporary connection");
    
    bool success = performInverterOperationWithDB("measure_kjrl", m_start_capacity_tables,
                                                 m_start_capacity_base, m_start_capacity_algorithm);
    
    log_test_step("test_button_start_capacity", 5, 4, "execute_fill", 
                 "load_measure_data_dlg", "performInverterOperationWithDB", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Start capacity data completion successful");
        log_test_step("test_button_start_capacity", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_start_capacity_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Start capacity data completion failed");
        log_test_step("test_button_start_capacity", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_start_capacity_execute_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_calculate_sum_execute_clicked()
{
    log_test_step("test_button_calculate_sum", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_calculate_sum_execute_clicked", 
                 "button_name", "calculate_sum_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_calculate_sum", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_calculate_sum", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_calculate_sum", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting calculate sum data completion with temporary connection");
    
    bool success = performInverterOperationWithDB("total_p", m_calculate_sum_tables,
                                                 m_calculate_sum_base, m_calculate_sum_algorithm);
    
    log_test_step("test_button_calculate_sum", 5, 4, "execute_fill", 
                 "load_measure_data_dlg", "performInverterOperationWithDB", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Calculate sum data completion successful");
        log_test_step("test_button_calculate_sum", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_calculate_sum_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Calculate sum data completion failed");
        log_test_step("test_button_calculate_sum", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_calculate_sum_execute_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_weather_execute_clicked()
{
    log_test_step("test_button_weather", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_weather_execute_clicked", 
                 "button_name", "weather_execute");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_weather", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_weather", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_weather", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting weather data completion with temporary connection");
    
    bool success = performWeatherOperationWithDB(m_weather_tables, m_weather_base, m_weather_algorithm);
    
    log_test_step("test_button_weather", 5, 4, "execute_fill", 
                 "load_measure_data_dlg", "performWeatherOperationWithDB", 
                 "fill_result", success ? "true" : "false");
    
    if (success) {
        append_log("Weather data completion successful");
        log_test_step("test_button_weather", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_weather_execute_clicked", 
                     "final_result", "success");
    } else {
        append_log("Weather data completion failed");
        log_test_step("test_button_weather", 5, 5, "execution_complete", 
                     "load_measure_data_dlg", "on_weather_execute_clicked", 
                     "final_result", "failed");
    }
}

// Deduplication button functions
void load_measure_data_dlg::on_inverter_state_dedup_clicked()
{
    log_test_step("test_button_inverter_state_dedup", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_inverter_state_dedup_clicked", 
                 "button_name", "inverter_state_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_inverter_state_dedup", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_inverter_state_dedup", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_inverter_state_dedup", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting inverter state data deduplication");
    
    bool success = performDedupOperationWithDB("inverter_state", m_inverter_state_tables);
    
    log_test_step("test_button_inverter_state_dedup", 5, 4, "execute_dedup", 
                 "load_measure_data_dlg", "performDedupOperationWithDB", 
                 "dedup_result", success ? "true" : "false");
    
    if (success) {
        append_log("Inverter state data deduplication successful");
        log_test_step("test_button_inverter_state_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_inverter_state_dedup_clicked", 
                     "final_result", "success");
    } else {
        append_log("Inverter state data deduplication failed");
        log_test_step("test_button_inverter_state_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_inverter_state_dedup_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_measure_power_dedup_clicked()
{
    log_test_step("test_button_measure_power_dedup", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_measure_power_dedup_clicked", 
                 "button_name", "measure_power_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_measure_power_dedup", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_measure_power_dedup", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_measure_power_dedup", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting measure power data deduplication");
    
    bool success = performDedupOperationWithDB("measure_power", m_measure_power_tables);
    
    log_test_step("test_button_measure_power_dedup", 5, 4, "execute_dedup", 
                 "load_measure_data_dlg", "performDedupOperationWithDB", 
                 "dedup_result", success ? "true" : "false");
    
    if (success) {
        append_log("Measure power data deduplication successful");
        log_test_step("test_button_measure_power_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_measure_power_dedup_clicked", 
                     "final_result", "success");
    } else {
        append_log("Measure power data deduplication failed");
        log_test_step("test_button_measure_power_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_measure_power_dedup_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_start_capacity_dedup_clicked()
{
    log_test_step("test_button_start_capacity_dedup", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_start_capacity_dedup_clicked", 
                 "button_name", "start_capacity_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_start_capacity_dedup", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_start_capacity_dedup", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_start_capacity_dedup", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting start capacity data deduplication");
    
    bool success = performDedupOperationWithDB("start_capacity", m_start_capacity_tables);
    
    log_test_step("test_button_start_capacity_dedup", 5, 4, "execute_dedup", 
                 "load_measure_data_dlg", "performDedupOperationWithDB", 
                 "dedup_result", success ? "true" : "false");
    
    if (success) {
        append_log("Start capacity data deduplication successful");
        log_test_step("test_button_start_capacity_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_start_capacity_dedup_clicked", 
                     "final_result", "success");
    } else {
        append_log("Start capacity data deduplication failed");
        log_test_step("test_button_start_capacity_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_start_capacity_dedup_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_calculate_sum_dedup_clicked()
{
    log_test_step("test_button_calculate_sum_dedup", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_calculate_sum_dedup_clicked", 
                 "button_name", "calculate_sum_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_calculate_sum_dedup", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_calculate_sum_dedup", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_calculate_sum_dedup", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting calculate sum data deduplication");
    
    bool success = performDedupOperationWithDB("calculate_sum", m_calculate_sum_tables);
    
    log_test_step("test_button_calculate_sum_dedup", 5, 4, "execute_dedup", 
                 "load_measure_data_dlg", "performDedupOperationWithDB", 
                 "dedup_result", success ? "true" : "false");
    
    if (success) {
        append_log("Calculate sum data deduplication successful");
        log_test_step("test_button_calculate_sum_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_calculate_sum_dedup_clicked", 
                     "final_result", "success");
    } else {
        append_log("Calculate sum data deduplication failed");
        log_test_step("test_button_calculate_sum_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_calculate_sum_dedup_clicked", 
                     "final_result", "failed");
    }
}

void load_measure_data_dlg::on_weather_dedup_clicked()
{
    log_test_step("test_button_weather_dedup", 5, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_weather_dedup_clicked", 
                 "button_name", "weather_dedup");
    
    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_weather_dedup", 5, 2, "check_database", 
                     "load_measure_data_dlg", "check_database_connection", 
                     "db_connected", "false");
        return;
    }
    
    log_test_step("test_button_weather_dedup", 5, 2, "check_database", 
                 "load_measure_data_dlg", "check_database_connection", 
                 "db_connected", "true");
    
    update_member_variables();
    log_test_step("test_button_weather_dedup", 5, 3, "update_variables", 
                 "load_measure_data_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting weather data deduplication");
    
    bool success = performDedupOperationWithDB("weather", m_weather_tables);
    
    log_test_step("test_button_weather_dedup", 5, 4, "execute_dedup", 
                 "load_measure_data_dlg", "performDedupOperationWithDB", 
                 "dedup_result", success ? "true" : "false");
    
    if (success) {
        append_log("Weather data deduplication successful");
        log_test_step("test_button_weather_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_weather_dedup_clicked", 
                     "final_result", "success");
    } else {
        append_log("Weather data deduplication failed");
        log_test_step("test_button_weather_dedup", 5, 5, "dedup_complete", 
                     "load_measure_data_dlg", "on_weather_dedup_clicked", 
                     "final_result", "failed");
    }
}



bool load_measure_data_dlg::performWeatherOperationWithDB(const QString &table_names, const QString &base_data, const QString &algorithm)
{
    if (!m_dbManager) {
        append_log("Error: Database manager is not available for weather operation");
        return false;
    }

    // Initialize temporary database connection
    if (!initializeDatabaseConnection()) {
        append_log("Error: Failed to initialize database connection for weather operation");
        return false;
    }

    try {
        QDateTime start_time = m_ui->weather_start_datetime->dateTime();
        QDateTime end_time = m_ui->weather_end_datetime->dateTime();

        append_log("Executing weather data operation with database");
        append_log(QString("Start time: %1, End time: %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
        append_log(QString("Target tables: %1").arg(table_names));
        append_log(QString("Base data: %1").arg(base_data));
        append_log(QString("Algorithm: %1").arg(algorithm));

        // Add actual weather database operation logic here
        bool success = generate_weather_data(table_names, start_time, end_time, 
                                           base_data.toDouble(), algorithm);

        QTimer::singleShot(800, this, [this]() {
            append_log("Success: Weather data completion finished");
            cleanupDatabaseConnection();
        });

        return success;
    } catch (const std::exception &e) {
        append_log(QString("Error: Weather operation failed: %1").arg(e.what()));
        cleanupDatabaseConnection();
        return false;
    }
}

bool load_measure_data_dlg::performDedupOperationWithDB(const QString &table_type, const QString &table_names)
{
    if (!m_dbManager) {
        append_log("Error: Database manager is not available for deduplication");
        return false;
    }

    // Initialize temporary database connection
    if (!initializeDatabaseConnection()) {
        append_log("Error: Failed to initialize database connection for deduplication");
        return false;
    }

    try {
        append_log(QString("Executing %1 deduplication with database").arg(table_type));
        append_log(QString("Target tables: %1").arg(table_names));

        bool success = false;
        if (table_type == "weather") {
            success = deduplicate_weather_data(table_names);
        } else {
            success = deduplicate_measure_data(table_names);
        }

        QTimer::singleShot(500, this, [this, table_type]() {
            append_log(QString("Success: %1 deduplication finished").arg(table_type));
            cleanupDatabaseConnection();
        });

        return success;
    } catch (const std::exception &e) {
        append_log(QString("Error: Deduplication failed: %1").arg(e.what()));
        cleanupDatabaseConnection();
        return false;
    }
}

// Part 4: Auxiliary Functions and Event Handling

// Auto run control functions
void load_measure_data_dlg::on_auto_run_clicked()
{
    log_test_step("test_button_auto_run", 5, 1, "button_clicked",
                 "load_measure_data_dlg", "on_auto_run_clicked",
                 "button_name", "auto_run_btn");

    if (m_autoRunning)
    {
        append_log("Auto run is already started");
        log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status",
                     "load_measure_data_dlg", "on_auto_run_clicked",
                     "already_running", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active",
                     "load_measure_data_dlg", "on_auto_run_clicked",
                     "final_status", "already_running");
      //  return;
    }

    log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status",
                 "load_measure_data_dlg", "on_auto_run_clicked",
                 "already_running", "false");

    update_member_variables();
    log_test_step("test_button_auto_run", 5, 3, "update_variables",
                 "load_measure_data_dlg", "update_member_variables",
                 "variables_updated", "true");

    // 新增：验证自动运行时间范围
    QDateTime currentTime = QDateTime::currentDateTime();
    QDateTime autoRunStart = QDateTime::fromString(m_auto_run_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime autoRunEnd = QDateTime::fromString(m_auto_run_end_datetime, "yyyy-MM-dd hh:mm:ss");


    append_log("Starting auto run with persistent database connection");

    // 启动自动运行使用持久化连接
   // if (check_database_connection(db_mysql_mng::PersistentConnection))
     if (check_database_connection(db_mysql_mng::TemporaryConnection))
    {
        start_auto_run();
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run",
                     "load_measure_data_dlg", "start_auto_run",
                     "auto_run_started", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active",
                     "load_measure_data_dlg", "on_auto_run_clicked",
                     "final_status", "running");
    }
    else
    {
        append_log("Failed to start auto run - persistent database connection failed");
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run",
                     "load_measure_data_dlg", "start_auto_run",
                     "auto_run_started", "false");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active",
                     "load_measure_data_dlg", "on_auto_run_clicked",
                     "final_status", "failed");
    }














}

void load_measure_data_dlg::on_stop_auto_run_clicked()
{
    log_test_step("test_button_stop_auto_run", 4, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_stop_auto_run_clicked", 
                 "button_name", "stop_auto_run_btn");
    
    if (!m_autoRunning) {
        append_log("Auto run is not running");
        log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                     "load_measure_data_dlg", "on_stop_auto_run_clicked", 
                     "currently_running", "false");
        log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                     "load_measure_data_dlg", "on_stop_auto_run_clicked", 
                     "final_status", "already_stopped");
        return;
    }
    
    log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                 "load_measure_data_dlg", "on_stop_auto_run_clicked", 
                 "currently_running", "true");
    
    append_log("Stopping auto run and closing persistent connection");
    stop_auto_run();
    
    log_test_step("test_button_stop_auto_run", 4, 3, "stop_auto_run", 
                 "load_measure_data_dlg", "stop_auto_run", 
                 "auto_run_stopped", "true");
    log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                 "load_measure_data_dlg", "on_stop_auto_run_clicked", 
                 "final_status", "stopped");
}

void load_measure_data_dlg::start_auto_run()
{
    m_autoRunning = true;
    m_ui->auto_run_btn->setEnabled(false);
    m_ui->stop_auto_run_btn->setEnabled(true);
    
    // Set auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(true, m_moduleName);
    }
    
    // Start timer, execute every 15 minutes for measured data
    m_autoRunTimer->start(15 * 60 * 1000);
    
    // Execute immediately once
    QTimer::singleShot(1000, this, &load_measure_data_dlg::execute_auto_run_tasks);
    
    append_log("Auto run started successfully with persistent connection - 15 minute interval");
}

void load_measure_data_dlg::stop_auto_run()
{
    m_autoRunning = false;
    
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
    }
    
    m_ui->auto_run_btn->setEnabled(true);
    m_ui->stop_auto_run_btn->setEnabled(false);

    // 重置时间戳
       m_lastWeatherDataTime = QDateTime::currentDateTime().addSecs(-900);
       m_lastPowerDataTime = QDateTime::currentDateTime().addSecs(-900);
    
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

void load_measure_data_dlg::on_auto_run_timeout()
{
    if (m_autoRunning) {
        execute_auto_run_tasks();
    }
}


void load_measure_data_dlg::execute_auto_run_tasks()
{
    if (!m_autoRunning) return;

    append_log("--------");

    // 检查持久化连接是否仍然有效
    if (!check_database_connection(db_mysql_mng::PersistentConnection)) {
        append_log("Persistent connection lost, stopping auto run");
        stop_auto_run();
        return;
    }

    // 新增：检查当前时间是否在自动运行时间范围内
   //批量生成
    QDateTime autoRunStart = QDateTime::fromString(m_auto_run_start_datetime, "yyyy-MM-dd hh:mm:ss");
    int minute = autoRunStart.time().minute();
    int roundedMinute = (minute / 15) * 15;
    autoRunStart.setTime(QTime(autoRunStart.time().hour(), roundedMinute, 0));

    QDateTime autoRunEnd = QDateTime::fromString(m_auto_run_end_datetime, "yyyy-MM-dd hh:mm:ss");
    int minute1 = autoRunStart.time().minute();
    int roundedMinute1 = (minute1 / 15) * 15;
    autoRunEnd.setTime(QTime(autoRunEnd.time().hour(), roundedMinute1, 0));
    // 执行自动测量数据生成任务
    try {

        // 执行所有5个测量数据表操作
        bool success1 = generate_measure_data("measure_nbqzt", m_inverter_state_tables,
                                            autoRunStart, autoRunEnd,
                                            m_inverter_state_base.toDouble(),
                                            m_inverter_state_algorithm);
        if(!success1)
        {
            append_log("execute_auto_run_tasks() ----measure_nbqzt------failed--");
        }

        bool success2 = generate_measure_data("measure_power_15", m_measure_power_tables,
                                            autoRunStart, autoRunEnd,
                                            m_measure_power_base.toDouble(),
                                            m_measure_power_algorithm);
        if(!success2)
        {
            append_log("execute_auto_run_tasks() ----measure_power_15------failed--");
        }

        bool success3 = generate_measure_data("measure_kjrl", m_start_capacity_tables,
                                            autoRunStart, autoRunEnd,
                                            m_start_capacity_base.toDouble(),
                                            m_start_capacity_algorithm);
        if(!success3)
        {
            append_log("execute_auto_run_tasks() ----measure_kjrl------failed--");
        }

        bool success4 = generate_measure_data("measure_power", m_calculate_sum_tables,
                                            autoRunStart, autoRunEnd,
                                            m_calculate_sum_base.toDouble(),
                                            m_calculate_sum_algorithm);
        if(!success4)
        {
            append_log("execute_auto_run_tasks() ----measure_power------failed--");
        }

        bool success5 = generate_weather_data(m_weather_tables, autoRunStart, autoRunEnd,
                                            m_weather_base.toDouble(),
                                            m_weather_algorithm);
        if(!success5)
        {
            append_log("execute_auto_run_tasks() ----m_weather_tables------failed--");
        }





         QDateTime currentTime = QDateTime::currentDateTime();
         // 获取分钟数并取整
         int minute = currentTime.time().minute();
         int roundedMinute = (minute / 15) * 15;

         // 设置为取整后的时间（秒和毫秒设为0）
         currentTime.setTime(QTime(currentTime.time().hour(), roundedMinute, 0, 0));
        // 1. 检查并执行实测气象数据（每15分钟）
            if (shouldGenerateData(m_lastWeatherDataTime, currentTime))
            {
                generate_auto_run_weather_data();
                QString str;
                str=QString("generate_auto_run_weather_data----实测气象数据-----m_lastWeatherDataTime= %1")
                        .arg(currentTime.toString());
                append_log(str);
                m_lastWeatherDataTime = currentTime;
            }

            // 2. 检查并执行实测功率数据（每15分钟，与气象数据相差1分钟）
            QDateTime powerCheckTime = currentTime.addSecs(-60); // 检查1分钟前的时间
            if (shouldGenerateData(m_lastPowerDataTime, powerCheckTime))
            {
                generate_auto_run_power_data();
                QString str;
                str=QString("generate_auto_run_weather_data----实测功率数据-----m_lastPowerDataTime= %1")
                        .arg(m_lastPowerDataTime.toString());
                append_log("generate_auto_run_power_data----实测功率数据-----");
                m_lastPowerDataTime = powerCheckTime;
            }




    } catch (const std::exception& e) {
        append_log(QString("Auto run task error: %1").arg(e.what()));
    }
}
// 辅助函数：检查是否应该生成数据（每15分钟）
bool load_measure_data_dlg::shouldGenerateData(const QDateTime& lastTime, const QDateTime& currentTime)
{
    // 15分钟 = 900秒
    return lastTime.secsTo(currentTime) >= 900;
}
void load_measure_data_dlg::generate_auto_run_weather_data()
{
    append_log("load_measure_data_dlg::generate_auto_run_weather_data()");

        QDateTime currentTime = QDateTime::currentDateTime();

        // 使用控件中的配置值
        QString tableNames = m_weather_tables;
        QString algorithm = m_weather_algorithm;
        double baseValue = m_weather_base.toDouble();

        append_log(QString("Weather data - Time: %1, Tables: %2, Algorithm: %3, Base: %4")
                  .arg(currentTime.toString("yyyy-MM-dd hh:mm:ss"))
                  .arg(tableNames).arg(algorithm).arg(baseValue));

        bool success = generate_single_weather_point(tableNames, currentTime, baseValue, algorithm);

        if (success) {
            append_log("Auto run weather data generation completed successfully");
        } else {
            append_log("Auto run weather data generation failed");
        }
}

void load_measure_data_dlg::generate_auto_run_power_data()
{
    append_log("Starting auto run power data generation...");

        // 使用1分钟前的时间，确保与气象数据有1分钟差距
        QDateTime powerTime = QDateTime::currentDateTime().addSecs(-60);

        bool success = generate_single_power_point(powerTime);

        if (success) {
            append_log("Auto run power data generation completed successfully");
        } else {
            append_log("Auto run power data generation failed");
        }
}
bool load_measure_data_dlg::generate_single_weather_point(const QString& table_names, const QDateTime& data_time,
                                                         double base_value, const QString& algorithm)
{
    append_log(QString("Generating single weather data point at %1")
              .arg(data_time.toString("yyyy-MM-dd hh:mm:ss")));

    // 检查该时间点是否已经存在数据
    if (check_weather_data_exists(table_names, data_time)) {
        append_log(QString("Weather data already exists at %1, skipping insertion")
                  .arg(data_time.toString("yyyy-MM-dd hh:mm:ss")));
        return true;
    }

    // 使用极窄的时间范围确保只生成一条数据
    QDateTime startTime = data_time.addSecs(-30);
    QDateTime endTime = data_time.addSecs(30);

   // return generate_weather_data(table_names, startTime, endTime, base_value, algorithm);
    return generate_weather_data(table_names, startTime, startTime, base_value, algorithm);
}

bool load_measure_data_dlg::generate_single_power_point(const QDateTime& data_time)
{
    append_log(QString("Generating single power data point at %1")
              .arg(data_time.toString("yyyy-MM-dd hh:mm:ss")));

    // 检查该时间点是否已经存在数据
    if (check_power_data_exists(data_time)) {
        append_log(QString("Power data already exists at %1, skipping insertion")
                  .arg(data_time.toString("yyyy-MM-dd hh:mm:ss")));
        return true;
    }

    bool allSuccess = true;

    // Total E 数据补全
    if (!m_total_e_tables.isEmpty()) {
        bool success1 = generate_measure_data("total_e", m_total_e_tables,
                                            data_time.addSecs(-30), data_time.addSecs(30),
                                            m_total_e_base.toDouble(), m_total_e_algorithm);
        if (!success1) allSuccess = false;
    }

    // Total P 数据补全
    if (!m_total_p_tables.isEmpty()) {
        bool success2 = generate_measure_data("total_p", m_total_p_tables,
                                            data_time.addSecs(-30), data_time.addSecs(30),
                                            m_total_p_base.toDouble(), m_total_p_algorithm);
        if (!success2) allSuccess = false;
    }

    // Total KJRL 数据补全
    if (!m_total_kjrl_tables.isEmpty()) {
        bool success3 = generate_measure_data("total_kjrl", m_total_kjrl_tables,
                                            data_time.addSecs(-30), data_time.addSecs(30),
                                            m_total_kjrl_base.toDouble(), m_total_kjrl_algorithm);
        if (!success3) allSuccess = false;
    }

    return allSuccess;
}


bool load_measure_data_dlg::check_weather_data_exists(const QString& table_names, const QDateTime& data_time)
{
    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::PersistentConnection)) {
        append_log("Database not connected, cannot check weather data existence");
        return false;
    }

    try {
        QStringList tables = table_names.split(",", QString::SkipEmptyParts);
        for (const QString& table : tables) {
            QString trimmedTable = table.trimmed();

            // 构建查询语句 - 根据 measure_weather 表结构，使用 curtime 字段
            QString queryStr = QString("SELECT COUNT(*) FROM %1 WHERE curtime = '%2'")
                              .arg(trimmedTable)
                              .arg(data_time.toString("yyyy-MM-dd hh:mm:ss"));

            append_log(QString("Checking weather data in table %1 at time %2")
                      .arg(trimmedTable)
                      .arg(data_time.toString("yyyy-MM-dd hh:mm:ss")));

            // 执行查询
            QVariant result = m_dbManager->executeQuery(queryStr);
            if (result.isValid()) {
                int count = result.toInt();
                if (count > 0) {
                    append_log(QString("Weather data exists in table %1 at %2 (count: %3)")
                              .arg(trimmedTable)
                              .arg(data_time.toString("yyyy-MM-dd hh:mm:ss"))
                              .arg(count));
                    return true; // 数据已存在
                }
            } else {
                append_log(QString("Failed to check weather data in table %1").arg(trimmedTable));
            }
        }

        append_log(QString("No weather data found at %1 in tables: %2")
                  .arg(data_time.toString("yyyy-MM-dd hh:mm:ss"))
                  .arg(table_names));
        return false; // 所有表中都不存在该时间点的数据

    } catch (const std::exception& e) {
        append_log(QString("Error checking weather data existence: %1").arg(e.what()));
        return false; // 检查出错时允许插入，避免因检查失败而丢失数据
    }
}

bool load_measure_data_dlg::check_power_data_exists(const QDateTime& data_time)
{
    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::PersistentConnection)) {
        append_log("Database not connected, cannot check power data existence");
        return false;
    }

    try {
        // 检查三个功率表：total_e, total_p, total_kjrl 对应的表
        QStringList tablesToCheck;

        if (!m_total_e_tables.isEmpty()) {
            tablesToCheck.append(m_total_e_tables.split(",", QString::SkipEmptyParts));
        }
        if (!m_total_p_tables.isEmpty()) {
            tablesToCheck.append(m_total_p_tables.split(",", QString::SkipEmptyParts));
        }
        if (!m_total_kjrl_tables.isEmpty()) {
            tablesToCheck.append(m_total_kjrl_tables.split(",", QString::SkipEmptyParts));
        }

        // 去重
        tablesToCheck = tablesToCheck.toSet().toList();

        for (const QString& table : tablesToCheck) {
            QString trimmedTable = table.trimmed();
            if (trimmedTable.isEmpty()) continue;

            // 构建查询语句 - 根据 measure_power 表结构，使用 curtime 字段
            QString queryStr = QString("SELECT COUNT(*) FROM %1 WHERE curtime = '%2'")
                              .arg(trimmedTable)
                              .arg(data_time.toString("yyyy-MM-dd hh:mm:ss"));

            append_log(QString("Checking power data in table %1 at time %2")
                      .arg(trimmedTable)
                      .arg(data_time.toString("yyyy-MM-dd hh:mm:ss")));

            // 执行查询
            QVariant result = m_dbManager->executeQuery(queryStr);
            if (result.isValid()) {
                int count = result.toInt();
                if (count > 0) {
                    append_log(QString("Power data exists in table %1 at %2 (count: %3)")
                              .arg(trimmedTable)
                              .arg(data_time.toString("yyyy-MM-dd hh:mm:ss"))
                              .arg(count));
                    return true; // 数据已存在
                }
            } else {
                append_log(QString("Failed to check power data in table %1").arg(trimmedTable));
            }
        }

        append_log(QString("No power data found at %1")
                  .arg(data_time.toString("yyyy-MM-dd hh:mm:ss")));
        return false; // 所有表中都不存在该时间点的数据

    } catch (const std::exception& e) {
        append_log(QString("Error checking power data existence: %1").arg(e.what()));
        return false; // 检查出错时允许插入
    }
}




// Default value buttons
void load_measure_data_dlg::on_inverter_default_clicked()
{
    log_test_step("test_button_inverter_default", 4, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_inverter_default_clicked", 
                 "button_name", "inverter_default_btn");
    
    // Set default inverter parameters
    m_ui->inverter_start_datetime->setDateTime(QDateTime::currentDateTime());
    m_ui->inverter_end_datetime->setDateTime(QDateTime::currentDateTime().addDays(1));
    m_ui->inverter_state_tables->setText("measure_nbqzt");
    m_ui->inverter_state_algorithm->setCurrentIndex(0);
    m_ui->inverter_state_base->setText("1.0");
    m_ui->measure_power_tables->setText("measure_power_15");
    m_ui->measure_power_algorithm->setCurrentIndex(0);
    m_ui->measure_power_base->setText("1000.0");
    m_ui->start_capacity_tables->setText("measure_kjrl");
    m_ui->start_capacity_algorithm->setCurrentIndex(0);
    m_ui->start_capacity_base->setText("500.0");
    m_ui->calculate_sum_tables->setText("measure_power");
    m_ui->calculate_sum_algorithm->setCurrentIndex(0);
    m_ui->calculate_sum_base->setText("1500.0");
    
    log_test_step("test_button_inverter_default", 4, 2, "set_default_values", 
                 "load_measure_data_dlg", "on_inverter_default_clicked", 
                 "defaults_set", "true");
    
    update_member_variables();
    log_test_step("test_button_inverter_default", 4, 3, "update_ui_controls", 
                 "load_measure_data_dlg", "on_inverter_default_clicked", 
                 "ui_updated", "true");
    
    append_log("Inverter parameters set to default values");
    log_test_step("test_button_inverter_default", 4, 4, "defaults_applied", 
                 "load_measure_data_dlg", "on_inverter_default_clicked", 
                 "final_result", "success");
}

void load_measure_data_dlg::on_weather_default_clicked()
{
    log_test_step("test_button_weather_default", 4, 1, "button_clicked", 
                 "load_measure_data_dlg", "on_weather_default_clicked", 
                 "button_name", "weather_default_btn");
    
    // Set default weather parameters
    m_ui->weather_start_datetime->setDateTime(QDateTime::currentDateTime());
    m_ui->weather_end_datetime->setDateTime(QDateTime::currentDateTime().addDays(1));
    m_ui->weather_tables->setText("weather_table1,weather_table2");
    m_ui->weather_algorithm->setCurrentIndex(0);
    m_ui->weather_base->setText("25.0");
    
    log_test_step("test_button_weather_default", 4, 2, "set_default_values", 
                 "load_measure_data_dlg", "on_weather_default_clicked", 
                 "defaults_set", "true");
    
    update_member_variables();
    log_test_step("test_button_weather_default", 4, 3, "update_ui_controls", 
                 "load_measure_data_dlg", "on_weather_default_clicked", 
                 "ui_updated", "true");
    
    append_log("Weather parameters set to default values");
    log_test_step("test_button_weather_default", 4, 4, "defaults_applied", 
                 "load_measure_data_dlg", "on_weather_default_clicked", 
                 "final_result", "success");
}

// Control change handler functions
void load_measure_data_dlg::on_inverter_start_datetime_changed(const QDateTime &datetime)
{
    m_inverter_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Inverter start time updated: %1").arg(m_inverter_start_datetime));
    auto_save_config();
}

void load_measure_data_dlg::on_inverter_end_datetime_changed(const QDateTime &datetime)
{
    m_inverter_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Inverter end time updated: %1").arg(m_inverter_end_datetime));
    auto_save_config();
}

void load_measure_data_dlg::on_weather_start_datetime_changed(const QDateTime &datetime)
{
    m_weather_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Weather start time updated: %1").arg(m_weather_start_datetime));
    auto_save_config();
}

void load_measure_data_dlg::on_weather_end_datetime_changed(const QDateTime &datetime)
{
    m_weather_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Weather end time updated: %1").arg(m_weather_end_datetime));
    auto_save_config();
}

void load_measure_data_dlg::on_inverter_state_tables_changed()
{
    m_inverter_state_tables = m_ui->inverter_state_tables->text();
    append_log(QString("Inverter state tables updated: %1").arg(m_inverter_state_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_measure_power_tables_changed()
{
    m_measure_power_tables = m_ui->measure_power_tables->text();
    append_log(QString("Measure power tables updated: %1").arg(m_measure_power_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_start_capacity_tables_changed()
{
    m_start_capacity_tables = m_ui->start_capacity_tables->text();
    append_log(QString("Start capacity tables updated: %1").arg(m_start_capacity_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_calculate_sum_tables_changed()
{
    m_calculate_sum_tables = m_ui->calculate_sum_tables->text();
    append_log(QString("Calculate sum tables updated: %1").arg(m_calculate_sum_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_weather_tables_changed()
{
    m_weather_tables = m_ui->weather_tables->text();
    append_log(QString("Weather tables updated: %1").arg(m_weather_tables));
    auto_save_config();
}

void load_measure_data_dlg::on_inverter_state_algorithm_changed(int index)
{
    m_inverter_state_algorithm = m_ui->inverter_state_algorithm->itemText(index);
    append_log(QString("Inverter state algorithm updated: %1").arg(m_inverter_state_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_measure_power_algorithm_changed(int index)
{
    m_measure_power_algorithm = m_ui->measure_power_algorithm->itemText(index);
    append_log(QString("Measure power algorithm updated: %1").arg(m_measure_power_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_start_capacity_algorithm_changed(int index)
{
    m_start_capacity_algorithm = m_ui->start_capacity_algorithm->itemText(index);
    append_log(QString("Start capacity algorithm updated: %1").arg(m_start_capacity_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_calculate_sum_algorithm_changed(int index)
{
    m_calculate_sum_algorithm = m_ui->calculate_sum_algorithm->itemText(index);
    append_log(QString("Calculate sum algorithm updated: %1").arg(m_calculate_sum_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_weather_algorithm_changed(int index)
{
    m_weather_algorithm = m_ui->weather_algorithm->itemText(index);
    append_log(QString("Weather algorithm updated: %1").arg(m_weather_algorithm));
    auto_save_config();
}

void load_measure_data_dlg::on_inverter_state_base_changed()
{
    m_inverter_state_base = m_ui->inverter_state_base->text();
    append_log(QString("Inverter state base value updated: %1").arg(m_inverter_state_base));
    auto_save_config();
}

void load_measure_data_dlg::on_measure_power_base_changed()
{
    m_measure_power_base = m_ui->measure_power_base->text();
    append_log(QString("Measure power base value updated: %1").arg(m_measure_power_base));
    auto_save_config();
}

void load_measure_data_dlg::on_start_capacity_base_changed()
{
    m_start_capacity_base = m_ui->start_capacity_base->text();
    append_log(QString("Start capacity base value updated: %1").arg(m_start_capacity_base));
    auto_save_config();
}

void load_measure_data_dlg::on_calculate_sum_base_changed()
{
    m_calculate_sum_base = m_ui->calculate_sum_base->text();
    append_log(QString("Calculate sum base value updated: %1").arg(m_calculate_sum_base));
    auto_save_config();
}

void load_measure_data_dlg::on_weather_base_changed()
{
    m_weather_base = m_ui->weather_base->text();
    append_log(QString("Weather base value updated: %1").arg(m_weather_base));
    auto_save_config();
}

void load_measure_data_dlg::on_station_name_changed()
{
    m_station_name ="INT";// m_ui->station_name->text();
    append_log(QString("Station name updated: %1").arg(m_station_name));
    auto_save_config();
}

void load_measure_data_dlg::on_station_capacity_changed()
{
    m_station_capacity ="20";// m_ui->station_capacity->text();
    append_log(QString("Station capacity updated: %1").arg(m_station_capacity));
    auto_save_config();
}

void load_measure_data_dlg::on_max_efficiency_changed()
{
    m_max_efficiency = "0.9";//m_ui->max_efficiency->text();
    append_log(QString("Maximum efficiency updated: %1").arg(m_max_efficiency));
    auto_save_config();
}

void load_measure_data_dlg::on_longitude_changed()
{
    m_longitude = "118";//m_ui->longitude->text();
    append_log(QString("Longitude updated: %1").arg(m_longitude));
    auto_save_config();
}

void load_measure_data_dlg::on_latitude_changed()
{
    m_latitude ="32";// m_ui->latitude->text();
    append_log(QString("Latitude updated: %1").arg(m_latitude));
    auto_save_config();
}

// Configuration management
void load_measure_data_dlg::on_save_config_clicked()
{
    update_member_variables();
    save_config();
    append_log("Configuration saved successfully");
}

void load_measure_data_dlg::on_load_config_clicked()
{
    load_config();
    update_member_variables();
    append_log("Configuration loaded successfully");
}


void load_measure_data_dlg::save_config()
{
    update_member_variables();

    QJsonObject config;

    // 保存时间参数
    config["inverter_start_datetime"] = m_inverter_start_datetime;
    config["inverter_end_datetime"] = m_inverter_end_datetime;
    config["weather_start_datetime"] = m_weather_start_datetime;
    config["weather_end_datetime"] = m_weather_end_datetime;

    // 新增：保存自动运行时间参数
    config["auto_run_start_datetime"] = m_auto_run_start_datetime;
    config["auto_run_end_datetime"] = m_auto_run_end_datetime;

    // 保存表名
    config["inverter_state_tables"] = m_inverter_state_tables;
    config["measure_power_tables"] = m_measure_power_tables;
    config["start_capacity_tables"] = m_start_capacity_tables;
    config["calculate_sum_tables"] = m_calculate_sum_tables;
    config["weather_tables"] = m_weather_tables;

    // 保存算法选择
    config["inverter_state_algorithm"] = m_inverter_state_algorithm;
    config["measure_power_algorithm"] = m_measure_power_algorithm;
    config["start_capacity_algorithm"] = m_start_capacity_algorithm;
    config["calculate_sum_algorithm"] = m_calculate_sum_algorithm;
    config["weather_algorithm"] = m_weather_algorithm;

    // 保存基础值
    config["inverter_state_base"] = m_inverter_state_base;
    config["measure_power_base"] = m_measure_power_base;
    config["start_capacity_base"] = m_start_capacity_base;
    config["calculate_sum_base"] = m_calculate_sum_base;
    config["weather_base"] = m_weather_base;

    // 保存电站参数
    config["station_name"] = m_station_name;
    config["station_capacity"] = m_station_capacity;
    config["max_efficiency"] = m_max_efficiency;
    config["longitude"] = m_longitude;
    config["latitude"] = m_latitude;
    config["run_mode"] = m_run_mode;

    // 保存新增的表名
    config["total_e_tables"] = m_total_e_tables;
    config["total_p_tables"] = m_total_p_tables;
    config["total_kjrl_tables"] = m_total_kjrl_tables;

    // 保存新增的算法选择
    config["total_e_algorithm"] = m_total_e_algorithm;
    config["total_p_algorithm"] = m_total_p_algorithm;
    config["total_kjrl_algorithm"] = m_total_kjrl_algorithm;

    // 保存新增的基础值
    config["total_e_base"] = m_total_e_base;
    config["total_p_base"] = m_total_p_base;
    config["total_kjrl_base"] = m_total_kjrl_base;

    // 保存HTTP API配置
    config["http_api"] = m_http_api;
    // 确保自动运行时间参数被正确保存
        config["auto_run_start_datetime"] = m_auto_run_start_datetime;
        config["auto_run_end_datetime"] = m_auto_run_end_datetime;

    // 保存到文件
    QString config_file = "D:/QtPrj/debugpvf_tool/config/load_measure_data_config.json";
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


void load_measure_data_dlg::load_config()
{
    QString config_file = "D:/QtPrj/debugpvf_tool/config/load_measure_data_config.json";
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

        // 加载时间参数
        if (config.contains("inverter_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["inverter_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->inverter_start_datetime->setDateTime(dt);
        }
        if (config.contains("inverter_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["inverter_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->inverter_end_datetime->setDateTime(dt);
        }
        if (config.contains("weather_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["weather_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->weather_start_datetime->setDateTime(dt);
        }
        if (config.contains("weather_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["weather_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->weather_end_datetime->setDateTime(dt);
        }

        // 新增：加载自动运行时间参数
        if (config.contains("auto_run_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_run_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) {
                m_ui->auto_run_start_datetime->setDateTime(dt);
            }
        }
        if (config.contains("auto_run_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_run_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) {
                m_ui->auto_run_end_datetime->setDateTime(dt);
            }
        }

        // 加载表名
        if (config.contains("inverter_state_tables"))
            m_ui->inverter_state_tables->setText(config["inverter_state_tables"].toString());
        if (config.contains("measure_power_tables"))
            m_ui->measure_power_tables->setText(config["measure_power_tables"].toString());
        if (config.contains("start_capacity_tables"))
            m_ui->start_capacity_tables->setText(config["start_capacity_tables"].toString());
        if (config.contains("calculate_sum_tables"))
            m_ui->calculate_sum_tables->setText(config["calculate_sum_tables"].toString());
        if (config.contains("weather_tables"))
            m_ui->weather_tables->setText(config["weather_tables"].toString());

        // 加载算法选择
        if (config.contains("inverter_state_algorithm")) {
            QString algo = config["inverter_state_algorithm"].toString();
            int index = m_ui->inverter_state_algorithm->findText(algo);
            if (index >= 0) m_ui->inverter_state_algorithm->setCurrentIndex(index);
        }
        if (config.contains("measure_power_algorithm")) {
            QString algo = config["measure_power_algorithm"].toString();
            int index = m_ui->measure_power_algorithm->findText(algo);
            if (index >= 0) m_ui->measure_power_algorithm->setCurrentIndex(index);
        }
        if (config.contains("start_capacity_algorithm")) {
            QString algo = config["start_capacity_algorithm"].toString();
            int index = m_ui->start_capacity_algorithm->findText(algo);
            if (index >= 0) m_ui->start_capacity_algorithm->setCurrentIndex(index);
        }
        if (config.contains("calculate_sum_algorithm")) {
            QString algo = config["calculate_sum_algorithm"].toString();
            int index = m_ui->calculate_sum_algorithm->findText(algo);
            if (index >= 0) m_ui->calculate_sum_algorithm->setCurrentIndex(index);
        }
        if (config.contains("weather_algorithm")) {
            QString algo = config["weather_algorithm"].toString();
            int index = m_ui->weather_algorithm->findText(algo);
            if (index >= 0) m_ui->weather_algorithm->setCurrentIndex(index);
        }

        // 加载新增的表名
        if (config.contains("total_e_tables"))
            m_ui->total_e_tables->setText(config["total_e_tables"].toString());
        if (config.contains("total_p_tables"))
            m_ui->total_p_tables->setText(config["total_p_tables"].toString());
        if (config.contains("total_kjrl_tables"))
            m_ui->total_kjrl_tables->setText(config["total_kjrl_tables"].toString());

        // 加载新增的算法选择
        if (config.contains("total_e_algorithm")) {
            QString algo = config["total_e_algorithm"].toString();
            int index = m_ui->total_e_algorithm->findText(algo);
            if (index >= 0) m_ui->total_e_algorithm->setCurrentIndex(index);
        }
        if (config.contains("total_p_algorithm")) {
            QString algo = config["total_p_algorithm"].toString();
            int index = m_ui->total_p_algorithm->findText(algo);
            if (index >= 0) m_ui->total_p_algorithm->setCurrentIndex(index);
        }
        if (config.contains("total_kjrl_algorithm")) {
            QString algo = config["total_kjrl_algorithm"].toString();
            int index = m_ui->total_kjrl_algorithm->findText(algo);
            if (index >= 0) m_ui->total_kjrl_algorithm->setCurrentIndex(index);
        }

        // 加载新增的基础值
        if (config.contains("total_e_base"))
            m_ui->total_e_base->setText(config["total_e_base"].toString());
        if (config.contains("total_p_base"))
            m_ui->total_p_base->setText(config["total_p_base"].toString());
        if (config.contains("total_kjrl_base"))
            m_ui->total_kjrl_base->setText(config["total_kjrl_base"].toString());

        // 加载基础值
        if (config.contains("inverter_state_base"))
            m_ui->inverter_state_base->setText(config["inverter_state_base"].toString());
        if (config.contains("measure_power_base"))
            m_ui->measure_power_base->setText(config["measure_power_base"].toString());
        if (config.contains("start_capacity_base"))
            m_ui->start_capacity_base->setText(config["start_capacity_base"].toString());
        if (config.contains("calculate_sum_base"))
            m_ui->calculate_sum_base->setText(config["calculate_sum_base"].toString());
        if (config.contains("weather_base"))
            m_ui->weather_base->setText(config["weather_base"].toString());

        // 加载HTTP API配置
        if (config.contains("http_api"))
            m_ui->http_api_edit->setText(config["http_api"].toString());

        update_member_variables();
        append_log("Configuration loaded successfully");
    } else {
        append_log("Failed to load configuration file");
    }
}

// Auto save and log methods
void load_measure_data_dlg::auto_save_config()
{
    static QTimer* auto_save_timer = nullptr;
    if (!auto_save_timer) {
        auto_save_timer = new QTimer(this);
        auto_save_timer->setSingleShot(true);
        connect(auto_save_timer, &QTimer::timeout, this, &load_measure_data_dlg::save_config);
    }
    
    // Restart timer, auto save after 2 seconds of inactivity
    auto_save_timer->start(2000);
}

void load_measure_data_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
   m_ui->log_text_edit->append(QString("[%1] %2").arg(timestamp).arg(message));
    
    // Also use Logger to record
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "load_measure_data_dlg", 
                     "，", "，", message);
    }
}

void load_measure_data_dlg::connectToGlobalConfigSignals()
{
    // Connect to main window's global configuration change signals
    // Implementation depends on the main application structure
}

// Physical model and data generation methods (stubs for now)
double load_measure_data_dlg::calculate_sine_factor(const QDateTime &data_time, const QDateTime &sunrise, const QDateTime &sunset)
{
    // Simplified implementation - should be replaced with actual physical model
    if (data_time < sunrise || data_time > sunset) {
        return 0.0; // Night time
    }
    
    double total_seconds = sunrise.secsTo(sunset);
    double current_seconds = sunrise.secsTo(data_time);
    double ratio = current_seconds / total_seconds;
    
    return std::sin(M_PI * ratio);
}

QDateTime load_measure_data_dlg::calculate_sunrise_time(const QDate &date, double longitude, double latitude)
{
    // Simplified sunrise time calculation
    int day_of_year = date.dayOfYear();
    double approx_sunrise_hour = 6.0 + 0.1 * std::sin(2 * M_PI * (day_of_year - 80) / 365.0);
    
    int hour = static_cast<int>(approx_sunrise_hour);
    int minute = static_cast<int>((approx_sunrise_hour - hour) * 60);
    
    return QDateTime(date, QTime(hour, minute, 0));
}
QDateTime load_measure_data_dlg::calculate_sunset_time(const QDate &date, double longitude, double latitude)
{
    // Simplified sunset time calculation
    int day_of_year = date.dayOfYear();
    double approx_sunset_hour = 18.0 + 0.1 * std::sin(2 * M_PI * (day_of_year - 80) / 365.0);
    
    int hour = static_cast<int>(approx_sunset_hour);
    int minute = static_cast<int>((approx_sunset_hour - hour) * 60);
    
    return QDateTime(date, QTime(hour, minute, 0));
}
// Database operation methods
bool load_measure_data_dlg::performInverterOperationWithDB(const QString &table_type, const QString &table_names, const QString &base_data, const QString &algorithm)
{
    if (!m_dbManager) {
        append_log("Database manager is not available for inverter operation");
        return false;
    }

    // Initialize temporary database connection
    if (!initializeDatabaseConnection()) {
        append_log("Failed to initialize database connection for inverter operation");
        return false;
    }

    try {
        QDateTime start_time = m_ui->inverter_start_datetime->dateTime();
        QDateTime end_time = m_ui->inverter_end_datetime->dateTime();

        append_log(QString("Executing inverter %1 operation with database").arg(table_type));
        append_log(QString("Start time: %1, End time: %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
        append_log(QString("Target tables: %1").arg(table_names));
        append_log(QString("Base data: %1").arg(base_data));
        append_log(QString("Algorithm: %1").arg(algorithm));

        // Add actual inverter database operation logic here
        bool success = generate_measure_data(table_type, table_names, start_time, end_time,
                                           base_data.toDouble(), algorithm);

        QTimer::singleShot(800, this, [this, table_type]() {
            append_log(QString("Success: Inverter %1 data completion finished").arg(table_type));
            cleanupDatabaseConnection();
        });

        return success;
    } catch (const std::exception &e) {
        append_log(QString("Error: Inverter operation failed: %1").arg(e.what()));
        cleanupDatabaseConnection();
        return false;
    }
}

bool load_measure_data_dlg::generate_measure_data(const QString &table_type, const QString &table_names,
                                                const QDateTime &start_time, const QDateTime &end_time,
                                                double base_value, const QString &algorithm)
{
    append_log(QString("load_measure_data_dlg::generate_measure_data Generating %1 measured data using %2 algorithm").arg(table_type).arg(algorithm));
    if (!m_dbManager)
    {
        append_log("Database manager is not available for inverter operation");
        return false;
    }

    // Use runfill_measure to generate measured data
    if (algorithm == "Physical Simulator")
    {
        // Implementation using m_runfill for physical simulation
        return m_runfill.fill_measured_data(table_type, start_time, end_time, base_value, table_names.split(","));
    }
    else if (algorithm == "Measured Value _Previous One")
    {
        // Implementation using previous value method
        return m_runfill.fill_measured_data_previous(table_type, start_time, end_time, base_value, table_names.split(","));
    }
    
    return false;
}

bool load_measure_data_dlg::generate_weather_data(const QString &table_names,
                                                const QDateTime &start_time, const QDateTime &end_time,
                                                double base_value, const QString &algorithm)
{
    append_log(QString("Generating weather data using %1 algorithm").arg(algorithm));
    
    // Use runfill_measure to generate weather data
    if (algorithm == "Physical Simulator") {
        return m_runfill.fill_weather_data(start_time, end_time, base_value, table_names.split(","));
    } else if (algorithm == "Measured Value _Previous One") {
        return m_runfill.fill_weather_data_previous(start_time, end_time, base_value, table_names.split(","));
    }
    
    return false;
}

bool load_measure_data_dlg::deduplicate_measure_data(const QString &table_name)
{
    append_log("Deduplicating measured data");
    
  //  QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime inverter_start = QDateTime::fromString(m_inverter_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime inverter_end = QDateTime::fromString(m_inverter_end_datetime, "yyyy-MM-dd 00:00:00");
    
//    for (const QString &table : tables) {
        bool success = m_runfill.deduplicate_measured_data(inverter_start, inverter_end, table_name.trimmed());
        if (!success) {
            all_success = false;
            append_log(QString("Failed to deduplicate table: %1").arg(table_name));
        }
   // }
    
    return all_success;
}
bool load_measure_data_dlg::deduplicate_weather_data(const QString &table_name)
{
    append_log("Deduplicating measured data");

 //   QStringList tables = table_names.split(",", QString::SkipEmptyParts);
    bool all_success = true;
    QDateTime inverter_start = QDateTime::fromString(m_inverter_start_datetime, "yyyy-MM-dd 00:00:00");
    QDateTime inverter_end = QDateTime::fromString(m_inverter_end_datetime, "yyyy-MM-dd 00:00:00");

  //  for (const QString &table : tables) {
        bool success = m_runfill.deduplicate_weather_data(inverter_start, inverter_end, table_name.trimmed());
        if (!success) {
            all_success = false;
            append_log(QString("Failed to deduplicate table: %1").arg(table_name));
      //  }
    }

    return all_success;
}
// New auto run datetime control slot functions
void load_measure_data_dlg::on_auto_run_start_datetime_changed(const QDateTime &datetime)
{
    m_auto_run_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Auto run start time updated: %1").arg(m_auto_run_start_datetime));
    auto_save_config();
}

void load_measure_data_dlg::on_auto_run_end_datetime_changed(const QDateTime &datetime)
{
    m_auto_run_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Auto run end time updated: %1").arg(m_auto_run_end_datetime));
    auto_save_config();
}

void load_measure_data_dlg::on_http_api_changed()
{
    m_http_api = m_ui->http_api_edit->text();
    append_log(QString("HTTP API address updated: %1").arg(m_http_api));
    auto_save_config();
}


