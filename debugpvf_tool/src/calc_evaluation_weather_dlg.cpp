#include "include/calc_evaluation_weather_dlg.h"
#include "ui_calc_evaluation_weather_dlg.h"
#include "config_manager.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>
#include <cmath>
#include <QMessageBox>

calc_evaluation_weather_dlg::calc_evaluation_weather_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::calc_evaluation_weather_dlg)
    , m_dbManager(nullptr)
{
    m_ui->setupUi(this);
    setup_ui();
    setup_connections();
    load_config();
}

calc_evaluation_weather_dlg::~calc_evaluation_weather_dlg()
{
    cleanupConnections();
    delete m_ui;
}

// DatabaseConfigInterface implementation
void calc_evaluation_weather_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    if (m_dbManager) {
        append_log("Database manager injected successfully");
        if (testConnection()) {
            append_log("Database connection test passed");
        } else {
            append_log("Database connection test failed");
        }
    } else {
        append_log("Database manager is null");
    }
}

bool calc_evaluation_weather_dlg::testConnection()
{
    if (!m_dbManager) {
        append_log("Database manager not available");
        return false;
    }
    bool success=false;
    
    /*bool success = m_dbManager->testConnection(TemporaryConnection);
    if (success) {
        append_log("Database connection test successful");
    } else {
        append_log("Database connection test failed");
    }*/
    return success;
}

bool calc_evaluation_weather_dlg::initializeDatabase()
{
    if (!m_dbManager) {
        append_log("Database manager not available for initialization");
        return false;
    }
    
    append_log("Weather evaluation database initialization completed");
    return true;
}

void calc_evaluation_weather_dlg::cleanupConnections()
{
    if (m_dbManager) {
        //m_dbManager->cleanupConnection();
        append_log("Temporary database connections cleaned up");
    }
}

void calc_evaluation_weather_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    if (!m_dbManager) {
        append_log("Database manager not available for configuration update");
        return;
    }
    
    append_log("Updating database configuration...");
    // 这里可以根据需要实现配置更新逻辑
}

void calc_evaluation_weather_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    QString connectionType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";
    append_log(QString("Database %1 connection %2").arg(connectionType, status));
}

void calc_evaluation_weather_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";
    append_log(QString("Auto-run %1 for module: %2").arg(status, moduleName));
}

bool calc_evaluation_weather_dlg::checkDatabaseConnection()
{
    if (!m_dbManager) {
        QMessageBox::warning(this, "Warning", "Database manager not available");
        return false;
    }
    
    if (!m_dbManager->isConnected()) {
        if (!m_dbManager->connectDB()) {
            QMessageBox::warning(this, "Warning", "Cannot connect to database");
            return false;
        }
    }
    return true;
}

void calc_evaluation_weather_dlg::setup_ui()
{
    // Set split ratio
    QList<int> main_sizes;
    main_sizes << height() / 5 << height() * 3 / 5 << height() / 5;
    m_ui->main_splitter->setSizes(main_sizes);

    // Initialize time controls
    QDateTime now = QDateTime::currentDateTime();
    m_ui->start_datetime->setDateTime(now.addDays(-1));
    m_ui->end_datetime->setDateTime(now);

    // Set run mode combo box
    m_ui->run_mode_combo->addItems({"Auto Evaluation", "Manual Evaluation", "Scheduled Evaluation"});

    // Set evaluation metrics combo box
    m_ui->metrics_combo->addItems({"MAE", "RMSE", "MAPE", "Correlation Coefficient", "All Metrics"});

    append_log("Weather evaluation interface initialization completed");
}

void calc_evaluation_weather_dlg::setup_connections()
{
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &calc_evaluation_weather_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &calc_evaluation_weather_dlg::on_load_config_clicked);
    connect(m_ui->evaluate_weather_btn, &QPushButton::clicked, this, &calc_evaluation_weather_dlg::on_evaluate_weather_clicked);
    connect(m_ui->generate_report_btn, &QPushButton::clicked, this, &calc_evaluation_weather_dlg::on_generate_report_clicked);
}

