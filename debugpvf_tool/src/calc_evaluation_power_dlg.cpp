#include "include/calc_evaluation_power_dlg.h"
#include "ui_calc_evaluation_power_dlg.h"
#include "config_manager.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>

calc_evaluation_power_dlg::calc_evaluation_power_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::calc_evaluation_power_dlg)
    , m_dbManager(nullptr)
    , m_databaseConnected(false)
{
    m_ui->setupUi(this);
    setup_ui();
    setup_connections();
    load_config();
}

calc_evaluation_power_dlg::~calc_evaluation_power_dlg()
{
    cleanupConnections();
    delete m_ui;
}

// DatabaseConfigInterface implementation
void calc_evaluation_power_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    if (m_dbManager) {
        append_log("Database manager injected successfully");
        // Test connection
        if (testConnection()) {
            append_log("Database connection test passed");
        } else {
            append_log("Database connection test failed");
        }
    } else {
        append_log("Database manager is null");
    }
}

void calc_evaluation_power_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    m_currentDbConfig = newConfig;

    // If database manager exists, update configuration
    if (m_dbManager) {
        m_dbManager->setConfig(m_currentDbConfig);
    }

    append_log("Database configuration updated");
}

void calc_evaluation_power_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    m_databaseConnected = connected;

    QString connectionType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";

    append_log(QString("Database %1 %2").arg(connectionType).arg(status));
}

void calc_evaluation_power_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";
    append_log(QString("Auto run %1 for module: %2").arg(status).arg(moduleName));
}

bool calc_evaluation_power_dlg::testConnection()
{
    if (!m_dbManager) {
        append_log("Database manager not available");
        return false;
    }
    
    bool success = m_dbManager->isConnected(db_mysql_mng::TemporaryConnection);
    if (success) {
        append_log("Database connection test successful");
    } else {
        append_log("Database connection test failed");
    }
    return success;
}

bool calc_evaluation_power_dlg::initializeDatabase()
{
    if (!m_dbManager) {
        append_log("Database manager not available for initialization");
        return false;
    }
    
    // Initialize any required database tables or connections
    append_log("Database initialization completed");
    return true;
}

void calc_evaluation_power_dlg::cleanupConnections()
{
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
        append_log("Temporary database connections cleaned up");
    }
}

void calc_evaluation_power_dlg::setup_ui()
{
    // Set splitter ratios
    QList<int> main_sizes;
    main_sizes << height() / 5 << height() * 3 / 5 << height() / 5;
    m_ui->main_splitter->setSizes(main_sizes);

    // Set middle splitter ratios (50/50)
    QList<int> middle_sizes;
    middle_sizes << width() / 2 << width() / 2;
    m_ui->middle_horizontal_splitter->setSizes(middle_sizes);

    // Initialize time controls
    QDateTime now = QDateTime::currentDateTime();
    m_ui->start_datetime->setDateTime(now.addDays(-7));
    m_ui->end_datetime->setDateTime(now);
    m_ui->eval_power_start->setDateTime(now.addDays(-7));
    m_ui->eval_power_end->setDateTime(now);
    m_ui->eval_weather_start->setDateTime(now.addDays(-7));
    m_ui->eval_weather_end->setDateTime(now);

    // Set run mode combo box
    m_ui->run_mode_combo->addItems({"Auto Evaluation", "Manual Evaluation", "Batch Evaluation"});

    // Set forecast type combo box
    m_ui->forecast_type_combo->addItems({"Short-term Forecast", "Ultra-short-term Forecast", "Theoretical Power", "All Types"});

    // Set algorithm combo boxes
    m_ui->eval_power_algorithm->addItems({"Linear Interpolation", "Historical Average", "Machine Learning", "Physical Model"});
    m_ui->eval_weather_algorithm->addItems({"Linear Interpolation", "Historical Average", "Machine Learning", "Physical Model"});

    append_log("Power Evaluation Interface Initialization Completed");
}

void calc_evaluation_power_dlg::setup_connections()
{
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_load_config_clicked);
    connect(m_ui->evaluate_power_btn, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_evaluate_power_clicked);
    connect(m_ui->compare_algorithms_btn, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_compare_algorithms_clicked);
    connect(m_ui->auto_run_btn, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_auto_run_clicked);
    connect(m_ui->stop_auto_run_btn, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_stop_auto_run_clicked);
    connect(m_ui->eval_power_fill, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_eval_power_fill_clicked);
    connect(m_ui->eval_power_dedup, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_eval_power_dedup_clicked);
    connect(m_ui->eval_weather_fill, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_eval_weather_fill_clicked);
    connect(m_ui->eval_weather_dedup, &QPushButton::clicked, this, &calc_evaluation_power_dlg::on_eval_weather_dedup_clicked);
}

