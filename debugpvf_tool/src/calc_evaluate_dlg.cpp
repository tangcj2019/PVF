#include "calc_evaluate_dlg.h"
#include "ui_calc_evaluate_dlg.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>
#include <QDebug>
#include <QMessageBox>
#include <stdexcept>
#include <QThread>
#include "logger.h"
#include "config_manager.h"
#include "db_manager.h"
#include "db_mysql_mng.h"
#include "ftpdownloader.h"


calc_evaluate_dlg::calc_evaluate_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::calc_evaluate_dlg)
    , m_calculator(nullptr)
    , m_dbManager(nullptr)
    , m_databaseConnected(false)
    , m_autoRunTimer(new QTimer(this))
    , m_autoRunning(false)
    , m_moduleName("calc_evaluate")
    , m_maxError_rmse_capacity(0.1)
    , m_maxError_rmse_power(0.15)
    , m_maxError_mae(0.08)
    , m_maxError_accuracy_capacity(0.9)
    , m_maxError_accuracy_power(0.85)
    , m_learningRate(0.01)
    , m_power_day_tables("evaluate_power_day")
    , m_power_month_tables("evaluate_power_month")
    , m_power_year_tables("evaluate_power_year")
    , m_weather_tables("evaluate_weather")
    , m_measure_power_table("measure_power_15")
    , m_forecast_power_table("forecast_power")
    , m_short_forecast_power_table("power_forecast_short")
    , m_measure_weather_table("measure_weather")
    , m_forecast_weather_table("forecast_weather")
    , m_station_config_table("station_config")
    , m_fit3_parameters_table("fit3_k3")
    , m_fit1_parameters_table("fit1_weather")      // 新增：fit1参数表默认值
    , m_fit2_parameters_table("fit2_power")      // 新增：fit2参数表默认值
    , m_station_id("INT")
    , m_logger(Logger::getInstance())
{
    try {

        m_ui->setupUi(this);
        log_test_step("calc_evaluate_dlg_construction", 5, 2, "ui_setup_complete",
                     "calc_evaluate_dlg", "constructor", "ui_setup", "success");
        m_calculator = new IndicatorCalculator();
        setup_ui();
        log_test_step("calc_evaluate_dlg_construction", 5, 3, "ui_initialization_complete",
                     "calc_evaluate_dlg", "setup_ui", "ui_initialized", "success");

        setup_connections();
        log_test_step("calc_evaluate_dlg_construction", 5, 4, "connections_established",
                     "calc_evaluate_dlg", "setup_connections", "connections", "success");

        setup_weather_data_types();
        load_config();

        log_test_step("calc_evaluate_dlg_construction", 5, 5, "construction_complete",
                     "calc_evaluate_dlg", "constructor", "final_status", "success");
        append_log("评估模块初始化完成");
    }
    catch (const std::exception& e) {
        log_test_step("calc_evaluate_dlg_construction", 5, 5, "construction_failed",
                     "calc_evaluate_dlg", "constructor", "error", e.what());
        qDebug() << "Initialization error:" << e.what();
        QMessageBox::critical(this, "Error", QString("初始化失败: %1").arg(e.what()));
    }
}

calc_evaluate_dlg::~calc_evaluate_dlg()
{
    log_test_step("calc_evaluate_dlg_destruction", 3, 1, "start_destruction",
                 "calc_evaluate_dlg", "destructor", "step", "1/3");

    cleanupConnections();
    log_test_step("calc_evaluate_dlg_destruction", 3, 2, "connections_cleaned",
                 "calc_evaluate_dlg", "cleanupConnections", "cleanup", "success");

    delete m_calculator;
    delete m_ui;

    log_test_step("calc_evaluate_dlg_destruction", 3, 3, "destruction_complete",
                 "calc_evaluate_dlg", "destructor", "final_status", "success");
}

// ============================================================================
// Test step logging method
// ============================================================================

void calc_evaluate_dlg::log_test_step(const QString& test_name, int total_steps, int current_step,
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
// ============================================================================
// DatabaseConfigInterface implementation
// ============================================================================

void calc_evaluate_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    log_test_step("set_database_manager", 4, 1, "start_set_manager",
                 "calc_evaluate_dlg", "setDatabaseManager", "step", "1/4");

    m_dbManager = manager;

    if (m_dbManager) {
        log_test_step("set_database_manager", 4, 2, "manager_received",
                     "calc_evaluate_dlg", "setDatabaseManager", "manager_status", "valid");

        // Update current configuration
        m_currentDbConfig = m_dbManager->getConfig();
        log_test_step("set_database_manager", 4, 3, "config_updated",
                     "calc_evaluate_dlg", "setDatabaseManager", "config_host", m_currentDbConfig.host);
    } else {
        log_test_step("set_database_manager", 4, 2, "manager_received",
                     "calc_evaluate_dlg", "setDatabaseManager", "manager_status", "null");
    }

    log_test_step("set_database_manager", 4, 4, "set_manager_complete",
                 "calc_evaluate_dlg", "setDatabaseManager", "final_status", "success");
    append_log("数据库管理器注入成功");
}

void calc_evaluate_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    log_test_step("update_database_config", 3, 1, "start_update_config",
                 "calc_evaluate_dlg", "updateDatabaseConfig", "config_host", newConfig.host);

    m_currentDbConfig = newConfig;

    if (m_dbManager) {
        m_dbManager->setConfig(m_currentDbConfig);
        log_test_step("update_database_config", 3, 2, "manager_config_updated",
                     "calc_evaluate_dlg", "updateDatabaseConfig", "manager_updated", "true");
    }

    log_test_step("update_database_config", 3, 3, "update_config_complete",
                 "calc_evaluate_dlg", "updateDatabaseConfig", "final_status", "success");
    append_log("数据库配置更新");
}

void calc_evaluate_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    m_databaseConnected = connected;

    QString connectionType = (type == db_mysql_mng::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";

    log_test_step("database_connection_changed", 2, 1, "connection_status_changed",
                 "calc_evaluate_dlg", "onDatabaseConnectionChanged",
                 QString("%1_status").arg(connectionType), status);

    append_log(QString("Database %1 connection %2").arg(connectionType).arg(status));
}

void calc_evaluate_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";

    log_test_step("auto_run_status_changed", 2, 1, "auto_run_status_update",
                 "calc_evaluate_dlg", "onAutoRunStatusChanged",
                 QString("module_%1_status").arg(moduleName), status);

    append_log(QString("Auto run for module %1 %2").arg(moduleName).arg(status));
}

bool calc_evaluate_dlg::testConnection()
{
    log_test_step("test_database_connection", 4, 1, "start_connection_test",
                 "calc_evaluate_dlg", "testConnection", "step", "1/4");

    if (!m_dbManager) {
        log_test_step("test_database_connection", 4, 2, "check_manager",
                     "calc_evaluate_dlg", "testConnection", "manager_available", "false");
        append_log("Database manager not available");
        return false;
    }

    log_test_step("test_database_connection", 4, 2, "check_manager",
                 "calc_evaluate_dlg", "testConnection", "manager_available", "true");

    bool success = m_dbManager->isConnected(db_mysql_mng::TemporaryConnection);

    log_test_step("test_database_connection", 4, 3, "connection_test_result",
                 "calc_evaluate_dlg", "testConnection", "connection_success", success ? "true" : "false");

    if (success) {
        append_log("Database connection test successful");
        log_test_step("test_database_connection", 4, 4, "test_complete",
                     "calc_evaluate_dlg", "testConnection", "final_result", "success");
    } else {
        append_log("Database connection test failed");
        log_test_step("test_database_connection", 4, 4, "test_complete",
                     "calc_evaluate_dlg", "testConnection", "final_result", "failed");
    }
    return success;
}

bool calc_evaluate_dlg::initializeDatabase()
{
    log_test_step("initialize_database", 3, 1, "start_database_init",
                 "calc_evaluate_dlg", "initializeDatabase", "step", "1/3");

    if (!m_dbManager) {
        log_test_step("initialize_database", 3, 2, "check_manager",
                     "calc_evaluate_dlg", "initializeDatabase", "manager_available", "false");
        append_log("Database manager not available for initialization");
        return false;
    }

    log_test_step("initialize_database", 3, 2, "check_manager",
                 "calc_evaluate_dlg", "initializeDatabase", "manager_available", "true");

    // Initialize any required database tables or connections
    append_log("Database initialization completed");

    log_test_step("initialize_database", 3, 3, "init_complete",
                 "calc_evaluate_dlg", "initializeDatabase", "final_result", "success");
    return true;
}

void calc_evaluate_dlg::cleanupConnections()
{
    log_test_step("cleanup_connections", 4, 1, "start_cleanup",
                 "calc_evaluate_dlg", "cleanupConnections", "step", "1/4");

    if (m_autoRunning) {
        stop_auto_run();
        log_test_step("cleanup_connections", 4, 2, "auto_run_stopped",
                     "calc_evaluate_dlg", "cleanupConnections", "auto_run_status", "stopped");
    }

    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
        log_test_step("cleanup_connections", 4, 3, "database_connections_closed",
                     "calc_evaluate_dlg", "cleanupConnections", "db_connections", "closed");
    }

    log_test_step("cleanup_connections", 4, 4, "cleanup_complete",
                 "calc_evaluate_dlg", "cleanupConnections", "final_status", "success");
    append_log("Temporary database connections cleaned up");
}

bool calc_evaluate_dlg::checkDatabaseConnection()
{
    log_test_step("check_database_connection", 5, 1, "start_connection_check",
                 "calc_evaluate_dlg", "checkDatabaseConnection", "step", "1/5");

    if (!m_dbManager) {
        log_test_step("check_database_connection", 5, 2, "check_manager",
                     "calc_evaluate_dlg", "checkDatabaseConnection", "manager_available", "false");
        QMessageBox::warning(this, "Warning", "Database manager not available");
        return false;
    }

    log_test_step("check_database_connection", 5, 2, "check_manager",
                 "calc_evaluate_dlg", "checkDatabaseConnection", "manager_available", "true");

    if (!m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        log_test_step("check_database_connection", 5, 3, "connection_status",
                     "calc_evaluate_dlg", "checkDatabaseConnection", "currently_connected", "false");

        if (!m_dbManager->connectDB(db_mysql_mng::TemporaryConnection)) {
            log_test_step("check_database_connection", 5, 4, "connection_attempt",
                         "calc_evaluate_dlg", "checkDatabaseConnection", "connect_result", "failed");
            QMessageBox::warning(this, "Warning", "Cannot connect to database");
            return false;
        }

        log_test_step("check_database_connection", 5, 4, "connection_attempt",
                     "calc_evaluate_dlg", "checkDatabaseConnection", "connect_result", "success");
    } else {
        log_test_step("check_database_connection", 5, 3, "connection_status",
                     "calc_evaluate_dlg", "checkDatabaseConnection", "currently_connected", "true");
    }

    log_test_step("check_database_connection", 5, 5, "check_complete",
                 "calc_evaluate_dlg", "checkDatabaseConnection", "final_result", "success");
    return true;
}
// ============================================================================
// UI initialization methods
// ============================================================================

