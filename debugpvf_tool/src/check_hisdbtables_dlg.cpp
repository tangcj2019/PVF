#include "check_hisdbtables_dlg.h"
#include "ui_check_hisdbtables_dlg.h"
#include "config_manager.h"
#include "db_manager.h"
#include "db_mysql_mng.h"
#include "table_schema.h"
#include "sql_schema_parser.h"
#include <QFileDialog>
#include <QMessageBox>

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>
#include <QDebug>
#include <QMessageBox>
#include <QJsonArray>
#include <QtConcurrent>

check_hisdbtables_dlg::check_hisdbtables_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::check_hisdbtables_dlg)
    , m_dbManager(nullptr)
    , m_logger(Logger::getInstance())  // Initialize logger
    , m_databaseConnected(false)
    , m_sqlParser(std::make_unique<SqlSchemaParser>())
    , m_schemaManager(TableSchemaManager::getInstance())
{
     try {
    m_ui->setupUi(this);
    setup_ui();
    setup_connections();
    setupSqlDirectoryConfiguration();  // Add this line
    load_config();

    // Initialize database status
    updateDatabaseStatusUI();
    append_log("Database table check interface initialization completed");
        
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg", 
                         "initialization_complete", "status", "success");
        }
    }
    catch (const std::exception& e) {
        qDebug() << "check_hisdbtables_dlg constructor exception:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "constructor_exception", "error", e.what());
        }
        QMessageBox::critical(this, "Error", QString("Initialization failed: %1").arg(e.what()));
    }
}

check_hisdbtables_dlg::~check_hisdbtables_dlg()
{
    try {
        cleanupDatabaseConnection();
        
        // Smart pointers will auto-delete, no manual deletion needed
        
        delete m_ui;
        
        append_log("Database table check interface destroyed");
        
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg", 
                         "destruction_complete", "status", "success");
        }
    }
    catch (const std::exception& e) {
        qDebug() << "check_hisdbtables_dlg destructor exception:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "destructor_exception", "error", e.what());
        }
    }
}

// DatabaseConfigInterface implementation
void check_hisdbtables_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    if (m_dbManager) {
        append_log("Database manager injected successfully");
    } else {
        append_log("Database manager is null");
    }
}

void check_hisdbtables_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    m_currentDbConfig = newConfig;

    // If database manager exists, update configuration
    if (m_dbManager) {
        m_dbManager->setConfig(m_currentDbConfig);
    }

    append_log("Database configuration updated");
}

void check_hisdbtables_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    m_databaseConnected = connected;
    updateDatabaseStatusUI();

    QString connectionType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";

    append_log(QString("Database %1 %2").arg(connectionType).arg(status));
}

void check_hisdbtables_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";

    if (moduleName == "full_database_check" || moduleName.isEmpty()) {
        append_log(QString("Full database check auto-run %1").arg(status));
    } else if (moduleName == "measure_module") {
        append_log(QString("Measure module check auto-run %1").arg(status));
    } else if (moduleName == "power_module") {
        append_log(QString("Power module check auto-run %1").arg(status));
    } else if (moduleName == "evaluate_module") {
        append_log(QString("Evaluate module check auto-run %1").arg(status));
    } else if (moduleName == "simulation_module") {
        append_log(QString("Simulation module check auto-run %1").arg(status));
    } else if (moduleName == "attr_module") {
        append_log(QString("Attribute module check auto-run %1").arg(status));
    }
}