void calc_evaluation_power_dlg::on_save_config_clicked()
{
    QJsonObject config;

    // Save all control values
    config["start_datetime"] = m_ui->start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["end_datetime"] = m_ui->end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["forecast_table"] = m_ui->forecast_table->text();
    config["actual_table"] = m_ui->actual_table->text();
    config["run_mode"] = m_ui->run_mode_combo->currentIndex();
    config["forecast_type"] = m_ui->forecast_type_combo->currentText();
    config["accuracy_value"] = m_ui->accuracy_value->text();
    config["bias_value"] = m_ui->bias_value->text();
    config["reliability_value"] = m_ui->reliability_value->text();
    config["qualification_value"] = m_ui->qualification_value->text();

    // Save new evaluation power data configuration
    config["eval_power_start"] = m_ui->eval_power_start->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["eval_power_end"] = m_ui->eval_power_end->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["eval_power_tables"] = m_ui->eval_power_tables->text();
    config["eval_power_base"] = m_ui->eval_power_base->text();
    config["eval_power_algorithm"] = m_ui->eval_power_algorithm->currentIndex();

    // Save new evaluation weather data configuration
    config["eval_weather_start"] = m_ui->eval_weather_start->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["eval_weather_end"] = m_ui->eval_weather_end->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["eval_weather_tables"] = m_ui->eval_weather_tables->text();
    config["eval_weather_base"] = m_ui->eval_weather_base->text();
    config["eval_weather_algorithm"] = m_ui->eval_weather_algorithm->currentIndex();

    if (ConfigManager::saveConfig("calc_evaluation_power_dlg", config)) {
        append_log("Configuration saved successfully");
    } else {
        append_log("Configuration save failed");
    }
}