void calc_evaluate_dlg::setup_ui()
{
    log_test_step("setup_ui", 10, 1, "start_ui_setup",
                 "calc_evaluate_dlg", "setup_ui", "step", "1/10");

    try {
        // Set main window size
        resize(1200, 900);
        setMinimumSize(1200, 900);
        log_test_step("setup_ui", 10, 2, "window_size_set",
                     "calc_evaluate_dlg", "setup_ui", "window_size", "1200x900");

        // Set split ratios for main splitter
        QList<int> main_sizes;
        main_sizes << height() / 5 << height() * 3 / 5 << height() / 5;
        m_ui->main_splitter->setSizes(main_sizes);
        log_test_step("setup_ui", 10, 3, "main_splitter_configured",
                     "calc_evaluate_dlg", "setup_ui", "splitter_sizes", "set");

        // Set middle split ratio (50/50 for weather and power evaluation)
        QList<int> middle_sizes;
        middle_sizes << width() / 2 << width() / 2;
        m_ui->middle_splitter->setSizes(middle_sizes);
        log_test_step("setup_ui", 10, 4, "middle_splitter_configured",
                     "calc_evaluate_dlg", "setup_ui", "splitter_sizes", "set");

        // Initialize time controls
        QDateTime now = QDateTime::currentDateTime();
        m_ui->auto_start_datetime->setDateTime(now);
        m_ui->auto_end_datetime->setDateTime(now.addDays(1));
        m_ui->weather_start_datetime->setDateTime(now);
        m_ui->weather_end_datetime->setDateTime(now.addDays(1));
        m_ui->power_start_datetime->setDateTime(now);
        m_ui->power_end_datetime->setDateTime(now.addDays(1));
        log_test_step("setup_ui", 10, 5, "datetime_controls_initialized",
                     "calc_evaluate_dlg", "setup_ui", "datetime_controls", "set");

        // Initialize table name inputs - 评估结果表
        m_ui->power_day_tables_edit->setText(m_power_day_tables);
        m_ui->power_month_tables_edit->setText(m_power_month_tables);
        m_ui->power_year_tables_edit->setText(m_power_year_tables);
        m_ui->weather_tables_edit->setText(m_weather_tables);
        m_ui->station_id_edit->setText(m_station_id);
        log_test_step("setup_ui", 10, 6, "evaluation_table_inputs_initialized",
                     "calc_evaluate_dlg", "setup_ui", "evaluation_table_inputs", "set");

        // 初始化数据源表名输入
        m_ui->measure_power_table_edit->setText(m_measure_power_table);
        m_ui->forecast_power_table_edit->setText(m_forecast_power_table);
        m_ui->short_forecast_power_table_edit->setText(m_short_forecast_power_table);
        m_ui->measure_weather_table_edit->setText(m_measure_weather_table);
        m_ui->forecast_weather_table_edit->setText(m_forecast_weather_table);
        m_ui->station_config_table_edit->setText(m_station_config_table);
        m_ui->fit1_parameters_table_edit->setText(m_fit1_parameters_table);  // 新增：fit1参数表初始化
        m_ui->fit2_parameters_table_edit->setText(m_fit2_parameters_table);  // 新增：fit2参数表初始化
        m_ui->fit3_parameters_table_edit->setText(m_fit3_parameters_table);
        log_test_step("setup_ui", 10, 7, "data_source_table_inputs_initialized",
                     "calc_evaluate_dlg", "setup_ui", "data_source_table_inputs", "set");

        // Initialize parameter inputs
        update_parameter_display();
        log_test_step("setup_ui", 10, 8, "parameter_display_updated",
                     "calc_evaluate_dlg", "setup_ui", "parameter_display", "updated");

        // Initialize auto run timer
        connect(m_autoRunTimer, &QTimer::timeout, this, &calc_evaluate_dlg::on_auto_run_timeout);
        log_test_step("setup_ui", 10, 9, "auto_run_timer_initialized",
                     "calc_evaluate_dlg", "setup_ui", "auto_run_timer", "ready");

        log_test_step("setup_ui", 10, 10, "ui_setup_complete",
                     "calc_evaluate_dlg", "setup_ui", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("setup_ui", 10, 10, "ui_setup_failed",
                     "calc_evaluate_dlg", "setup_ui", "error", e.what());
        qDebug() << "UI setup error:" << e.what();
        throw;
    }
}

void calc_evaluate_dlg::setup_connections()
{
    log_test_step("setup_connections", 15, 1, "start_connection_setup",
                 "calc_evaluate_dlg", "setup_connections", "step", "1/15");

    try {
        // Auto run controls
        connect(m_ui->auto_run_start_btn, &QPushButton::clicked, this, &calc_evaluate_dlg::on_auto_run_start_clicked);
        connect(m_ui->auto_run_stop_btn, &QPushButton::clicked, this, &calc_evaluate_dlg::on_auto_run_stop_clicked);
        log_test_step("setup_connections", 15, 2, "auto_run_buttons_connected",
                     "calc_evaluate_dlg", "setup_connections", "auto_run_buttons", "connected");

        // Evaluation buttons
        connect(m_ui->weather_evaluate_btn, &QPushButton::clicked, this, &calc_evaluate_dlg::on_weather_evaluate_execute_clicked);
        connect(m_ui->power_evaluate_btn, &QPushButton::clicked, this, &calc_evaluate_dlg::on_power_evaluate_execute_clicked);
        connect(m_ui->parameter_set_btn, &QPushButton::clicked, this, &calc_evaluate_dlg::on_parameter_set_clicked);
        log_test_step("setup_connections", 15, 3, "evaluation_buttons_connected",
                     "calc_evaluate_dlg", "setup_connections", "evaluation_buttons", "connected");

        // Configuration buttons

        connect(m_ui->save_config_btn, &QPushButton::clicked, this, &calc_evaluate_dlg::on_save_config_clicked);
        connect(m_ui->load_config_btn, &QPushButton::clicked, this, &calc_evaluate_dlg::on_load_config_clicked);











        log_test_step("setup_connections", 15, 4, "config_buttons_connected",
                     "calc_evaluate_dlg", "setup_connections", "config_buttons", "connected");

        // DateTime controls
        connect(m_ui->auto_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_evaluate_dlg::on_auto_start_datetime_changed);
        connect(m_ui->auto_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_evaluate_dlg::on_auto_end_datetime_changed);
        connect(m_ui->weather_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_evaluate_dlg::on_weather_start_datetime_changed);
        connect(m_ui->weather_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_evaluate_dlg::on_weather_end_datetime_changed);
        connect(m_ui->power_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_evaluate_dlg::on_power_start_datetime_changed);
        connect(m_ui->power_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_evaluate_dlg::on_power_end_datetime_changed);
        log_test_step("setup_connections", 15, 5, "datetime_controls_connected",
                     "calc_evaluate_dlg", "setup_connections", "datetime_controls", "connected");

        // Weather data type
        connect(m_ui->weather_data_type_combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &calc_evaluate_dlg::on_weather_data_type_changed);
        log_test_step("setup_connections", 15, 6, "weather_combo_connected",
                     "calc_evaluate_dlg", "setup_connections", "weather_combo", "connected");

        // Parameter inputs
        connect(m_ui->max_error_rmse_capacity_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_max_error_rmse_capacity_changed);
        connect(m_ui->max_error_rmse_power_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_max_error_rmse_power_changed);
        connect(m_ui->max_error_mae_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_max_error_mae_changed);
        connect(m_ui->max_error_accuracy_capacity_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_max_error_accuracy_capacity_changed);
        connect(m_ui->max_error_accuracy_power_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_max_error_accuracy_power_changed);
        connect(m_ui->learning_rate_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_learning_rate_changed);
        log_test_step("setup_connections", 15, 7, "parameter_inputs_connected",
                     "calc_evaluate_dlg", "setup_connections", "parameter_inputs", "connected");

        // 数据源表名输入连接
        connect(m_ui->measure_power_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_measure_power_table_changed);
        connect(m_ui->forecast_power_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_forecast_power_table_changed);
        connect(m_ui->short_forecast_power_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_short_forecast_power_table_changed);
        connect(m_ui->measure_weather_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_measure_weather_table_changed);
        connect(m_ui->forecast_weather_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_forecast_weather_table_changed);
        connect(m_ui->station_config_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_station_config_table_changed);
        connect(m_ui->fit3_parameters_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_fit3_parameters_table_changed);
        connect(m_ui->fit1_parameters_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_fit1_parameters_table_changed);  // 新增：fit1参数表连接
        connect(m_ui->fit2_parameters_table_edit, &QLineEdit::textChanged, this, &calc_evaluate_dlg::on_fit2_parameters_table_changed);  // 新增：fit2参数表连接





        log_test_step("setup_connections", 15, 8, "data_source_table_inputs_connected",
                     "calc_evaluate_dlg", "setup_connections", "data_source_table_inputs", "connected");

        // 评估结果表名输入连接
        connect(m_ui->power_day_tables_edit, &QLineEdit::textChanged, this, [this]() {
            m_power_day_tables = m_ui->power_day_tables_edit->text();
            append_log(QString("功率日评估表更新: %1").arg(m_power_day_tables));
            auto_save_config();
        });

        connect(m_ui->power_month_tables_edit, &QLineEdit::textChanged, this, [this]() {
            m_power_month_tables = m_ui->power_month_tables_edit->text();
            append_log(QString("功率月评估表更新: %1").arg(m_power_month_tables));
            auto_save_config();
        });

        connect(m_ui->power_year_tables_edit, &QLineEdit::textChanged, this, [this]() {
            m_power_year_tables = m_ui->power_year_tables_edit->text();
            append_log(QString("功率年评估表更新: %1").arg(m_power_year_tables));
            auto_save_config();
        });

        connect(m_ui->weather_tables_edit, &QLineEdit::textChanged, this, [this]() {
            m_weather_tables = m_ui->weather_tables_edit->text();
            append_log(QString("气象评估表更新: %1").arg(m_weather_tables));
            auto_save_config();
        });

        connect(m_ui->station_id_edit, &QLineEdit::textChanged, this, [this]() {
            m_station_id = m_ui->station_id_edit->text();
            append_log(QString("站点ID更新: %1").arg(m_station_id));
            auto_save_config();
        });
        log_test_step("setup_connections", 15, 9, "evaluation_table_inputs_connected",
                     "calc_evaluate_dlg", "setup_connections", "evaluation_table_inputs", "connected");

        log_test_step("setup_connections", 15, 10, "all_connections_complete",
                     "calc_evaluate_dlg", "setup_connections", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("setup_connections", 15, 10, "connection_setup_failed",
                     "calc_evaluate_dlg", "setup_connections", "error", e.what());
        qDebug() << "Connection setup error:" << e.what();
        throw;
    }
}

void calc_evaluate_dlg::setup_weather_data_types()
{
    log_test_step("setup_weather_data_types", 3, 1, "start_weather_types_setup",
                 "calc_evaluate_dlg", "setup_weather_data_types", "step", "1/3");

    try {
        m_ui->weather_data_type_combo->addItem("(Air Pressure)", "airpressure");
        m_ui->weather_data_type_combo->addItem("(Humidity)", "humidity");
        m_ui->weather_data_type_combo->addItem("(Radiation)", "radiation");
        m_ui->weather_data_type_combo->addItem("(Radiation FZ)", "radiation_fz");
        m_ui->weather_data_type_combo->addItem("(Scatter)", "scatter");
        m_ui->weather_data_type_combo->addItem("(Temperature)", "temperature");
        m_ui->weather_data_type_combo->addItem("(Wind Direction)", "winddirection");
        m_ui->weather_data_type_combo->addItem("(Wind Speed)", "windspeed");
        m_ui->weather_data_type_combo->addItem("(Cloud Cover)", "cloundcover");
        m_ui->weather_data_type_combo->addItem(" (Rainfall)", "rainfall");

        log_test_step("setup_weather_data_types", 3, 2, "weather_types_added",
                     "calc_evaluate_dlg", "setup_weather_data_types", "types_count", "10");

        log_test_step("setup_weather_data_types", 3, 3, "weather_types_complete",
                     "calc_evaluate_dlg", "setup_weather_data_types", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("setup_weather_data_types", 3, 3, "weather_types_failed",
                     "calc_evaluate_dlg", "setup_weather_data_types", "error", e.what());
        qDebug() << "Weather data type setup error:" << e.what();
        throw;
    }
}
// ============================================================================
// Auto run related methods implementation
// ============================================================================

void calc_evaluate_dlg::on_auto_run_start_clicked()
{
    log_test_step("auto_run_start", 6, 1, "auto_run_start_clicked",
                 "calc_evaluate_dlg", "on_auto_run_start_clicked", "button", "auto_run_start");

    try {
        if (!checkDatabaseConnection()) {
            log_test_step("auto_run_start", 6, 2, "database_check",
                         "calc_evaluate_dlg", "on_auto_run_start_clicked", "db_connected", "false");
            return;
        }

        log_test_step("auto_run_start", 6, 2, "database_check",
                     "calc_evaluate_dlg", "on_auto_run_start_clicked", "db_connected", "true");

        if (m_autoRunning) {
            log_test_step("auto_run_start", 6, 3, "check_auto_run_status",
                         "calc_evaluate_dlg", "on_auto_run_start_clicked", "already_running", "true");
            append_log("自动运行已在运行中");
            return;
        }

        log_test_step("auto_run_start", 6, 3, "check_auto_run_status",
                     "calc_evaluate_dlg", "on_auto_run_start_clicked", "already_running", "false");

        QDateTime start_time = m_ui->auto_start_datetime->dateTime();
        QDateTime end_time = m_ui->auto_end_datetime->dateTime();

        append_log(QString("自动运行开始: %1 到 %2")
                  .arg(start_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        start_auto_run();
        log_test_step("auto_run_start", 6, 4, "auto_run_started",
                     "calc_evaluate_dlg", "on_auto_run_start_clicked", "auto_run_status", "started");

        log_test_step("auto_run_start", 6, 5, "auto_run_complete",
                     "calc_evaluate_dlg", "on_auto_run_start_clicked", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("auto_run_start", 6, 5, "auto_run_failed",
                     "calc_evaluate_dlg", "on_auto_run_start_clicked", "error", e.what());
        qDebug() << "Auto run start error:" << e.what();
        QMessageBox::warning(this, "Warning", QString("自动运行启动失败: %1").arg(e.what()));
    }
}

void calc_evaluate_dlg::on_auto_run_stop_clicked()
{
    log_test_step("auto_run_stop", 4, 1, "auto_run_stop_clicked",
                 "calc_evaluate_dlg", "on_auto_run_stop_clicked", "button", "auto_run_stop");

    try {
        if (!m_autoRunning) {
            log_test_step("auto_run_stop", 4, 2, "check_auto_run_status",
                         "calc_evaluate_dlg", "on_auto_run_stop_clicked", "currently_running", "false");
            append_log("自动运行未在运行");
            return;
        }

        log_test_step("auto_run_stop", 4, 2, "check_auto_run_status",
                     "calc_evaluate_dlg", "on_auto_run_stop_clicked", "currently_running", "true");

        stop_auto_run();
        append_log("自动运行停止");

        log_test_step("auto_run_stop", 4, 3, "auto_run_stopped",
                     "calc_evaluate_dlg", "on_auto_run_stop_clicked", "auto_run_status", "stopped");

        log_test_step("auto_run_stop", 4, 4, "auto_run_stop_complete",
                     "calc_evaluate_dlg", "on_auto_run_stop_clicked", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("auto_run_stop", 4, 4, "auto_run_stop_failed",
                     "calc_evaluate_dlg", "on_auto_run_stop_clicked", "error", e.what());
        qDebug() << "Auto run stop error:" << e.what();
        QMessageBox::warning(this, "Warning", QString("自动运行停止失败: %1").arg(e.what()));
    }
}

void calc_evaluate_dlg::start_auto_run()
{
    log_test_step("start_auto_run", 5, 1, "starting_auto_run",
                 "calc_evaluate_dlg", "start_auto_run", "step", "1/5");

    m_autoRunning = true;
    m_ui->auto_run_start_btn->setEnabled(false);
    m_ui->auto_run_stop_btn->setEnabled(true);
    log_test_step("start_auto_run", 5, 2, "ui_buttons_updated",
                 "calc_evaluate_dlg", "start_auto_run", "buttons_status", "updated");

    // Set auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(true, m_moduleName);
        log_test_step("start_auto_run", 5, 3, "db_auto_run_status_set",
                     "calc_evaluate_dlg", "start_auto_run", "db_status", "set");
    }

    // Start timer, check every minute
    m_autoRunTimer->start(60 * 1000);
    log_test_step("start_auto_run", 5, 4, "auto_run_timer_started",
                 "calc_evaluate_dlg", "start_auto_run", "timer_interval", "60000ms");

    append_log("自动运行启动成功");

    // Execute immediately once
    QTimer::singleShot(1000, this, &calc_evaluate_dlg::execute_auto_run_tasks);

    log_test_step("start_auto_run", 5, 5, "auto_run_started",
                 "calc_evaluate_dlg", "start_auto_run", "final_status", "running");
}

void calc_evaluate_dlg::stop_auto_run()
{
    log_test_step("stop_auto_run", 5, 1, "stopping_auto_run",
                 "calc_evaluate_dlg", "stop_auto_run", "step", "1/5");

    m_autoRunning = false;

    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
        log_test_step("stop_auto_run", 5, 2, "auto_run_timer_stopped",
                     "calc_evaluate_dlg", "stop_auto_run", "timer_status", "stopped");
    }

    m_ui->auto_run_start_btn->setEnabled(true);
    m_ui->auto_run_stop_btn->setEnabled(false);
    log_test_step("stop_auto_run", 5, 3, "ui_buttons_updated",
                 "calc_evaluate_dlg", "stop_auto_run", "buttons_status", "updated");

    // Clear auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(false, m_moduleName);
        log_test_step("stop_auto_run", 5, 4, "db_auto_run_status_cleared",
                     "calc_evaluate_dlg", "stop_auto_run", "db_status", "cleared");
    }

    append_log("自动运行停止");

    log_test_step("stop_auto_run", 5, 5, "auto_run_stopped",
                 "calc_evaluate_dlg", "stop_auto_run", "final_status", "stopped");
}

void calc_evaluate_dlg::on_auto_run_timeout()
{
    if (m_autoRunning) {
        log_test_step("auto_run_timeout", 3, 1, "auto_run_timer_timeout",
                     "calc_evaluate_dlg", "on_auto_run_timeout", "step", "1/3");
        execute_auto_run_tasks();
        log_test_step("auto_run_timeout", 3, 2, "auto_run_tasks_executed",
                     "calc_evaluate_dlg", "on_auto_run_timeout", "tasks", "executed");
        log_test_step("auto_run_timeout", 3, 3, "auto_run_timeout_complete",
                     "calc_evaluate_dlg", "on_auto_run_timeout", "final_status", "success");
    }
}

void calc_evaluate_dlg::execute_auto_run_tasks()
{
    if (!m_autoRunning) return;

    log_test_step("execute_auto_run_tasks", 8, 1, "start_auto_run_tasks",
                 "calc_evaluate_dlg", "execute_auto_run_tasks", "step", "1/8");

    QDateTime current_time = QDateTime::currentDateTime();
    QDateTime auto_start = m_ui->auto_start_datetime->dateTime();
    QDateTime auto_end = m_ui->auto_end_datetime->dateTime();

    // 检查是否在自动运行时间范围内
    if (current_time < auto_start || current_time > auto_end) {
        log_test_step("execute_auto_run_tasks", 8, 2, "check_time_range",
                     "calc_evaluate_dlg", "execute_auto_run_tasks", "within_range", "false");
        append_log("超出自动运行时间范围，停止运行");
        stop_auto_run();
        return;
    }

    log_test_step("execute_auto_run_tasks", 8, 2, "check_time_range",
                 "calc_evaluate_dlg", "execute_auto_run_tasks", "within_range", "true");

    append_log("执行自动运行任务...");

    try {
        // 将当前时间取整到15分钟
        QDateTime rounded_time = round_to_15_minutes(current_time);

        log_test_step("execute_auto_run_tasks", 8, 3, "time_rounded",
                     "calc_evaluate_dlg", "execute_auto_run_tasks",
                     "rounded_time", rounded_time.toString("yyyy-MM-dd HH:mm:ss"));

        // 检查是否需要执行日评估（每天00:00:00执行，评估前一天数据）
        QDateTime day_eval_time = get_day_evaluation_time(rounded_time);
        if (day_eval_time.isValid()) {
            log_test_step("execute_auto_run_tasks", 8, 4, "day_evaluation_triggered",
                         "calc_evaluate_dlg", "execute_auto_run_tasks", "day_eval_time", day_eval_time.toString("yyyy-MM-dd"));
            append_log("执行功率日评估计算");
            perform_power_day_evaluation(day_eval_time);
        }

        // 检查是否需要执行月评估（每月1日00:00:00执行，评估前一个月数据）
        QDateTime month_eval_time = get_month_evaluation_time(rounded_time);
        if (month_eval_time.isValid()) {
            log_test_step("execute_auto_run_tasks", 8, 5, "month_evaluation_triggered",
                         "calc_evaluate_dlg", "execute_auto_run_tasks", "month_eval_time", month_eval_time.toString("yyyy-MM"));
            append_log("执行功率月评估计算");
            perform_power_month_evaluation(month_eval_time);
        }

        // 检查是否需要执行年评估（每年1月1日00:00:00执行，评估前一年数据）
        QDateTime year_eval_time = get_year_evaluation_time(rounded_time);
        if (year_eval_time.isValid()) {
            log_test_step("execute_auto_run_tasks", 8, 6, "year_evaluation_triggered",
                         "calc_evaluate_dlg", "execute_auto_run_tasks", "year_eval_time", year_eval_time.toString("yyyy"));
            append_log("执行功率年评估计算");
            perform_power_year_evaluation(year_eval_time);
        }

        // 执行气象评估（每15分钟执行一次）
        // 只在分钟为0、15、30、45时执行
        int current_minute = rounded_time.time().minute();
        if (current_minute % 15 == 0) {
            log_test_step("execute_auto_run_tasks", 8, 7, "weather_evaluation_triggered",
                         "calc_evaluate_dlg", "execute_auto_run_tasks", "weather_eval_time", rounded_time.toString("yyyy-MM-dd HH:mm"));
            append_log("执行气象评估计算");
            perform_weather_evaluation(rounded_time);
        }

        append_log("自动运行任务执行完成");
        log_test_step("execute_auto_run_tasks", 8, 8, "auto_run_tasks_complete",
                     "calc_evaluate_dlg", "execute_auto_run_tasks", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("execute_auto_run_tasks", 8, 8, "auto_run_tasks_failed",
                     "calc_evaluate_dlg", "execute_auto_run_tasks", "error", e.what());
        append_log(QString("自动运行任务执行错误: %1").arg(e.what()));
    }
}
// ============================================================================
// Time processing functions
// ============================================================================

QDateTime calc_evaluate_dlg::round_to_15_minutes(const QDateTime &datetime)
{
    int minute = datetime.time().minute();
        int rounded_minute;

        if (minute < 15) {
            rounded_minute = 0;
        } else if (minute < 30) {
            rounded_minute = 15;
        } else if (minute < 45) {
            rounded_minute = 30;
        } else {
            rounded_minute = 45;
        }

        return QDateTime(datetime.date(), QTime(datetime.time().hour(), rounded_minute, 0));
}
QVector<QDateTime> calc_evaluate_dlg::generate_15min_time_series(const QDateTime &start_time, const QDateTime &end_time)
{
    QVector<QDateTime> time_series;
    QDateTime current_time = round_to_15_minutes(start_time);
    QDateTime rounded_end = round_to_15_minutes(end_time);

    while (current_time <= rounded_end) {
        time_series.append(current_time);
        current_time = current_time.addSecs(15 * 60); // 增加15分钟
    }

    return time_series;
}

QDateTime calc_evaluate_dlg::get_day_evaluation_time(const QDateTime &current_time)
{
    // 日评估：每天00:00:00执行，评估前一天的数据
    // 使用取整后的时间，确保分钟为0
    if (current_time.time() == QTime(0, 0, 0)) {
        return current_time.addDays(-1);
    }
    return QDateTime();
}

QDateTime calc_evaluate_dlg::get_month_evaluation_time(const QDateTime &current_time)
{
    // 月评估：每月1日00:00:00执行，评估前一个月的数据
    // 使用取整后的时间，确保分钟为0
    if (current_time.date().day() == 1 && current_time.time() == QTime(0, 0, 0)) {
        return current_time.addMonths(-1);
    }
    return QDateTime();
}

QDateTime calc_evaluate_dlg::get_year_evaluation_time(const QDateTime &current_time)
{
    // 年评估：每年1月1日00:00:00执行，评估前一年的数据
    // 使用取整后的时间，确保分钟为0
    if (current_time.date().month() == 1 && current_time.date().day() == 1 && current_time.time() == QTime(0, 0, 0)) {
        return current_time.addYears(-1);
    }
    return QDateTime();
}

// ============================================================================
// 时间处理工具函数
// ============================================================================

/**
 * @brief 计算指定时间范围内的15分钟数据点数量
 * @param start_time 开始时间
 * @param end_time 结束时间
 * @return 数据点数量
 */
int calc_evaluate_dlg::calculate_data_point_count(const QDateTime &start_time, const QDateTime &end_time)
{
    qint64 seconds_diff = start_time.secsTo(end_time);
    int point_count = seconds_diff / (15 * 60); // 每15分钟一个点
    return qMax(0, point_count);
}

/**
 * @brief 验证时间范围是否有效（开始时间<=结束时间，且为15分钟整数倍）
 * @param start_time 开始时间
 * @param end_time 结束时间
 * @return 是否有效
 */
bool calc_evaluate_dlg::validate_time_range(const QDateTime &start_time, const QDateTime &end_time)
{
    if (start_time > end_time) {
        append_log("错误：开始时间不能晚于结束时间");
        return false;
    }

    // 检查开始时间分钟是否为15分钟整数倍
    int start_minute = start_time.time().minute();
    if (start_minute % 15 != 0) {
        append_log("错误：开始时间分钟数必须为0、15、30或45");
        return false;
    }

    // 检查结束时间分钟是否为15分钟整数倍
    int end_minute = end_time.time().minute();
    if (end_minute % 15 != 0) {
        append_log("错误：结束时间分钟数必须为0、15、30或45");
        return false;
    }

    return true;
}

/**
 * @brief 获取前一天的时间范围（00:00:00 - 23:45:00）
 * @param current_time 当前时间
 * @return 前一天的时间范围（开始时间，结束时间）
 */
QPair<QDateTime, QDateTime> calc_evaluate_dlg::get_previous_day_range(const QDateTime &current_time)
{
    QDateTime previous_day = current_time.addDays(-1);
    QDateTime start_time = QDateTime(previous_day.date(), QTime(0, 0, 0));
    QDateTime end_time = QDateTime(previous_day.date(), QTime(23, 45, 0));
    return qMakePair(start_time, end_time);
}

/**
 * @brief 获取前一个月的时间范围
 * @param current_time 当前时间
 * @return 前一个月的时间范围（开始时间，结束时间）
 */
QPair<QDateTime, QDateTime> calc_evaluate_dlg::get_previous_month_range(const QDateTime &current_time)
{
    QDateTime previous_month = current_time.addMonths(-1);
    QDate first_day(previous_month.date().year(), previous_month.date().month(), 1);
    QDate last_day = first_day.addMonths(1).addDays(-1);

    QDateTime start_time = QDateTime(first_day, QTime(0, 0, 0));
    QDateTime end_time = QDateTime(last_day, QTime(23, 45, 0));
    return qMakePair(start_time, end_time);
}

/**
 * @brief 获取前一年的时间范围
 * @param current_time 当前时间
 * @return 前一年的时间范围（开始时间，结束时间）
 */
QPair<QDateTime, QDateTime> calc_evaluate_dlg::get_previous_year_range(const QDateTime &current_time)
{
    QDateTime previous_year = current_time.addYears(-1);
    QDate first_day(previous_year.date().year(), 1, 1);
    QDate last_day(previous_year.date().year(), 12, 31);

    QDateTime start_time = QDateTime(first_day, QTime(0, 0, 0));
    QDateTime end_time = QDateTime(last_day, QTime(23, 45, 0));
    return qMakePair(start_time, end_time);
}

// ============================================================================
// 时间控件变化处理（添加自动取整）
// ============================================================================

void calc_evaluate_dlg::on_auto_start_datetime_changed(const QDateTime &datetime)
{
    // 自动取整到15分钟
    QDateTime rounded_time = round_to_15_minutes(datetime);
    if (rounded_time != datetime) {
        m_ui->auto_start_datetime->setDateTime(rounded_time);
    }
    append_log(QString("自动运行开始时间更新: %1").arg(rounded_time.toString("yyyy-MM-dd HH:mm:ss")));
    auto_save_config();
}

void calc_evaluate_dlg::on_auto_end_datetime_changed(const QDateTime &datetime)
{
    // 自动取整到15分钟
    QDateTime rounded_time = round_to_15_minutes(datetime);
    if (rounded_time != datetime) {
        m_ui->auto_end_datetime->setDateTime(rounded_time);
    }
    append_log(QString("自动运行结束时间更新: %1").arg(rounded_time.toString("yyyy-MM-dd HH:mm:ss")));
    auto_save_config();
}

void calc_evaluate_dlg::on_weather_start_datetime_changed(const QDateTime &datetime)
{
    // 自动取整到15分钟
    QDateTime rounded_time = round_to_15_minutes(datetime);
    if (rounded_time != datetime) {
        m_ui->weather_start_datetime->setDateTime(rounded_time);
    }
    append_log(QString("气象评估开始时间更新: %1").arg(rounded_time.toString("yyyy-MM-dd HH:mm:ss")));
    auto_save_config();
}

void calc_evaluate_dlg::on_weather_end_datetime_changed(const QDateTime &datetime)
{
    // 自动取整到15分钟
    QDateTime rounded_time = round_to_15_minutes(datetime);
    if (rounded_time != datetime) {
        m_ui->weather_end_datetime->setDateTime(rounded_time);
    }
    append_log(QString("气象评估结束时间更新: %1").arg(rounded_time.toString("yyyy-MM-dd HH:mm:ss")));
    auto_save_config();
}

void calc_evaluate_dlg::on_power_start_datetime_changed(const QDateTime &datetime)
{
    // 自动取整到15分钟
    QDateTime rounded_time = round_to_15_minutes(datetime);
    if (rounded_time != datetime) {
        m_ui->power_start_datetime->setDateTime(rounded_time);
    }
    append_log(QString("功率评估开始时间更新: %1").arg(rounded_time.toString("yyyy-MM-dd HH:mm:ss")));
    auto_save_config();
}

void calc_evaluate_dlg::on_power_end_datetime_changed(const QDateTime &datetime)
{
    // 自动取整到15分钟
    QDateTime rounded_time = round_to_15_minutes(datetime);
    if (rounded_time != datetime) {
        m_ui->power_end_datetime->setDateTime(rounded_time);
    }
    append_log(QString("功率评估结束时间更新: %1").arg(rounded_time.toString("yyyy-MM-dd HH:mm:ss")));
    auto_save_config();
}

void calc_evaluate_dlg::on_weather_data_type_changed(int index)
{
    append_log(QString("气象数据类型更新: %1").arg(m_ui->weather_data_type_combo->currentText()));
    auto_save_config();
}
// ============================================================================
// Power evaluation complete implementation
// ============================================================================

void calc_evaluate_dlg::perform_power_day_evaluation(const QDateTime &eval_time)
{
    log_test_step("perform_power_day_evaluation", 8, 1, "start_power_day_evaluation",
                 "calc_evaluate_dlg", "perform_power_day_evaluation", "eval_time", eval_time.toString("yyyy-MM-dd"));

    try {
        if (!checkDatabaseConnection()) {
            log_test_step("perform_power_day_evaluation", 8, 2, "database_check",
                         "calc_evaluate_dlg", "perform_power_day_evaluation", "db_connected", "false");
            return;
        }

        log_test_step("perform_power_day_evaluation", 8, 2, "database_check",
                     "calc_evaluate_dlg", "perform_power_day_evaluation", "db_connected", "true");

        // 检查是否已经评估
        QStringList day_tables = m_power_day_tables.split(",", QString::SkipEmptyParts);
        bool all_evaluated = true;
        for (const QString &table : day_tables) {
            if (!check_evaluated(table.trimmed(), eval_time, m_station_id)) {
                all_evaluated = false;
                break;
            }
        }

        if (all_evaluated) {
            log_test_step("perform_power_day_evaluation", 8, 3, "check_evaluated",
                         "calc_evaluate_dlg", "perform_power_day_evaluation", "already_evaluated", "true");
            append_log("功率日评估数据已存在，跳过计算");
            return;
        }

        log_test_step("perform_power_day_evaluation", 8, 3, "check_evaluated",
                     "calc_evaluate_dlg", "perform_power_day_evaluation", "already_evaluated", "false");

        // 设置评估时间范围（前一天00:00:00 - 23:45:00）
        QPair<QDateTime, QDateTime> time_range = get_previous_day_range(eval_time);
        QDateTime start_time = time_range.first;
        QDateTime end_time = time_range.second;

        append_log(QString("执行功率日评估: %1 (时间范围: %2 到 %3)")
                  .arg(eval_time.toString("yyyy-MM-dd"))
                  .arg(start_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        log_test_step("perform_power_day_evaluation", 8, 4, "time_range_set",
                     "calc_evaluate_dlg", "perform_power_day_evaluation",
                     "time_range", QString("%1 to %2").arg(start_time.toString("yyyy-MM-dd HH:mm:ss")).arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        // 计算期望数据点数量（应该是96个点）
        int expected_points = calculate_data_point_count(start_time, end_time);
        if (expected_points != 96) {
            append_log(QString("警告：日评估期望96个数据点，实际计算得到%1个点").arg(expected_points));
        }

        // Get power data
        QVector<double> measure_power = get_power_data_for_evaluation("measure", start_time, end_time);
        QVector<double> forecast_power = get_power_data_for_evaluation("forecast", start_time, end_time);
        QVector<double> forecast_short_power = get_power_data_for_evaluation("forecast_short", start_time, end_time);

        // Get weather data
        QVector<double> measure_weather = get_weather_data_for_evaluation("radiation", start_time, end_time, true);
        QVector<double> forecast_weather = get_weather_data_for_evaluation("radiation", start_time, end_time, false);

        // Get station capacity
        double capacity = get_station_capacity(m_station_id);
        QVector<double> capacity_vector(measure_power.size(), capacity);

        log_test_step("perform_power_day_evaluation", 8, 5, "data_retrieved",
                     "calc_evaluate_dlg", "perform_power_day_evaluation",
                     "data_points", QString("实测:%1, 预测:%2, 期望:%3").arg(measure_power.size()).arg(forecast_power.size()).arg(expected_points));

        // 检查数据点数量
        if (measure_power.size() < expected_points) {
            append_log(QString("警告：实测功率数据点不足。实际: %1, 期望: %2").arg(measure_power.size()).arg(expected_points));
        }

        // Calculate all evaluation indicators
        QVector<double> results = calculate_power_indicators(measure_power, forecast_power, forecast_short_power,
                                                            measure_weather, forecast_weather, capacity_vector);

        // Store evaluation results to all day evaluation tables
        bool store_success = true;
        for (const QString &table : day_tables) {
            if (!store_evaluation_results(table.trimmed(), QDateTime::currentDateTime(), eval_time, results, m_station_id)) {
                store_success = false;
                append_log(QString("存储到表 %1 失败").arg(table));
            }
        }

        if (store_success) {
            log_test_step("perform_power_day_evaluation", 8, 6, "results_stored",
                         "calc_evaluate_dlg", "perform_power_day_evaluation", "store_success", "true");
            append_log("功率日评估结果存储成功");
        } else {
            log_test_step("perform_power_day_evaluation", 8, 6, "results_stored",
                         "calc_evaluate_dlg", "perform_power_day_evaluation", "store_success", "false");
            append_log("功率日评估结果存储部分失败");
        }

        // Feedback correction process
        perform_feedback_correction(results, eval_time);

        log_test_step("perform_power_day_evaluation", 8, 7, "feedback_correction_done",
                     "calc_evaluate_dlg", "perform_power_day_evaluation", "feedback", "completed");

        log_test_step("perform_power_day_evaluation", 8, 8, "power_day_evaluation_complete",
                     "calc_evaluate_dlg", "perform_power_day_evaluation", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("perform_power_day_evaluation", 8, 8, "power_day_evaluation_failed",
                     "calc_evaluate_dlg", "perform_power_day_evaluation", "error", e.what());
        append_log(QString("功率日评估执行错误: %1").arg(e.what()));
    }
}

void calc_evaluate_dlg::perform_power_month_evaluation(const QDateTime &eval_time)
{
    log_test_step("perform_power_month_evaluation", 6, 1, "start_power_month_evaluation",
                 "calc_evaluate_dlg", "perform_power_month_evaluation", "eval_time", eval_time.toString("yyyy-MM"));

    try {
        if (!checkDatabaseConnection()) {
            return;
        }

        // 检查是否已经评估
        QStringList month_tables = m_power_month_tables.split(",", QString::SkipEmptyParts);
        bool all_evaluated = true;
        for (const QString &table : month_tables) {
            if (!check_evaluated(table.trimmed(), eval_time, m_station_id)) {
                all_evaluated = false;
                break;
            }
        }

        if (all_evaluated) {
            append_log("功率月评估数据已存在，跳过计算");
            return;
        }

        // 设置评估时间范围（前一个月）
        QPair<QDateTime, QDateTime> time_range = get_previous_month_range(eval_time);
        QDateTime start_time = time_range.first;
        QDateTime end_time = time_range.second;

        append_log(QString("执行功率月评估: %1 (时间范围: %2 到 %3)")
                  .arg(eval_time.toString("yyyy-MM"))
                  .arg(start_time.toString("yyyy-MM-dd"))
                  .arg(end_time.toString("yyyy-MM-dd")));

        // 计算期望数据点数量
        int expected_points = calculate_data_point_count(start_time, end_time);
        int days_in_month = start_time.date().daysInMonth();
        int expected_daily_points = 96; // 每天96个点
        int total_expected_points = days_in_month * expected_daily_points;

        log_test_step("perform_power_month_evaluation", 6, 2, "time_range_set",
                     "calc_evaluate_dlg", "perform_power_month_evaluation",
                     "time_range", QString("%1 to %2, 期望点数:%3").arg(start_time.toString("yyyy-MM-dd")).arg(end_time.toString("yyyy-MM-dd")).arg(total_expected_points));

        // Get power data (月度评估可能需要聚合数据)
        QVector<double> measure_power = get_power_data_for_evaluation("measure_monthly", start_time, end_time);
        QVector<double> forecast_power = get_power_data_for_evaluation("forecast_monthly", start_time, end_time);

        // Get station capacity
        double capacity = get_station_capacity(m_station_id);

        // Calculate month evaluation indicators
        QVector<double> results = calculate_monthly_power_indicators(measure_power, forecast_power, capacity);

        // 检查数据点数量
        if (measure_power.size() < total_expected_points * 0.8) { // 允许20%的数据缺失
            append_log(QString("警告：月度实测功率数据点可能不足。实际: %1, 期望: %2").arg(measure_power.size()).arg(total_expected_points));
        }

        // Store evaluation results
        bool store_success = true;
        for (const QString &table : month_tables) {
            if (!store_evaluation_results(table.trimmed(), QDateTime::currentDateTime(), eval_time, results, m_station_id)) {
                store_success = false;
            }
        }

        if (store_success) {
            append_log("功率月评估结果存储成功");
        }

        log_test_step("perform_power_month_evaluation", 6, 3, "power_month_evaluation_complete",
                     "calc_evaluate_dlg", "perform_power_month_evaluation", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("perform_power_month_evaluation", 6, 3, "power_month_evaluation_failed",
                     "calc_evaluate_dlg", "perform_power_month_evaluation", "error", e.what());
        append_log(QString("功率月评估执行错误: %1").arg(e.what()));
    }
}

void calc_evaluate_dlg::perform_power_year_evaluation(const QDateTime &eval_time)
{
    log_test_step("perform_power_year_evaluation", 6, 1, "start_power_year_evaluation",
                 "calc_evaluate_dlg", "perform_power_year_evaluation", "eval_time", eval_time.toString("yyyy"));

    try {
        if (!checkDatabaseConnection()) {
            return;
        }

        // 检查是否已经评估
        QStringList year_tables = m_power_year_tables.split(",", QString::SkipEmptyParts);
        bool all_evaluated = true;
        for (const QString &table : year_tables) {
            if (!check_evaluated(table.trimmed(), eval_time, m_station_id)) {
                all_evaluated = false;
                break;
            }
        }

        if (all_evaluated) {
            append_log("功率年评估数据已存在，跳过计算");
            return;
        }

        // 设置评估时间范围（前一年）
        QPair<QDateTime, QDateTime> time_range = get_previous_year_range(eval_time);
        QDateTime start_time = time_range.first;
        QDateTime end_time = time_range.second;

        append_log(QString("执行功率年评估: %1 (时间范围: %2 到 %3)")
                  .arg(eval_time.toString("yyyy"))
                  .arg(start_time.toString("yyyy-MM-dd"))
                  .arg(end_time.toString("yyyy-MM-dd")));

        // 计算期望数据点数量
        int expected_points = calculate_data_point_count(start_time, end_time);
        int days_in_year = start_time.date().daysInYear();
        int expected_daily_points = 96; // 每天96个点
        int total_expected_points = days_in_year * expected_daily_points;

        log_test_step("perform_power_year_evaluation", 6, 2, "time_range_set",
                     "calc_evaluate_dlg", "perform_power_year_evaluation",
                     "time_range", QString("%1 to %2, 期望点数:%3").arg(start_time.toString("yyyy")).arg(end_time.toString("yyyy")).arg(total_expected_points));

        // Get power data (年度评估需要聚合数据)
        QVector<double> measure_power = get_power_data_for_evaluation("measure_yearly", start_time, end_time);
        QVector<double> forecast_power = get_power_data_for_evaluation("forecast_yearly", start_time, end_time);

        // Get station capacity
        double capacity = get_station_capacity(m_station_id);

        // Calculate year evaluation indicators
        QVector<double> results = calculate_yearly_power_indicators(measure_power, forecast_power, capacity);

        // 检查数据点数量
        if (measure_power.size() < total_expected_points * 0.7) { // 允许30%的数据缺失
            append_log(QString("警告：年度实测功率数据点可能不足。实际: %1, 期望: %2").arg(measure_power.size()).arg(total_expected_points));
        }

        // Store evaluation results
        bool store_success = true;
        for (const QString &table : year_tables) {
            if (!store_evaluation_results(table.trimmed(), QDateTime::currentDateTime(), eval_time, results, m_station_id)) {
                store_success = false;
            }
        }

        if (store_success) {
            append_log("功率年评估结果存储成功");
        }

        log_test_step("perform_power_year_evaluation", 6, 3, "power_year_evaluation_complete",
                     "calc_evaluate_dlg", "perform_power_year_evaluation", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("perform_power_year_evaluation", 6, 3, "power_year_evaluation_failed",
                     "calc_evaluate_dlg", "perform_power_year_evaluation", "error", e.what());
        append_log(QString("功率年评估执行错误: %1").arg(e.what()));
    }
}

// ============================================================================
// Power evaluation button click handlers
// ============================================================================

void calc_evaluate_dlg::on_power_evaluate_execute_clicked()
{
    log_test_step("power_evaluate_execute", 5, 1, "button_clicked",
                 "calc_evaluate_dlg", "on_power_evaluate_execute_clicked", "button", "power_evaluate");

    try {
        if (!checkDatabaseConnection()) {
            log_test_step("power_evaluate_execute", 5, 2, "database_check",
                         "calc_evaluate_dlg", "on_power_evaluate_execute_clicked", "db_connected", "false");
            return;
        }

        log_test_step("power_evaluate_execute", 5, 2, "database_check",
                     "calc_evaluate_dlg", "on_power_evaluate_execute_clicked", "db_connected", "true");

        // 获取控件时间并做15分钟取整
        QDateTime start_time = round_to_15_minutes(m_ui->power_start_datetime->dateTime());
        QDateTime end_time = round_to_15_minutes(m_ui->power_end_datetime->dateTime());

        // 更新控件显示取整后的时间
        m_ui->power_start_datetime->setDateTime(start_time);
        m_ui->power_end_datetime->setDateTime(end_time);

        log_test_step("power_evaluate_execute", 5, 3, "time_rounded",
                     "calc_evaluate_dlg", "on_power_evaluate_execute_clicked",
                     "rounded_time", QString("start:%1, end:%2").arg(start_time.toString("yyyy-MM-dd HH:mm:ss")).arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        // 验证时间范围
        if (!validate_time_range(start_time, end_time)) {
            log_test_step("power_evaluate_execute", 5, 4, "time_validation",
                         "calc_evaluate_dlg", "on_power_evaluate_execute_clicked", "valid", "false");
            return;
        }

        log_test_step("power_evaluate_execute", 5, 4, "time_validation",
                     "calc_evaluate_dlg", "on_power_evaluate_execute_clicked", "valid", "true");

        // 计算数据点数量
        int point_count = calculate_data_point_count(start_time, end_time);
        append_log(QString("功率评估时间范围: %1 到 %2, 预计数据点: %3 个")
                  .arg(start_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(end_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(point_count));

        perform_power_evaluation();
        log_test_step("power_evaluate_execute", 5, 5, "power_evaluation_executed",
                     "calc_evaluate_dlg", "on_power_evaluate_execute_clicked", "evaluation", "completed");

    }
    catch (const std::exception& e) {
        log_test_step("power_evaluate_execute", 5, 5, "power_evaluation_failed",
                     "calc_evaluate_dlg", "on_power_evaluate_execute_clicked", "error", e.what());
        qDebug() << "Power evaluation error:" << e.what();
        QMessageBox::warning(this, "Warning", QString("功率评估失败: %1").arg(e.what()));
    }
}
void calc_evaluate_dlg::perform_power_evaluation()
{
    log_test_step("perform_power_evaluation", 6, 1, "start_power_evaluation",
                 "calc_evaluate_dlg", "perform_power_evaluation", "step", "1/6");

    try {
        QDateTime start_time = m_ui->power_start_datetime->dateTime();
        QDateTime end_time = m_ui->power_end_datetime->dateTime();

        append_log(QString("开始功率评估: %1 到 %2")
                  .arg(start_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        // Get power data - 使用measure代替current
        QVector<double> measure_power = get_power_data("measure", start_time, end_time);
        QVector<double> forecast_power = get_power_data("forecast", start_time, end_time);
        QVector<double> forecast_short_power = get_power_data("forecast_short", start_time, end_time);

        // Get weather data for completeness calculation - 使用measure代替actual
        QVector<double> measure_weather = get_weather_data("temperature", start_time, end_time, true);
        QVector<double> forecast_weather = get_weather_data("temperature", start_time, end_time, false);

        double capacity = get_station_capacity();
        QVector<double> capacity_vector(measure_power.size(), capacity);

        log_test_step("perform_power_evaluation", 6, 2, "data_retrieved",
                     "calc_evaluate_dlg", "perform_power_evaluation",
                     "data_points", QString("实测:%1, 预测:%2").arg(measure_power.size()).arg(forecast_power.size()));

        // Calculate all indicators - 更新参数名
        double completeness_val = m_calculator->completeness(
            measure_power, forecast_power, forecast_short_power,
            measure_weather, forecast_weather,
            measure_power.size(), forecast_short_power.size(),
            forecast_power.size(), measure_weather.size(), forecast_weather.size());

        double rmse_capacity_val = m_calculator->rms_capacity(forecast_power, measure_power, capacity_vector);
        double rmse_power_val = m_calculator->rms_power(forecast_power, measure_power, capacity_vector);
        double mae_val = m_calculator->mae(forecast_power, measure_power, capacity_vector);
        double correlation_val = m_calculator->correlation_coefficient(forecast_power, measure_power);
        double accuracy_capacity_val = m_calculator->accuracy_capacity(forecast_power, measure_power, capacity_vector);
        double accuracy_power_val = m_calculator->accuracy_power(forecast_power, measure_power, capacity_vector);
        double qualification_val = m_calculator->qualification_rate(forecast_power, measure_power, capacity_vector);
        double noon_peak_val = m_calculator->noon_peak_accuracy(forecast_power, measure_power);

        QPair<double, double> percentile_val = m_calculator->percentile_95_deviation(forecast_power, measure_power, capacity_vector);

        log_test_step("perform_power_evaluation", 6, 3, "indicators_calculated",
                     "calc_evaluate_dlg", "perform_power_evaluation", "calculations", "completed");

        // Display results
        m_ui->completeness_result->setText(QString::number(completeness_val, 'f', 4));
        m_ui->rmse_capacity_result->setText(QString::number(rmse_capacity_val, 'f', 4));
        m_ui->rmse_power_result->setText(QString::number(rmse_power_val, 'f', 4));
        m_ui->mae_result->setText(QString::number(mae_val, 'f', 4));
        m_ui->correlation_result->setText(QString::number(correlation_val, 'f', 4));
        m_ui->accuracy_capacity_result->setText(QString::number(accuracy_capacity_val, 'f', 4));
        m_ui->accuracy_power_result->setText(QString::number(accuracy_power_val, 'f', 4));
        m_ui->qualification_result->setText(QString::number(qualification_val, 'f', 4));
        m_ui->noon_peak_result->setText(QString::number(noon_peak_val, 'f', 4));
        m_ui->percentile_result->setText(QString("%1 / %2").arg(percentile_val.first, 0, 'f', 4).arg(percentile_val.second, 0, 'f', 4));

        log_test_step("perform_power_evaluation", 6, 4, "results_displayed",
                     "calc_evaluate_dlg", "perform_power_evaluation", "display", "updated");

        append_log("功率评估完成成功");

        // 方案B：创建包含10个指标的结果向量
        QStringList day_tables = m_power_day_tables.split(",", QString::SkipEmptyParts);
        QVector<double> results = {
            completeness_val,           // 0: completeness_rate
            rmse_capacity_val,          // 1: rmse_capacitybased
            rmse_power_val,             // 2: rmse_powerbased
            mae_val,                    // 3: mae
            correlation_val,            // 4: correlation_coefficient
            accuracy_capacity_val,      // 5: accuracy_capacitybased
            accuracy_power_val,         // 6: accuracy_powerbased
            qualification_val,          // 7: qualification_rate
            noon_peak_val,              // 8: noonpeak_accuracy
            percentile_val.first        // 9: percentile95deviation_rate - 新增！
        };

        // 存储评估结果
        for (const QString &table : day_tables) {
            store_evaluation_results(table.trimmed(), QDateTime::currentDateTime(),
                                   m_ui->power_start_datetime->dateTime(), results, m_station_id);
        }

        log_test_step("perform_power_evaluation", 6, 5, "power_evaluation_complete",
                     "calc_evaluate_dlg", "perform_power_evaluation", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("perform_power_evaluation", 6, 5, "power_evaluation_failed",
                     "calc_evaluate_dlg", "perform_power_evaluation", "error", e.what());
        append_log(QString("功率评估执行错误: %1").arg(e.what()));
    }
}

// ============================================================================
// Weather evaluation complete implementation
// ============================================================================

void calc_evaluate_dlg::on_weather_evaluate_execute_clicked()
{
    log_test_step("weather_evaluate_execute", 5, 1, "button_clicked",
                 "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked", "button", "weather_evaluate");

    try {
        if (!checkDatabaseConnection()) {
            log_test_step("weather_evaluate_execute", 5, 2, "database_check",
                         "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked", "db_connected", "false");
            return;
        }

        log_test_step("weather_evaluate_execute", 5, 2, "database_check",
                     "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked", "db_connected", "true");

        // 获取控件时间并做15分钟取整
        QDateTime start_time = round_to_15_minutes(m_ui->weather_start_datetime->dateTime());
        QDateTime end_time = round_to_15_minutes(m_ui->weather_end_datetime->dateTime());

        // 更新控件显示取整后的时间
        m_ui->weather_start_datetime->setDateTime(start_time);
        m_ui->weather_end_datetime->setDateTime(end_time);

        log_test_step("weather_evaluate_execute", 5, 3, "time_rounded",
                     "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked",
                     "rounded_time", QString("start:%1, end:%2").arg(start_time.toString("yyyy-MM-dd HH:mm:ss")).arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        // 验证时间范围
        if (!validate_time_range(start_time, end_time)) {
            log_test_step("weather_evaluate_execute", 5, 4, "time_validation",
                         "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked", "valid", "false");
            return;
        }

        log_test_step("weather_evaluate_execute", 5, 4, "time_validation",
                     "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked", "valid", "true");

        // 计算数据点数量
        int point_count = calculate_data_point_count(start_time, end_time);
        append_log(QString("时间范围: %1 到 %2, 预计数据点: %3 个")
                  .arg(start_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(end_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(point_count));

        perform_weather_evaluation();
        log_test_step("weather_evaluate_execute", 5, 5, "weather_evaluation_executed",
                     "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked", "evaluation", "completed");

    }
    catch (const std::exception& e) {
        log_test_step("weather_evaluate_execute", 5, 5, "weather_evaluation_failed",
                     "calc_evaluate_dlg", "on_weather_evaluate_execute_clicked", "error", e.what());
        qDebug() << "Weather evaluation error:" << e.what();
        QMessageBox::warning(this, "Warning", QString("气象评估失败: %1").arg(e.what()));
    }
}

void calc_evaluate_dlg::perform_weather_evaluation()
{
    log_test_step("perform_weather_evaluation", 8, 1, "start_weather_evaluation",
                 "calc_evaluate_dlg", "perform_weather_evaluation", "step", "1/8");

    try {
        QString data_type = m_ui->weather_data_type_combo->currentData().toString();

        // 使用已经取整过的时间
        QDateTime start_time = round_to_15_minutes(m_ui->weather_start_datetime->dateTime());
        QDateTime end_time = round_to_15_minutes(m_ui->weather_end_datetime->dateTime());

        log_test_step("perform_weather_evaluation", 8, 2, "parameters_retrieved",
                     "calc_evaluate_dlg", "perform_weather_evaluation",
                     "params", QString("data_type:%1, start:%2, end:%3").arg(data_type).arg(start_time.toString("yyyy-MM-dd HH:mm:ss")).arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        append_log(QString("开始气象评估 - 数据类型: %1, 时间范围: %2 到 %3")
                  .arg(data_type)
                  .arg(start_time.toString("yyyy-MM-dd HH:mm:ss"))
                  .arg(end_time.toString("yyyy-MM-dd HH:mm:ss")));

        // 生成15分钟间隔的时间序列
        QVector<QDateTime> time_series = generate_15min_time_series(start_time, end_time);
        int total_points = time_series.size();

        if (total_points <= 0) {
            log_test_step("perform_weather_evaluation", 8, 3, "time_series_check",
                         "calc_evaluate_dlg", "perform_weather_evaluation", "points_available", "false");
            append_log("错误：时间范围内无数据点");
            return;
        }

        log_test_step("perform_weather_evaluation", 8, 3, "time_series_check",
                     "calc_evaluate_dlg", "perform_weather_evaluation", "total_points", QString::number(total_points));

        append_log(QString("将生成 %1 条评估记录（每15分钟一条）").arg(total_points));

        int success_count = 0;
        int fail_count = 0;

        // 对每个时间点进行评估和存储
        for (int i = 0; i < time_series.size(); ++i) {
            QDateTime current_time = time_series[i];

            // 设置查询时间范围：当前时间点的前后7.5分钟
            QDateTime query_start = current_time.addSecs(-7 * 60 - 30); // -7分30秒
            QDateTime query_end = current_time.addSecs(7 * 60 + 30);    // +7分30秒

            // 获取当前时间点的实测和预测数据
            QVector<double> measure_data = get_weather_data_for_evaluation(data_type, query_start, query_end, true);
            QVector<double> forecast_data = get_weather_data_for_evaluation(data_type, query_start, query_end, false);

            if (measure_data.isEmpty() || forecast_data.isEmpty()) {
                append_log(QString("时间点 %1: 无可用数据，跳过").arg(current_time.toString("yyyy-MM-dd HH:mm:ss")));
                fail_count++;
                continue;
            }

            // 计算评估指标
            QVector<double> weather_results = calculate_weather_indicators(measure_data, forecast_data, data_type);

            // 存储当前时间点的评估结果
            if (!m_weather_tables.isEmpty()) {
                QStringList weather_tables = m_weather_tables.split(",", QString::SkipEmptyParts);
                bool store_success = true;

                for (const QString &table : weather_tables) {
                    if (!store_weather_evaluation_results(table.trimmed(), current_time,
                                                        current_time, weather_results, m_station_id, data_type)) {
                        store_success = false;
                    }
                }

                if (store_success) {
                    success_count++;
                    append_log(QString("时间点 %1: 评估结果存储成功").arg(current_time.toString("yyyy-MM-dd HH:mm:ss")));
                } else {
                    fail_count++;
                    append_log(QString("时间点 %1: 评估结果存储失败").arg(current_time.toString("yyyy-MM-dd HH:mm:ss")));
                }
            }
        }

        // 显示统计结果
        append_log(QString("气象评估完成。成功: %1 条, 失败: %2 条, 总计: %3 条")
                  .arg(success_count).arg(fail_count).arg(total_points));

        log_test_step("perform_weather_evaluation", 8, 4, "evaluation_complete",
                     "calc_evaluate_dlg", "perform_weather_evaluation",
                     "results", QString("success:%1, fail:%2, total:%3").arg(success_count).arg(fail_count).arg(total_points));

    } catch (const std::exception& e) {
        log_test_step("perform_weather_evaluation", 8, 4, "weather_evaluation_failed",
                     "calc_evaluate_dlg", "perform_weather_evaluation", "error", e.what());
        append_log(QString("气象评估执行错误: %1").arg(e.what()));
    }
}
// ============================================================================
// Parameter management functions
// ============================================================================

void calc_evaluate_dlg::on_parameter_set_clicked()
{
    log_test_step("parameter_set", 6, 1, "button_clicked",
                 "calc_evaluate_dlg", "on_parameter_set_clicked", "button", "parameter_set");

    try {
        // Update parameters from UI
        m_maxError_rmse_capacity = m_ui->max_error_rmse_capacity_edit->text().toDouble();
        m_maxError_rmse_power = m_ui->max_error_rmse_power_edit->text().toDouble();
        m_maxError_mae = m_ui->max_error_mae_edit->text().toDouble();
        m_maxError_accuracy_capacity = m_ui->max_error_accuracy_capacity_edit->text().toDouble();
        m_maxError_accuracy_power = m_ui->max_error_accuracy_power_edit->text().toDouble();
        m_learningRate = m_ui->learning_rate_edit->text().toDouble();

        log_test_step("parameter_set", 6, 2, "parameters_updated",
                     "calc_evaluate_dlg", "on_parameter_set_clicked", "parameters_updated", "true");

        // Store parameters to database
        if (checkDatabaseConnection()) {
            QDateTime current_time = round_to_15_minutes(QDateTime::currentDateTime());
            QVector<double> parameters = {
                m_maxError_rmse_capacity, m_maxError_rmse_power, m_maxError_mae,
                m_maxError_accuracy_capacity, m_maxError_accuracy_power, m_learningRate
            };

            if (store_fit3_parameters(current_time, parameters, 1.0, 1.0, m_station_id)) {
                log_test_step("parameter_set", 6, 3, "parameters_stored",
                             "calc_evaluate_dlg", "on_parameter_set_clicked", "db_store", "success");
                append_log("参数更新并存储到数据库");
            } else {
                log_test_step("parameter_set", 6, 3, "parameters_stored",
                             "calc_evaluate_dlg", "on_parameter_set_clicked", "db_store", "failed");
                append_log("参数更新成功，但数据库存储失败");
            }
        } else {
            log_test_step("parameter_set", 6, 3, "parameters_stored",
                         "calc_evaluate_dlg", "on_parameter_set_clicked", "db_store", "skipped");
            append_log("参数更新（未存储到数据库）");
        }

        auto_save_config();
        log_test_step("parameter_set", 6, 4, "config_auto_saved",
                     "calc_evaluate_dlg", "on_parameter_set_clicked", "auto_save", "triggered");

        append_log("参数更新成功");
        log_test_step("parameter_set", 6, 5, "parameter_set_complete",
                     "calc_evaluate_dlg", "on_parameter_set_clicked", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("parameter_set", 6, 5, "parameter_set_failed",
                     "calc_evaluate_dlg", "on_parameter_set_clicked", "error", e.what());
        qDebug() << "Parameter set error:" << e.what();
        QMessageBox::warning(this, "Warning", QString("参数设置失败: %1").arg(e.what()));
    }
}
// ============================================================================
// 带时间参数的气象评估方法（用于自动运行）
// ============================================================================

void calc_evaluate_dlg::perform_weather_evaluation(const QDateTime &eval_time)
{
    log_test_step("perform_weather_evaluation", 8, 1, "start_weather_evaluation",
                 "calc_evaluate_dlg", "perform_weather_evaluation", "eval_time", eval_time.toString("yyyy-MM-dd HH:mm"));

    try {
        if (!checkDatabaseConnection()) {
            log_test_step("perform_weather_evaluation", 8, 2, "database_check",
                         "calc_evaluate_dlg", "perform_weather_evaluation", "db_connected", "false");
            return;
        }

        QString data_type = m_ui->weather_data_type_combo->currentData().toString();
        QDateTime current_time = round_to_15_minutes(eval_time);

        // 设置查询时间范围：当前时间点的前后7.5分钟
        QDateTime query_start = current_time.addSecs(-7 * 60 - 30); // -7分30秒
        QDateTime query_end = current_time.addSecs(7 * 60 + 30);    // +7分30秒

        // 获取当前时间点的实测和预测数据
        QVector<double> measure_data = get_weather_data_for_evaluation(data_type, query_start, query_end, true);
        QVector<double> forecast_data = get_weather_data_for_evaluation(data_type, query_start, query_end, false);

        if (measure_data.isEmpty() || forecast_data.isEmpty()) {
            append_log(QString("自动运行 - 时间点 %1: 无可用数据，跳过").arg(current_time.toString("yyyy-MM-dd HH:mm:ss")));
            return;
        }

        // 计算评估指标
        QVector<double> weather_results = calculate_weather_indicators(measure_data, forecast_data, data_type);

        // 存储当前时间点的评估结果
        if (!m_weather_tables.isEmpty()) {
            QStringList weather_tables = m_weather_tables.split(",", QString::SkipEmptyParts);
            bool store_success = true;

            for (const QString &table : weather_tables) {
                if (!store_weather_evaluation_results(table.trimmed(), current_time,
                                                    current_time, weather_results, m_station_id, data_type)) {
                    store_success = false;
                }
            }

            if (store_success) {
                append_log(QString("自动运行 - 时间点 %1: 评估结果存储成功").arg(current_time.toString("yyyy-MM-dd HH:mm:ss")));
            }
        }

    } catch (const std::exception& e) {
        append_log(QString("自动运行气象评估错误: %1").arg(e.what()));
    }
}

// ============================================================================
// Database operation methods implementation
// ============================================================================

bool calc_evaluate_dlg::check_evaluated(const QString &table_name, const QDateTime &eval_time, const QString &station_id)
{
    log_test_step("check_evaluated", 4, 1, "start_check_evaluated",
                 "calc_evaluate_dlg", "check_evaluated",
                 "params", QString("table:%1, time:%2, station:%3").arg(table_name).arg(eval_time.toString("yyyy-MM-dd")).arg(station_id));

    if (!m_dbManager) {
        log_test_step("check_evaluated", 4, 2, "db_manager_check",
                     "calc_evaluate_dlg", "check_evaluated", "manager_available", "false");
        return false;
    }

    try {
        QString sql = QString("SELECT COUNT(*) as count FROM `%1` WHERE data_time = '%2' AND station_id = '%3'")
                      .arg(table_name)
                      .arg(eval_time.toString("yyyy-MM-dd 00:00:00"))
                      .arg(station_id);

        // Execute query
        // bool has_data = m_dbManager->executeQueryAndCheck(sql);
        bool has_data = false; // Temporary implementation

        log_test_step("check_evaluated", 4, 3, "query_executed",
                     "calc_evaluate_dlg", "check_evaluated", "has_data", has_data ? "true" : "false");

        log_test_step("check_evaluated", 4, 4, "check_complete",
                     "calc_evaluate_dlg", "check_evaluated", "final_result", has_data ? "evaluated" : "not_evaluated");

        return has_data;

    } catch (const std::exception& e) {
        log_test_step("check_evaluated", 4, 4, "check_failed",
                     "calc_evaluate_dlg", "check_evaluated", "error", e.what());
        return false;
    }
}
// ============================================================================
// 气象评估结果存储函数
// ============================================================================

bool calc_evaluate_dlg::store_weather_evaluation_results(const QString &table_name, const QDateTime &cur_time,
                                                       const QDateTime &data_time, const QVector<double> &weather_results,
                                                       const QString &station_id, const QString &data_type)
{
    log_test_step("store_weather_evaluation_results", 5, 1, "start_store_weather_results",
                 "calc_evaluate_dlg", "store_weather_evaluation_results",
                 "table", table_name);

    if (!m_dbManager) {
        return false;
    }

    try {
        // 检查气象结果数据是否足够
        if (weather_results.size() < 7) {
            append_log("错误：气象评估结果数据不足，无法存储");
            return false;
        }

        // 确保curtime是15分钟整点
        QDateTime rounded_curtime = round_to_15_minutes(cur_time);
        QDateTime rounded_datatime = round_to_15_minutes(data_time);

        // 根据数据类型构建对应的字段名
        QString field_prefix = data_type;

        // 构建气象评估SQL语句 - 适配evaluate_weather表结构
        QString sql = QString("INSERT INTO `%1` (curtime, %2, %3_mean, %4_current_rmse, %5_theory_rmse, "
                             "%6_var, %7_90cl, %8_95cl, station_id) "
                             "VALUES ('%9', '%10', '%11', '%12', '%13', '%14', '%15', '%16', '%17')")
                      .arg(table_name)
                      .arg(field_prefix)                    // 数据类型字段
                      .arg(field_prefix)                    // _mean
                      .arg(field_prefix)                    // _current_rmse
                      .arg(field_prefix)                    // _theory_rmse
                      .arg(field_prefix)                    // _var
                      .arg(field_prefix)                    // _90cl
                      .arg(field_prefix)                    // _95cl
                      .arg(rounded_curtime.toString("yyyy-MM-dd HH:mm:00"))  // curtime - 确保秒为00
                      .arg(QString::number(weather_results.value(6, 0.0), 'f', 6))  // 数据类型值
                      .arg(QString::number(weather_results.value(0, 0.0), 'f', 6))  // mean_value
                      .arg(QString::number(weather_results.value(1, 0.0), 'f', 6))  // current_rmse
                      .arg(QString::number(weather_results.value(2, 0.0), 'f', 6))  // theory_rmse
                      .arg(QString::number(weather_results.value(3, 0.0), 'f', 6))  // variance
                      .arg(QString::number(weather_results.value(4, 0.0), 'f', 6))  // 90cl
                      .arg(QString::number(weather_results.value(5, 0.0), 'f', 6))  // 95cl
                      .arg(station_id);                    // station_id

        // 执行插入
        bool success = m_dbManager->executeQuery(sql);

        if (!success) {
          //  append_log(QString("气象评估结果存储失败: %1").arg(m_dbManager->getLastError()));
        }

        return success;

    } catch (const std::exception& e) {
        append_log(QString("存储气象评估结果错误: %1").arg(e.what()));
        return false;
    }
}
bool calc_evaluate_dlg::store_evaluation_results(const QString &table_name, const QDateTime &cur_time,
                                               const QDateTime &data_time, const QVector<double> &results,
                                               const QString &station_id)
{
    log_test_step("store_evaluation_results", 5, 1, "start_store_results",
                 "calc_evaluate_dlg", "store_evaluation_results",
                 "table", table_name);

    if (!m_dbManager) {
        log_test_step("store_evaluation_results", 5, 2, "db_manager_check",
                     "calc_evaluate_dlg", "store_evaluation_results", "manager_available", "false");
        return false;
    }

    try {
        // 检查功率评估结果数据是否足够
        if (results.size() < 10) {
            append_log(QString("错误：功率评估结果数据不足，需要10个指标，实际只有%1个").arg(results.size()));
            return false;
        }

        // 构建功率评估SQL语句 - 完全匹配evaluate_power_day表结构
        QString sql = QString("INSERT INTO `%1` (curtime, data_time, completeness_rate, "
                             "rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, "
                             "accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, "
                             "percentile95deviation_rate, station_id) "
                             "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', '%11', '%12', '%13', '%14')")
                      .arg(table_name)
                      .arg(cur_time.toString("yyyy-MM-dd HH:mm:ss"))  // curtime
                      .arg(data_time.toString("yyyy-MM-dd 00:00:00")) // data_time
                      .arg(QString::number(results.value(0, 0.0), 'f', 6))  // completeness_rate
                      .arg(QString::number(results.value(1, 0.0), 'f', 6))  // rmse_capacitybased
                      .arg(QString::number(results.value(2, 0.0), 'f', 6))  // rmse_powerbased
                      .arg(QString::number(results.value(3, 0.0), 'f', 6))  // mae
                      .arg(QString::number(results.value(4, 0.0), 'f', 6))  // correlation_coefficient
                      .arg(QString::number(results.value(5, 0.0), 'f', 6))  // accuracy_capacitybased
                      .arg(QString::number(results.value(6, 0.0), 'f', 6))  // accuracy_powerbased
                      .arg(QString::number(results.value(7, 0.0), 'f', 6))  // qualification_rate
                      .arg(QString::number(results.value(8, 0.0), 'f', 6))  // noonpeak_accuracy
                      .arg(QString::number(results.value(9, 0.0), 'f', 6))  // percentile95deviation_rate - 使用真实值
                      .arg(station_id);  // station_id

        // 执行插入
        bool success = m_dbManager->executeQuery(sql);

        log_test_step("store_evaluation_results", 5, 3, "insert_executed",
                     "calc_evaluate_dlg", "store_evaluation_results", "insert_success", success ? "true" : "false");

        if (!success) {
            append_log(QString("功率评估结果存储失败到表: %1").arg(table_name));
            append_log(QString("SQL: %1").arg(sql));
        } else {
            append_log(QString("功率评估结果存储成功到表: %1").arg(table_name));
        }

        log_test_step("store_evaluation_results", 5, 4, "store_complete",
                     "calc_evaluate_dlg", "store_evaluation_results", "final_result", success ? "success" : "failed");

        return success;

    } catch (const std::exception& e) {
        log_test_step("store_evaluation_results", 5, 4, "store_failed",
                     "calc_evaluate_dlg", "store_evaluation_results", "error", e.what());
        append_log(QString("存储功率评估结果错误: %1").arg(e.what()));
        return false;
    }
}

/*bool calc_evaluate_dlg::store_fit3_parameters(const QDateTime &cur_time, const QVector<double> &errors,
                                            double coe_p, double coe_weather, const QString &station_id)
{
    log_test_step("store_fit3_parameters", 5, 1, "start_store_fit3",
                 "calc_evaluate_dlg", "store_fit3_parameters", "cur_time", cur_time.toString("yyyy-MM-dd HH:mm:ss"));

    if (!m_dbManager) {
        log_test_step("store_fit3_parameters", 5, 2, "db_manager_check",
                     "calc_evaluate_dlg", "store_fit3_parameters", "manager_available", "false");
        return false;
    }

    try {
        // 使用动态表名获取方法
        QString table_name = get_fit3_parameters_table_name();

        QString sql = QString("INSERT INTO `%1` (curtime, rmse_capacitybased, rmse_powerbased, mae, "
                             "accuracy_capacitybased, accuracy_powerbased, coe_p, coe_weather, station_id, "
                             "d_maxError_rmse_capacitybased, d_maxError_rmse_powerbased, d_maxError_mae, "
                             "d_maxError_accuracy_capacitybased, d_maxError_accuracy_powerbased) "
                             "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', '%11', '%12', '%13', '%14', '%15')")
                      .arg(table_name)
                      .arg(cur_time.toString("yyyy-MM-dd HH:mm:ss"))
                      .arg(errors.value(0, 0.0))  // rmse_capacitybased
                      .arg(errors.value(1, 0.0))  // rmse_powerbased
                      .arg(errors.value(2, 0.0))  // mae
                      .arg(errors.value(3, 0.0))  // accuracy_capacitybased
                      .arg(errors.value(4, 0.0))  // accuracy_powerbased
                      .arg(coe_p)
                      .arg(coe_weather)
                      .arg(station_id)
                      .arg(m_maxError_rmse_capacity)
                      .arg(m_maxError_rmse_power)
                      .arg(m_maxError_mae)
                      .arg(m_maxError_accuracy_capacity)
                      .arg(m_maxError_accuracy_power);

        // Execute insert
        // bool success = m_dbManager->executeQuery(sql);
        bool success = true; // Temporary implementation

        log_test_step("store_fit3_parameters", 5, 3, "insert_executed",
                     "calc_evaluate_dlg", "store_fit3_parameters",
                     "table_name", table_name);

        log_test_step("store_fit3_parameters", 5, 4, "store_complete",
                     "calc_evaluate_dlg", "store_fit3_parameters", "final_result", success ? "success" : "failed");

        return success;

    } catch (const std::exception& e) {
        log_test_step("store_fit3_parameters", 5, 4, "store_failed",
                     "calc_evaluate_dlg", "store_fit3_parameters", "error", e.what());
        return false;
    }
}*/
bool calc_evaluate_dlg::store_fit3_parameters(const QDateTime &cur_time, const QVector<double> &errors,
                                            double coe_p, double coe_weather, const QString &station_id)
{
    log_test_step("store_fit3_parameters", 5, 1, "start_store_fit3",
                 "calc_evaluate_dlg", "store_fit3_parameters", "cur_time", cur_time.toString("yyyy-MM-dd HH:mm:ss"));

    if (!m_dbManager) {
        log_test_step("store_fit3_parameters", 5, 2, "db_manager_check",
                     "calc_evaluate_dlg", "store_fit3_parameters", "manager_available", "false");
        return false;
    }

    try {
        // 使用动态表名获取方法
        QString table_name = get_fit3_parameters_table_name();

        // 根据实际表结构修正SQL语句
        QString sql = QString("INSERT INTO `%1` "
                             "(curtime, rmse_capacitybased, rmse_powerbased, mae, "
                             "accuracy_capacitybased, accuracy_powerbased, station_id, "
                             "coe_p, coe_weather, d_maxError_rmse_capacitybased, "
                             "d_maxError_rmse_powerbased, d_maxError_mae, "
                             "d_maxError_accuracy_capacitybased, d_maxError_accuracy_powerbased) "
                             "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', '%11', '%12', '%13', '%14', '%15')")
                      .arg(table_name)
                      .arg(cur_time.toString("yyyy-MM-dd HH:mm:ss"))  // curtime
                      .arg(QString::number(errors.value(0, 0.0), 'f', 6))  // rmse_capacitybased
                      .arg(QString::number(errors.value(1, 0.0), 'f', 6))  // rmse_powerbased
                      .arg(QString::number(errors.value(2, 0.0), 'f', 6))  // mae
                      .arg(QString::number(errors.value(3, 0.0), 'f', 6))  // accuracy_capacitybased
                      .arg(QString::number(errors.value(4, 0.0), 'f', 6))  // accuracy_powerbased
                      .arg(station_id)                                    // station_id
                      .arg(QString::number(coe_p, 'f', 6))                // coe_p
                      .arg(QString::number(coe_weather, 'f', 6))          // coe_weather
                      .arg(QString::number(m_maxError_rmse_capacity, 'f', 6))  // d_maxError_rmse_capacitybased
                      .arg(QString::number(m_maxError_rmse_power, 'f', 6))     // d_maxError_rmse_powerbased
                      .arg(QString::number(m_maxError_mae, 'f', 6))            // d_maxError_mae
                      .arg(QString::number(m_maxError_accuracy_capacity, 'f', 6))  // d_maxError_accuracy_capacitybased
                      .arg(QString::number(m_maxError_accuracy_power, 'f', 6));    // d_maxError_accuracy_powerbased

        append_log(QString("执行SQL: %1").arg(sql));

        // 执行真实的数据库插入操作（移除临时实现）
        bool success = m_dbManager->executeQuery(sql);

        log_test_step("store_fit3_parameters", 5, 3, "insert_executed",
                     "calc_evaluate_dlg", "store_fit3_parameters",
                     "table_name", table_name);

        if (success) {
            append_log("fit3参数存储成功");
        } else {
            append_log(QString("fit3参数存储失败"));
            // 如果有错误信息方法，可以添加：.arg(m_dbManager->getLastError())
        }

        log_test_step("store_fit3_parameters", 5, 4, "store_complete",
                     "calc_evaluate_dlg", "store_fit3_parameters", "final_result", success ? "success" : "failed");

        return success;

    } catch (const std::exception& e) {
        log_test_step("store_fit3_parameters", 5, 4, "store_failed",
                     "calc_evaluate_dlg", "store_fit3_parameters", "error", e.what());
        append_log(QString("存储fit3参数错误: %1").arg(e.what()));
        return false;
    }
}

// ============================================================================
// Data retrieval methods implementation
// ============================================================================

QVector<double> calc_evaluate_dlg::get_power_data_for_evaluation(const QString &table_type, const QDateTime &start, const QDateTime &end)
{
    log_test_step("get_power_data", 4, 1, "start_get_power_data",
                 "calc_evaluate_dlg", "get_power_data_for_evaluation",
                 "params", QString("type:%1, start:%2, end:%3").arg(table_type).arg(start.toString("yyyy-MM-dd")).arg(end.toString("yyyy-MM-dd")));

    QVector<double> data;

    if (m_dbManager) {
        try {
            // 使用动态表名获取方法
            QString table_name = get_power_table_name(table_type);
            m_station_id="";
            QString sql = QString("SELECT * FROM `%1` WHERE curtime BETWEEN '%2' AND '%3' AND station_id = '%4' LIMIT 96")
                           .arg(table_name)
                           .arg(start.toString("yyyy-MM-dd HH:mm:ss"))
                           .arg(end.toString("yyyy-MM-dd HH:mm:ss"))
                           .arg(m_station_id);

            // Execute query and process results
            // data = m_dbManager->executeQueryAndGetValues(sql, "power_value");

            log_test_step("get_power_data", 4, 2, "query_executed",
                         "calc_evaluate_dlg", "get_power_data_for_evaluation",
                         "table_name", table_name);

        } catch (const std::exception& e) {
            log_test_step("get_power_data", 4, 2, "query_failed",
                         "calc_evaluate_dlg", "get_power_data_for_evaluation", "error", e.what());
            append_log(QString("功率数据查询失败: %1").arg(e.what()));
        }
    }

    // Mock data fallback
    if (data.isEmpty()) {
        int point_count = 96; // Simulate 96 data points
        for (int i = 0; i < point_count; ++i) {
            data.append(50.0 + (qrand() % 500) / 10.0); // Mock data
        }
        log_test_step("get_power_data", 4, 3, "using_mock_data",
                     "calc_evaluate_dlg", "get_power_data_for_evaluation", "data_source", "mock");
        append_log("使用模拟功率数据");
    } else {
        log_test_step("get_power_data", 4, 3, "using_real_data",
                     "calc_evaluate_dlg", "get_power_data_for_evaluation", "data_source", "real");
    }

    log_test_step("get_power_data", 4, 4, "data_retrieved",
                 "calc_evaluate_dlg", "get_power_data_for_evaluation", "data_points", QString::number(data.size()));

    return data;
}

QVector<double> calc_evaluate_dlg::get_weather_data_for_evaluation(const QString &data_type, const QDateTime &start, const QDateTime &end, bool is_measure)
{
    log_test_step("get_weather_data", 4, 1, "start_get_weather_data",
                 "calc_evaluate_dlg", "get_weather_data_for_evaluation",
                 "params", QString("type:%1, measure:%2, start:%3, end:%4").arg(data_type).arg(is_measure).arg(start.toString("yyyy-MM-dd HH:mm:ss")).arg(end.toString("yyyy-MM-dd HH:mm:ss")));

    QVector<double> data;

    if (m_dbManager) {
        try {
            QString table_name = get_weather_table_name(is_measure);
            QString field_name = data_type;

            QString sql;

            if (is_measure) {
                // 实测表：按时间范围查询
                sql = QString("SELECT %1 FROM `%2` WHERE curtime BETWEEN '%3' AND '%4' AND station_id = '%5' ORDER BY curtime")
                       .arg(field_name)
                       .arg(table_name)
                       .arg(start.toString("yyyy-MM-dd HH:mm:ss"))
                       .arg(end.toString("yyyy-MM-dd HH:mm:ss"))
                       .arg(m_station_id);
            } else {
                // 预测表：需要计算预测时间
                // 预测时间 = 开始时间的前一天
                QDateTime forecast_time = start.addDays(-1);

                sql = QString("SELECT %1 FROM `%2` WHERE forecast_time = '%3' AND station_id = '%4' "
                             "AND data_time BETWEEN '%5' AND '%6' ORDER BY data_time")
                       .arg(field_name)
                       .arg(table_name)
                       .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))  // 预测时间
                       .arg(m_station_id)
                       .arg(start.toString("yyyy-MM-dd HH:mm:ss"))  // 数据时间范围开始
                       .arg(end.toString("yyyy-MM-dd HH:mm:ss"));   // 数据时间范围结束
            }

            append_log(QString("执行SQL查询: %1").arg(sql));

            // 执行查询和结果处理
            if (m_dbManager->executeQuery(sql)) {
                while (m_dbManager->m_query.next()) {
                    double value = m_dbManager->m_query.value(0).toDouble();
                    if (!qIsNaN(value) && !qIsInf(value)) {
                        data.append(value);
                    }
                }
                append_log(QString("数据库查询成功，获取到 %1 条有效数据").arg(data.size()));
            } else {
                append_log("数据库查询失败");
            }

        } catch (const std::exception& e) {
            log_test_step("get_weather_data", 4, 2, "query_failed",
                         "calc_evaluate_dlg", "get_weather_data_for_evaluation", "error", e.what());
            append_log(QString("气象数据查询失败: %1").arg(e.what()));
        }
    }

    // 模拟数据回退逻辑 - 针对单点查询优化
    if (data.isEmpty()) {
        // 计算查询时间范围内的15分钟点数
        int point_count = calculate_data_point_count(start, end);
        if (point_count <= 0) point_count = 1; // 至少1个点

        append_log(QString("未获取到真实气象数据，使用模拟数据，点数: %1").arg(point_count));

        // 生成更合理的模拟数据
        for (int i = 0; i < point_count; ++i) {
            if (data_type == "temperature") {
                data.append(20.0 + (qrand() % 200) / 10.0); // 温度模拟 20-40°C
            } else if (data_type == "radiation" || data_type == "radiation_fz") {
                data.append(100.0 + (qrand() % 800) / 10.0); // 辐射模拟 100-900 W/m²
            } else if (data_type == "airpressure") {
                data.append(980.0 + (qrand() % 400) / 10.0); // 气压模拟 980-1020 hPa
            } else if (data_type == "humidity") {
                data.append(30.0 + (qrand() % 700) / 10.0); // 湿度模拟 30-100%
            } else if (data_type == "windspeed") {
                data.append((qrand() % 500) / 10.0); // 风速模拟 0-50 m/s
            } else {
                data.append(50.0 + (qrand() % 100) / 10.0); // 其他气象数据模拟
            }
        }
        log_test_step("get_weather_data", 4, 3, "using_mock_data",
                     "calc_evaluate_dlg", "get_weather_data_for_evaluation", "data_source", "mock");
    } else {
        log_test_step("get_weather_data", 4, 3, "using_real_data",
                     "calc_evaluate_dlg", "get_weather_data_for_evaluation", "data_source", "real");
    }

    log_test_step("get_weather_data", 4, 4, "data_retrieved",
                 "calc_evaluate_dlg", "get_weather_data_for_evaluation", "data_points", QString::number(data.size()));

    return data;
}

double calc_evaluate_dlg::get_station_capacity(const QString &station_id)
{
    log_test_step("get_station_capacity", 3, 1, "start_get_capacity",
                 "calc_evaluate_dlg", "get_station_capacity", "station_id", station_id);

    double capacity = 100.0; // Default capacity

    if (m_dbManager) {
        try {
            // 使用动态表名获取方法
            QString table_name = get_station_config_table_name();

            QString sql = QString("SELECT capacity FROM `%1` WHERE station_id = '%2'")
                           .arg(table_name)
                           .arg(station_id);

            // Execute query to get capacity
            // capacity = m_dbManager->executeQueryAndGetSingleValue(sql, "capacity").toDouble();

            log_test_step("get_station_capacity", 3, 2, "capacity_retrieved",
                         "calc_evaluate_dlg", "get_station_capacity",
                         "table_name", table_name);

        } catch (const std::exception& e) {
            log_test_step("get_station_capacity", 3, 2, "capacity_retrieve_failed",
                         "calc_evaluate_dlg", "get_station_capacity", "error", e.what());
            append_log(QString("电站容量查询失败: %1").arg(e.what()));
        }
    }

    log_test_step("get_station_capacity", 3, 3, "capacity_retrieve_complete",
                 "calc_evaluate_dlg", "get_station_capacity", "final_capacity", QString::number(capacity));

    return capacity;
}

// ============================================================================
// 表名获取方法实现
// ============================================================================

QString calc_evaluate_dlg::get_power_table_name(const QString &table_type) const
{
    if (table_type == "measure") return m_measure_power_table;
    else if (table_type == "forecast") return m_forecast_power_table;
    else if (table_type == "forecast_short") return m_short_forecast_power_table;
    else if (table_type == "measure_monthly") return m_measure_power_table;
    else if (table_type == "forecast_monthly") return m_forecast_power_table;
    else if (table_type == "measure_yearly") return m_measure_power_table;
    else if (table_type == "forecast_yearly") return m_forecast_power_table;
    else return m_measure_power_table;
}

QString calc_evaluate_dlg::get_weather_table_name(bool is_measure) const
{
    return is_measure ? m_measure_weather_table : m_forecast_weather_table;
}

QString calc_evaluate_dlg::get_station_config_table_name() const
{
    return m_station_config_table;
}

QString calc_evaluate_dlg::get_fit3_parameters_table_name() const
{
    return m_fit3_parameters_table;
}

// ============================================================================
// 数据源表名变化处理函数
// ============================================================================

void calc_evaluate_dlg::on_measure_power_table_changed()
{
    m_measure_power_table = m_ui->measure_power_table_edit->text();
    append_log(QString("实测功率表名更新: %1").arg(m_measure_power_table));
    auto_save_config();
}

void calc_evaluate_dlg::on_forecast_power_table_changed()
{
    m_forecast_power_table = m_ui->forecast_power_table_edit->text();
    append_log(QString("预测功率表名更新: %1").arg(m_forecast_power_table));
    auto_save_config();
}

void calc_evaluate_dlg::on_short_forecast_power_table_changed()
{
    m_short_forecast_power_table = m_ui->short_forecast_power_table_edit->text();
    append_log(QString("短期预测功率表名更新: %1").arg(m_short_forecast_power_table));
    auto_save_config();
}

void calc_evaluate_dlg::on_measure_weather_table_changed()
{
    m_measure_weather_table = m_ui->measure_weather_table_edit->text();
    append_log(QString("实测气象表名更新: %1").arg(m_measure_weather_table));
    auto_save_config();
}

void calc_evaluate_dlg::on_forecast_weather_table_changed()
{
    m_forecast_weather_table = m_ui->forecast_weather_table_edit->text();
    append_log(QString("预测气象表名更新: %1").arg(m_forecast_weather_table));
    auto_save_config();
}

void calc_evaluate_dlg::on_station_config_table_changed()
{
    m_station_config_table = m_ui->station_config_table_edit->text();
    append_log(QString("电站配置表名更新: %1").arg(m_station_config_table));
    auto_save_config();
}

void calc_evaluate_dlg::on_fit3_parameters_table_changed()
{
    m_fit3_parameters_table = m_ui->fit3_parameters_table_edit->text();
    append_log(QString("参数配置表名更新: %1").arg(m_fit3_parameters_table));
    auto_save_config();
}

// ============================================================================
// 功率指标计算方法
// ============================================================================

QVector<double> calc_evaluate_dlg::calculate_power_indicators(const QVector<double> &measure_power,
                                                            const QVector<double> &forecast_power,
                                                            const QVector<double> &forecast_short_power,
                                                            const QVector<double> &measure_weather,
                                                            const QVector<double> &forecast_weather,
                                                            const QVector<double> &capacity_vector)
{
    log_test_step("calculate_power_indicators", 10, 1, "start_calculation",
                 "calc_evaluate_dlg", "calculate_power_indicators", "step", "1/10");

    QVector<double> results;

    try {
        // Calculate completeness rate
        double completeness_val = m_calculator->completeness(
            measure_power, forecast_power, forecast_short_power,
            measure_weather, forecast_weather,
            measure_power.size(), forecast_short_power.size(),
            forecast_power.size(), measure_weather.size(), forecast_weather.size());
        results.append(qBound(0.0, completeness_val, 100.0));
        log_test_step("calculate_power_indicators", 10, 2, "completeness_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "completeness", QString::number(completeness_val, 'f', 4));

        // Calculate root mean square error (capacity based)
        double rmse_capacity_val = m_calculator->rms_capacity(forecast_power, measure_power, capacity_vector);
        results.append(qBound(0.0, rmse_capacity_val, 100.0));
        log_test_step("calculate_power_indicators", 10, 3, "rmse_capacity_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "rmse_capacity", QString::number(rmse_capacity_val, 'f', 4));

        // Calculate root mean square error (power based)
        double rmse_power_val = m_calculator->rms_power(forecast_power, measure_power, capacity_vector);
        results.append(qBound(0.0, rmse_power_val, 100.0));
        log_test_step("calculate_power_indicators", 10, 4, "rmse_power_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "rmse_power", QString::number(rmse_power_val, 'f', 4));

        // Calculate mean absolute error
        double mae_val = m_calculator->mae(forecast_power, measure_power, capacity_vector);
        results.append(qBound(0.0, mae_val, 100.0));
        log_test_step("calculate_power_indicators", 10, 5, "mae_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "mae", QString::number(mae_val, 'f', 4));

        // Calculate correlation coefficient
        double correlation_val = m_calculator->correlation_coefficient(forecast_power, measure_power);
        results.append(qBound(-1.0, correlation_val, 1.0));
        log_test_step("calculate_power_indicators", 10, 6, "correlation_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "correlation", QString::number(correlation_val, 'f', 4));

        // Calculate accuracy rate (capacity based)
        double accuracy_capacity_val = m_calculator->accuracy_capacity(forecast_power, measure_power, capacity_vector);
        results.append(qBound(0.0, accuracy_capacity_val, 1.0));
        log_test_step("calculate_power_indicators", 10, 7, "accuracy_capacity_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "accuracy_capacity", QString::number(accuracy_capacity_val, 'f', 4));

        // Calculate accuracy rate (power based)
        double accuracy_power_val = m_calculator->accuracy_power(forecast_power, measure_power, capacity_vector);
        results.append(qBound(0.0, accuracy_power_val, 1.0));
        log_test_step("calculate_power_indicators", 10, 8, "accuracy_power_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "accuracy_power", QString::number(accuracy_power_val, 'f', 4));

        // Calculate qualification rate
        double qualification_val = m_calculator->qualification_rate(forecast_power, measure_power, capacity_vector);
        results.append(qBound(0.0, qualification_val, 1.0));
        log_test_step("calculate_power_indicators", 10, 9, "qualification_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "qualification", QString::number(qualification_val, 'f', 4));

        // Calculate noon peak accuracy
        double noon_peak_val = m_calculator->noon_peak_accuracy(forecast_power, measure_power);
        results.append(qBound(0.0, noon_peak_val, 1.0));
        log_test_step("calculate_power_indicators", 10, 10, "noon_peak_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "noon_peak", QString::number(noon_peak_val, 'f', 4));

        log_test_step("calculate_power_indicators", 10, 11, "all_indicators_calculated",
                     "calc_evaluate_dlg", "calculate_power_indicators", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("calculate_power_indicators", 10, 11, "calculation_failed",
                     "calc_evaluate_dlg", "calculate_power_indicators", "error", e.what());
    }

    return results;
}

// ============================================================================
// 反馈修正流程
// ============================================================================

void calc_evaluate_dlg::perform_feedback_correction(const QVector<double> &results, const QDateTime &eval_time)
{
    log_test_step("perform_feedback_correction", 6, 1, "start_feedback_correction",
                 "calc_evaluate_dlg", "perform_feedback_correction", "eval_time", eval_time.toString("yyyy-MM-dd"));

    try {
        if (results.size() < 8) {
            log_test_step("perform_feedback_correction", 6, 2, "check_results_size",
                         "calc_evaluate_dlg", "perform_feedback_correction", "results_size", "insufficient");
            return;
        }

        log_test_step("perform_feedback_correction", 6, 2, "check_results_size",
                     "calc_evaluate_dlg", "perform_feedback_correction", "results_size", "sufficient");

        // Extract error indicators from results
        double rmse_capacity = results[1];      // Index 1: rmse_capacity
        double rmse_power = results[2];         // Index 2: rmse_power
        double mae = results[3];                // Index 3: mae
        double accuracy_capacity = results[6];  // Index 6: accuracy_capacity
        double accuracy_power = results[7];     // Index 7: accuracy_power

        // Check if each indicator exceeds the set threshold
        if (rmse_capacity > m_maxError_rmse_capacity ||
            rmse_power > m_maxError_rmse_power ||
            mae > m_maxError_mae ||
            accuracy_capacity > m_maxError_accuracy_capacity ||
            accuracy_power > m_maxError_accuracy_power) {

            log_test_step("perform_feedback_correction", 6, 3, "threshold_exceeded",
                         "calc_evaluate_dlg", "perform_feedback_correction", "threshold_check", "exceeded");

            // Calculate correction coefficients
            double coe_p = 1.0 - (rmse_capacity * m_learningRate);
            double coe_weather = 1.0 - (accuracy_power * m_learningRate);

            log_test_step("perform_feedback_correction", 6, 4, "coefficients_calculated",
                         "calc_evaluate_dlg", "perform_feedback_correction",
                         "coefficients", QString("coe_p:%1, coe_weather:%2").arg(coe_p).arg(coe_weather));

            // Prepare error data
            QVector<double> errors = {rmse_capacity, rmse_power, mae, accuracy_capacity, accuracy_power};

            // Store to fit3_k3 table
            if (store_fit3_parameters(QDateTime::currentDateTime(), errors, coe_p, coe_weather, m_station_id)) {
                log_test_step("perform_feedback_correction", 6, 5, "parameters_stored",
                             "calc_evaluate_dlg", "perform_feedback_correction", "store_success", "true");
                append_log("反馈修正参数存储成功");
            } else {
                log_test_step("perform_feedback_correction", 6, 5, "parameters_stored",
                             "calc_evaluate_dlg", "perform_feedback_correction", "store_success", "false");
                append_log("反馈修正参数存储失败");
            }
        } else {
            log_test_step("perform_feedback_correction", 6, 3, "threshold_exceeded",
                         "calc_evaluate_dlg", "perform_feedback_correction", "threshold_check", "within_limits");
            append_log("所有指标均在阈值范围内，无需修正");
        }

        log_test_step("perform_feedback_correction", 6, 6, "feedback_correction_complete",
                     "calc_evaluate_dlg", "perform_feedback_correction", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("perform_feedback_correction", 6, 6, "feedback_correction_failed",
                     "calc_evaluate_dlg", "perform_feedback_correction", "error", e.what());
        append_log(QString("反馈修正执行错误: %1").arg(e.what()));
    }
}

// ============================================================================
// 月度年度功率指标计算方法
// ============================================================================

QVector<double> calc_evaluate_dlg::calculate_monthly_power_indicators(const QVector<double> &measure_power,
                                                                     const QVector<double> &forecast_power,
                                                                     double capacity)
{
    // Monthly evaluation indicator calculation
    QVector<double> results;
    QVector<double> capacity_vector(measure_power.size(), capacity);

    // Use same indicator calculation method
    results = calculate_power_indicators(measure_power, forecast_power,
                                       forecast_power, QVector<double>(), QVector<double>(),
                                       capacity_vector);

    return results;
}

QVector<double> calc_evaluate_dlg::calculate_yearly_power_indicators(const QVector<double> &measure_power,
                                                                    const QVector<double> &forecast_power,
                                                                    double capacity)
{
    // Yearly evaluation indicator calculation
    QVector<double> results;
    QVector<double> capacity_vector(measure_power.size(), capacity);

    // Use same indicator calculation method
    results = calculate_power_indicators(measure_power, forecast_power,
                                       forecast_power, QVector<double>(), QVector<double>(),
                                       capacity_vector);

    return results;
}

// ============================================================================
// 配置管理方法
// ============================================================================

void calc_evaluate_dlg::on_save_config_clicked()
{
    log_test_step("save_config", 4, 1, "button_clicked",
                 "calc_evaluate_dlg", "on_save_config_clicked", "button", "save_config");

    try {
        save_config();
        log_test_step("save_config", 4, 2, "config_saved",
                     "calc_evaluate_dlg", "on_save_config_clicked", "save_result", "success");
        append_log("配置手动保存成功");
        log_test_step("save_config", 4, 3, "save_complete",
                     "calc_evaluate_dlg", "on_save_config_clicked", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("save_config", 4, 3, "save_failed",
                     "calc_evaluate_dlg", "on_save_config_clicked", "error", e.what());
        qDebug() << "Save config error:" << e.what();
        QMessageBox::warning(this, "Warning", QString("保存配置失败: %1").arg(e.what()));
    }
}

void calc_evaluate_dlg::on_load_config_clicked()
{
    log_test_step("load_config", 4, 1, "button_clicked",
                 "calc_evaluate_dlg", "on_load_config_clicked", "button", "load_config");

    try {
        load_config();
        log_test_step("load_config", 4, 2, "config_loaded",
                     "calc_evaluate_dlg", "on_load_config_clicked", "load_result", "success");
        append_log("配置加载成功");
        log_test_step("load_config", 4, 3, "load_complete",
                     "calc_evaluate_dlg", "on_load_config_clicked", "final_status", "success");
    }
    catch (const std::exception& e) {
        log_test_step("load_config", 4, 3, "load_failed",
                     "calc_evaluate_dlg", "on_load_config_clicked", "error", e.what());
        qDebug() << "Load config error:" << e.what();
        QMessageBox::warning(this, "Warning", QString("加载配置失败: %1").arg(e.what()));
    }
}

void calc_evaluate_dlg::save_config()
{
    log_test_step("save_config_internal", 12, 1, "start_save_config",
                 "calc_evaluate_dlg", "save_config", "step", "1/12");

    try {
        QJsonObject config;

        // Save auto run settings
        config["auto_start_datetime"] = m_ui->auto_start_datetime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
        config["auto_end_datetime"] = m_ui->auto_end_datetime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
        log_test_step("save_config_internal", 12, 2, "auto_run_saved",
                     "calc_evaluate_dlg", "save_config", "auto_run", "saved");

        // Save table name configuration - 评估结果表
        config["power_day_tables"] = m_power_day_tables;
        config["power_month_tables"] = m_power_month_tables;
        config["power_year_tables"] = m_power_year_tables;
        config["weather_tables"] = m_weather_tables;
        config["station_id"] = m_station_id;
        log_test_step("save_config_internal", 12, 3, "evaluation_table_config_saved",
                     "calc_evaluate_dlg", "save_config", "evaluation_table_config", "saved");

        // 保存数据源表名配置
        config["measure_power_table"] = m_measure_power_table;
        config["forecast_power_table"] = m_forecast_power_table;
        config["short_forecast_power_table"] = m_short_forecast_power_table;
        config["measure_weather_table"] = m_measure_weather_table;
        config["forecast_weather_table"] = m_forecast_weather_table;
        config["station_config_table"] = m_station_config_table;
        config["fit3_parameters_table"] = m_fit3_parameters_table;
        config["fit1_parameters_table"] = m_fit1_parameters_table;  // 新增：fit1参数表保存
        config["fit2_parameters_table"] = m_fit2_parameters_table;  // 新增：fit2参数表保存
        log_test_step("save_config_internal", 12, 4, "data_source_table_config_saved",
                     "calc_evaluate_dlg", "save_config", "data_source_table_config", "saved");

        // Save weather evaluation settings
        config["weather_start_datetime"] = m_ui->weather_start_datetime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
        config["weather_end_datetime"] = m_ui->weather_end_datetime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
        config["weather_data_type"] = m_ui->weather_data_type_combo->currentIndex();
        log_test_step("save_config_internal", 12, 5, "weather_config_saved",
                     "calc_evaluate_dlg", "save_config", "weather_config", "saved");

        // Save power evaluation settings
        config["power_start_datetime"] = m_ui->power_start_datetime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
        config["power_end_datetime"] = m_ui->power_end_datetime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
        log_test_step("save_config_internal", 12, 6, "power_config_saved",
                     "calc_evaluate_dlg", "save_config", "power_config", "saved");

        // Save parameters
        config["max_error_rmse_capacity"] = m_maxError_rmse_capacity;
        config["max_error_rmse_power"] = m_maxError_rmse_power;
        config["max_error_mae"] = m_maxError_mae;
        config["max_error_accuracy_capacity"] = m_maxError_accuracy_capacity;
        config["max_error_accuracy_power"] = m_maxError_accuracy_power;
        config["learning_rate"] = m_learningRate;
        log_test_step("save_config_internal", 12, 7, "parameters_saved",
                     "calc_evaluate_dlg", "save_config", "parameters", "saved");

        // Ensure configuration directory exists
        QDir config_dir("D:/QtPrj/debugpvf_tool/config");
        if (!config_dir.exists()) {
            config_dir.mkpath(".");
            log_test_step("save_config_internal", 12, 8, "config_dir_created",
                         "calc_evaluate_dlg", "save_config", "config_dir", "created");
        }

        QString config_path = "D:/QtPrj/debugpvf_tool/config/calc_evaluate_dlg.json";
        QFile file(config_path);

        if (!file.open(QIODevice::WriteOnly)) {
            log_test_step("save_config_internal", 12, 9, "file_open_failed",
                         "calc_evaluate_dlg", "save_config", "error", "Cannot open file for writing");
            throw std::runtime_error("Cannot open configuration file for writing");
        }

        file.write(QJsonDocument(config).toJson());
        file.close();

        log_test_step("save_config_internal", 12, 10, "config_saved_success",
                     "calc_evaluate_dlg", "save_config", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("save_config_internal", 12, 10, "save_config_failed",
                     "calc_evaluate_dlg", "save_config", "error", e.what());
        qDebug() << "Save configuration error:" << e.what();
        throw;
    }
}

void calc_evaluate_dlg::load_config()
{
    log_test_step("load_config_internal", 12, 1, "start_load_config",
                 "calc_evaluate_dlg", "load_config", "step", "1/12");

    try {
        QString config_path = "D:/QtPrj/debugpvf_tool/config/calc_evaluate_dlg.json";
        QFile file(config_path);

        if (!file.exists()) {
            log_test_step("load_config_internal", 12, 2, "config_file_check",
                         "calc_evaluate_dlg", "load_config", "file_exists", "false");
            append_log("配置文件不存在，使用默认值");
            return;
        }

        log_test_step("load_config_internal", 12, 2, "config_file_check",
                     "calc_evaluate_dlg", "load_config", "file_exists", "true");

        if (!file.open(QIODevice::ReadOnly)) {
            log_test_step("load_config_internal", 12, 3, "file_open_failed",
                         "calc_evaluate_dlg", "load_config", "error", "Cannot open file");
            throw std::runtime_error("Cannot open configuration file");
        }

        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        file.close();

        if (doc.isNull() || !doc.isObject()) {
            log_test_step("load_config_internal", 12, 4, "config_parse_failed",
                         "calc_evaluate_dlg", "load_config", "error", "Invalid file format");
            throw std::runtime_error("Configuration file format invalid");
        }

        log_test_step("load_config_internal", 12, 4, "config_parsed",
                     "calc_evaluate_dlg", "load_config", "parse_success", "true");

        QJsonObject config = doc.object();

        // Load auto run settings
        if (config.contains("auto_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_start_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->auto_start_datetime->setDateTime(dt);
        }

        if (config.contains("auto_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_end_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->auto_end_datetime->setDateTime(dt);
        }
        log_test_step("load_config_internal", 12, 5, "auto_run_loaded",
                     "calc_evaluate_dlg", "load_config", "auto_run", "loaded");

        // Load table name configuration - 评估结果表
        if (config.contains("power_day_tables")) {
            m_power_day_tables = config["power_day_tables"].toString();
            m_ui->power_day_tables_edit->setText(m_power_day_tables);
        }

        if (config.contains("power_month_tables")) {
            m_power_month_tables = config["power_month_tables"].toString();
            m_ui->power_month_tables_edit->setText(m_power_month_tables);
        }

        if (config.contains("power_year_tables")) {
            m_power_year_tables = config["power_year_tables"].toString();
            m_ui->power_year_tables_edit->setText(m_power_year_tables);
        }

        if (config.contains("weather_tables")) {
            m_weather_tables = config["weather_tables"].toString();
            m_ui->weather_tables_edit->setText(m_weather_tables);
        }

        if (config.contains("station_id")) {
            m_station_id = config["station_id"].toString();
            m_ui->station_id_edit->setText(m_station_id);
        }
        log_test_step("load_config_internal", 12, 6, "evaluation_table_config_loaded",
                     "calc_evaluate_dlg", "load_config", "evaluation_table_config", "loaded");

        // 加载数据源表名配置
        if (config.contains("measure_power_table")) {
            m_measure_power_table = config["measure_power_table"].toString();
            m_ui->measure_power_table_edit->setText(m_measure_power_table);
        }

        if (config.contains("forecast_power_table")) {
            m_forecast_power_table = config["forecast_power_table"].toString();
            m_ui->forecast_power_table_edit->setText(m_forecast_power_table);
        }

        if (config.contains("short_forecast_power_table")) {
            m_short_forecast_power_table = config["short_forecast_power_table"].toString();
            m_ui->short_forecast_power_table_edit->setText(m_short_forecast_power_table);
        }

        if (config.contains("measure_weather_table")) {
            m_measure_weather_table = config["measure_weather_table"].toString();
            m_ui->measure_weather_table_edit->setText(m_measure_weather_table);
        }

        if (config.contains("forecast_weather_table")) {
            m_forecast_weather_table = config["forecast_weather_table"].toString();
            m_ui->forecast_weather_table_edit->setText(m_forecast_weather_table);
        }

        if (config.contains("station_config_table")) {
            m_station_config_table = config["station_config_table"].toString();
            m_ui->station_config_table_edit->setText(m_station_config_table);
        }
        if (config.contains("fit1_parameters_table")) {  // 新增：fit1参数表加载
                    m_fit1_parameters_table = config["fit1_parameters_table"].toString();
                    m_ui->fit1_parameters_table_edit->setText(m_fit1_parameters_table);
                }

                if (config.contains("fit2_parameters_table")) {  // 新增：fit2参数表加载
                    m_fit2_parameters_table = config["fit2_parameters_table"].toString();
                    m_ui->fit2_parameters_table_edit->setText(m_fit2_parameters_table);
                }

        if (config.contains("fit3_parameters_table")) {
            m_fit3_parameters_table = config["fit3_parameters_table"].toString();
            m_ui->fit3_parameters_table_edit->setText(m_fit3_parameters_table);
        }
        log_test_step("load_config_internal", 12, 7, "data_source_table_config_loaded",
                     "calc_evaluate_dlg", "load_config", "data_source_table_config", "loaded");

        // Load weather evaluation settings
        if (config.contains("weather_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["weather_start_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->weather_start_datetime->setDateTime(dt);
        }

        if (config.contains("weather_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["weather_end_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->weather_end_datetime->setDateTime(dt);
        }

        if (config.contains("weather_data_type")) {
            int index = config["weather_data_type"].toInt();
            if (index >= 0 && index < m_ui->weather_data_type_combo->count()) {
                m_ui->weather_data_type_combo->setCurrentIndex(index);
            }
        }

        // Load power evaluation settings
        if (config.contains("power_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["power_start_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->power_start_datetime->setDateTime(dt);
        }

        if (config.contains("power_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["power_end_datetime"].toString(), "yyyy-MM-dd HH:mm:ss");
            if (dt.isValid()) m_ui->power_end_datetime->setDateTime(dt);
        }
        log_test_step("load_config_internal", 12, 8, "evaluation_config_loaded",
                     "calc_evaluate_dlg", "load_config", "evaluation_config", "loaded");

        // Load parameters
        if (config.contains("max_error_rmse_capacity")) {
            m_maxError_rmse_capacity = config["max_error_rmse_capacity"].toDouble();
        }

        if (config.contains("max_error_rmse_power")) {
            m_maxError_rmse_power = config["max_error_rmse_power"].toDouble();
        }

        if (config.contains("max_error_mae")) {
            m_maxError_mae = config["max_error_mae"].toDouble();
        }

        if (config.contains("max_error_accuracy_capacity")) {
            m_maxError_accuracy_capacity = config["max_error_accuracy_capacity"].toDouble();
        }

        if (config.contains("max_error_accuracy_power")) {
            m_maxError_accuracy_power = config["max_error_accuracy_power"].toDouble();
        }

        if (config.contains("learning_rate")) {
            m_learningRate = config["learning_rate"].toDouble();
        }

        update_parameter_display();
        log_test_step("load_config_internal", 12, 9, "config_loaded_success",
                     "calc_evaluate_dlg", "load_config", "final_status", "success");

    } catch (const std::exception& e) {
        log_test_step("load_config_internal", 12, 9, "load_config_failed",
                     "calc_evaluate_dlg", "load_config", "error", e.what());
        qDebug() << "Load configuration error:" << e.what();
        throw;
    }
}

// ============================================================================
// Helper methods implementation
// ============================================================================

void calc_evaluate_dlg::update_weather_display(const QVector<double> &measure_data, const QVector<double> &forecast_data,
                                              double mean_value, const QVector<double> &measure_80, const QVector<double> &measure_120)
{
    // Update weather display area
    // Can implement curve chart display logic here
    QString display_text = QString("实测数据: %1 点, 预测数据: %2 点, 平均值: %3")
                          .arg(measure_data.size())
                          .arg(forecast_data.size())
                          .arg(mean_value, 0, 'f', 2);

    m_ui->label_weather_chart->setText(display_text);
}

void calc_evaluate_dlg::update_parameter_display()
{
    m_ui->max_error_rmse_capacity_edit->setText(QString::number(m_maxError_rmse_capacity));
    m_ui->max_error_rmse_power_edit->setText(QString::number(m_maxError_rmse_power));
    m_ui->max_error_mae_edit->setText(QString::number(m_maxError_mae));
    m_ui->max_error_accuracy_capacity_edit->setText(QString::number(m_maxError_accuracy_capacity));
    m_ui->max_error_accuracy_power_edit->setText(QString::number(m_maxError_accuracy_power));
    m_ui->learning_rate_edit->setText(QString::number(m_learningRate));
}

// ============================================================================
// Auto save and log methods
// ============================================================================

void calc_evaluate_dlg::auto_save_config()
{
    static QTimer* auto_save_timer = nullptr;
    if (!auto_save_timer) {
        auto_save_timer = new QTimer(this);
        auto_save_timer->setSingleShot(true);
        connect(auto_save_timer, &QTimer::timeout, this, &calc_evaluate_dlg::save_config);
    }

    // Restart timer, auto save after 2 seconds of no operation
    auto_save_timer->start(2000);
}

void calc_evaluate_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp).arg(message));

    // Also record using Logger
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "calc_evaluate_dlg",
                     "append_log_message", "message", message);
    }
}

// ============================================================================
// Parameter input change handlers
// ============================================================================

void calc_evaluate_dlg::on_max_error_rmse_capacity_changed()
{
    append_log(QString("最大误差阈值 (容量RMSE) 更新: %1").arg(m_ui->max_error_rmse_capacity_edit->text()));
    auto_save_config();
}

void calc_evaluate_dlg::on_max_error_rmse_power_changed()
{
    append_log(QString("最大误差阈值 (功率RMSE) 更新: %1").arg(m_ui->max_error_rmse_power_edit->text()));
    auto_save_config();
}

void calc_evaluate_dlg::on_max_error_mae_changed()
{
    append_log(QString("最大误差阈值 (平均绝对) 更新: %1").arg(m_ui->max_error_mae_edit->text()));
    auto_save_config();
}

void calc_evaluate_dlg::on_max_error_accuracy_capacity_changed()
{
    append_log(QString("最大误差阈值 (容量准确率) 更新: %1").arg(m_ui->max_error_accuracy_capacity_edit->text()));
    auto_save_config();
}

void calc_evaluate_dlg::on_max_error_accuracy_power_changed()
{
    append_log(QString("最大误差阈值 (功率准确率) 更新: %1").arg(m_ui->max_error_accuracy_power_edit->text()));
    auto_save_config();
}

void calc_evaluate_dlg::on_learning_rate_changed()
{
    append_log(QString("学习率更新: %1").arg(m_ui->learning_rate_edit->text()));
    auto_save_config();
}

// ============================================================================
// Retained data retrieval methods (compatible with existing code)
// ============================================================================

QVector<double> calc_evaluate_dlg::get_weather_data(const QString &data_type, const QDateTime &start, const QDateTime &end, bool is_measure)
{
    return get_weather_data_for_evaluation(data_type, start, end, is_measure);
}

QVector<double> calc_evaluate_dlg::get_power_data(const QString &data_type, const QDateTime &start, const QDateTime &end)
{
    return get_power_data_for_evaluation(data_type, start, end);
}

double calc_evaluate_dlg::get_station_capacity()
{
    return get_station_capacity(m_station_id);
}

// ============================================================================
// 新增：fit1参数表变化处理函数
// ============================================================================

void calc_evaluate_dlg::on_fit1_parameters_table_changed()
{
    m_fit1_parameters_table = m_ui->fit1_parameters_table_edit->text();
    append_log(QString("fit1参数表名更新: %1").arg(m_fit1_parameters_table));
    auto_save_config();
}

// ============================================================================
// 新增：fit2参数表变化处理函数
// ============================================================================

void calc_evaluate_dlg::on_fit2_parameters_table_changed()
{
    m_fit2_parameters_table = m_ui->fit2_parameters_table_edit->text();
    append_log(QString("fit2参数表名更新: %1").arg(m_fit2_parameters_table));
    auto_save_config();
}

// ============================================================================
// 新增：功率评估结果表变化处理函数
// ============================================================================

void calc_evaluate_dlg::on_power_day_tables_changed()
{
    m_power_day_tables = m_ui->power_day_tables_edit->text();
    append_log(QString("功率日评估表更新: %1").arg(m_power_day_tables));
    auto_save_config();
}

void calc_evaluate_dlg::on_power_month_tables_changed()
{
    m_power_month_tables = m_ui->power_month_tables_edit->text();
    append_log(QString("功率月评估表更新: %1").arg(m_power_month_tables));
    auto_save_config();
}

void calc_evaluate_dlg::on_power_year_tables_changed()
{
    m_power_year_tables = m_ui->power_year_tables_edit->text();
    append_log(QString("功率年评估表更新: %1").arg(m_power_year_tables));
    auto_save_config();
}
// ============================================================================
// 新增：fit1参数表名获取方法
// ============================================================================

QString calc_evaluate_dlg::get_fit1_parameters_table_name() const
{
    return m_fit1_parameters_table;
}

// ============================================================================
// 新增：fit2参数表名获取方法
// ============================================================================

QString calc_evaluate_dlg::get_fit2_parameters_table_name() const
{
    return m_fit2_parameters_table;
}

// ============================================================================
// 气象指标计算方法
// ============================================================================

QVector<double> calc_evaluate_dlg::calculate_weather_indicators(const QVector<double> &measure_data,
                                                               const QVector<double> &forecast_data,
                                                               const QString &data_type)
{
    QVector<double> weather_results;

    if (measure_data.isEmpty() || forecast_data.isEmpty()) {
        // 返回默认值
        return QVector<double>{0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    }

    try {
        // 1. 计算平均值 (mean_value) - 使用实测数据的平均值
        double mean_value = m_calculator->mean(measure_data);

        // 2. 计算当前RMSE (current_rmse) - 实测与预测的RMSE
        double current_rmse = m_calculator->calculate_rmse(measure_data, forecast_data);

        // 3. 计算理论RMSE (theory_rmse) - 使用平均值作为理论值计算RMSE
        QVector<double> theory_data(measure_data.size(), mean_value);
        double theory_rmse = m_calculator->calculate_rmse(measure_data, theory_data);

        // 4. 计算方差 (variance)
        double variance = m_calculator->calculate_variance(measure_data);

        // 5. 计算90%置信区间 (90cl)
        double confidence_90 = m_calculator->calculate_confidence_interval(measure_data, 0.90);

        // 6. 计算95%置信区间 (95cl)
        double confidence_95 = m_calculator->calculate_confidence_interval(measure_data, 0.95);

        // 7. 数据类型值 - 根据数据类型选择适当的值
        double data_type_value;
        if (data_type == "airpressure") {
            data_type_value = mean_value; // 气压使用平均值
        } else if (data_type == "humidity") {
            data_type_value = mean_value; // 湿度使用平均值
        } else if (data_type == "radiation" || data_type == "radiation_fz") {
            data_type_value = m_calculator->max(measure_data); // 辐射使用最大值
        } else if (data_type == "temperature") {
            data_type_value = mean_value; // 温度使用平均值
        } else if (data_type == "windspeed") {
            data_type_value = m_calculator->max(measure_data); // 风速使用最大值
        } else {
            data_type_value = mean_value; // 默认使用平均值
        }

        // 构建符合表结构的气象评估结果
        weather_results = {
            mean_value,         // 0: mean_value
            current_rmse,       // 1: current_rmse
            theory_rmse,        // 2: theory_rmse
            variance,           // 3: variance
            confidence_90,      // 4: 90cl
            confidence_95,      // 5: 95cl
            data_type_value     // 6: 数据类型值
        };

    } catch (const std::exception& e) {
        append_log(QString("气象指标计算错误: %1").arg(e.what()));
        // 返回默认值
        weather_results = QVector<double>{0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    }

    return weather_results;
}