void check_hisdbtables_dlg::setup_ui()
{
    try {
        // Set main window size
        resize(1400, 1000);
        setMinimumSize(1400, 1000);

        // Set split ratios for main splitter (1/5, 3/5, 1/5)
        QList<int> main_sizes;
        main_sizes << height() / 5 << height() * 3 / 5 << height() / 5;
        m_ui->main_splitter->setSizes(main_sizes);

        // Set middle splitter ratios (equal 3 columns)
        QList<int> middle_sizes;
        middle_sizes << width() / 3 << width() / 3 << width() / 3;
        m_ui->middle_splitter->setSizes(middle_sizes);

        // Initialize time controls
        QDateTime now = QDateTime::currentDateTime();
        m_ui->start_datetime->setDateTime(now);
        m_ui->end_datetime->setDateTime(now.addDays(1));

        append_log("Database table check interface initialization completed");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in setup_ui:" << e.what();
        QMessageBox::critical(this, "Error", QString("Setup UI failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::setup_connections()
{
    try {
        // Configuration buttons
        connect(m_ui->save_config_btn, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_save_config_clicked);
        connect(m_ui->load_config_btn, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_load_config_clicked);

        // Auto run control buttons
        connect(m_ui->start_full_auto_run, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_start_full_auto_run_clicked);
        connect(m_ui->stop_full_auto_run, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_stop_full_auto_run_clicked);
        connect(m_ui->start_measure_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_start_measure_module_clicked);
        connect(m_ui->stop_measure_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_stop_measure_module_clicked);
        connect(m_ui->start_power_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_start_power_module_clicked);
        connect(m_ui->stop_power_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_stop_power_module_clicked);
        connect(m_ui->start_evaluate_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_start_evaluate_module_clicked);
        connect(m_ui->stop_evaluate_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_stop_evaluate_module_clicked);
        connect(m_ui->start_simulation_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_start_simulation_module_clicked);
        connect(m_ui->stop_simulation_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_stop_simulation_module_clicked);
        connect(m_ui->start_attr_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_start_attr_module_clicked);
        connect(m_ui->stop_attr_module, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_stop_attr_module_clicked);

        // Database test button
        //connect(m_ui->test_database_btn, &QPushButton::clicked, this, &check_hisdbtables_dlg::on_test_database_btn_clicked);

        // DateTime controls
        connect(m_ui->start_datetime, &QDateTimeEdit::dateTimeChanged, this, &check_hisdbtables_dlg::on_start_datetime_changed);
        connect(m_ui->end_datetime, &QDateTimeEdit::dateTimeChanged, this, &check_hisdbtables_dlg::on_end_datetime_changed);

        // Calculation parameters table name inputs
        connect(m_ui->cal_paras_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_cal_paras_tables_changed);
        connect(m_ui->fit1_weather_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_fit1_weather_tables_changed);
        connect(m_ui->fit2_power_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_fit2_power_tables_changed);
        connect(m_ui->fit3_k3_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_fit3_k3_tables_changed);

        // Measurement table name inputs
        connect(m_ui->measure_power_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_measure_power_tables_changed);
        connect(m_ui->measure_dj_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_measure_dj_tables_changed);
        connect(m_ui->measure_kjrl_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_measure_kjrl_tables_changed);
        connect(m_ui->measure_nbqzt_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_measure_nbqzt_tables_changed);
        connect(m_ui->measure_weather_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_measure_weather_tables_changed);
        connect(m_ui->measure_power_15_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_measure_power_15_tables_changed);

        // Forecast table name inputs
        connect(m_ui->forecast_power_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_forecast_power_tables_changed);
        connect(m_ui->forecast_weather_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_forecast_weather_tables_changed);
        connect(m_ui->forecast_ultrashortpower_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_forecast_ultrashortpower_tables_changed);

        // Theory table name inputs
        connect(m_ui->theory_power_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_theory_power_tables_changed);
        connect(m_ui->theory_weather_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_theory_weather_tables_changed);
        connect(m_ui->theory_ultrashortpower_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_theory_ultrashortpower_tables_changed);

        // Evaluation table name inputs
        connect(m_ui->evaluate_power_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_evaluate_power_tables_changed);
        connect(m_ui->evaluate_weather_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_evaluate_weather_tables_changed);

        // Simulation table name inputs
        connect(m_ui->simulation_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_simulation_tables_changed);
        connect(m_ui->attr_tables, &QLineEdit::textChanged, this, &check_hisdbtables_dlg::on_attr_tables_changed);
    }
    catch (const std::exception& e) {
        qDebug() << "Error in setup_connections:" << e.what();
        QMessageBox::critical(this, "Error", QString("Setup connections failed: %1").arg(e.what()));
    }
}

bool check_hisdbtables_dlg::initializeDatabaseConnection()
{
    if (!m_dbManager) {
        // Create database manager instance directly, not using singleton pattern
        m_dbManager = std::make_shared<db_mysql_mng>();
    }

    if (!m_dbManager) {
        return false;
    }

    // Set database configuration
    if (!m_currentDbConfig.host.isEmpty() &&
        !m_currentDbConfig.port.isEmpty() &&
        !m_currentDbConfig.dbname.isEmpty() &&
        !m_currentDbConfig.user.isEmpty()) {
        m_dbManager->setConfig(m_currentDbConfig);
    } else {
        // If no configuration, load default configuration
        m_currentDbConfig = db_manager::loadGlobalConfig();
        m_dbManager->setConfig(m_currentDbConfig);
    }

    return m_dbManager->connectDB();
}

void check_hisdbtables_dlg::cleanupDatabaseConnection()
{
    if (m_dbManager) {
        m_dbManager->closeDB();
    }
}

void check_hisdbtables_dlg::on_test_database_btn_clicked()
{
    if (!testDatabaseConnection()) {
        append_log("❌ Database connection test failed");
    } else {
        append_log("✅ Database connection test successful");
    }
}

bool check_hisdbtables_dlg::testDatabaseConnection()
{
    if (!initializeDatabaseConnection()) {
        append_log("❌ Database connection test failed");
        return false;
    }

    if (m_dbManager->isConnected()) {
        append_log("✅ Database connection test successful");
        return true;
    } else {
        append_log("❌ Database connection test failed");
        return false;
    }
}

void check_hisdbtables_dlg::updateDatabaseStatusUI()
{
    QString statusText = m_databaseConnected ? "✅ Database Connected" : "❌ Database Disconnected";
    // Can add status label in UI to display database connection status
}




bool check_hisdbtables_dlg::logCheckOperation(const QString &table_type, const QString &status, const QString &details)
{
    if (!initializeDatabaseConnection()) {
        return false;
    }

    try {
        // Implement logic to save check operation log to database
        // Example implementation:
        // QString query = "INSERT INTO check_logs (table_type, status, details, timestamp) VALUES (?, ?, ?, NOW())";
        // return m_dbManager->executeQuery(query, {table_type, status, details});
        return true;
    }
    catch (const std::exception& e) {
        qDebug() << "Error logging check operation:" << e.what();
        return false;
    }
}

// Auto run control slot implementations
void check_hisdbtables_dlg::on_start_full_auto_run_clicked()
{
    try {
        append_log("🚀 Starting full database auto run check");
        logCheckOperation("full_database", "started");
        check_full_database();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_start_full_auto_run_clicked:" << e.what();
        append_log(QString("❌ Full auto run failed: %1").arg(e.what()));
        logCheckOperation("full_database", "failed", QString("Error: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_stop_full_auto_run_clicked()
{
    try {
        append_log("🛑 Stopping full database auto run check");
        logCheckOperation("full_database", "stopped");
        // Add stop logic here
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_stop_full_auto_run_clicked:" << e.what();
        append_log(QString("❌ Stop full auto run failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_start_measure_module_clicked()
{
    try {
        append_log("🚀 Starting measure module table check");
        logCheckOperation("measure_module", "started");
        check_measure_module();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_start_measure_module_clicked:" << e.what();
        append_log(QString("❌ Start measure module failed: %1").arg(e.what()));
        logCheckOperation("measure_module", "failed", QString("Error: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_stop_measure_module_clicked()
{
    try {
        append_log("🛑 Stopping measure module table check");
        logCheckOperation("measure_module", "stopped");
        // Add stop logic here
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_stop_measure_module_clicked:" << e.what();
        append_log(QString("❌ Stop measure module failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_start_power_module_clicked()
{
    try {
        append_log("🚀 Starting power module table check");
        logCheckOperation("power_module", "started");
        check_power_module();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_start_power_module_clicked:" << e.what();
        append_log(QString("❌ Start power module failed: %1").arg(e.what()));
        logCheckOperation("power_module", "failed", QString("Error: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_stop_power_module_clicked()
{
    try {
        append_log("🛑 Stopping power module table check");
        logCheckOperation("power_module", "stopped");
        // Add stop logic here
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_stop_power_module_clicked:" << e.what();
        append_log(QString("❌ Stop power module failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_start_evaluate_module_clicked()
{
    try {
        append_log("🚀 Starting evaluate module table check");
        logCheckOperation("evaluate_module", "started");
        check_evaluate_module();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_start_evaluate_module_clicked:" << e.what();
        append_log(QString("❌ Start evaluate module failed: %1").arg(e.what()));
        logCheckOperation("evaluate_module", "failed", QString("Error: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_stop_evaluate_module_clicked()
{
    try {
        append_log("🛑 Stopping evaluate module table check");
        logCheckOperation("evaluate_module", "stopped");
        // Add stop logic here
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_stop_evaluate_module_clicked:" << e.what();
        append_log(QString("❌ Stop evaluate module failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_start_simulation_module_clicked()
{
    try {
        append_log("🚀 Starting simulation tables check");
        logCheckOperation("simulation_module", "started");
        check_simulation_tables();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_start_simulation_module_clicked:" << e.what();
        append_log(QString("❌ Start simulation module failed: %1").arg(e.what()));
        logCheckOperation("simulation_module", "failed", QString("Error: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_stop_simulation_module_clicked()
{
    try {
        append_log("🛑 Stopping simulation tables check");
        logCheckOperation("simulation_module", "stopped");
        // Add stop logic here
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_stop_simulation_module_clicked:" << e.what();
        append_log(QString("❌ Stop simulation module failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_start_attr_module_clicked()
{
    try {
        append_log("🚀 Starting attr tables check");
        logCheckOperation("attr_module", "started");
        check_attr_tables();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_start_attr_module_clicked:" << e.what();
        append_log(QString("❌ Start attr module failed: %1").arg(e.what()));
        logCheckOperation("attr_module", "failed", QString("Error: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_stop_attr_module_clicked()
{
    try {
        append_log("🛑 Stopping attr tables check");
        logCheckOperation("attr_module", "stopped");
        // Add stop logic here
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_stop_attr_module_clicked:" << e.what();
        append_log(QString("❌ Stop attr module failed: %1").arg(e.what()));
    }
}

// DateTime change handlers
void check_hisdbtables_dlg::on_start_datetime_changed(const QDateTime &datetime)
{
    try {
        append_log(QString("Start datetime changed to: %1").arg(datetime.toString("yyyy-MM-dd hh:mm:ss")));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_start_datetime_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_end_datetime_changed(const QDateTime &datetime)
{
    try {
        append_log(QString("End datetime changed to: %1").arg(datetime.toString("yyyy-MM-dd hh:mm:ss")));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_end_datetime_changed:" << e.what();
    }
}

// Table name change handlers (keep original implementation unchanged)
void check_hisdbtables_dlg::on_cal_paras_tables_changed()
{
    try {
        append_log(QString("cal_paras tables changed to: %1").arg(m_ui->cal_paras_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_cal_paras_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_fit1_weather_tables_changed()
{
    try {
        append_log(QString("fit1_weather tables changed to: %1").arg(m_ui->fit1_weather_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_fit1_weather_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_fit2_power_tables_changed()
{
    try {
        append_log(QString("fit2_power tables changed to: %1").arg(m_ui->fit2_power_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_fit2_power_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_fit3_k3_tables_changed()
{
    try {
        append_log(QString("fit3_k3 tables changed to: %1").arg(m_ui->fit3_k3_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_fit3_k3_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_measure_power_tables_changed()
{
    try {
        append_log(QString("measure_power tables changed to: %1").arg(m_ui->measure_power_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_measure_power_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_measure_dj_tables_changed()
{
    try {
        append_log(QString("measure_dj tables changed to: %1").arg(m_ui->measure_dj_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_measure_dj_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_measure_kjrl_tables_changed()
{
    try {
        append_log(QString("measure_kjrl tables changed to: %1").arg(m_ui->measure_kjrl_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_measure_kjrl_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_measure_nbqzt_tables_changed()
{
    try {
        append_log(QString("measure_nbqzt tables changed to: %1").arg(m_ui->measure_nbqzt_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_measure_nbqzt_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_measure_weather_tables_changed()
{
    try {
        append_log(QString("measure_weather tables changed to: %1").arg(m_ui->measure_weather_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_measure_weather_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_measure_power_15_tables_changed()
{
    try {
        append_log(QString("measure_power_15 tables changed to: %1").arg(m_ui->measure_power_15_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_measure_power_15_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_forecast_power_tables_changed()
{
    try {
        append_log(QString("forecast_power tables changed to: %1").arg(m_ui->forecast_power_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_forecast_power_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_forecast_weather_tables_changed()
{
    try {
        append_log(QString("forecast_weather tables changed to: %1").arg(m_ui->forecast_weather_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_forecast_weather_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_forecast_ultrashortpower_tables_changed()
{
    try {
        append_log(QString("forecast_ultrashortpower tables changed to: %1").arg(m_ui->forecast_ultrashortpower_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_forecast_ultrashortpower_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_theory_power_tables_changed()
{
    try {
        append_log(QString("theory_power tables changed to: %1").arg(m_ui->theory_power_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_theory_power_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_theory_weather_tables_changed()
{
    try {
        append_log(QString("theory_weather tables changed to: %1").arg(m_ui->theory_weather_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_theory_weather_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_theory_ultrashortpower_tables_changed()
{
    try {
        append_log(QString("theory_ultrashortpower tables changed to: %1").arg(m_ui->theory_ultrashortpower_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_theory_ultrashortpower_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_evaluate_power_tables_changed()
{
    try {
        append_log(QString("evaluate_power tables changed to: %1").arg(m_ui->evaluate_power_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_evaluate_power_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_evaluate_weather_tables_changed()
{
    try {
        append_log(QString("evaluate_weather tables changed to: %1").arg(m_ui->evaluate_weather_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_evaluate_weather_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_simulation_tables_changed()
{
    try {
        append_log(QString("simulation tables changed to: %1").arg(m_ui->simulation_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_simulation_tables_changed:" << e.what();
    }
}

void check_hisdbtables_dlg::on_attr_tables_changed()
{
    try {
        append_log(QString("attr tables changed to: %1").arg(m_ui->attr_tables->text()));
        auto_save_config();
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_attr_tables_changed:" << e.what();
    }
}





// Module check functions
void check_hisdbtables_dlg::check_full_database()
{
    try {
        // Check all table types
        check_measure_module();
        check_power_module();
        check_evaluate_module();
        check_simulation_tables();
        check_attr_tables();

        append_log("Full database check completed");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_full_database:" << e.what();
        append_log(QString("❌ Full database check failed: %1").arg(e.what()));
    }
}




void check_hisdbtables_dlg::auto_save_config()
{
    try {
        // Use a timer to debounce multiple rapid changes
        static QTimer* auto_save_timer = nullptr;
        if (!auto_save_timer) {
            auto_save_timer = new QTimer(this);
            auto_save_timer->setSingleShot(true);
            connect(auto_save_timer, &QTimer::timeout, this, &check_hisdbtables_dlg::save_config);
        }
        
        // Restart timer, auto save after 2 seconds of inactivity
        auto_save_timer->start(2000);
        
        if (m_logger) {
            m_logger->log(Logger::DEBUG, __FUNCTION__, "check_hisdbtables_dlg", 
                         "auto_save_triggered", "status", "scheduled");
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in auto_save_config:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "auto_save_exception", "error", e.what());
        }
    }
}

void check_hisdbtables_dlg::on_save_config_clicked()
{
    try {
        save_config();
        append_log("Configuration saved successfully");
        QMessageBox::information(this, "Success", "Configuration saved successfully");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_save_config_clicked:" << e.what();
        QMessageBox::critical(this, "Error", QString("Save configuration failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_load_config_clicked()
{
    try {
        load_config();
        append_log("Configuration loaded successfully");
        QMessageBox::information(this, "Success", "Configuration loaded successfully");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_load_config_clicked:" << e.what();
        QMessageBox::critical(this, "Error", QString("Load configuration failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::load_config()
{
    try {
        // Priority: load configuration from database

        // Database loading failed, load from file
        QFile config_file("D:/QtPrj/debugpvf_tool/config/check_hisdbtables_dlg.json");
        if (!config_file.exists()) {
            append_log("Configuration file not found, using default values");
            return;
        }

        if (config_file.open(QIODevice::ReadOnly)) {
            QJsonDocument doc = QJsonDocument::fromJson(config_file.readAll());
            QJsonObject config = doc.object();

            if (config.contains("sql_directory_path")) {
                            m_sqlDirectoryPath = config["sql_directory_path"].toString();
                            m_ui->sql_directory_path->setText(m_sqlDirectoryPath);
                            append_log(QString("Loaded SQL directory path: %1").arg(m_sqlDirectoryPath));
                        }

            // Load datetime parameters
            if (config.contains("start_datetime")) {
                QDateTime dt = QDateTime::fromString(config["start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
                if (dt.isValid()) m_ui->start_datetime->setDateTime(dt);
            }
            if (config.contains("end_datetime")) {
                QDateTime dt = QDateTime::fromString(config["end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
                if (dt.isValid()) m_ui->end_datetime->setDateTime(dt);
            }

            // Load calculation parameters tables
            if (config.contains("cal_paras_tables"))
                m_ui->cal_paras_tables->setText(config["cal_paras_tables"].toString());
            if (config.contains("fit1_weather_tables"))
                m_ui->fit1_weather_tables->setText(config["fit1_weather_tables"].toString());
            if (config.contains("fit2_power_tables"))
                m_ui->fit2_power_tables->setText(config["fit2_power_tables"].toString());
            if (config.contains("fit3_k3_tables"))
                m_ui->fit3_k3_tables->setText(config["fit3_k3_tables"].toString());

            // Load measurement tables
            if (config.contains("measure_power_tables"))
                m_ui->measure_power_tables->setText(config["measure_power_tables"].toString());
            if (config.contains("measure_dj_tables"))
                m_ui->measure_dj_tables->setText(config["measure_dj_tables"].toString());
            if (config.contains("measure_kjrl_tables"))
                m_ui->measure_kjrl_tables->setText(config["measure_kjrl_tables"].toString());
            if (config.contains("measure_nbqzt_tables"))
                m_ui->measure_nbqzt_tables->setText(config["measure_nbqzt_tables"].toString());
            if (config.contains("measure_weather_tables"))
                m_ui->measure_weather_tables->setText(config["measure_weather_tables"].toString());
            if (config.contains("measure_power_15_tables"))
                m_ui->measure_power_15_tables->setText(config["measure_power_15_tables"].toString());

            // Load forecast tables
            if (config.contains("forecast_power_tables"))
                m_ui->forecast_power_tables->setText(config["forecast_power_tables"].toString());
            if (config.contains("forecast_weather_tables"))
                m_ui->forecast_weather_tables->setText(config["forecast_weather_tables"].toString());
            if (config.contains("forecast_ultrashortpower_tables"))
                m_ui->forecast_ultrashortpower_tables->setText(config["forecast_ultrashortpower_tables"].toString());

            // Load theory tables
            if (config.contains("theory_power_tables"))
                m_ui->theory_power_tables->setText(config["theory_power_tables"].toString());
            if (config.contains("theory_weather_tables"))
                m_ui->theory_weather_tables->setText(config["theory_weather_tables"].toString());
            if (config.contains("theory_ultrashortpower_tables"))
                m_ui->theory_ultrashortpower_tables->setText(config["theory_ultrashortpower_tables"].toString());

            // Load evaluation tables
            if (config.contains("evaluate_power_tables"))
                m_ui->evaluate_power_tables->setText(config["evaluate_power_tables"].toString());
            if (config.contains("evaluate_weather_tables"))
                m_ui->evaluate_weather_tables->setText(config["evaluate_weather_tables"].toString());

            // Load simulation tables
            if (config.contains("simulation_tables"))
                m_ui->simulation_tables->setText(config["simulation_tables"].toString());
            if (config.contains("attr_tables"))
                m_ui->attr_tables->setText(config["attr_tables"].toString());
            updateSqlStatusDisplay();
            config_file.close();
            append_log("Configuration loaded from file (database not available)");
        } else {
            append_log("Failed to open configuration file");
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in load_config:" << e.what();
        QMessageBox::critical(this, "Error", QString("Load configuration failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::save_config()
{
    try {
         log_test_step("save_config", 5, 1, "start_config_saving", 
                     "check_hisdbtables_dlg", "save_config", "step", "1/5");
        // Save to file
        QJsonObject config;



        // Save datetime parameters
        config["start_datetime"] = m_ui->start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
        config["end_datetime"] = m_ui->end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");

        // Save calculation parameters tables
        config["cal_paras_tables"] = m_ui->cal_paras_tables->text();
        config["fit1_weather_tables"] = m_ui->fit1_weather_tables->text();
        config["fit2_power_tables"] = m_ui->fit2_power_tables->text();
        config["fit3_k3_tables"] = m_ui->fit3_k3_tables->text();

        // Save measurement tables
        config["measure_power_tables"] = m_ui->measure_power_tables->text();
        config["measure_dj_tables"] = m_ui->measure_dj_tables->text();
        config["measure_kjrl_tables"] = m_ui->measure_kjrl_tables->text();
        config["measure_nbqzt_tables"] = m_ui->measure_nbqzt_tables->text();
        config["measure_weather_tables"] = m_ui->measure_weather_tables->text();
        config["measure_power_15_tables"] = m_ui->measure_power_15_tables->text();

        // Save forecast tables
        config["forecast_power_tables"] = m_ui->forecast_power_tables->text();
        config["forecast_weather_tables"] = m_ui->forecast_weather_tables->text();
        config["forecast_ultrashortpower_tables"] = m_ui->forecast_ultrashortpower_tables->text();

        // Save theory tables
        config["theory_power_tables"] = m_ui->theory_power_tables->text();
        config["theory_weather_tables"] = m_ui->theory_weather_tables->text();
        config["theory_ultrashortpower_tables"] = m_ui->theory_ultrashortpower_tables->text();

        // Save evaluation tables
        config["evaluate_power_tables"] = m_ui->evaluate_power_tables->text();
        config["evaluate_weather_tables"] = m_ui->evaluate_weather_tables->text();

        // Save simulation tables
        config["simulation_tables"] = m_ui->simulation_tables->text();
        config["attr_tables"] = m_ui->attr_tables->text();

         // Save SQL directory configuration
        config["sql_directory_path"] = m_sqlDirectoryPath;

        // Save datetime parameters
        config["start_datetime"] = m_ui->start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
        config["end_datetime"] = m_ui->end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");

        // Save all table configurations (existing implementation)
        config["cal_paras_tables"] = m_ui->cal_paras_tables->text();
        config["fit1_weather_tables"] = m_ui->fit1_weather_tables->text();
 // Save table schemas if available

        QStringList tableNames = m_schemaManager.getAllTableNames();
        if (!tableNames.isEmpty()) {
            QJsonArray tablesArray;
            for (const QString& tableName : tableNames) {
                tablesArray.append(tableName);
            }
            config["available_tables"] = tablesArray;
            config["table_count"] = tableNames.size();
        }

        // Save to file
        QString config_file = "D:/QtPrj/debugpvf_tool/config/check_hisdbtables_dlg.json";
        QDir config_dir = QFileInfo(config_file).dir();
        if (!config_dir.exists()) {
            config_dir.mkpath(".");
        }
        
        QFile file(config_file);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(QJsonDocument(config).toJson());
            file.close();
            append_log("✅ Configuration saved to file successfully");
            
            log_test_step("save_config", 5, 2, "file_config_saved", 
                         "check_hisdbtables_dlg", "save_config", "destination", "file");
        } else {
            append_log("❌ Failed to save configuration file");
            log_test_step("save_config", 5, 3, "file_save_failed", 
                         "check_hisdbtables_dlg", "save_config", "save_result", "failed");
        }



        
        log_test_step("save_config", 5, 5, "config_save_complete", 
                     "check_hisdbtables_dlg", "save_config", "result", "success");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in save_config:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "save_config_exception", "error", e.what());
        }
    }
}




void check_hisdbtables_dlg::updateSqlStatusDisplay() 
{
   try {

        int tableCount = m_schemaManager.getAllTableNames().size();
        
        m_ui->sql_table_count_label->setText(QString("Tables: %1").arg(tableCount));
        
        if (tableCount > 0) {
            m_ui->sql_status_label->setText("Status: Loaded");
            m_ui->sql_status_label->setStyleSheet("color: green;");
            
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg", 
                             "sql_status_updated", "table_count", QString::number(tableCount));
            }
        } else {
            m_ui->sql_status_label->setText("Status: Not loaded");
            m_ui->sql_status_label->setStyleSheet("color: red;");
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in updateSqlStatusDisplay:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "update_sql_status_exception", "error", e.what());
        }
    }
}

// SQL Directory Slots implementation:

   void check_hisdbtables_dlg::on_browse_sql_directory_btn_clicked()
{
    try {
        log_test_step("browse_sql_directory", 3, 1, "open_directory_dialog", 
                     "check_hisdbtables_dlg", "on_browse_sql_directory_btn_clicked", "step", "1/3");
        
        QString directory = QFileDialog::getExistingDirectory(this,
            "Select SQL Files Directory",
            m_sqlDirectoryPath.isEmpty() ? QDir::homePath() : m_sqlDirectoryPath,
            QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
        
        if (!directory.isEmpty()) {
            m_ui->sql_directory_path->setText(directory);
            m_sqlDirectoryPath = directory;
            
            log_test_step("browse_sql_directory", 3, 2, "directory_selected", 
                         "check_hisdbtables_dlg", "on_browse_sql_directory_btn_clicked", "directory_path", directory);
            
            append_log("📁 SQL directory selected: " + directory);
            
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg", 
                             "sql_directory_selected", "directory", directory);
            }
        }
        
        log_test_step("browse_sql_directory", 3, 3, "browse_complete", 
                     "check_hisdbtables_dlg", "on_browse_sql_directory_btn_clicked", "result", "success");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_browse_sql_directory_btn_clicked:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "browse_directory_exception", "error", e.what());
        }
        QMessageBox::critical(this, "Error", QString("Browse directory failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_apply_sql_directory_btn_clicked() {
    try {
        log_test_step("apply_sql_directory", 5, 1, "start_sql_loading", 
                     "check_hisdbtables_dlg", "on_apply_sql_directory_btn_clicked", "step", "1/5");
        
        QString directoryPath = m_ui->sql_directory_path->text().trimmed();
        
        if (directoryPath.isEmpty()) {
            QMessageBox::warning(this, "Warning", "Please select a directory containing SQL files.");
            return;
        }
        
        QDir directory(directoryPath);
        if (!directory.exists()) {
            QMessageBox::warning(this, "Warning", "Selected directory does not exist.");
            return;
        }
        
        append_log("🔄 Loading SQL files from directory: " + directoryPath);
        
        log_test_step("apply_sql_directory", 5, 2, "validate_directory", 
                     "check_hisdbtables_dlg", "on_apply_sql_directory_btn_clicked", "directory_valid", "true");
        
        // Disable buttons during processing
        m_ui->apply_sql_directory_btn->setEnabled(false);
        m_ui->browse_sql_directory_btn->setEnabled(false);
        
        log_test_step("apply_sql_directory", 5, 3, "start_async_loading", 
                     "check_hisdbtables_dlg", "on_apply_sql_directory_btn_clicked", "async_loading", "started");
         // Load schemas in a separate thread


        bool success = m_schemaManager.loadSchemasFromDirectory(directoryPath);
        on_sql_parsing_finished(success, m_schemaManager.getAllTableNames().size());
       /*  QtConcurrent::run([this, directoryPath]() {
            try {

                bool success = m_schemaManager.loadSchemasFromDirectory(directoryPath);

                // Emit signal to update UI in main thread
                QMetaObject::invokeMethod(this, [this, success]() {
                    on_sql_parsing_finished(success, 
                        m_schemaManager.getAllTableNames().size());
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Async SQL loading exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    on_sql_parsing_error(QString("Async loading failed: %1").arg(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/
        
        log_test_step("apply_sql_directory", 5, 4, "async_loading_started", 
                     "check_hisdbtables_dlg", "on_apply_sql_directory_btn_clicked", "loading_status", "in_progress");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_apply_sql_directory_btn_clicked:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "apply_sql_directory_exception", "error", e.what());
        }
        QMessageBox::critical(this, "Error", QString("Apply SQL directory failed: %1").arg(e.what()));
    }
}

void check_hisdbtables_dlg::on_sql_parsing_progress(int current, int total, const QString& fileName) {
    QString message = QString("Parsing SQL file %1/%2: %3").arg(current).arg(total).arg(fileName);
    append_log(message);
}

void check_hisdbtables_dlg::on_sql_parsing_finished(bool success, int tableCount) {
    // Re-enable buttons
    m_ui->apply_sql_directory_btn->setEnabled(true);
    m_ui->browse_sql_directory_btn->setEnabled(true);

    if (success) {
        append_log(QString("✅ Successfully loaded %1 table schemas").arg(tableCount));
        QMessageBox::information(this, "Success",
            QString("Successfully loaded %1 table schemas from SQL files.").arg(tableCount));
    } else {
        append_log("❌ Failed to load table schemas from SQL files");
        QMessageBox::warning(this, "Error", "Failed to load table schemas from SQL files.");
    }

    updateSqlStatusDisplay();
    auto_save_config();
}

void check_hisdbtables_dlg::on_sql_parsing_error(const QString& errorMessage) {
    append_log("❌ SQL Parsing Error: " + errorMessage);
}




void check_hisdbtables_dlg::setupSqlDirectoryConfiguration()
{
    try {
        log_test_step("setup_sql_directory", 3, 1, "start_sql_directory_setup", 
                     "check_hisdbtables_dlg", "setupSqlDirectoryConfiguration", "step", "1/3");
        
        // Connect SQL parser signals
        connect(m_sqlParser.get(), &SqlSchemaParser::parsingProgress,
                this, &check_hisdbtables_dlg::on_sql_parsing_progress);
        connect(m_sqlParser.get(), &SqlSchemaParser::parsingFinished,
                this, &check_hisdbtables_dlg::on_sql_parsing_finished);
        connect(m_sqlParser.get(), &SqlSchemaParser::errorOccurred,
                this, &check_hisdbtables_dlg::on_sql_parsing_error);
        
        updateSqlStatusDisplay();
        
        log_test_step("setup_sql_directory", 3, 3, "sql_directory_setup_complete", 
                     "check_hisdbtables_dlg", "setupSqlDirectoryConfiguration", "setup_result", "success");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in setupSqlDirectoryConfiguration:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "sql_directory_setup_exception", "error", e.what());
        }
        append_log("❌ SQL directory configuration setup failed: " + QString(e.what()));
    }
}

void check_hisdbtables_dlg::setupTableChecker()
{
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qWarning() << "Cannot setup table checker - database not connected";
            append_log("❌ Cannot setup table checker - database not connected");
            return;
        }
        qDebug() << "m_dbManager:" << m_dbManager.get();
        qDebug() << "m_temporaryDb valid:" << m_dbManager->m_temporaryDb.isValid();
        qDebug() << "m_temporaryDb open:" << m_dbManager->m_temporaryDb.isOpen();
        qDebug() << "m_temporaryDb name:" << m_dbManager->m_temporaryDb.databaseName();
        m_tableChecker = std::make_unique<mysqlchecker>(m_dbManager->m_temporaryDb, this);
                
        append_log("✅ Table checker initialized successfully");
        
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg", 
                         "table_checker_initialized", "status", "success");
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in setupTableChecker:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "table_checker_setup_exception", "error", e.what());
        }
        append_log("❌ Table checker setup failed: " + QString(e.what()));
    }
}

void check_hisdbtables_dlg::setupDeduplicationEngine()
{
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qWarning() << "Cannot setup deduplication engine - database not connected";
            append_log("❌ Cannot setup deduplication engine - database not connected");
            return;
        }

        m_deduplicationEngine = std::make_unique<DataDeduplicationEngine>(m_dbManager->m_temporaryDb, this);
        
        // Connect deduplication engine signals
        connect(m_deduplicationEngine.get(), &DataDeduplicationEngine::deduplicationProgress,
                this, &check_hisdbtables_dlg::on_deduplication_progress);
        connect(m_deduplicationEngine.get(), &DataDeduplicationEngine::deduplicationFinished,
                this, &check_hisdbtables_dlg::on_deduplication_finished);
        connect(m_deduplicationEngine.get(), &DataDeduplicationEngine::analysisComplete,
                this, &check_hisdbtables_dlg::on_deduplication_analysis_complete);
        connect(m_deduplicationEngine.get(), &DataDeduplicationEngine::errorOccurred,
                this, &check_hisdbtables_dlg::on_deduplication_error);
        
        append_log("✅ Deduplication engine initialized successfully");
        
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg", 
                         "deduplication_engine_initialized", "status", "success");
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in setupDeduplicationEngine:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "deduplication_engine_setup_exception", "error", e.what());
        }
        append_log("❌ Deduplication engine setup failed: " + QString(e.what()));
    }
}
void check_hisdbtables_dlg::on_check_all_tables_btn_clicked()
{
    try {
        append_log("🔍 开始检查所有表（过滤有SQL schema的表）");

        if (!initializeDatabaseConnection()) {
            append_log("❌ 数据库连接失败");
            return;
        }

        setupTableChecker();

        if (!m_tableChecker) {
            append_log("❌ 表检查器未初始化");
            return;
        }

        // 从所有控件收集表名
        QStringList allTables = collectAllTableNamesFromUI();

        // 过滤：只检查有SQL schema的表
        QStringList tablesWithSchema;
        for (const QString& tableName : allTables) {
            if (m_schemaManager.hasSchema(tableName)) {
                tablesWithSchema.append(tableName);
            } else {
                append_log("⚠️ 跳过没有SQL schema的表: " + tableName);
            }
        }

        if (tablesWithSchema.isEmpty()) {
            append_log("❌ 没有找到需要检查的表（所有表都没有SQL schema）");
            return;
        }

        append_log(QString("📊 总共检查 %1 个有SQL schema的表").arg(tablesWithSchema.size()));
        append_log("📋 表列表: " + tablesWithSchema.join(", "));
        bool success = m_tableChecker->checkTablesWithWorkflow(tablesWithSchema);

        // 使用新方法检查
       /* QtConcurrent::run([this, tablesWithSchema]() {
            try {
                bool success = m_tableChecker->checkTablesWithWorkflow(tablesWithSchema);
                QMetaObject::invokeMethod(this, [this, success]() {
                    append_log(success ? "✅ 所有表检查成功" : "⚠️ 表检查完成，有部分错误");
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Table check background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ 表检查失败: " + QString(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/

        append_log("🔄 表检查已启动，正在后台执行...");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_check_all_tables_btn_clicked:" << e.what();
        append_log("❌ 表检查失败: " + QString(e.what()));
    }
}

// 添加辅助方法收集所有表名
QStringList check_hisdbtables_dlg::collectAllTableNamesFromUI()
{
    QStringList allTables;

    // 计算参数表
    addTablesFromLineEdit(m_ui->cal_paras_tables, allTables, {"calpara", "fit1_weather", "fit2_power", "fit3_k3"});
    addTablesFromLineEdit(m_ui->fit1_weather_tables, allTables, {"fit1_weather"});
    addTablesFromLineEdit(m_ui->fit2_power_tables, allTables, {"fit2_power"});
    addTablesFromLineEdit(m_ui->fit3_k3_tables, allTables, {"fit3_k3"});

    // 测量表
    addTablesFromLineEdit(m_ui->measure_power_tables, allTables, {"measure_power"});
    addTablesFromLineEdit(m_ui->measure_dj_tables, allTables, {"measure_dj"});
    addTablesFromLineEdit(m_ui->measure_kjrl_tables, allTables, {"measure_kjrl"});
    addTablesFromLineEdit(m_ui->measure_nbqzt_tables, allTables, {"measure_nbqzt"});
    addTablesFromLineEdit(m_ui->measure_weather_tables, allTables, {"measure_weather"});
    addTablesFromLineEdit(m_ui->measure_power_15_tables, allTables, {"measure_power_15"});

    // 预测表
    addTablesFromLineEdit(m_ui->forecast_power_tables, allTables, {"forecast_power"});
    addTablesFromLineEdit(m_ui->forecast_weather_tables, allTables, {"forecast_weather"});
    addTablesFromLineEdit(m_ui->forecast_ultrashortpower_tables, allTables, {"forecast_ultrashortpower"});

    // 理论值表
    addTablesFromLineEdit(m_ui->theory_power_tables, allTables, {"theory_power"});
    addTablesFromLineEdit(m_ui->theory_weather_tables, allTables, {"theory_weather"});
    addTablesFromLineEdit(m_ui->theory_ultrashortpower_tables, allTables, {"theory_ultrashortpower"});

    // 评估表
    addTablesFromLineEdit(m_ui->evaluate_power_tables, allTables, {"evaluate_power"});
    addTablesFromLineEdit(m_ui->evaluate_weather_tables, allTables, {"evaluate_weather"});

    // 模拟表
    addTablesFromLineEdit(m_ui->simulation_tables, allTables, {"simulation"});

    // 属性表
    addTablesFromLineEdit(m_ui->attr_tables, allTables, {"attr"});

    // 清理表名
    allTables.removeAll("");
    return allTables;
}

void check_hisdbtables_dlg::addTablesFromLineEdit(QLineEdit* lineEdit, QStringList& tableList, const QStringList& defaultTables)
{
    QString text = lineEdit->text().trimmed();
    if (!text.isEmpty()) {
        tableList.append(text.split(",", QString::SkipEmptyParts));
    } else {
        tableList.append(defaultTables);
    }
}

void check_hisdbtables_dlg::on_deduplicate_all_tables_btn_clicked()
{
    try {
        log_test_step("deduplicate_all_tables", 4, 1, "start_deduplication", 
                     "check_hisdbtables_dlg", "on_deduplicate_all_tables_btn_clicked", "step", "1/4");
        
        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed");
            return;
        }
        
        setupDeduplicationEngine();
        
        if (!m_deduplicationEngine) {
            append_log("❌ Deduplication engine not initialized");
            return;
        }
        
        log_test_step("deduplicate_all_tables", 4, 2, "deduplication_engine_ready", 
                     "check_hisdbtables_dlg", "on_deduplicate_all_tables_btn_clicked", "engine_status", "ready");
        
        append_log("🚀 Starting deduplication for all tables");
          bool success = m_deduplicationEngine->deduplicateAllTables();
        
        // Execute in background thread
     /*   QtConcurrent::run([this]() {
            try {
                bool success = m_deduplicationEngine->deduplicateAllTables();
                QMetaObject::invokeMethod(this, [this, success]() {
                    append_log(success ? "✅ All tables deduplicated successfully" : "❌ Deduplication completed with errors");
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Deduplication background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ Deduplication failed: " + QString(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/
        
        log_test_step("deduplicate_all_tables", 4, 3, "deduplication_started", 
                     "check_hisdbtables_dlg", "on_deduplicate_all_tables_btn_clicked", "deduplication_status", "running");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_deduplicate_all_tables_btn_clicked:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "deduplicate_all_tables_exception", "error", e.what());
        }
        append_log("❌ Error starting deduplication: " + QString(e.what()));
    }
}


void check_hisdbtables_dlg::log_test_step(const QString& test_name, int total_steps, int current_step, 
                                          const QString& step_name, const QString& class_name,
                                          const QString& function_name, const QString& variable_name,
                                          const QString& variable_value)
{
    try {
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
    catch (const std::exception& e) {
        qDebug() << "Error in log_test_step:" << e.what();
        // Don't use logger here to avoid infinite recursion
    }
}

void check_hisdbtables_dlg::append_log(const QString &message)
{
    try {
        QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
       // m_ui->log_text->appendPlainText(QString("[%1] %2").arg(timestamp, message));
        
        // Also log to system logger if available
        /*if (m_logger && message.contains("❌")) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg", 
                         "error_logged", "message", message);
        } else if (m_logger && (message.contains("✅") || message.contains("🚀"))) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg", 
                         "info_logged", "message", message);
        }*/
    }
    catch (const std::exception& e) {
        qDebug() << "Error in append_log:" << e.what();
        // Don't use logger here to avoid infinite recursion
    }
}






// Deduplication Signal Handlers
void check_hisdbtables_dlg::on_deduplication_progress(const QString& tableName, int current, int total, int removedCount)
{
    try {
        QString message = QString("🔄 Deduplicating table %1/%2: %3 (removed: %4)")
            .arg(current).arg(total).arg(tableName).arg(removedCount);
        append_log(message);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg",
                         "deduplication_progress", "table_name", tableName);
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_deduplication_progress:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg",
                         "deduplication_progress_exception", "error", e.what());
        }
    }
}

void check_hisdbtables_dlg::on_deduplication_finished(bool success, const QString& tableName, int removedCount)
{
    try {
        if (success) {
            append_log(QString("✅ Deduplication completed for %1. Removed %2 duplicates").arg(tableName).arg(removedCount));
        } else {
            append_log(QString("❌ Deduplication failed for %1").arg(tableName));
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg",
                         "deduplication_finished", "table_name", tableName);
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_deduplication_finished:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg",
                         "deduplication_finished_exception", "error", e.what());
        }
    }
}

void check_hisdbtables_dlg::on_deduplication_analysis_complete(const QMap<QString, int>& duplicateStats)
{
    try {
        append_log("📊 Duplicate Analysis Results:");
        int totalDuplicates = 0;

        for (auto it = duplicateStats.begin(); it != duplicateStats.end(); ++it) {
            if (it.value() > 0) {
                append_log(QString("   %1: %2 duplicates").arg(it.key()).arg(it.value()));
                totalDuplicates += it.value();
            }
        }

        if (totalDuplicates == 0) {
            append_log("   No duplicates found in any table");
        } else {
            append_log(QString("   Total duplicates across all tables: %1").arg(totalDuplicates));
        }

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg",
                         "duplicate_analysis_complete", "total_duplicates", QString::number(totalDuplicates));
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_deduplication_analysis_complete:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg",
                         "duplicate_analysis_exception", "error", e.what());
        }
    }
}

void check_hisdbtables_dlg::on_deduplication_error(const QString& errorMessage)
{
    try {
        append_log("❌ Deduplication Error: " + errorMessage);

        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg",
                         "deduplication_error", "error_message", errorMessage);
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_deduplication_error:" << e.what();
        // Don't log to avoid recursion
    }
}

void check_hisdbtables_dlg::on_analyze_duplicates_btn_clicked()
{
    try {
        log_test_step("analyze_duplicates", 4, 1, "start_duplicate_analysis",
                     "check_hisdbtables_dlg", "on_analyze_duplicates_btn_clicked", "step", "1/4");

        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed");
            return;
        }

        setupDeduplicationEngine();

        if (!m_deduplicationEngine) {
            append_log("❌ Deduplication engine not initialized");
            return;
        }

        log_test_step("analyze_duplicates", 4, 2, "analysis_engine_ready",
                     "check_hisdbtables_dlg", "on_analyze_duplicates_btn_clicked", "engine_status", "ready");

        append_log("🔍 Starting duplicate analysis for all tables");
 QMap<QString, int> duplicateStats = m_deduplicationEngine->analyzeAllTablesDuplicateCount();
 on_deduplication_analysis_complete(duplicateStats);
        // Execute in background thread
     /*   QtConcurrent::run([this]() {
            try {
                QMap<QString, int> duplicateStats = m_deduplicationEngine->analyzeAllTablesDuplicateCount();
                QMetaObject::invokeMethod(this, [this, duplicateStats]() {
                    on_deduplication_analysis_complete(duplicateStats);
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Duplicate analysis background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ Duplicate analysis failed: " + QString(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/

        log_test_step("analyze_duplicates", 4, 3, "analysis_started",
                     "check_hisdbtables_dlg", "on_analyze_duplicates_btn_clicked", "analysis_status", "running");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_analyze_duplicates_btn_clicked:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg",
                         "analyze_duplicates_exception", "error", e.what());
        }
        append_log("❌ Error starting duplicate analysis: " + QString(e.what()));
    }
}

void check_hisdbtables_dlg::on_generate_report_btn_clicked()
{
    try {
        log_test_step("generate_report", 5, 1, "start_report_generation",
                     "check_hisdbtables_dlg", "on_generate_report_btn_clicked", "step", "1/5");


        QStringList tableNames = m_schemaManager.getAllTableNames();

        if (tableNames.isEmpty()) {
            append_log("❌ No tables available for report generation");
            QMessageBox::warning(this, "Warning", "No table schemas loaded. Please load SQL files first.");
            return;
        }

        log_test_step("generate_report", 5, 2, "tables_available",
                     "check_hisdbtables_dlg", "on_generate_report_btn_clicked", "table_count", QString::number(tableNames.size()));

        append_log("📋 Generating comprehensive system report");

        QString report;
        report += "=== Database Table Management System Report ===\n";
        report += "Generated: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") + "\n";
        report += "===============================================\n\n";

        report += "Table Schema Summary:\n";
        report += "---------------------\n";
        report += QString("Total Tables: %1\n").arg(tableNames.size());

        // Categorize tables by type
        QMap<QString, int> tableTypes;
        for (const QString& tableName : tableNames) {
            TableSchema schema = m_schemaManager.getSchema(tableName);
            tableTypes[schema.tableType]++;
        }

        report += "Table Types:\n";
        for (auto it = tableTypes.begin(); it != tableTypes.end(); ++it) {
            report += QString("  %1: %2 tables\n").arg(it.key()).arg(it.value());
        }

        report += "\nIndividual Table Details:\n";
        report += "-------------------------\n";

        for (const QString& tableName : tableNames) {
            TableSchema schema = m_schemaManager.getSchema(tableName);
            report += QString("Table: %1\n").arg(tableName);
            report += QString("  Type: %1\n").arg(schema.tableType);
            report += QString("  Time Field: %1\n").arg(schema.timeField);
            report += QString("  Required Columns: %1\n").arg(schema.requiredColumns.join(", "));
            report += QString("  Unique Constraints: %1\n").arg(schema.uniqueConstraints.join(", "));
            report += "  ---\n";
        }

        // Display report in log
        append_log("📄 System Report Generated:");
        QStringList reportLines = report.split('\n');
        for (const QString& line : reportLines) {
            if (!line.trimmed().isEmpty()) {
                append_log("   " + line);
            }
        }

        // Optionally save to file
        QString reportFile = "D:/QtPrj/debugpvf_tool/reports/table_management_report_" +
                           QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".txt";
        QDir reportDir = QFileInfo(reportFile).dir();
        if (!reportDir.exists()) {
            reportDir.mkpath(".");
        }

        QFile file(reportFile);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << report;
            file.close();
            append_log("✅ Report saved to: " + reportFile);
        }

        log_test_step("generate_report", 5, 3, "report_generated",
                     "check_hisdbtables_dlg", "on_generate_report_btn_clicked", "report_file", reportFile);

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "check_hisdbtables_dlg",
                         "report_generated", "table_count", QString::number(tableNames.size()));
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Error in on_generate_report_btn_clicked:" << e.what();
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "check_hisdbtables_dlg",
                         "generate_report_exception", "error", e.what());
        }
        append_log("❌ Error generating report: " + QString(e.what()));
    }
}



// Modify the check_database_tables function to use mysqlchecker with complete workflow
bool check_hisdbtables_dlg::check_database_tables(const QString &table_type, const QString &table_names)
{
    try {
        append_log(QString("🚀 Starting complete workflow check for %1 tables").arg(table_type));
        append_log(QString("Target tables: %1").arg(table_names));
        logCheckOperation(table_type, "started", QString("Tables: %1").arg(table_names));

        // Initialize database connection and table checker
        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed");
            logCheckOperation(table_type, "failed", "Database connection failed");
            return false;
        }

        setupTableChecker();
        QStringList tables = table_names.split(",", QString::SkipEmptyParts);
        int checkedCount = 0;
        int totalCount = tables.size();
        bool overallSuccess = true;

        append_log(QString("📊 Processing %1 tables using SQL schema information").arg(totalCount));

        for (const QString &tableName : tables) {
            QString trimmedTable = tableName.trimmed();
            
            if (trimmedTable.isEmpty()) {
                continue;
            }

            append_log(QString("🔍 Checking table: %1").arg(trimmedTable));

            // Use mysqlchecker's complete workflow
            bool success = m_tableChecker->checkTableWithWorkflow(trimmedTable);
            
            if (success) {
                append_log(QString("✅ Table %1 check completed successfully").arg(trimmedTable));
                checkedCount++;
            } else {
                append_log(QString("❌ Table %1 check failed").arg(trimmedTable));
                overallSuccess = false;
            }

            // Emit progress signal

        }

        QString result = QString("Checked %1/%2 tables").arg(checkedCount).arg(totalCount);
        
        if (overallSuccess && checkedCount == totalCount) {
            append_log(QString("🎉 %1 tables check completed successfully - %2").arg(table_type, result));
            logCheckOperation(table_type, "success", result);
        } else if (checkedCount > 0) {
            append_log(QString("⚠️ %1 tables check completed with issues - %2").arg(table_type, result));
            logCheckOperation(table_type, "partial_success", result);
        } else {
            append_log(QString("❌ %1 tables check failed - %2").arg(table_type, result));
            logCheckOperation(table_type, "failed", result);
        }

        return overallSuccess;
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_database_tables:" << e.what();
        append_log(QString("❌ Error checking %1 tables: %2").arg(table_type, e.what()));
        logCheckOperation(table_type, "failed", QString("Error: %1").arg(e.what()));
        return false;
    }
}

// Enhance table existence check to use mysqlchecker
bool check_hisdbtables_dlg::check_table_existence(const QString &table_name)
{
    try {
        if (!m_tableChecker) {
            setupTableChecker();
        }
        
        if (!m_tableChecker) {
            append_log("❌ Table checker not available for existence check");
            return false;
        }

        bool exists = m_tableChecker->checkTableExistence(table_name);
        
        if (exists) {
            append_log(QString("✅ Table exists: %1").arg(table_name));
        } else {
            append_log(QString("❌ Table does not exist: %1").arg(table_name));
        }
        
        return exists;
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_table_existence:" << e.what();
        append_log(QString("❌ Error checking table existence for %1: %2").arg(table_name, e.what()));
        return false;
    }
}

// Enhance table structure validation to use mysqlchecker
bool check_hisdbtables_dlg::validate_table_structure(const QString &table_name)
{
    try {
        if (!m_tableChecker) {
            setupTableChecker();
        }
        
        if (!m_tableChecker) {
            append_log("❌ Table checker not available for structure validation");
            return false;
        }

        bool valid = m_tableChecker->validateTableStructure(table_name);
        
        if (valid) {
            append_log(QString("✅ Table structure valid: %1").arg(table_name));
        } else {
            append_log(QString("❌ Table structure invalid: %1").arg(table_name));
        }
        
        return valid;
    }
    catch (const std::exception& e) {
        qDebug() << "Error in validate_table_structure:" << e.what();
        append_log(QString("❌ Error validating table structure for %1: %2").arg(table_name, e.what()));
        return false;
    }
}

// Add new method to check tables using SQL schema information
void check_hisdbtables_dlg::check_tables_using_sql_schema(const QStringList& tableNames, const QString& moduleName)
{
    try {
        append_log(QString("🔧 Starting SQL schema-based check for %1: %2 tables").arg(moduleName).arg(tableNames.size()));
        
        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed for SQL schema check");
            return;
        }

        setupTableChecker();
        
        if (!m_tableChecker) {
            append_log("❌ Table checker not initialized for SQL schema check");
            return;
        }

        // Check if SQL schemas are loaded

        QStringList availableTables = m_schemaManager.getAllTableNames();
        
        if (availableTables.isEmpty()) {
            append_log("⚠️ No SQL schemas loaded. Please load SQL files first.");
            QMessageBox::warning(this, "SQL Schema Missing", 
                                "No table schemas loaded from SQL files. Please load SQL files first.");
            return;
        }

        append_log(QString("📚 Using %1 available SQL schemas").arg(availableTables.size()));

        int successCount = 0;
        int totalCount = tableNames.size();

        for (const QString& tableName : tableNames) {
            QString trimmedTable = tableName.trimmed();
            
            if (trimmedTable.isEmpty()) {
                continue;
            }

            append_log(QString("📋 Processing table using SQL schema: %1").arg(trimmedTable));

            // Check if schema exists for this table
            if (!m_schemaManager.hasSchema(trimmedTable)) {
                append_log(QString("⚠️ No SQL schema found for table: %1").arg(trimmedTable));
                
                // Try to find similar table in available schemas
                QString similarSchema;
                for (const QString& availableTable : availableTables) {
                    if (availableTable.contains(trimmedTable, Qt::CaseInsensitive) || 
                        trimmedTable.contains(availableTable, Qt::CaseInsensitive)) {
                        similarSchema = availableTable;
                        break;
                    }
                }
                
                if (!similarSchema.isEmpty()) {
                    append_log(QString("🔍 Using similar SQL schema: %1 for table: %2").arg(similarSchema).arg(trimmedTable));
                } else {
                    append_log(QString("❌ No suitable SQL schema found for table: %1").arg(trimmedTable));
                    continue;
                }
            }
          // Use the enhanced workflow with SQL schema
            bool success = m_tableChecker->checkTableWithWorkflow(trimmedTable);
            
            if (success) {
                successCount++;
                append_log(QString("✅ SQL schema check successful for: %1").arg(trimmedTable));
            } else {
                append_log(QString("❌ SQL schema check failed for: %1").arg(trimmedTable));
            }
        }

        append_log(QString("📊 SQL schema check completed for %1: %2/%3 tables successful")
                  .arg(moduleName).arg(successCount).arg(totalCount));
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_tables_using_sql_schema:" << e.what();
        append_log(QString("❌ Error in SQL schema check for %1: %2").arg(moduleName, e.what()));
    }
}





void check_hisdbtables_dlg::check_measure_module()
{
    try {
        append_log("🚀 Starting measure module table check with complete workflow");
        logCheckOperation("measure_module", "started");

        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed for measure module");
            return;
        }

        setupTableChecker();

        if (!m_tableChecker) {
            append_log("❌ Table checker not initialized for measure module");
            return;
        }

        // 从控件收集实采模块表名
        QStringList measureTables;

        // 功率测量表
        QString measurePowerTables = m_ui->measure_power_tables->text().trimmed();
        if (!measurePowerTables.isEmpty()) {
            measureTables.append(measurePowerTables.split(",", QString::SkipEmptyParts));
        } else {
            measureTables.append("measure_power");
            append_log("⚠️ 功率测量表控件为空，使用默认表名: measure_power");
        }

        // DJ测量表
        QString measureDjTables = m_ui->measure_dj_tables->text().trimmed();
        if (!measureDjTables.isEmpty()) {
            measureTables.append(measureDjTables.split(",", QString::SkipEmptyParts));
        } else {
            measureTables.append("measure_dj");
            append_log("⚠️ DJ测量表控件为空，使用默认表名: measure_dj");
        }

        // KJRL测量表
        QString measureKjrlTables = m_ui->measure_kjrl_tables->text().trimmed();
        if (!measureKjrlTables.isEmpty()) {
            measureTables.append(measureKjrlTables.split(",", QString::SkipEmptyParts));
        } else {
            measureTables.append("measure_kjrl");
            append_log("⚠️ KJRL测量表控件为空，使用默认表名: measure_kjrl");
        }

        // NBQZT测量表
        QString measureNbqztTables = m_ui->measure_nbqzt_tables->text().trimmed();
        if (!measureNbqztTables.isEmpty()) {
            measureTables.append(measureNbqztTables.split(",", QString::SkipEmptyParts));
        } else {
            measureTables.append("measure_nbqzt");
            append_log("⚠️ NBQZT测量表控件为空，使用默认表名: measure_nbqzt");
        }

        // 气象测量表
        QString measureWeatherTables = m_ui->measure_weather_tables->text().trimmed();
        if (!measureWeatherTables.isEmpty()) {
            measureTables.append(measureWeatherTables.split(",", QString::SkipEmptyParts));
        } else {
            measureTables.append("measure_weather");
            append_log("⚠️ 气象测量表控件为空，使用默认表名: measure_weather");
        }

        // 15分钟功率测量表
        QString measurePower15Tables = m_ui->measure_power_15_tables->text().trimmed();
        if (!measurePower15Tables.isEmpty()) {
            measureTables.append(measurePower15Tables.split(",", QString::SkipEmptyParts));
        } else {
            measureTables.append("measure_power_15");
            append_log("⚠️ 15分钟功率测量表控件为空，使用默认表名: measure_power_15");
        }

        // 清理表名（去除空格）
        for (int i = 0; i < measureTables.size(); i++) {
            measureTables[i] = measureTables[i].trimmed();
        }
        measureTables.removeAll(""); // 移除空字符串

        // === 新增：过滤表名，只保留m_schemaManager中存在的表 ===
        QStringList availableTables = m_schemaManager.getAllTableNames();
        QStringList filteredTables;
        QStringList missingTables;

        for (const QString& table : measureTables) {
            if (availableTables.contains(table)) {
                filteredTables.append(table);
            } else {
                missingTables.append(table);
            }
        }

        if (!missingTables.isEmpty()) {
            append_log("⚠️ 以下表在SQL schema中不存在，将被跳过: " + missingTables.join(", "));
        }

        append_log(QString("📊 实采模块总共需要检查 %1 个表，过滤后剩余 %2 个表").arg(measureTables.size()).arg(filteredTables.size()));
        append_log("📋 实采模块过滤后表列表: " + filteredTables.join(", "));

        if (filteredTables.isEmpty()) {
            append_log("❌ 实采模块没有找到需要检查的表（所有表在SQL schema中都不存在）");
            return;
        }
          bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
/*
        // 使用后台线程执行完整检查
        QtConcurrent::run([this, filteredTables]() {
            try {
                bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
                QMetaObject::invokeMethod(this, [this, success]() {
                    if (success) {
                        append_log("🎉 实采模块表检查完成！所有表检查成功");
                    } else {
                        append_log("⚠️ 实采模块表检查完成，有部分表检查失败");
                    }
                    logCheckOperation("measure_module", success ? "success" : "partial_success");
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Measure module check background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ 实采模块表检查失败: " + QString(e.what()));
                    logCheckOperation("measure_module", "failed", QString("Error: %1").arg(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/

        append_log("🔄 实采模块表检查已启动，正在后台执行完整工作流...");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_measure_module:" << e.what();
        append_log(QString("❌ 实采模块表检查失败: %1").arg(e.what()));
        logCheckOperation("measure_module", "failed", QString("Error: %1").arg(e.what()));
    }
}
void check_hisdbtables_dlg::check_power_module()
{
    try {
        append_log("🚀 Starting power module table check with complete workflow");
        logCheckOperation("power_module", "started");

        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed for power module");
            return;
        }

        setupTableChecker();

        if (!m_tableChecker) {
            append_log("❌ Table checker not initialized for power module");
            return;
        }

        // 从控件收集功率计算模块表名
        QStringList powerTables;

        // 计算参数表
        QString calParasTables = m_ui->cal_paras_tables->text().trimmed();
        if (!calParasTables.isEmpty()) {
            powerTables.append(calParasTables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append({"calpara", "fit1_weather", "fit2_power", "fit3_k3"});
            append_log("⚠️ 计算参数表控件为空，使用默认表名: calpara, fit1_weather, fit2_power, fit3_k3");
        }

        // 拟合1气象表
        QString fit1WeatherTables = m_ui->fit1_weather_tables->text().trimmed();
        if (!fit1WeatherTables.isEmpty()) {
            powerTables.append(fit1WeatherTables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append("fit1_weather");
            append_log("⚠️ 拟合1气象表控件为空，使用默认表名: fit1_weather");
        }

        // 拟合2功率表
        QString fit2PowerTables = m_ui->fit2_power_tables->text().trimmed();
        if (!fit2PowerTables.isEmpty()) {
            powerTables.append(fit2PowerTables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append("fit2_power");
            append_log("⚠️ 拟合2功率表控件为空，使用默认表名: fit2_power");
        }

        // 拟合3 K3表
        QString fit3K3Tables = m_ui->fit3_k3_tables->text().trimmed();
        if (!fit3K3Tables.isEmpty()) {
            powerTables.append(fit3K3Tables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append("fit3_k3");
            append_log("⚠️ 拟合3 K3表控件为空，使用默认表名: fit3_k3");
        }

        // 预测功率表
        QString forecastPowerTables = m_ui->forecast_power_tables->text().trimmed();
        if (!forecastPowerTables.isEmpty()) {
            powerTables.append(forecastPowerTables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append("forecast_power");
            append_log("⚠️ 预测功率表控件为空，使用默认表名: forecast_power");
        }

        // 超短期预测功率表
        QString forecastUltrashortTables = m_ui->forecast_ultrashortpower_tables->text().trimmed();
        if (!forecastUltrashortTables.isEmpty()) {
            powerTables.append(forecastUltrashortTables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append("forecast_ultrashortpower");
            append_log("⚠️ 超短期预测功率表控件为空，使用默认表名: forecast_ultrashortpower");
        }

        // 理论功率表
        QString theoryPowerTables = m_ui->theory_power_tables->text().trimmed();
        if (!theoryPowerTables.isEmpty()) {
            powerTables.append(theoryPowerTables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append("theory_power");
            append_log("⚠️ 理论功率表控件为空，使用默认表名: theory_power");
        }

        // 理论超短期功率表
        QString theoryUltrashortTables = m_ui->theory_ultrashortpower_tables->text().trimmed();
        if (!theoryUltrashortTables.isEmpty()) {
            powerTables.append(theoryUltrashortTables.split(",", QString::SkipEmptyParts));
        } else {
            powerTables.append("theory_ultrashortpower");
            append_log("⚠️ 理论超短期功率表控件为空，使用默认表名: theory_ultrashortpower");
        }

        // 清理表名（去除空格）
        for (int i = 0; i < powerTables.size(); i++) {
            powerTables[i] = powerTables[i].trimmed();
        }
        powerTables.removeAll(""); // 移除空字符串

        // === 新增：过滤表名，只保留m_schemaManager中存在的表 ===
        QStringList availableTables = m_schemaManager.getAllTableNames();
        QStringList filteredTables;
        QStringList missingTables;

        for (const QString& table : powerTables) {
            if (availableTables.contains(table)) {
                filteredTables.append(table);
            } else {
                missingTables.append(table);
            }
        }

        if (!missingTables.isEmpty()) {
            append_log("⚠️ 以下表在SQL schema中不存在，将被跳过: " + missingTables.join(", "));
        }

        append_log(QString("📊 功率计算模块总共需要检查 %1 个表，过滤后剩余 %2 个表").arg(powerTables.size()).arg(filteredTables.size()));
        append_log("📋 功率计算模块过滤后表列表: " + filteredTables.join(", "));

        if (filteredTables.isEmpty()) {
            append_log("❌ 功率计算模块没有找到需要检查的表（所有表在SQL schema中都不存在）");
            return;
        }
  bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
        // 使用后台线程执行完整检查
       /* QtConcurrent::run([this, filteredTables]() {
            try {
                bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
                QMetaObject::invokeMethod(this, [this, success]() {
                    if (success) {
                        append_log("🎉 功率计算模块表检查完成！所有表检查成功");
                    } else {
                        append_log("⚠️ 功率计算模块表检查完成，有部分表检查失败");
                    }
                    logCheckOperation("power_module", success ? "success" : "partial_success");
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Power module check background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ 功率计算模块表检查失败: " + QString(e.what()));
                    logCheckOperation("power_module", "failed", QString("Error: %1").arg(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/

        append_log("🔄 功率计算模块表检查已启动，正在后台执行完整工作流...");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_power_module:" << e.what();
        append_log(QString("❌ 功率计算模块表检查失败: %1").arg(e.what()));
        logCheckOperation("power_module", "failed", QString("Error: %1").arg(e.what()));
    }
}
void check_hisdbtables_dlg::check_evaluate_module()
{
    try {
        append_log("🚀 Starting evaluate module table check with complete workflow");
        logCheckOperation("evaluate_module", "started");

        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed for evaluate module");
            return;
        }

        setupTableChecker();

        if (!m_tableChecker) {
            append_log("❌ Table checker not initialized for evaluate module");
            return;
        }

        // 从控件收集评估模块表名
        QStringList evaluateTables;

        // 评估功率表
        QString evaluatePowerTables = m_ui->evaluate_power_tables->text().trimmed();
        if (!evaluatePowerTables.isEmpty()) {
            evaluateTables.append(evaluatePowerTables.split(",", QString::SkipEmptyParts));
        } else {
            evaluateTables.append("evaluate_power");
            append_log("⚠️ 评估功率表控件为空，使用默认表名: evaluate_power");
        }

        // 评估气象表
        QString evaluateWeatherTables = m_ui->evaluate_weather_tables->text().trimmed();
        if (!evaluateWeatherTables.isEmpty()) {
            evaluateTables.append(evaluateWeatherTables.split(",", QString::SkipEmptyParts));
        } else {
            evaluateTables.append("evaluate_weather");
            append_log("⚠️ 评估气象表控件为空，使用默认表名: evaluate_weather");
        }

        // 清理表名（去除空格）
        for (int i = 0; i < evaluateTables.size(); i++) {
            evaluateTables[i] = evaluateTables[i].trimmed();
        }
        evaluateTables.removeAll(""); // 移除空字符串

        // === 新增：过滤表名，只保留m_schemaManager中存在的表 ===
        QStringList availableTables = m_schemaManager.getAllTableNames();
        QStringList filteredTables;
        QStringList missingTables;

        for (const QString& table : evaluateTables) {
            if (availableTables.contains(table)) {
                filteredTables.append(table);
            } else {
                missingTables.append(table);
            }
        }

        if (!missingTables.isEmpty()) {
            append_log("⚠️ 以下表在SQL schema中不存在，将被跳过: " + missingTables.join(", "));
        }

        append_log(QString("📊 评估模块总共需要检查 %1 个表，过滤后剩余 %2 个表").arg(evaluateTables.size()).arg(filteredTables.size()));
        append_log("📋 评估模块过滤后表列表: " + filteredTables.join(", "));

        if (filteredTables.isEmpty()) {
            append_log("❌ 评估模块没有找到需要检查的表（所有表在SQL schema中都不存在）");
            return;
        }
          bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);

        // 使用后台线程执行完整检查
       /* QtConcurrent::run([this, filteredTables]() {
            try {
                bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
                QMetaObject::invokeMethod(this, [this, success]() {
                    if (success) {
                        append_log("🎉 评估模块表检查完成！所有表检查成功");
                    } else {
                        append_log("⚠️ 评估模块表检查完成，有部分表检查失败");
                    }
                    logCheckOperation("evaluate_module", success ? "success" : "partial_success");
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Evaluate module check background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ 评估模块表检查失败: " + QString(e.what()));
                    logCheckOperation("evaluate_module", "failed", QString("Error: %1").arg(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/

        append_log("🔄 评估模块表检查已启动，正在后台执行完整工作流...");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_evaluate_module:" << e.what();
        append_log(QString("❌ 评估模块表检查失败: %1").arg(e.what()));
        logCheckOperation("evaluate_module", "failed", QString("Error: %1").arg(e.what()));
    }
}
void check_hisdbtables_dlg::check_simulation_tables()
{
    try {
        append_log("🚀 Starting simulation tables check with complete workflow");
        logCheckOperation("simulation_module", "started");

        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed for simulation tables");
            return;
        }

        setupTableChecker();

        if (!m_tableChecker) {
            append_log("❌ Table checker not initialized for simulation tables");
            return;
        }

        // 从控件收集simulation表名
        QStringList simulationTables;

        // 模拟表
        QString simulationTableText = m_ui->simulation_tables->text().trimmed();
        if (!simulationTableText.isEmpty()) {
            simulationTables.append(simulationTableText.split(",", QString::SkipEmptyParts));
        } else {
            simulationTables.append("simulation");
            append_log("⚠️ 模拟表控件为空，使用默认表名: simulation");
        }

        // 如果控件中没有以simulation开头的表，自动添加一些常见的simulation表
        bool hasSimulationTable = false;
        for (const QString& table : simulationTables) {
            if (table.startsWith("simulation", Qt::CaseInsensitive)) {
                hasSimulationTable = true;
                break;
            }
        }

        if (!hasSimulationTable) {
            simulationTables.append({"simulation_data", "simulation_results", "simulation_params"});
            append_log("⚠️ 没有找到以simulation开头的表，自动添加: simulation_data, simulation_results, simulation_params");
        }

        // 清理表名（去除空格）
        for (int i = 0; i < simulationTables.size(); i++) {
            simulationTables[i] = simulationTables[i].trimmed();
        }
        simulationTables.removeAll(""); // 移除空字符串

        // === 新增：过滤表名，只保留m_schemaManager中存在的表 ===
        QStringList availableTables = m_schemaManager.getAllTableNames();
        QStringList filteredTables;
        QStringList missingTables;

        for (const QString& table : simulationTables) {
            if (availableTables.contains(table)) {
                filteredTables.append(table);
            } else {
                missingTables.append(table);
            }
        }

        if (!missingTables.isEmpty()) {
            append_log("⚠️ 以下表在SQL schema中不存在，将被跳过: " + missingTables.join(", "));
        }

        append_log(QString("📊 simulation类表总共需要检查 %1 个表，过滤后剩余 %2 个表").arg(simulationTables.size()).arg(filteredTables.size()));
        append_log("📋 simulation类表过滤后表列表: " + filteredTables.join(", "));

        if (filteredTables.isEmpty()) {
            append_log("❌ 没有找到需要检查的simulation类表（所有表在SQL schema中都不存在）");
            return;
        }
     bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
        // 使用后台线程执行完整检查
     /*   QtConcurrent::run([this, filteredTables]() {
            try {
                bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
                QMetaObject::invokeMethod(this, [this, success]() {
                    if (success) {
                        append_log("🎉 simulation类表检查完成！所有表检查成功");
                    } else {
                        append_log("⚠️ simulation类表检查完成，有部分表检查失败");
                    }
                    logCheckOperation("simulation_module", success ? "success" : "partial_success");
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Simulation tables check background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ simulation类表检查失败: " + QString(e.what()));
                    logCheckOperation("simulation_module", "failed", QString("Error: %1").arg(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/

        append_log("🔄 simulation类表检查已启动，正在后台执行完整工作流...");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_simulation_tables:" << e.what();
        append_log(QString("❌ simulation类表检查失败: %1").arg(e.what()));
        logCheckOperation("simulation_module", "failed", QString("Error: %1").arg(e.what()));
    }
}
void check_hisdbtables_dlg::check_attr_tables()
{
    try {
        append_log("🚀 Starting attr tables check with complete workflow");
        logCheckOperation("attr_module", "started");

        if (!initializeDatabaseConnection()) {
            append_log("❌ Database connection failed for attr tables");
            return;
        }

        setupTableChecker();

        if (!m_tableChecker) {
            append_log("❌ Table checker not initialized for attr tables");
            return;
        }

        // 从控件收集attr表名
        QStringList attrTables;

        // 属性表
        QString attrTableText = m_ui->attr_tables->text().trimmed();
        if (!attrTableText.isEmpty()) {
            attrTables.append(attrTableText.split(",", QString::SkipEmptyParts));
        } else {
            attrTables.append("attr");
            append_log("⚠️ 属性表控件为空，使用默认表名: attr");
        }

        // 如果控件中没有以attr开头的表，自动添加一些常见的attr表
        bool hasAttrTable = false;
        for (const QString& table : attrTables) {
            if (table.startsWith("attr", Qt::CaseInsensitive)) {
                hasAttrTable = true;
                break;
            }
        }

        if (!hasAttrTable) {
            attrTables.append({"attr_trace1_weahter", "attr_trace2_power", "attr_trace3_final","attr_input_forecast_power", "attr_input_forecast_weather", "attr_input_measure_weather","attr_input_measure_power"});
            append_log("⚠️ 没有找到以attr开头的表，自动添加: attr_trace1_weahter, attr_trace2_power, attr_trace3_final,attr_input_forecast_power, attr_input_forecast_weather, attr_input_measure_weather,attr_input_measure_power");
        }

        // 清理表名（去除空格）
        for (int i = 0; i < attrTables.size(); i++) {
            attrTables[i] = attrTables[i].trimmed();
        }
        attrTables.removeAll(""); // 移除空字符串

        // === 新增：过滤表名，只保留m_schemaManager中存在的表 ===
        QStringList availableTables = m_schemaManager.getAllTableNames();
        QStringList filteredTables;
        QStringList missingTables;

        for (const QString& table : attrTables) {
            if (availableTables.contains(table)) {
                filteredTables.append(table);
            } else {
                missingTables.append(table);
            }
        }

        if (!missingTables.isEmpty()) {
            append_log("⚠️ 以下表在SQL schema中不存在，将被跳过: " + missingTables.join(", "));
        }

        append_log(QString("📊 attr类表总共需要检查 %1 个表，过滤后剩余 %2 个表").arg(attrTables.size()).arg(filteredTables.size()));
        append_log("📋 attr类表过滤后表列表: " + filteredTables.join(", "));

        if (filteredTables.isEmpty()) {
            append_log("❌ 没有找到需要检查的attr类表（所有表在SQL schema中都不存在）");
            return;
        }
 bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
        // 使用后台线程执行完整检查
     /*   QtConcurrent::run([this, filteredTables]() {
            try {
                bool success = m_tableChecker->checkTablesWithWorkflow(filteredTables);
                QMetaObject::invokeMethod(this, [this, success]() {
                    if (success) {
                        append_log("🎉 attr类表检查完成！所有表检查成功");
                    } else {
                        append_log("⚠️ attr类表检查完成，有部分表检查失败");
                    }
                    logCheckOperation("attr_module", success ? "success" : "partial_success");
                }, Qt::QueuedConnection);
            }
            catch (const std::exception& e) {
                qDebug() << "Attr tables check background exception:" << e.what();
                QMetaObject::invokeMethod(this, [this, e]() {
                    append_log("❌ attr类表检查失败: " + QString(e.what()));
                    logCheckOperation("attr_module", "failed", QString("Error: %1").arg(e.what()));
                }, Qt::QueuedConnection);
            }
        });*/

        append_log("🔄 attr类表检查已启动，正在后台执行完整工作流...");
    }
    catch (const std::exception& e) {
        qDebug() << "Error in check_attr_tables:" << e.what();
        append_log(QString("❌ attr类表检查失败: %1").arg(e.what()));
        logCheckOperation("attr_module", "failed", QString("Error: %1").arg(e.what()));
    }
}