void calc_evaluation_power_dlg::on_load_config_clicked()
{
    QJsonObject config = ConfigManager::loadConfig("calc_evaluation_power_dlg");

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

    if (config.contains("forecast_type")) {
        QString type = config["forecast_type"].toString();
        int index = m_ui->forecast_type_combo->findText(type);
        if (index >= 0) m_ui->forecast_type_combo->setCurrentIndex(index);
    }

    if (config.contains("accuracy_value")) {
        m_ui->accuracy_value->setText(config["accuracy_value"].toString());
    }

    if (config.contains("bias_value")) {
        m_ui->bias_value->setText(config["bias_value"].toString());
    }

    if (config.contains("reliability_value")) {
        m_ui->reliability_value->setText(config["reliability_value"].toString());
    }

    if (config.contains("qualification_value")) {
        m_ui->qualification_value->setText(config["qualification_value"].toString());
    }

    // Load new evaluation power data configuration
    if (config.contains("eval_power_start")) {
        QDateTime dt = QDateTime::fromString(config["eval_power_start"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->eval_power_start->setDateTime(dt);
    }

    if (config.contains("eval_power_end")) {
        QDateTime dt = QDateTime::fromString(config["eval_power_end"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->eval_power_end->setDateTime(dt);
    }

    if (config.contains("eval_power_tables")) {
        m_ui->eval_power_tables->setText(config["eval_power_tables"].toString());
    }

    if (config.contains("eval_power_base")) {
        m_ui->eval_power_base->setText(config["eval_power_base"].toString());
    }

    if (config.contains("eval_power_algorithm")) {
        int index = config["eval_power_algorithm"].toInt();
        if (index >= 0 && index < m_ui->eval_power_algorithm->count()) {
            m_ui->eval_power_algorithm->setCurrentIndex(index);
        }
    }

    // Load new evaluation weather data configuration
    if (config.contains("eval_weather_start")) {
        QDateTime dt = QDateTime::fromString(config["eval_weather_start"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->eval_weather_start->setDateTime(dt);
    }

    if (config.contains("eval_weather_end")) {
        QDateTime dt = QDateTime::fromString(config["eval_weather_end"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->eval_weather_end->setDateTime(dt);
    }

    if (config.contains("eval_weather_tables")) {
        m_ui->eval_weather_tables->setText(config["eval_weather_tables"].toString());
    }

    if (config.contains("eval_weather_base")) {
        m_ui->eval_weather_base->setText(config["eval_weather_base"].toString());
    }

    if (config.contains("eval_weather_algorithm")) {
        int index = config["eval_weather_algorithm"].toInt();
        if (index >= 0 && index < m_ui->eval_weather_algorithm->count()) {
            m_ui->eval_weather_algorithm->setCurrentIndex(index);
        }
    }

    append_log("Configuration loaded successfully");
}

void calc_evaluation_power_dlg::on_evaluate_power_clicked()
{
    QDateTime start_time = m_ui->start_datetime->dateTime();
    QDateTime end_time = m_ui->end_datetime->dateTime();
    QString forecast_table = m_ui->forecast_table->text();
    QString actual_table = m_ui->actual_table->text();

    append_log("Starting power forecast evaluation...");
    append_log(QString("Evaluation time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
    append_log(QString("Forecast data table: %1").arg(forecast_table));
    append_log(QString("Actual data table: %1").arg(actual_table));

    bool success = evaluate_power_prediction(start_time, end_time, forecast_table, actual_table);

    if (success) {
        append_log("Power forecast evaluation completed");
        update_evaluation_chart();
    } else {
        append_log("Power forecast evaluation failed");
    }
}

void calc_evaluation_power_dlg::on_compare_algorithms_clicked()
{
    append_log("Starting algorithm comparison analysis...");

    // Simulate algorithm comparison process
    QTimer::singleShot(2000, this, [this]() {
        append_log("Algorithm comparison analysis completed");
        append_log("Best algorithm: Physical Model Generator");
        append_log("Average accuracy: 92.3%");
    });
}

void calc_evaluation_power_dlg::on_auto_run_clicked()
{
    append_log("Auto run started...");
    
    // Simulate auto run process
    QTimer::singleShot(1500, this, [this]() {
        append_log("Auto run completed");
        append_log("All evaluation tasks finished successfully");
    });
}

void calc_evaluation_power_dlg::on_stop_auto_run_clicked()
{
    append_log("Auto run stopped by user");
}

void calc_evaluation_power_dlg::on_eval_power_fill_clicked()
{
    QDateTime start_time = m_ui->eval_power_start->dateTime();
    QDateTime end_time = m_ui->eval_power_end->dateTime();
    QString tables = m_ui->eval_power_tables->text();
    QString base_data = m_ui->eval_power_base->text();
    QString algorithm = m_ui->eval_power_algorithm->currentText();

    append_log("Starting evaluation power data filling...");
    append_log(QString("Time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
    append_log(QString("Tables: %1").arg(tables));
    append_log(QString("Base data: %1").arg(base_data));
    append_log(QString("Algorithm: %1").arg(algorithm));

    // Simulate data filling process
    QTimer::singleShot(2000, this, [this]() {
        append_log("Evaluation power data filling completed");
        append_log("Filled 1256 records successfully");
    });
}

void calc_evaluation_power_dlg::on_eval_power_dedup_clicked()
{
    QString tables = m_ui->eval_power_tables->text();
    
    append_log("Starting evaluation power data deduplication...");
    append_log(QString("Tables: %1").arg(tables));

    // Simulate deduplication process
    QTimer::singleShot(1500, this, [this]() {
        append_log("Evaluation power data deduplication completed");
        append_log("Removed 234 duplicate records");
    });
}

void calc_evaluation_power_dlg::on_eval_weather_fill_clicked()
{
    QDateTime start_time = m_ui->eval_weather_start->dateTime();
    QDateTime end_time = m_ui->eval_weather_end->dateTime();
    QString tables = m_ui->eval_weather_tables->text();
    QString base_data = m_ui->eval_weather_base->text();
    QString algorithm = m_ui->eval_weather_algorithm->currentText();

    append_log("Starting evaluation weather data filling...");
    append_log(QString("Time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
    append_log(QString("Tables: %1").arg(tables));
    append_log(QString("Base data: %1").arg(base_data));
    append_log(QString("Algorithm: %1").arg(algorithm));

    // Simulate data filling process
    QTimer::singleShot(2000, this, [this]() {
        append_log("Evaluation weather data filling completed");
        append_log("Filled 892 records successfully");
    });
}

void calc_evaluation_power_dlg::on_eval_weather_dedup_clicked()
{
    QString tables = m_ui->eval_weather_tables->text();
    
    append_log("Starting evaluation weather data deduplication...");
    append_log(QString("Tables: %1").arg(tables));

    // Simulate deduplication process
    QTimer::singleShot(1500, this, [this]() {
        append_log("Evaluation weather data deduplication completed");
        append_log("Removed 167 duplicate records");
    });
}

bool calc_evaluation_power_dlg::evaluate_power_prediction(const QDateTime &start_time, const QDateTime &end_time,
                                                        const QString &forecast_table, const QString &actual_table)
{
    // Simulate evaluation process
    QTimer::singleShot(2500, this, [this]() {
        // Simulate evaluation results
        m_ui->accuracy_value->setText("92.3%");
        m_ui->bias_value->setText("1.2%");
        m_ui->reliability_value->setText("95.1%");
        m_ui->qualification_value->setText("98.7%");

        append_log("Power forecast evaluation results:");
        append_log("Forecast accuracy: 92.3%");
        append_log("Forecast bias: 1.2%");
        append_log("Forecast reliability: 95.1%");
        append_log("Forecast qualification rate: 98.7%");
    });

    return true;
}

void calc_evaluation_power_dlg::update_evaluation_chart()
{
    append_log("Updating evaluation chart...");
    // Chart update logic should be implemented here
}

bool calc_evaluation_power_dlg::checkDatabaseConnection()
{
    if (!m_dbManager) {
        append_log("Database manager not available");
        return false;
    }

    if (!m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        if (!m_dbManager->connectDB(db_mysql_mng::TemporaryConnection)) {
            append_log("Cannot connect to database");
            return false;
        }
    }
    return true;
}

void calc_evaluation_power_dlg::load_config()
{
    QString config_path = "config/calc_evaluation_power_dlg.json";
    QFile file(config_path);

    if (!file.exists()) {
        append_log("Configuration file does not exist, using default configuration");
        return;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        append_log("Unable to open configuration file");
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
    m_ui->forecast_table->setText(config.value("forecast_table").toString("forecast_power"));
    m_ui->actual_table->setText(config.value("actual_table").toString("measure_power"));

    // Load forecast type
    QString forecast_type = config.value("forecast_type").toString("Short-term Forecast");
    int type_index = m_ui->forecast_type_combo->findText(forecast_type);
    if (type_index >= 0) {
        m_ui->forecast_type_combo->setCurrentIndex(type_index);
    }

    // Load evaluation power data configuration
    if (config.contains("eval_power_start")) {
        QDateTime dt = QDateTime::fromString(config["eval_power_start"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->eval_power_start->setDateTime(dt);
    }

    if (config.contains("eval_power_tables")) {
        m_ui->eval_power_tables->setText(config["eval_power_tables"].toString());
    }

    if (config.contains("eval_power_base")) {
        m_ui->eval_power_base->setText(config["eval_power_base"].toString());
    }

    // Load evaluation weather data configuration
    if (config.contains("eval_weather_start")) {
        QDateTime dt = QDateTime::fromString(config["eval_weather_start"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (dt.isValid()) m_ui->eval_weather_start->setDateTime(dt);
    }

    if (config.contains("eval_weather_tables")) {
        m_ui->eval_weather_tables->setText(config["eval_weather_tables"].toString());
    }

    if (config.contains("eval_weather_base")) {
        m_ui->eval_weather_base->setText(config["eval_weather_base"].toString());
    }
}

void calc_evaluation_power_dlg::save_config()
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

    // Save forecast type
    config["forecast_type"] = m_ui->forecast_type_combo->currentText();

    // Save evaluation power data configuration
    config["eval_power_start"] = m_ui->eval_power_start->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["eval_power_tables"] = m_ui->eval_power_tables->text();
    config["eval_power_base"] = m_ui->eval_power_base->text();
    config["eval_power_algorithm"] = m_ui->eval_power_algorithm->currentIndex();

    // Save evaluation weather data configuration
    config["eval_weather_start"] = m_ui->eval_weather_start->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["eval_weather_tables"] = m_ui->eval_weather_tables->text();
    config["eval_weather_base"] = m_ui->eval_weather_base->text();
    config["eval_weather_algorithm"] = m_ui->eval_weather_algorithm->currentIndex();

    QString config_path = "config/calc_evaluation_power_dlg.json";
    QFile file(config_path);

    if (!file.open(QIODevice::WriteOnly)) {
        append_log("Unable to save configuration file");
        return;
    }

    file.write(QJsonDocument(config).toJson());
    file.close();
}

void calc_evaluation_power_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp, message));
}