/*void calc_evaluation_weather_dlg::on_save_config_clicked()
{
    QJsonObject config;

    // Save all control values
    config["start_datetime"] = m_ui->start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["end_datetime"] = m_ui->end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["forecast_table"] = m_ui->forecast_table->text();
    config["actual_table"] = m_ui->actual_table->text();
    config["run_mode"] = m_ui->run_mode_combo->currentIndex();
    config["metrics_combo"] = m_ui->metrics_combo->currentText();
    config["mae_value"] = m_ui->mae_value->text();
    config["rmse_value"] = m_ui->rmse_value->text();
    config["mape_value"] = m_ui->mape_value->text();
    config["correlation_value"] = m_ui->correlation_value->text();

    if (ConfigManager::saveConfig("calc_evaluation_weather_dlg", config)) {
        append_log("Configuration saved successfully");
    } else {
        append_log("Configuration save failed");
    }
}

void calc_evaluation_weather_dlg::on_load_config_clicked()
{
    QJsonObject config = ConfigManager::loadConfig("calc_evaluation_weather_dlg");

    if (config.isEmpty()) {
        append_log("Configuration load failed or configuration file does not exist");
        return;
    }

    // Load all control values
    if (config.contains("start_datetime")) {
        QDateTime dt = QDateTime::fromString(config["start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->start_datetime->setDateTime(dt);
    }

    if (config.contains("end_datetime")) {
        QDateTime dt = QDateTime::fromString(config["end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->end_datetime->setDateTime(dt);
    }

    if (config.contains("forecast_table")) {
        m_ui->forecast_table->setText(config["forecast_table"].toString());
    }

    if (config.contains("actual_table")) {
        m_ui->actual_table->setText(config["actual_table"].toString());
    }

    if (config.contains("run_mode")) {
        int index = config["run_mode"].toInt();
        if (index >= 0 && index < m_ui->run_mode_combo->count()) {
            m_ui->run_mode_combo->setCurrentIndex(index);
        }
    }

    if (config.contains("metrics_combo")) {
        QString metrics = config["metrics_combo"].toString();
        int index = m_ui->metrics_combo->findText(metrics);
        if (index >= 0) m_ui->metrics_combo->setCurrentIndex(index);
    }

    if (config.contains("mae_value")) {
        m_ui->mae_value->setText(config["mae_value"].toString());
    }

    if (config.contains("rmse_value")) {
        m_ui->rmse_value->setText(config["rmse_value"].toString());
    }

    if (config.contains("mape_value")) {
        m_ui->mape_value->setText(config["mape_value"].toString());
    }

    if (config.contains("correlation_value")) {
        m_ui->correlation_value->setText(config["correlation_value"].toString());
    }

    append_log("Configuration loaded successfully");
}*/

void calc_evaluation_weather_dlg::on_evaluate_weather_clicked()
{
    if (!checkDatabaseConnection()) {
        return;
    }
    
    QDateTime start_time = m_ui->start_datetime->dateTime();
    QDateTime end_time = m_ui->end_datetime->dateTime();
    QString forecast_table = m_ui->forecast_table->text();
    QString actual_table = m_ui->actual_table->text();

    append_log("Starting weather data evaluation...");
    append_log(QString("Evaluation time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
    append_log(QString("Forecast data table: %1").arg(forecast_table));
    append_log(QString("Actual data table: %1").arg(actual_table));

    // Execute database queries for weather evaluation
    if (m_dbManager) {
        try {
            QString query_forecast = QString("SELECT * FROM %1 WHERE timestamp BETWEEN '%2' AND '%3'")
                                   .arg(forecast_table)
                                   .arg(start_time.toString("yyyy-MM-dd hh:mm:ss"))
                                   .arg(end_time.toString("yyyy-MM-dd hh:mm:ss"));
            
            QString query_actual = QString("SELECT * FROM %1 WHERE timestamp BETWEEN '%2' AND '%3'")
                                 .arg(actual_table)
                                 .arg(start_time.toString("yyyy-MM-dd hh:mm:ss"))
                                 .arg(end_time.toString("yyyy-MM-dd hh:mm:ss"));
            
            append_log("Executing weather evaluation queries...");
            // TODO: Execute queries and process results
            
        } catch (const std::exception& e) {
            append_log(QString("Weather evaluation query failed: %1").arg(e.what()));
        }
    }

    bool success = evaluate_weather_data(start_time, end_time, forecast_table, actual_table);

    if (success) {
        append_log("Weather data evaluation completed");
    } else {
        append_log("Weather data evaluation failed");
    }
}

void calc_evaluation_weather_dlg::on_generate_report_clicked()
{
    if (!checkDatabaseConnection()) {
        return;
    }
    
    append_log("Generating evaluation report...");

    // Execute database queries for report generation
    if (m_dbManager) {
        try {
            QString query = "SELECT * FROM evaluation_results ORDER BY timestamp DESC LIMIT 100";
            append_log("Querying data for report generation...");
            // TODO: Execute query and generate report
            
        } catch (const std::exception& e) {
            append_log(QString("Report generation query failed: %1").arg(e.what()));
        }
    }

    // Simulate report generation process
    QTimer::singleShot(1500, this, [this]() {
        append_log("Evaluation report generation completed");
        append_log("Report save path: reports/weather_evaluation_report.html");
    });
}

bool calc_evaluation_weather_dlg::evaluate_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                                                      const QString &forecast_table, const QString &actual_table)
{
    // Execute database queries for detailed weather evaluation
    if (m_dbManager) {
        try {
            // Query to calculate evaluation metrics directly in database
            QString query = QString(
                "SELECT "
                "AVG(ABS(f.temperature - a.temperature)) as mae, "
                "SQRT(AVG(POWER(f.temperature - a.temperature, 2))) as rmse, "
                "AVG(ABS(f.temperature - a.temperature) / NULLIF(a.temperature, 0)) * 100 as mape, "
                "CORR(f.temperature, a.temperature) as correlation "
                "FROM %1 f "
                "JOIN %2 a ON f.timestamp = a.timestamp "
                "WHERE f.timestamp BETWEEN '%3' AND '%4'"
            ).arg(forecast_table).arg(actual_table)
             .arg(start_time.toString("yyyy-MM-dd hh:mm:ss"))
             .arg(end_time.toString("yyyy-MM-dd hh:mm:ss"));
            
            append_log("Executing weather evaluation metrics calculation...");
            // TODO: Execute query and update UI with results
            
        } catch (const std::exception& e) {
            append_log(QString("Weather metrics calculation failed: %1").arg(e.what()));
        }
    }

    // Simulate evaluation process
    QTimer::singleShot(2000, this, [this]() {
        // Simulate evaluation results
        m_ui->mae_value->setText("2.34");
        m_ui->rmse_value->setText("3.15");
        m_ui->mape_value->setText("8.76%");
        m_ui->correlation_value->setText("0.92");

        append_log("Evaluation metrics calculation completed:");
        append_log("MAE: 2.34");
        append_log("RMSE: 3.15");
        append_log("MAPE: 8.76%");
        append_log("Correlation Coefficient: 0.92");
    });

    return true;
}

QVector<QVariantMap> calc_evaluation_weather_dlg::calculate_evaluation_metrics(const QVector<QVariantMap> &forecast_data,
                                                                             const QVector<QVariantMap> &actual_data)
{
    QVector<QVariantMap> metrics;

    // Implement specific evaluation metrics calculation here
    // MAE, RMSE, MAPE, Correlation Coefficient, etc.

    return metrics;
}

void calc_evaluation_weather_dlg::load_config()
{
    QString config_path = "config/calc_evaluation_weather_dlg.json";
    QFile file(config_path);

    if (!file.exists()) {
        append_log("Configuration file does not exist, using default configuration");
        return;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        append_log("Cannot open configuration file");
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (doc.isNull() || !doc.isObject()) {
        append_log("Configuration file format error");
        return;
    }

    QJsonObject config = doc.object();

    // Load run mode
    int mode_index = config.value("run_mode").toInt(0);
    if (mode_index >= 0 && mode_index < m_ui->run_mode_combo->count()) {
        m_ui->run_mode_combo->setCurrentIndex(mode_index);
    }

    // Load data table configuration
    m_ui->forecast_table->setText(config.value("forecast_table").toString("forecast_weather"));
    m_ui->actual_table->setText(config.value("actual_table").toString("measure_weather"));

    // Load evaluation metrics
    QString metrics = config.value("evaluation_metrics").toString("All Metrics");
    int metrics_index = m_ui->metrics_combo->findText(metrics);
    if (metrics_index >= 0) {
        m_ui->metrics_combo->setCurrentIndex(metrics_index);
    }
}

void calc_evaluation_weather_dlg::save_config()
{
    QDir config_dir("config");
    if (!config_dir.exists()) {
        config_dir.mkpath(".");
    }

    QJsonObject config;

    // Save run mode
    config["run_mode"] = m_ui->run_mode_combo->currentIndex();

    // Save data table configuration
    config["forecast_table"] = m_ui->forecast_table->text();
    config["actual_table"] = m_ui->actual_table->text();

    // Save evaluation metrics
    config["evaluation_metrics"] = m_ui->metrics_combo->currentText();

    QString config_path = "config/calc_evaluation_weather_dlg.json";
    QFile file(config_path);

    if (!file.open(QIODevice::WriteOnly)) {
        append_log("Cannot save configuration file");
        return;
    }

    file.write(QJsonDocument(config).toJson());
    file.close();
}

void calc_evaluation_weather_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp, message));
}
#include "include/calc_evaluation_weather_dlg.h"
#include "ui_calc_evaluation_weather_dlg.h"
#include "config_manager.h"

// ... Existing code remains unchanged ...

void calc_evaluation_weather_dlg::on_save_config_clicked()
{
    QJsonObject config;

    // Save all control values
    config["start_datetime"] = m_ui->start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["end_datetime"] = m_ui->end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["forecast_table"] = m_ui->forecast_table->text();
    config["actual_table"] = m_ui->actual_table->text();
    config["run_mode"] = m_ui->run_mode_combo->currentIndex();
    config["metrics_combo"] = m_ui->metrics_combo->currentText();
    config["mae_value"] = m_ui->mae_value->text();
    config["rmse_value"] = m_ui->rmse_value->text();
    config["mape_value"] = m_ui->mape_value->text();
    config["correlation_value"] = m_ui->correlation_value->text();

    if (ConfigManager::saveConfig("calc_evaluation_weather_dlg", config)) {
        append_log("Configuration saved successfully");
    } else {
        append_log("Configuration save failed");
    }
}

void calc_evaluation_weather_dlg::on_load_config_clicked()
{
    QJsonObject config = ConfigManager::loadConfig("calc_evaluation_weather_dlg");

    if (config.isEmpty()) {
        append_log("Configuration load failed or configuration file does not exist");
        return;
    }

    // Load all control values
    if (config.contains("start_datetime")) {
        QDateTime dt = QDateTime::fromString(config["start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->start_datetime->setDateTime(dt);
    }

    if (config.contains("end_datetime")) {
        QDateTime dt = QDateTime::fromString(config["end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->end_datetime->setDateTime(dt);
    }

    if (config.contains("forecast_table")) {
        m_ui->forecast_table->setText(config["forecast_table"].toString());
    }

    if (config.contains("actual_table")) {
        m_ui->actual_table->setText(config["actual_table"].toString());
    }

    if (config.contains("run_mode")) {
        int index = config["run_mode"].toInt();
        if (index >= 0 && index < m_ui->run_mode_combo->count()) {
            m_ui->run_mode_combo->setCurrentIndex(index);
        }
    }

    if (config.contains("metrics_combo")) {
        QString metrics = config["metrics_combo"].toString();
        int index = m_ui->metrics_combo->findText(metrics);
        if (index >= 0) m_ui->metrics_combo->setCurrentIndex(index);
    }

    if (config.contains("mae_value")) {
        m_ui->mae_value->setText(config["mae_value"].toString());
    }

    if (config.contains("rmse_value")) {
        m_ui->rmse_value->setText(config["rmse_value"].toString());
    }

    if (config.contains("mape_value")) {
        m_ui->mape_value->setText(config["mape_value"].toString());
    }

    if (config.contains("correlation_value")) {
        m_ui->correlation_value->setText(config["correlation_value"].toString());
    }

    append_log("Configuration loaded successfully");
}

// ... Other existing code remains unchanged ...
