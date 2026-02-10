#include "config_calc_paras_dlg.h"
#include "ui_config_calc_paras_dlg.h"
#include "db_mysql_mng.h"
#include "db_manager.h"

#include <QMessageBox>
#include <QSettings>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QSqlQuery>

// ... [保持第一批次的所有代码不变，直到数据库相关函数]
#include "config_calc_paras_dlg.h"
#include "ui_config_calc_paras_dlg.h"
#include "db_mysql_mng.h"
#include "db_manager.h"

#include <QMessageBox>
#include <QSettings>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include <QDateTime>

config_calc_paras_dlg::config_calc_paras_dlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::config_calc_paras_dlg),
    m_dbManager(nullptr),
    m_logger(Logger::getInstance()),
    m_databaseConnected(false)
{
    ui->setupUi(this);

    // Initialize UI and connections
    initUI();
    initConnections();
    initDefaultValues();
    loadCurrentValues();

    // Initialize database status
    updateDatabaseStatusUI();

    append_log("Calculation parameters dialog initialized");
}

config_calc_paras_dlg::~config_calc_paras_dlg()
{
    cleanupDatabaseConnection();
    delete ui;
}

void config_calc_paras_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    if (m_dbManager) {
        m_databaseConnected = m_dbManager->isConnected();
        updateDatabaseStatusUI();
        append_log("Database manager injected successfully");
    }

    // 重要：数据库连接建立后，重新从数据库加载数据
           if (m_databaseConnected) {
               append_log("Re-loading parameters from database now that connection is available");
               loadParametersFromDatabase();  // 从数据库重新加载
           }

}

void config_calc_paras_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    m_currentDbConfig = newConfig;

    // If database manager exists, update configuration
    if (m_dbManager) {
        m_dbManager->setConfig(m_currentDbConfig);
    }

    append_log("Database configuration updated");
}

void config_calc_paras_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    m_databaseConnected = connected;
    updateDatabaseStatusUI();

    QString connectionType = (type == db_mysql_mng::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";

    append_log(QString("Database %1 %2").arg(connectionType).arg(status));
}

void config_calc_paras_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    if (moduleName == "calc_parameters" || moduleName.isEmpty()) {
        QString status = running ? "started" : "stopped";
        append_log(QString("Calculation parameters auto-run %1").arg(status));
    }
}

void config_calc_paras_dlg::initUI()
{
    // Set window properties
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    // Set splitter ratios
    ui->main_splitter->setStretchFactor(0, 1);  // Top title
    ui->main_splitter->setStretchFactor(1, 8);  // Middle parameter area
    ui->main_splitter->setStretchFactor(2, 1);  // Bottom buttons

    // Set horizontal splitter initial equal width
    QList<int> sizes;
    sizes << 400 << 400 << 400;
    ui->params_splitter->setSizes(sizes);
}

void config_calc_paras_dlg::initConnections()
{
    // Connect all buttons
    connect(ui->ill_apply_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_ill_apply_btn_clicked);
    connect(ui->ill_default_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_ill_default_btn_clicked);
    connect(ui->power_apply_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_power_apply_btn_clicked);
    connect(ui->power_default_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_power_default_btn_clicked);
    connect(ui->factor_apply_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_factor_apply_btn_clicked);
    connect(ui->factor_default_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_factor_default_btn_clicked);

    // Bottom buttons
    connect(ui->save_all_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_save_all_btn_clicked);
    connect(ui->reset_all_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_reset_all_btn_clicked);
    connect(ui->close_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_close_btn_clicked);

    // Database test button
    connect(ui->test_database_btn, &QPushButton::clicked, this, &config_calc_paras_dlg::on_test_database_btn_clicked);
}





void config_calc_paras_dlg::saveCurrentValues()
{
    log_test_step("save_configuration", 3, 1, "start_saving",
                 "config_calc_paras_dlg", "saveCurrentValues",
                 "step", "1/3");

    // Save to JSON configuration file
    if (saveConfigToJson()) {
        append_log("Configuration saved to file successfully");
        log_test_step("save_configuration", 3, 2, "save_to_file",
                     "config_calc_paras_dlg", "saveConfigToJson",
                     "result", "success");
    } else {
        append_log("Failed to save configuration to file");
        log_test_step("save_configuration", 3, 2, "save_to_file",
                     "config_calc_paras_dlg", "saveConfigToJson",
                     "result", "failed");
    }

    log_test_step("save_configuration", 3, 3, "saving_complete",
                 "config_calc_paras_dlg", "saveCurrentValues",
                 "final_result", "complete");
}

QString config_calc_paras_dlg::getConfigFilePath() const
{
    return "D:/QtPrj/debugpvf_tool/config/config_calc_paras_dlg.json";
}




void config_calc_paras_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    // 如果有日志文本框，可以在这里添加
    // ui->log_textedit->append(QString("[%1] %2").arg(timestamp).arg(message));

    qDebug() << QString("[%1] %2").arg(timestamp).arg(message);

    // 使用Logger类记录 - 参照calc_preliminary_power_dlg的写法
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "config_calc_paras_dlg",
                     "append_log_message", "message", message);
    }
}

void config_calc_paras_dlg::log_test_step(const QString& test_name, int total_steps, int current_step,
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

    // 使用Logger类记录 - 参照calc_preliminary_power_dlg的写法
    if (m_logger) {
        m_logger->log(Logger::INFO, function_name, class_name, step_name, variable_name, variable_value);
    }
}



// 按钮点击处理函数
void config_calc_paras_dlg::on_ill_apply_btn_clicked()
{
    applyIlluminationParams();
    saveCurrentValues();
    append_log("Illumination parameters set and saved successfully!");
}

void config_calc_paras_dlg::on_ill_default_btn_clicked()
{
    setIlluminationDefaults();
    append_log("Illumination parameters restored to default values!");
}

void config_calc_paras_dlg::on_power_apply_btn_clicked()
{
    applyPowerParams();
    saveCurrentValues();
    append_log("Power parameters set and saved successfully!");
}

void config_calc_paras_dlg::on_power_default_btn_clicked()
{
    setPowerDefaults();
    append_log("Power parameters restored to default values!");
}

void config_calc_paras_dlg::on_factor_apply_btn_clicked()
{
    applyFactorParams();
    saveCurrentValues();
    append_log("Influence factors set and saved successfully!");
}

void config_calc_paras_dlg::on_factor_default_btn_clicked()
{
    setFactorDefaults();
    append_log("Influence factors restored to default values!");
}




void config_calc_paras_dlg::on_close_btn_clicked()
{
    accept();
}




// 参数应用函数
void config_calc_paras_dlg::applyIlluminationParams()
{
    m_cal_ill_m_phi = ui->cal_ill_m_phi->text();
    m_cal_ill_m_pvmodule_beta = ui->cal_ill_m_pvmodule_beta->text();
    m_cal_ill_m_pvmodule_gamma = ui->cal_ill_m_pvmodule_gamma->text();
    m_cal_ill_m_h = ui->cal_ill_m_h->text();
    m_cal_ill_m_gamma = ui->cal_ill_m_gamma->text();
    m_cal_ill_m_theta_z = ui->cal_ill_m_theta_z->text();
    m_cal_ill_m_theta = ui->cal_ill_m_theta->text();
    m_cal_ill_m_delta = ui->cal_ill_m_delta->text();
    m_cal_ill_m_omega = ui->cal_ill_m_omega->text();
    m_cal_ill_m_dayyear = ui->cal_ill_m_dayyear->text();
    m_cal_ill_m_ai = ui->cal_ill_m_ai->text();
    m_cal_ill_m_bif = ui->cal_ill_m_bif->text();
    m_cal_ill_m_Hi = ui->cal_ill_m_Hi->text();
    m_cal_ill_m_a = ui->cal_ill_m_a->text();
    m_cal_ill_m_b = ui->cal_ill_m_b->text();
    m_cal_ill_m_c = ui->cal_ill_m_c->text();
    m_cal_ill_m_fn_1 = ui->cal_ill_m_fn_1->text();
    m_cal_ill_m_fn_2 = ui->cal_ill_m_fn_2->text();
    m_cal_ill_m_fn_3 = ui->cal_ill_m_fn_3->text();
    m_cal_ill_type = ui->cal_ill_type->text();

   //   m_geographic_longitude = ui->cal_ill_m_phi->text().trimmed();
      m_coefficient_a = ui->coefficient_a->text().trimmed();
      m_irradiance_utilization = ui->irradiance_utilization->text().trimmed();
      m_geographic_longitude = ui->geographic_longitude->text().trimmed();

      // 如果字段为空，使用默认值
      if (m_geographic_longitude.isEmpty()) m_geographic_longitude = m_defaultValues["geographic_longitude"];
      if (m_coefficient_a.isEmpty()) m_coefficient_a = m_defaultValues["coefficient_a"];
      if (m_irradiance_utilization.isEmpty()) m_irradiance_utilization = m_defaultValues["irradiance_utilization"];}

void config_calc_paras_dlg::applyPowerParams()
{
     m_cal_power_DEFAULT_INI_m_count = ui->cal_power_DEFAULT_INI_m_count->text();
    m_cal_power_DEFAULT_INI_m_count = ui->cal_power_DEFAULT_INI_m_count->text();
    m_cal_power_DEFAULT_AGING_LOSS = ui->cal_power_DEFAULT_AGING_LOSS->text();
    m_cal_power_DEFAULT_MISMATCH_LOSS = ui->cal_power_DEFAULT_MISMATCH_LOSS->text();
    m_cal_power_DEFAULT_DUST_LOSS = ui->cal_power_DEFAULT_DUST_LOSS->text();
    m_cal_power_DEFAULT_LINE_LOSS = ui->cal_power_DEFAULT_LINE_LOSS->text();
    m_cal_power_DEFAULT_STATION_LOSS = ui->cal_power_DEFAULT_STATION_LOSS->text();
    m_cal_power_DEFAULT_INI_f_n1 = ui->cal_power_DEFAULT_INI_f_n1->text();
    m_cal_power_DEFAULT_INI_f_n2 = ui->cal_power_DEFAULT_INI_f_n2->text();
    m_cal_power_DEFAULT_INI_f_n3 = ui->cal_power_DEFAULT_INI_f_n3->text();
    m_cal_power_DEFAULT_INI_f_A = ui->cal_power_DEFAULT_INI_f_A->text();
    m_cal_power_DEFAULT_INI_f_Ta = ui->cal_power_DEFAULT_INI_f_Ta->text();
    m_cal_power_DEFAULT_INI_f_Tw = ui->cal_power_DEFAULT_INI_f_Tw->text();

    // 新增：功率相关参数
       m_rated_power = ui->rated_power->text().trimmed();
       m_component_count = ui->component_count->text().trimmed();
       m_inverter_efficiency = ui->inverter_efficiency->text().trimmed();

       // 如果字段为空，使用默认值
       if (m_rated_power.isEmpty()) m_rated_power = m_defaultValues["rated_power"];
       if (m_component_count.isEmpty()) m_component_count = m_defaultValues["component_count"];
       if (m_inverter_efficiency.isEmpty()) m_inverter_efficiency = m_defaultValues["inverter_efficiency"];
}

void config_calc_paras_dlg::applyFactorParams()
{
    m_airpressure_coef = ui->airpressure_coef->text();
    m_humidity_coef = ui->humidity_coef->text();
    m_radiation_coef = ui->radiation_coef->text();
    m_radiation_fz_coef =m_defaultValues["radiation_fz_coef"];
    m_scatter_coef = m_defaultValues["scatter_coef"];
    m_temperature_coef = ui->temperature_coef->text();
    m_winddirection_coef = ui->winddirection_coef->text();
    m_windspeed_coef = ui->windspeed_coef->text();

    // 新增：影响因子参数
        m_rainfall_coef = ui->rainfall_coef->text().trimmed();
        m_cloud_coef = ui->cloud_coef->text().trimmed();
        m_power_coef = ui->power_coef->text().trimmed();
        m_meteorological_coef = ui->meteorological_coef->text().trimmed();

        // 如果字段为空，使用默认值
        if (m_rainfall_coef.isEmpty()) m_rainfall_coef = m_defaultValues["rainfall_coef"];
        if (m_cloud_coef.isEmpty()) m_cloud_coef = m_defaultValues["cloud_coef"];
        if (m_power_coef.isEmpty()) m_power_coef = m_defaultValues["power_coef"];
        if (m_meteorological_coef.isEmpty()) m_meteorological_coef = m_defaultValues["meteorological_coef"];
}

// 设置默认值到UI
void config_calc_paras_dlg::setIlluminationDefaults()
{
    ui->cal_ill_m_phi->setText(m_defaultValues["cal_ill_m_phi"]);
    ui->cal_ill_m_pvmodule_beta->setText(m_defaultValues["cal_ill_m_pvmodule_beta"]);
    ui->cal_ill_m_pvmodule_gamma->setText(m_defaultValues["cal_ill_m_pvmodule_gamma"]);
    ui->cal_ill_m_h->setText(m_defaultValues["cal_ill_m_h"]);
    ui->cal_ill_m_gamma->setText(m_defaultValues["cal_ill_m_gamma"]);
    ui->cal_ill_m_theta_z->setText(m_defaultValues["cal_ill_m_theta_z"]);
    ui->cal_ill_m_theta->setText(m_defaultValues["cal_ill_m_theta"]);
    ui->cal_ill_m_delta->setText(m_defaultValues["cal_ill_m_delta"]);
    ui->cal_ill_m_omega->setText(m_defaultValues["cal_ill_m_omega"]);
    ui->cal_ill_m_dayyear->setText(m_defaultValues["cal_ill_m_dayyear"]);
    ui->cal_ill_m_ai->setText(m_defaultValues["cal_ill_m_ai"]);
    ui->cal_ill_m_bif->setText(m_defaultValues["cal_ill_m_bif"]);
    ui->cal_ill_m_Hi->setText(m_defaultValues["cal_ill_m_Hi"]);
    ui->cal_ill_m_a->setText(m_defaultValues["cal_ill_m_a"]);
    ui->cal_ill_m_b->setText(m_defaultValues["cal_ill_m_b"]);
    ui->cal_ill_m_c->setText(m_defaultValues["cal_ill_m_c"]);
    ui->cal_ill_m_fn_1->setText(m_defaultValues["cal_ill_m_fn_1"]);
    ui->cal_ill_m_fn_2->setText(m_defaultValues["cal_ill_m_fn_2"]);
    ui->cal_ill_m_fn_3->setText(m_defaultValues["cal_ill_m_fn_3"]);
    ui->cal_ill_type->setText(m_defaultValues["cal_ill_type"]);

    // 新增：设置地理经度相关默认值到UI
  ui->geographic_longitude->setText(m_defaultValues["geographic_longitude"]);  // 修正：使用正确的控件
        ui->coefficient_a->setText(m_defaultValues["coefficient_a"]);
        ui->irradiance_utilization->setText(m_defaultValues["irradiance_utilization"]);

}

void config_calc_paras_dlg::setPowerDefaults()
{
    ui->cal_power_DEFAULT_INI_m_count->setText(m_defaultValues["cal_power_DEFAULT_INI_m_count"]);
    ui->cal_power_DEFAULT_AGING_LOSS->setText(m_defaultValues["cal_power_DEFAULT_AGING_LOSS"]);
    ui->cal_power_DEFAULT_MISMATCH_LOSS->setText(m_defaultValues["cal_power_DEFAULT_MISMATCH_LOSS"]);
    ui->cal_power_DEFAULT_DUST_LOSS->setText(m_defaultValues["cal_power_DEFAULT_DUST_LOSS"]);
    ui->cal_power_DEFAULT_LINE_LOSS->setText(m_defaultValues["cal_power_DEFAULT_LINE_LOSS"]);
    ui->cal_power_DEFAULT_STATION_LOSS->setText(m_defaultValues["cal_power_DEFAULT_STATION_LOSS"]);
    ui->cal_power_DEFAULT_INI_f_n1->setText(m_defaultValues["cal_power_DEFAULT_INI_f_n1"]);
    ui->cal_power_DEFAULT_INI_f_n2->setText(m_defaultValues["cal_power_DEFAULT_INI_f_n2"]);
    ui->cal_power_DEFAULT_INI_f_n3->setText(m_defaultValues["cal_power_DEFAULT_INI_f_n3"]);
    ui->cal_power_DEFAULT_INI_f_A->setText(m_defaultValues["cal_power_DEFAULT_INI_f_A"]);
    ui->cal_power_DEFAULT_INI_f_Ta->setText(m_defaultValues["cal_power_DEFAULT_INI_f_Ta"]);
    ui->cal_power_DEFAULT_INI_f_Tw->setText(m_defaultValues["cal_power_DEFAULT_INI_f_Tw"]);

    // 新增：设置功率相关默认值到UI
       ui->rated_power->setText(m_defaultValues["rated_power"]);
       ui->component_count->setText(m_defaultValues["component_count"]);
       ui->inverter_efficiency->setText(m_defaultValues["inverter_efficiency"]);
}

void config_calc_paras_dlg::setFactorDefaults()
{
    ui->airpressure_coef->setText(m_defaultValues["airpressure_coef"]);
    ui->humidity_coef->setText(m_defaultValues["humidity_coef"]);
    ui->radiation_coef->setText(m_defaultValues["radiation_coef"]);
 //   ui->radiation_fz_coef->setText(m_defaultValues["radiation_fz_coef"]);
   // ui->scatter_coef->setText(m_defaultValues["scatter_coef"]);
    ui->temperature_coef->setText(m_defaultValues["temperature_coef"]);
    ui->winddirection_coef->setText(m_defaultValues["winddirection_coef"]);
    ui->windspeed_coef->setText(m_defaultValues["windspeed_coef"]);

    // 新增：设置影响因子默认值到UI
       ui->rainfall_coef->setText(m_defaultValues["rainfall_coef"]);
       ui->cloud_coef->setText(m_defaultValues["cloud_coef"]);
       ui->power_coef->setText(m_defaultValues["power_coef"]);
       ui->meteorological_coef->setText(m_defaultValues["meteorological_coef"]);
}





// ============================================================================
// 第二批次新增：数据库连接和测试功能
// ============================================================================

bool config_calc_paras_dlg::initializeDatabaseConnection()
{
    log_test_step("initialize_database", 4, 1, "start_initialization",
                 "config_calc_paras_dlg", "initializeDatabaseConnection",
                 "step", "1/4");

    if (!m_dbManager) {
        m_currentDbConfig = db_manager::loadGlobalConfig();
        append_log("Database manager not available");
        log_test_step("initialize_database", 4, 2, "check_manager",
                     "config_calc_paras_dlg", "initializeDatabaseConnection",
                     "manager_available", "false");
        return false;
    }
    else
    {
        m_currentDbConfig = m_dbManager->getConfig();
    }

    log_test_step("initialize_database", 4, 2, "check_manager",
                 "config_calc_paras_dlg", "initializeDatabaseConnection",
                 "manager_available", "true");

    // Set database configuration if available

        m_dbManager->setConfig(m_currentDbConfig);
        log_test_step("initialize_database", 4, 3, "set_config",
                     "config_calc_paras_dlg", "initializeDatabaseConnection",
                     "config_set", "true");

    // Connect to database using temporary connection
    bool connected = m_dbManager->connectDB(db_mysql_mng::TemporaryConnection);

    log_test_step("initialize_database", 4, 4, "connection_result",
                 "config_calc_paras_dlg", "initializeDatabaseConnection",
                 "connected", connected ? "true" : "false");

    if (connected) {
        append_log("Database connection established successfully");
        m_databaseConnected = true;
        updateDatabaseStatusUI();
    } else {
        append_log("Failed to establish database connection");
        m_databaseConnected = false;
        updateDatabaseStatusUI();
    }

    return connected;
}

void config_calc_paras_dlg::cleanupDatabaseConnection()
{
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
        append_log("Database connection closed");
    }
    m_databaseConnected = false;
    updateDatabaseStatusUI();
}

bool config_calc_paras_dlg::checkDatabaseConnection(db_mysql_mng::ConnectionType type)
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

bool config_calc_paras_dlg::testDatabaseConnection()
{
    log_test_step("test_database_connection", 5, 1, "start_test",
                 "config_calc_paras_dlg", "testDatabaseConnection",
                 "step", "1/5");

    append_log("Testing database connection...");

    if (!m_dbManager) {
        append_log("Database manager not available for testing");
        log_test_step("test_database_connection", 5, 2, "check_manager",
                     "config_calc_paras_dlg", "testDatabaseConnection",
                     "manager_available", "false");
        return false;
    }

    log_test_step("test_database_connection", 5, 2, "check_manager",
                 "config_calc_paras_dlg", "testDatabaseConnection",
                 "manager_available", "true");

    // Test connection using temporary connection
    bool connected = checkDatabaseConnection(db_mysql_mng::TemporaryConnection);

    log_test_step("test_database_connection", 5, 3, "connection_test",
                 "config_calc_paras_dlg", "testDatabaseConnection",
                 "connection_result", connected ? "success" : "failed");

    if (connected) {
        // Test basic query execution
        QSqlQuery query(m_dbManager->m_temporaryDb);
        bool querySuccess = query.exec("SELECT 1");

        log_test_step("test_database_connection", 5, 4, "query_test",
                     "config_calc_paras_dlg", "testDatabaseConnection",
                     "query_result", querySuccess ? "success" : "failed");

        if (querySuccess) {
            append_log("Database connection test successful - connection and basic query working");
            log_test_step("test_database_connection", 5, 5, "test_complete",
                         "config_calc_paras_dlg", "testDatabaseConnection",
                         "final_result", "success");
            return true;
        } else {
            append_log("Database connection established but query execution failed");
            log_test_step("test_database_connection", 5, 5, "test_complete",
                         "config_calc_paras_dlg", "testDatabaseConnection",
                         "final_result", "query_failed");
            return false;
        }
    } else {
        append_log("Database connection test failed");
        log_test_step("test_database_connection", 5, 5, "test_complete",
                     "config_calc_paras_dlg", "testDatabaseConnection",
                     "final_result", "connection_failed");
        return false;
    }
}

  bool config_calc_paras_dlg::createTablesIfNotExist()
    {
        log_test_step("create_tables", 3, 1, "start_creation",
                     "config_calc_paras_dlg", "createTablesIfNotExist",
                     "step", "1/3");

        if (!checkDatabaseConnection()) {
            log_test_step("create_tables", 3, 2, "check_connection",
                         "config_calc_paras_dlg", "createTablesIfNotExist",
                         "connection_available", "false");
            return false;
        }

        log_test_step("create_tables", 3, 2, "check_connection",
                     "config_calc_paras_dlg", "createTablesIfNotExist",
                     "connection_available", "true");

        bool allSuccess = true;

        // 更新 cal_paras table - 添加新增字段
        QString createCalParasTable =
            "CREATE TABLE IF NOT EXISTS `cal_paras` ("
            "`id` int NOT NULL,"
            "`curtime` datetime NULL DEFAULT NULL,"
            "`cal_ill_m_φ` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_pvmoduleβ` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_pvmoduleγ` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_h` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_γ` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_θz` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_Θ` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_δ` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_ω` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_dayyear` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_ai` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_bif` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_Hi` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_a` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_b` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_c` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_fn_1` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_fn_2` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_m_fn_3` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_ill_type` varchar(255) CHARACTER SET armscii8 COLLATE armscii8_general_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_INI_m_count` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_AGING_LOSS` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_MISMATCH_LOSS` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_DUST_LOSS` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_LINE_LOSS` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_STATION_LOSS` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_INI_f_n1` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_INI_f_n2` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_INI_f_n3` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_INI_f_A` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_INI_f_Ta` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`cal_power_DEFAULT_INI_f_Tw` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            // 新增：地理经度相关字段
            "`geographic_longitude` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`coefficient_a` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`irradiance_utilization` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            // 新增：功率相关字段
            "`rated_power` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`component_count` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "`inverter_efficiency` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NULL DEFAULT NULL,"
            "PRIMARY KEY (`id`) USING BTREE"
            ") ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic";

        bool calParasSuccess = m_dbManager->executeQuery(createCalParasTable);

        // 更新 fit2_power table - 添加新增字段
        QString createFit2PowerTable =
            "CREATE TABLE IF NOT EXISTS `fit2_power` ("
            "`id` int NOT NULL AUTO_INCREMENT COMMENT '自增主键',"
            "`curtime` datetime NULL DEFAULT CURRENT_TIMESTAMP COMMENT '记录创建时间',"
            "`station_id` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci NOT NULL COMMENT '站点ID',"
            "`data_time` datetime NOT NULL COMMENT '数据时间（对应功率计算的时间点）',"
            "`airpressure_coef` double NULL DEFAULT NULL COMMENT '气压对功率的影响系数',"
            "`humidity_coef` double NULL DEFAULT NULL COMMENT '湿度对功率的影响系数',"
            "`radiation_coef` double NULL DEFAULT NULL COMMENT '辐射对功率的影响系数',"
            "`radiation_fz_coef` double NULL DEFAULT NULL COMMENT '辐射_fz对功率的影响系数',"
            "`scatter_coef` double NULL DEFAULT NULL COMMENT '散射对功率的影响系数',"
            "`temperature_coef` double NULL DEFAULT NULL COMMENT '温度对功率的影响系数',"
            "`winddirection_coef` double NULL DEFAULT NULL COMMENT '风向对功率的影响系数',"
            "`windspeed_coef` double NULL DEFAULT NULL COMMENT '风速对功率的影响系数',"
            // 新增：影响因子字段
            "`rainfall_coef` double NULL DEFAULT NULL COMMENT '降雨量对功率的影响系数',"
            "`cloud_coef` double NULL DEFAULT NULL COMMENT '云量对功率的影响系数',"
            "`power_coef` double NULL DEFAULT NULL COMMENT '功率影响系数',"
            "`meteorological_coef` double NULL DEFAULT NULL COMMENT '气象影响系数',"
            "PRIMARY KEY (`id`) USING BTREE"
            ") ENGINE = InnoDB CHARACTER SET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci ROW_FORMAT = Dynamic";

        bool fit2PowerSuccess = m_dbManager->executeQuery(createFit2PowerTable);

        allSuccess = calParasSuccess && fit2PowerSuccess;

        if (allSuccess) {
            append_log("Database tables created/verified successfully with new fields");
            log_test_step("create_tables", 3, 3, "creation_complete",
                         "config_calc_paras_dlg", "createTablesIfNotExist",
                         "final_result", "success");
        } else {
            append_log("Failed to create/verify some database tables");
            log_test_step("create_tables", 3, 3, "creation_complete",
                         "config_calc_paras_dlg", "createTablesIfNotExist",
                         "final_result", "partial_failure");
        }

        return allSuccess;
    }


// 更新保存参数到数据库的完整实现
bool config_calc_paras_dlg::saveParametersToDatabase()
{
    log_test_step("save_to_database", 6, 1, "start_saving",
                 "config_calc_paras_dlg", "saveParametersToDatabase",
                 "step", "1/6");

    if (!checkDatabaseConnection()) {
        append_log("Failed to connect to database for saving");
        log_test_step("save_to_database", 6, 2, "check_connection",
                     "config_calc_paras_dlg", "saveParametersToDatabase",
                     "connection_available", "false");
        return false;
    }

    log_test_step("save_to_database", 6, 2, "check_connection",
                 "config_calc_paras_dlg", "saveParametersToDatabase",
                 "connection_available", "true");

    // Ensure tables exist
    if (!createTablesIfNotExist()) {
        append_log("Failed to create/verify database tables");
        log_test_step("save_to_database", 6, 3, "create_tables",
                     "config_calc_paras_dlg", "saveParametersToDatabase",
                     "tables_created", "false");
        return false;
    }

    log_test_step("save_to_database", 6, 3, "create_tables",
                 "config_calc_paras_dlg", "saveParametersToDatabase",
                 "tables_created", "true");

    bool allSuccess = true;
    QDateTime currentTime = getRoundedDateTime();

    // Save illumination and power parameters to cal_paras table
    bool illuminationSaved = saveIlluminationParamsToDatabase(currentTime);
    log_test_step("save_to_database", 6, 4, "save_illumination",
                 "config_calc_paras_dlg", "saveParametersToDatabase",
                 "illumination_saved", illuminationSaved ? "true" : "false");

    bool powerSaved = savePowerParamsToDatabase(currentTime);
    log_test_step("save_to_database", 6, 5, "save_power",
                 "config_calc_paras_dlg", "saveParametersToDatabase",
                 "power_saved", powerSaved ? "true" : "false");

    // Save factor parameters to fit2_power table
    bool factorSaved = saveFactorParamsToDatabase(currentTime);
    log_test_step("save_to_database", 6, 6, "save_factors",
                 "config_calc_paras_dlg", "saveParametersToDatabase",
                 "factors_saved", factorSaved ? "true" : "false");

    allSuccess = illuminationSaved && powerSaved && factorSaved;

    if (allSuccess) {
        append_log("All parameters saved to database successfully");
    } else {
        append_log("Some parameters failed to save to database");
    }

    return allSuccess;
}

// 实现保存光照参数到数据库
bool config_calc_paras_dlg::saveIlluminationParamsToDatabase(const QDateTime &curtime)
{
    log_test_step("save_illumination_db", 3, 1, "start_saving",
                 "config_calc_paras_dlg", "saveIlluminationParamsToDatabase",
                 "step", "1/3");

    // 根据 curtime 检查记录是否存在
    QString checkSql = QString("SELECT COUNT(*) FROM cal_paras WHERE curtime = '%1'")
        .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"));

    QSqlQuery checkQuery(m_dbManager->m_temporaryDb);
    bool recordExists = false;

    if (checkQuery.exec(checkSql) && checkQuery.next()) {
        recordExists = (checkQuery.value(0).toInt() > 0);
    }

    QString sql;
    if (recordExists) {
        // 更新现有记录 - 完整SQL
        sql = QString(
            "UPDATE cal_paras SET "
            "curtime = '%1', "
            "cal_ill_m_φ = '%2', cal_ill_m_pvmoduleβ = '%3', cal_ill_m_pvmoduleγ = '%4', "
            "cal_ill_m_h = '%5', cal_ill_m_γ = '%6', cal_ill_m_θz = '%7', "
            "cal_ill_m_Θ = '%8', cal_ill_m_δ = '%9', cal_ill_m_ω = '%10', "
            "cal_ill_m_dayyear = '%11', cal_ill_m_ai = '%12', cal_ill_m_bif = '%13', "
            "cal_ill_m_Hi = '%14', cal_ill_m_a = '%15', cal_ill_m_b = '%16', "
            "cal_ill_m_c = '%17', cal_ill_m_fn_1 = '%18', cal_ill_m_fn_2 = '%19', "
            "cal_ill_m_fn_3 = '%20', cal_ill_type = '%21', "
            "geographic_longitude = '%22', coefficient_a = '%23', irradiance_utilization = '%24' "
            "WHERE curtime = '%25'")
            .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(m_cal_ill_m_phi)
            .arg(m_cal_ill_m_pvmodule_beta)
            .arg(m_cal_ill_m_pvmodule_gamma)
            .arg(m_cal_ill_m_h)
            .arg(m_cal_ill_m_gamma)
            .arg(m_cal_ill_m_theta_z)
            .arg(m_cal_ill_m_theta)
            .arg(m_cal_ill_m_delta)
            .arg(m_cal_ill_m_omega)
            .arg(m_cal_ill_m_dayyear)
            .arg(m_cal_ill_m_ai)
            .arg(m_cal_ill_m_bif)
            .arg(m_cal_ill_m_Hi)
            .arg(m_cal_ill_m_a)
            .arg(m_cal_ill_m_b)
            .arg(m_cal_ill_m_c)
            .arg(m_cal_ill_m_fn_1)
            .arg(m_cal_ill_m_fn_2)
            .arg(m_cal_ill_m_fn_3)
            .arg(m_cal_ill_type)
            .arg(m_geographic_longitude)
            .arg(m_coefficient_a)
            .arg(m_irradiance_utilization)
            .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"));
    } else {
        // 插入新记录 - 需要生成新的 id
        QString getMaxIdSql = "SELECT COALESCE(MAX(id), 0) + 1 FROM cal_paras";
        QSqlQuery maxIdQuery(m_dbManager->m_temporaryDb);
        int newId = 1;

        if (maxIdQuery.exec(getMaxIdSql) && maxIdQuery.next()) {
            newId = maxIdQuery.value(0).toInt();
        }

        // 插入新记录 - 完整SQL
        sql = QString(
            "INSERT INTO cal_paras (id, curtime, "
            "cal_ill_m_φ, cal_ill_m_pvmoduleβ, cal_ill_m_pvmoduleγ, cal_ill_m_h, "
            "cal_ill_m_γ, cal_ill_m_θz, cal_ill_m_Θ, cal_ill_m_δ, cal_ill_m_ω, "
            "cal_ill_m_dayyear, cal_ill_m_ai, cal_ill_m_bif, cal_ill_m_Hi, "
            "cal_ill_m_a, cal_ill_m_b, cal_ill_m_c, cal_ill_m_fn_1, cal_ill_m_fn_2, "
            "cal_ill_m_fn_3, cal_ill_type, "
            "geographic_longitude, coefficient_a, irradiance_utilization) "
            "VALUES (%1, '%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', '%11', "
            "'%12', '%13', '%14', '%15', '%16', '%17', '%18', '%19', '%20', '%21', '%22', "
            "'%23', '%24', '%25')")
            .arg(newId)
            .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(m_cal_ill_m_phi)
            .arg(m_cal_ill_m_pvmodule_beta)
            .arg(m_cal_ill_m_pvmodule_gamma)
            .arg(m_cal_ill_m_h)
            .arg(m_cal_ill_m_gamma)
            .arg(m_cal_ill_m_theta_z)
            .arg(m_cal_ill_m_theta)
            .arg(m_cal_ill_m_delta)
            .arg(m_cal_ill_m_omega)
            .arg(m_cal_ill_m_dayyear)
            .arg(m_cal_ill_m_ai)
            .arg(m_cal_ill_m_bif)
            .arg(m_cal_ill_m_Hi)
            .arg(m_cal_ill_m_a)
            .arg(m_cal_ill_m_b)
            .arg(m_cal_ill_m_c)
            .arg(m_cal_ill_m_fn_1)
            .arg(m_cal_ill_m_fn_2)
            .arg(m_cal_ill_m_fn_3)
            .arg(m_cal_ill_type)
            .arg(m_geographic_longitude)
            .arg(m_coefficient_a)
            .arg(m_irradiance_utilization);
    }

    // 输出完整的SQL语句用于调试
    append_log(QString("Illumination SQL: %1").arg(sql));

    QSqlQuery query(m_dbManager->m_temporaryDb);
    if (!query.exec(sql)) {
        append_log(QString("Failed to save illumination parameters: %1").arg(query.lastError().text()));
        append_log(QString("Full SQL: %1").arg(sql));
        log_test_step("save_illumination_db", 3, 2, "execute_query",
                     "config_calc_paras_dlg", "saveIlluminationParamsToDatabase",
                     "query_executed", "false");
        return false;
    }

    log_test_step("save_illumination_db", 3, 2, "execute_query",
                 "config_calc_paras_dlg", "saveIlluminationParamsToDatabase",
                 "query_executed", "true");

    append_log(QString("Illumination parameters saved to database successfully (curtime: %1)")
              .arg(curtime.toString("yyyy-MM-dd hh:mm:ss")));
    log_test_step("save_illumination_db", 3, 3, "saving_complete",
                 "config_calc_paras_dlg", "saveIlluminationParamsToDatabase",
                 "final_result", "success");

    return true;
}

// 实现保存功率参数到数据库
bool config_calc_paras_dlg::savePowerParamsToDatabase(const QDateTime &curtime)
{
    log_test_step("save_power_db", 3, 1, "start_saving",
                 "config_calc_paras_dlg", "savePowerParamsToDatabase",
                 "step", "1/3");

    // 根据 curtime 检查记录是否存在
    QString checkSql = QString("SELECT COUNT(*) FROM cal_paras WHERE curtime = '%1'")
        .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"));

    QSqlQuery checkQuery(m_dbManager->m_temporaryDb);
    bool recordExists = false;

    if (checkQuery.exec(checkSql) && checkQuery.next()) {
        recordExists = (checkQuery.value(0).toInt() > 0);
    }

    QString sql;
    if (recordExists) {
        // 更新现有记录 - 完整SQL
        sql = QString(
            "UPDATE cal_paras SET "
            "curtime = '%1', "
            "cal_power_DEFAULT_INI_m_count = '%2', cal_power_DEFAULT_AGING_LOSS = '%3', "
            "cal_power_DEFAULT_MISMATCH_LOSS = '%4', cal_power_DEFAULT_DUST_LOSS = '%5', "
            "cal_power_DEFAULT_LINE_LOSS = '%6', cal_power_DEFAULT_STATION_LOSS = '%7', "
            "cal_power_DEFAULT_INI_f_n1 = '%8', cal_power_DEFAULT_INI_f_n2 = '%9', "
            "cal_power_DEFAULT_INI_f_n3 = '%10', cal_power_DEFAULT_INI_f_A = '%11', "
            "cal_power_DEFAULT_INI_f_Ta = '%12', cal_power_DEFAULT_INI_f_Tw = '%13', "
            "rated_power = '%14', component_count = '%15', inverter_efficiency = '%16' "
            "WHERE curtime = '%17'")
            .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(m_cal_power_DEFAULT_INI_m_count)
            .arg(m_cal_power_DEFAULT_AGING_LOSS)
            .arg(m_cal_power_DEFAULT_MISMATCH_LOSS)
            .arg(m_cal_power_DEFAULT_DUST_LOSS)
            .arg(m_cal_power_DEFAULT_LINE_LOSS)
            .arg(m_cal_power_DEFAULT_STATION_LOSS)
            .arg(m_cal_power_DEFAULT_INI_f_n1)
            .arg(m_cal_power_DEFAULT_INI_f_n2)
            .arg(m_cal_power_DEFAULT_INI_f_n3)
            .arg(m_cal_power_DEFAULT_INI_f_A)
            .arg(m_cal_power_DEFAULT_INI_f_Ta)
            .arg(m_cal_power_DEFAULT_INI_f_Tw)
            .arg(m_rated_power)
            .arg(m_component_count)
            .arg(m_inverter_efficiency)
            .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"));
    } else {
        // 插入新记录 - 需要生成新的 id
        QString getMaxIdSql = "SELECT COALESCE(MAX(id), 0) + 1 FROM cal_paras";
        QSqlQuery maxIdQuery(m_dbManager->m_temporaryDb);
        int newId = 1;

        if (maxIdQuery.exec(getMaxIdSql) && maxIdQuery.next()) {
            newId = maxIdQuery.value(0).toInt();
        }

        // 插入新记录 - 完整SQL
        sql = QString(
            "INSERT INTO cal_paras (id, curtime, "
            "cal_power_DEFAULT_INI_m_count, cal_power_DEFAULT_AGING_LOSS, "
            "cal_power_DEFAULT_MISMATCH_LOSS, cal_power_DEFAULT_DUST_LOSS, "
            "cal_power_DEFAULT_LINE_LOSS, cal_power_DEFAULT_STATION_LOSS, "
            "cal_power_DEFAULT_INI_f_n1, cal_power_DEFAULT_INI_f_n2, "
            "cal_power_DEFAULT_INI_f_n3, cal_power_DEFAULT_INI_f_A, "
            "cal_power_DEFAULT_INI_f_Ta, cal_power_DEFAULT_INI_f_Tw, "
            "rated_power, component_count, inverter_efficiency) "
            "VALUES (%1, '%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', "
            "'%11', '%12', '%13', '%14', '%15', '%16', '%17')")
            .arg(newId)
            .arg(curtime.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(m_cal_power_DEFAULT_INI_m_count)
            .arg(m_cal_power_DEFAULT_AGING_LOSS)
            .arg(m_cal_power_DEFAULT_MISMATCH_LOSS)
            .arg(m_cal_power_DEFAULT_DUST_LOSS)
            .arg(m_cal_power_DEFAULT_LINE_LOSS)
            .arg(m_cal_power_DEFAULT_STATION_LOSS)
            .arg(m_cal_power_DEFAULT_INI_f_n1)
            .arg(m_cal_power_DEFAULT_INI_f_n2)
            .arg(m_cal_power_DEFAULT_INI_f_n3)
            .arg(m_cal_power_DEFAULT_INI_f_A)
            .arg(m_cal_power_DEFAULT_INI_f_Ta)
            .arg(m_cal_power_DEFAULT_INI_f_Tw)
            .arg(m_rated_power)
            .arg(m_component_count)
            .arg(m_inverter_efficiency);
    }

    // 输出完整的SQL语句用于调试
    append_log(QString("Power SQL: %1").arg(sql));

    QSqlQuery query(m_dbManager->m_temporaryDb);
    if (!query.exec(sql)) {
        append_log(QString("Failed to save power parameters: %1").arg(query.lastError().text()));
        append_log(QString("Full SQL: %1").arg(sql));
        log_test_step("save_power_db", 3, 2, "execute_query",
                     "config_calc_paras_dlg", "savePowerParamsToDatabase",
                     "query_executed", "false");
        return false;
    }

    log_test_step("save_power_db", 3, 2, "execute_query",
                 "config_calc_paras_dlg", "savePowerParamsToDatabase",
                 "query_executed", "true");

    append_log(QString("Power parameters saved to database successfully (curtime: %1)")
              .arg(curtime.toString("yyyy-MM-dd hh:mm:ss")));
    log_test_step("save_power_db", 3, 3, "saving_complete",
                 "config_calc_paras_dlg", "savePowerParamsToDatabase",
                 "final_result", "success");

    return true;
}
// 更新保存因子参数到数据库的函数（基于 curtime 判断）
bool config_calc_paras_dlg::saveFactorParamsToDatabase(const QDateTime &curtime)
{
    log_test_step("save_factors_db", 3, 1, "start_saving",
                 "config_calc_paras_dlg", "saveFactorParamsToDatabase",
                 "step", "1/3");



    // 根据 curtime 和 station_id 检查记录是否存在
    QString checkSql = QString("SELECT COUNT(*) FROM fit2_power WHERE curtime = '%1' AND station_id = '%2'")
        .arg(curtime.toString("yyyy-MM-dd hh:mm:00"))
        .arg(m_station_id);

    QSqlQuery checkQuery(m_dbManager->m_temporaryDb);
    bool recordExists = false;

    if (checkQuery.exec(checkSql) && checkQuery.next()) {
        recordExists = (checkQuery.value(0).toInt() > 0);
    }

    QString sql;
    if (recordExists) {
        // 更新现有记录 - 包含所有字段
        sql = QString(
            "UPDATE fit2_power SET "
            "data_time = '%1', "
            "airpressure_coef = %2, humidity_coef = %3, radiation_coef = %4, "
            "radiation_fz_coef = %5, scatter_coef = %6, temperature_coef = %7, "
            "winddirection_coef = %8, windspeed_coef = %9, "
            // 新增：包含4个新字段
            "rainfall_coef = %10, cloud_coef = %11, power_coef = %12, meteorological_coef = %13 "
            "WHERE curtime = '%14' AND station_id = '%15'")
            .arg(curtime.toString("yyyy-MM-dd hh:mm:00"))
            .arg(m_airpressure_coef)
            .arg(m_humidity_coef)
            .arg(m_radiation_coef)
            .arg(m_defaultValues["radiation_fz_coef"])
            .arg(m_defaultValues["scatter_coef"])
            .arg(m_temperature_coef)
            .arg(m_winddirection_coef)
            .arg(m_windspeed_coef)
            .arg(m_rainfall_coef)           // 新增
            .arg(m_cloud_coef)              // 新增
            .arg(m_power_coef)              // 新增
            .arg(m_meteorological_coef)     // 新增
            .arg(curtime.toString("yyyy-MM-dd hh:mm:00"))
            .arg(m_station_id);
    } else {
        // 插入新记录 - 包含所有字段
        sql = QString(
            "INSERT INTO fit2_power (curtime, station_id, data_time, "
            "airpressure_coef, humidity_coef, radiation_coef, radiation_fz_coef, "
            "scatter_coef, temperature_coef, winddirection_coef, windspeed_coef, "
            // 新增：包含4个新字段
            "rainfall_coef, cloud_coef, power_coef, meteorological_coef) "
            "VALUES ('%1', '%2', '%3', %4, %5, %6, %7, %8, %9, %10, %11, %12, %13, %14, %15)")
            .arg(curtime.toString("yyyy-MM-dd hh:mm:00"))
            .arg(m_station_id)
            .arg(curtime.toString("yyyy-MM-dd hh:mm:00"))
            .arg(m_airpressure_coef)
            .arg(m_humidity_coef)
            .arg(m_radiation_coef)
            .arg(m_defaultValues["radiation_fz_coef"])
            .arg(m_defaultValues["scatter_coef"])
            .arg(m_temperature_coef)
            .arg(m_winddirection_coef)
            .arg(m_windspeed_coef)
            .arg(m_rainfall_coef)           // 新增
            .arg(m_cloud_coef)              // 新增
            .arg(m_power_coef)              // 新增
            .arg(m_meteorological_coef);    // 新增
    }

    QSqlQuery query(m_dbManager->m_temporaryDb);
    if (!query.exec(sql)) {
        append_log(QString("Failed to save factor parameters: %1").arg(query.lastError().text()));
        append_log(QString("SQL: %1").arg(sql));
        log_test_step("save_factors_db", 3, 2, "execute_query",
                     "config_calc_paras_dlg", "saveFactorParamsToDatabase",
                     "query_executed", "false");
        return false;
    }

    log_test_step("save_factors_db", 3, 2, "execute_query",
                 "config_calc_paras_dlg", "saveFactorParamsToDatabase",
                 "query_executed", "true");

    append_log(QString("All factor parameters saved to database successfully (station_id: %1, curtime: %2)")
              .arg(m_station_id)
              .arg(curtime.toString("yyyy-MM-dd hh:mm:ss")));
    log_test_step("save_factors_db", 3, 3, "saving_complete",
                 "config_calc_paras_dlg", "saveFactorParamsToDatabase",
                 "final_result", "success");

    return true;
}

QDateTime config_calc_paras_dlg::getRoundedDateTime() const
{
    QDateTime now = QDateTime::currentDateTime();
    int minute = now.time().minute();
    int roundedMinute;

    if (minute < 15) {
        roundedMinute = 0;
    } else if (minute < 30) {
        roundedMinute = 15;
    } else if (minute < 45) {
        roundedMinute = 30;
    } else {
        roundedMinute = 45;
    }

    QTime roundedTime(now.time().hour(), roundedMinute, 0);
    return QDateTime(now.date(), roundedTime);
}

// 更新测试数据库按钮的点击处理函数
void config_calc_paras_dlg::on_test_database_btn_clicked()
{
    log_test_step("test_database_button", 3, 1, "button_clicked",
                 "config_calc_paras_dlg", "on_test_database_btn_clicked",
                 "button_name", "test_database_btn");

    append_log("Testing database connection...");

    bool success = testDatabaseConnection();

    log_test_step("test_database_button", 3, 2, "test_executed",
                 "config_calc_paras_dlg", "on_test_database_btn_clicked",
                 "test_result", success ? "success" : "failed");

    if (success) {
        append_log("Database connection test completed successfully");
        log_test_step("test_database_button", 3, 3, "test_complete",
                     "config_calc_paras_dlg", "on_test_database_btn_clicked",
                     "final_result", "success");

        QMessageBox::information(this,
                                      "Database Test Result",
                                      "✅ Database connection test successful!\n\n"
                                      "Connection established and basic query executed successfully.");
    }
    else
    {
        append_log("Database connection test failed");
        log_test_step("test_database_button", 3, 3, "test_complete",
                     "config_calc_paras_dlg", "on_test_database_btn_clicked",
                     "final_result", "failed");

        QMessageBox::critical(this,
                                   "Database Test Result",
                                   "❌ Database connection test failed!\n\n"
                                   "Please check:\n"
                                   "• Database configuration\n"
                                   "• Network connection\n"
                                   "• Database server status");
           }

}



void config_calc_paras_dlg::initDefaultValues()
{
    // 初始化站点ID - 第三批次新增
    m_station_id = "default_station";
    m_defaultValues["station_id"] = m_station_id;

    // Initialize illumination parameter default values
    m_defaultValues["cal_ill_m_phi"] = "39.9";
    m_defaultValues["cal_ill_m_pvmodule_beta"] = "30.0";
    m_defaultValues["cal_ill_m_pvmodule_gamma"] = "0.0";
    m_defaultValues["cal_ill_m_h"] = "45.0";
    m_defaultValues["cal_ill_m_gamma"] = "0.0";
    m_defaultValues["cal_ill_m_theta_z"] = "45.0";
    m_defaultValues["cal_ill_m_theta"] = "30.0";
    m_defaultValues["cal_ill_m_delta"] = "23.45";
    m_defaultValues["cal_ill_m_omega"] = "15.0";
    m_defaultValues["cal_ill_m_dayyear"] = "173";
    m_defaultValues["cal_ill_m_ai"] = "0.87";
    m_defaultValues["cal_ill_m_bif"] = "0.5";
    m_defaultValues["cal_ill_m_Hi"] = "1000.0";
    m_defaultValues["cal_ill_m_a"] = "0.7";
    m_defaultValues["cal_ill_m_b"] = "0.078";
    m_defaultValues["cal_ill_m_c"] = "0.32";
    m_defaultValues["cal_ill_m_fn_1"] = "1.0";
    m_defaultValues["cal_ill_m_fn_2"] = "0.5";
    m_defaultValues["cal_ill_m_fn_3"] = "0.2";
    m_defaultValues["cal_ill_type"] = "Standard Calculation";

    // Initialize power parameter default values
    m_defaultValues["cal_power_DEFAULT_INI_m_count"] = "1";
    m_defaultValues["cal_power_DEFAULT_AGING_LOSS"] = "0.02";
    m_defaultValues["cal_power_DEFAULT_MISMATCH_LOSS"] = "0.03";
    m_defaultValues["cal_power_DEFAULT_DUST_LOSS"] = "0.05";
    m_defaultValues["cal_power_DEFAULT_LINE_LOSS"] = "0.02";
    m_defaultValues["cal_power_DEFAULT_STATION_LOSS"] = "0.01";
    m_defaultValues["cal_power_DEFAULT_INI_f_n1"] = "1.0";
    m_defaultValues["cal_power_DEFAULT_INI_f_n2"] = "0.8";
    m_defaultValues["cal_power_DEFAULT_INI_f_n3"] = "0.6";
    m_defaultValues["cal_power_DEFAULT_INI_f_A"] = "1000.0";
    m_defaultValues["cal_power_DEFAULT_INI_f_Ta"] = "25.0";
    m_defaultValues["cal_power_DEFAULT_INI_f_Tw"] = "1.0";

    // Initialize factor default values
    m_defaultValues["airpressure_coef"] = "0.0001";
    m_defaultValues["humidity_coef"] = "0.001";
    m_defaultValues["radiation_coef"] = "1.0";
    m_defaultValues["radiation_fz_coef"] = "0.95";
    m_defaultValues["scatter_coef"] = "0.015";
    m_defaultValues["temperature_coef"] = "0.004";
    m_defaultValues["winddirection_coef"] = "0.005";
    m_defaultValues["windspeed_coef"] = "0.008";



    // 新增：地理经度相关默认值
       m_defaultValues["geographic_longitude"] = "118.4";           // 北京经度
       m_defaultValues["coefficient_a"] = "0.7";
       m_defaultValues["irradiance_utilization"] = "0.85";

       // 新增：功率相关默认值
       m_defaultValues["rated_power"] = "1000";
       m_defaultValues["component_count"] = "100";
       m_defaultValues["inverter_efficiency"] = "0.98";

       // 新增：影响因子默认值
       m_defaultValues["rainfall_coef"] = "0.002";
       m_defaultValues["cloud_coef"] = "0.01";
       m_defaultValues["power_coef"] = "1.0";
       m_defaultValues["meteorological_coef"] = "0.95";
}

// ... [保持其他代码不变]

bool config_calc_paras_dlg::saveConfigToJson()
{
    QJsonObject config;

    // 保存站点ID - 第三批次新增
    config["station_id"] = m_station_id;

    // Save illumination parameters
    QJsonObject illuminationParams;
    illuminationParams["cal_ill_m_phi"] = m_cal_ill_m_phi;
    illuminationParams["cal_ill_m_pvmodule_beta"] = m_cal_ill_m_pvmodule_beta;
    illuminationParams["cal_ill_m_pvmodule_gamma"] = m_cal_ill_m_pvmodule_gamma;
    illuminationParams["cal_ill_m_h"] = m_cal_ill_m_h;
    illuminationParams["cal_ill_m_gamma"] = m_cal_ill_m_gamma;
    illuminationParams["cal_ill_m_theta_z"] = m_cal_ill_m_theta_z;
    illuminationParams["cal_ill_m_theta"] = m_cal_ill_m_theta;
    illuminationParams["cal_ill_m_delta"] = m_cal_ill_m_delta;
    illuminationParams["cal_ill_m_omega"] = m_cal_ill_m_omega;
    illuminationParams["cal_ill_m_dayyear"] = m_cal_ill_m_dayyear;
    illuminationParams["cal_ill_m_ai"] = m_cal_ill_m_ai;
    illuminationParams["cal_ill_m_bif"] = m_cal_ill_m_bif;
    illuminationParams["cal_ill_m_Hi"] = m_cal_ill_m_Hi;
    illuminationParams["cal_ill_m_a"] = m_cal_ill_m_a;
    illuminationParams["cal_ill_m_b"] = m_cal_ill_m_b;
    illuminationParams["cal_ill_m_c"] = m_cal_ill_m_c;
    illuminationParams["cal_ill_m_fn_1"] = m_cal_ill_m_fn_1;
    illuminationParams["cal_ill_m_fn_2"] = m_cal_ill_m_fn_2;
    illuminationParams["cal_ill_m_fn_3"] = m_cal_ill_m_fn_3;
    illuminationParams["cal_ill_type"] = m_cal_ill_type;

    // 新增：保存地理经度相关参数
        illuminationParams["geographic_longitude"] = m_geographic_longitude;
        illuminationParams["coefficient_a"] = m_coefficient_a;
        illuminationParams["irradiance_utilization"] = m_irradiance_utilization;

    config["illumination"] = illuminationParams;






    // Save power parameters
    QJsonObject powerParams;
    powerParams["cal_power_DEFAULT_INI_m_count"] = m_cal_power_DEFAULT_INI_m_count;
    powerParams["cal_power_DEFAULT_AGING_LOSS"] = m_cal_power_DEFAULT_AGING_LOSS;
    powerParams["cal_power_DEFAULT_MISMATCH_LOSS"] = m_cal_power_DEFAULT_MISMATCH_LOSS;
    powerParams["cal_power_DEFAULT_DUST_LOSS"] = m_cal_power_DEFAULT_DUST_LOSS;
    powerParams["cal_power_DEFAULT_LINE_LOSS"] = m_cal_power_DEFAULT_LINE_LOSS;
    powerParams["cal_power_DEFAULT_STATION_LOSS"] = m_cal_power_DEFAULT_STATION_LOSS;
    powerParams["cal_power_DEFAULT_INI_f_n1"] = m_cal_power_DEFAULT_INI_f_n1;
    powerParams["cal_power_DEFAULT_INI_f_n2"] = m_cal_power_DEFAULT_INI_f_n2;
    powerParams["cal_power_DEFAULT_INI_f_n3"] = m_cal_power_DEFAULT_INI_f_n3;
    powerParams["cal_power_DEFAULT_INI_f_A"] = m_cal_power_DEFAULT_INI_f_A;
    powerParams["cal_power_DEFAULT_INI_f_Ta"] = m_cal_power_DEFAULT_INI_f_Ta;
    powerParams["cal_power_DEFAULT_INI_f_Tw"] = m_cal_power_DEFAULT_INI_f_Tw;
    // 新增：保存功率相关参数
       powerParams["rated_power"] = m_rated_power;
       powerParams["component_count"] = m_component_count;
       powerParams["inverter_efficiency"] = m_inverter_efficiency;
    config["power"] = powerParams;

    // Save factor parameters
    QJsonObject factorParams;
    factorParams["airpressure_coef"] = m_airpressure_coef;
    factorParams["humidity_coef"] = m_humidity_coef;
    factorParams["radiation_coef"] = m_radiation_coef;
    factorParams["radiation_fz_coef"] = m_radiation_fz_coef;
    factorParams["scatter_coef"] = m_scatter_coef;
    factorParams["temperature_coef"] = m_temperature_coef;
    factorParams["winddirection_coef"] = m_winddirection_coef;
    factorParams["windspeed_coef"] = m_windspeed_coef;


    // 新增：保存影响因子参数
       factorParams["rainfall_coef"] = m_rainfall_coef;
       factorParams["cloud_coef"] = m_cloud_coef;
       factorParams["power_coef"] = m_power_coef;
       factorParams["meteorological_coef"] = m_meteorological_coef;
    config["factors"] = factorParams;

    // Save metadata
    config["last_saved"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    config["version"] = "1.0";

    // Save to file
    QString configFile = getConfigFilePath();
    QDir configDir = QFileInfo(configFile).dir();
    if (!configDir.exists()) {
        if (!configDir.mkpath(".")) {
            append_log(QString("Failed to create config directory: %1").arg(configDir.path()));
            return false;
        }
    }

    QFile file(configFile);
    if (!file.open(QIODevice::WriteOnly)) {
        append_log(QString("Failed to open config file for writing: %1").arg(configFile));
        return false;
    }

    QJsonDocument doc(config);
    file.write(doc.toJson());
    file.close();

    append_log(QString("Configuration saved to: %1").arg(configFile));
    return true;
}

bool config_calc_paras_dlg::loadConfigFromJson()
{
    QString configFile = getConfigFilePath();
    QFile file(configFile);

    if (!file.exists()) {
        append_log(QString("Config file does not exist: %1").arg(configFile));
        return false;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        append_log(QString("Failed to open config file for reading: %1").arg(configFile));
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        append_log("Failed to parse JSON config file");
        return false;
    }

    QJsonObject config = doc.object();

    // 加载站点ID - 第三批次新增
    if (config.contains("station_id")) {
        m_station_id = config["station_id"].toString();
        append_log(QString("Loaded station_id: %1").arg(m_station_id));
    }

    // Load illumination parameters
    if (config.contains("illumination")) {
        QJsonObject illuminationParams = config["illumination"].toObject();

        if (illuminationParams.contains("cal_ill_m_phi"))
            ui->cal_ill_m_phi->setText(illuminationParams["cal_ill_m_phi"].toString());
        if (illuminationParams.contains("cal_ill_m_pvmodule_beta"))
            ui->cal_ill_m_pvmodule_beta->setText(illuminationParams["cal_ill_m_pvmodule_beta"].toString());
        if (illuminationParams.contains("cal_ill_m_pvmodule_gamma"))
            ui->cal_ill_m_pvmodule_gamma->setText(illuminationParams["cal_ill_m_pvmodule_gamma"].toString());
        if (illuminationParams.contains("cal_ill_m_h"))
            ui->cal_ill_m_h->setText(illuminationParams["cal_ill_m_h"].toString());
        if (illuminationParams.contains("cal_ill_m_gamma"))
            ui->cal_ill_m_gamma->setText(illuminationParams["cal_ill_m_gamma"].toString());
        if (illuminationParams.contains("cal_ill_m_theta_z"))
            ui->cal_ill_m_theta_z->setText(illuminationParams["cal_ill_m_theta_z"].toString());
        if (illuminationParams.contains("cal_ill_m_theta"))
            ui->cal_ill_m_theta->setText(illuminationParams["cal_ill_m_theta"].toString());
        if (illuminationParams.contains("cal_ill_m_delta"))
            ui->cal_ill_m_delta->setText(illuminationParams["cal_ill_m_delta"].toString());
        if (illuminationParams.contains("cal_ill_m_omega"))
            ui->cal_ill_m_omega->setText(illuminationParams["cal_ill_m_omega"].toString());
        if (illuminationParams.contains("cal_ill_m_dayyear"))
            ui->cal_ill_m_dayyear->setText(illuminationParams["cal_ill_m_dayyear"].toString());
        if (illuminationParams.contains("cal_ill_m_ai"))
            ui->cal_ill_m_ai->setText(illuminationParams["cal_ill_m_ai"].toString());
        if (illuminationParams.contains("cal_ill_m_bif"))
            ui->cal_ill_m_bif->setText(illuminationParams["cal_ill_m_bif"].toString());
        if (illuminationParams.contains("cal_ill_m_Hi"))
            ui->cal_ill_m_Hi->setText(illuminationParams["cal_ill_m_Hi"].toString());
        if (illuminationParams.contains("cal_ill_m_a"))
            ui->cal_ill_m_a->setText(illuminationParams["cal_ill_m_a"].toString());
        if (illuminationParams.contains("cal_ill_m_b"))
            ui->cal_ill_m_b->setText(illuminationParams["cal_ill_m_b"].toString());
        if (illuminationParams.contains("cal_ill_m_c"))
            ui->cal_ill_m_c->setText(illuminationParams["cal_ill_m_c"].toString());
        if (illuminationParams.contains("cal_ill_m_fn_1"))
            ui->cal_ill_m_fn_1->setText(illuminationParams["cal_ill_m_fn_1"].toString());
        if (illuminationParams.contains("cal_ill_m_fn_2"))
            ui->cal_ill_m_fn_2->setText(illuminationParams["cal_ill_m_fn_2"].toString());
        if (illuminationParams.contains("cal_ill_m_fn_3"))
            ui->cal_ill_m_fn_3->setText(illuminationParams["cal_ill_m_fn_3"].toString());
        if (illuminationParams.contains("cal_ill_type"))
            ui->cal_ill_type->setText(illuminationParams["cal_ill_type"].toString());

        // 新增：加载地理经度相关参数
                if (illuminationParams.contains("geographic_longitude"))
                    ui->geographic_longitude->setText(illuminationParams["geographic_longitude"].toString());
                if (illuminationParams.contains("coefficient_a"))
                    ui->coefficient_a->setText(illuminationParams["coefficient_a"].toString());
                if (illuminationParams.contains("irradiance_utilization"))
                    ui->irradiance_utilization->setText(illuminationParams["irradiance_utilization"].toString());

    }

    // Load power parameters
    if (config.contains("power")) {
        QJsonObject powerParams = config["power"].toObject();

        if (powerParams.contains("cal_power_DEFAULT_INI_m_count"))
            ui->cal_power_DEFAULT_INI_m_count->setText(powerParams["cal_power_DEFAULT_INI_m_count"].toString());
        if (powerParams.contains("cal_power_DEFAULT_AGING_LOSS"))
            ui->cal_power_DEFAULT_AGING_LOSS->setText(powerParams["cal_power_DEFAULT_AGING_LOSS"].toString());
        if (powerParams.contains("cal_power_DEFAULT_MISMATCH_LOSS"))
            ui->cal_power_DEFAULT_MISMATCH_LOSS->setText(powerParams["cal_power_DEFAULT_MISMATCH_LOSS"].toString());
        if (powerParams.contains("cal_power_DEFAULT_DUST_LOSS"))
            ui->cal_power_DEFAULT_DUST_LOSS->setText(powerParams["cal_power_DEFAULT_DUST_LOSS"].toString());
        if (powerParams.contains("cal_power_DEFAULT_LINE_LOSS"))
            ui->cal_power_DEFAULT_LINE_LOSS->setText(powerParams["cal_power_DEFAULT_LINE_LOSS"].toString());
        if (powerParams.contains("cal_power_DEFAULT_STATION_LOSS"))
            ui->cal_power_DEFAULT_STATION_LOSS->setText(powerParams["cal_power_DEFAULT_STATION_LOSS"].toString());
        if (powerParams.contains("cal_power_DEFAULT_INI_f_n1"))
            ui->cal_power_DEFAULT_INI_f_n1->setText(powerParams["cal_power_DEFAULT_INI_f_n1"].toString());
        if (powerParams.contains("cal_power_DEFAULT_INI_f_n2"))
            ui->cal_power_DEFAULT_INI_f_n2->setText(powerParams["cal_power_DEFAULT_INI_f_n2"].toString());
        if (powerParams.contains("cal_power_DEFAULT_INI_f_n3"))
            ui->cal_power_DEFAULT_INI_f_n3->setText(powerParams["cal_power_DEFAULT_INI_f_n3"].toString());
        if (powerParams.contains("cal_power_DEFAULT_INI_f_A"))
            ui->cal_power_DEFAULT_INI_f_A->setText(powerParams["cal_power_DEFAULT_INI_f_A"].toString());
        if (powerParams.contains("cal_power_DEFAULT_INI_f_Ta"))
            ui->cal_power_DEFAULT_INI_f_Ta->setText(powerParams["cal_power_DEFAULT_INI_f_Ta"].toString());
        if (powerParams.contains("cal_power_DEFAULT_INI_f_Tw"))
            ui->cal_power_DEFAULT_INI_f_Tw->setText(powerParams["cal_power_DEFAULT_INI_f_Tw"].toString());

        // 新增：加载功率相关参数
                if (powerParams.contains("rated_power"))
                    ui->rated_power->setText(powerParams["rated_power"].toString());
                if (powerParams.contains("component_count"))
                    ui->component_count->setText(powerParams["component_count"].toString());
                if (powerParams.contains("inverter_efficiency"))
                    ui->inverter_efficiency->setText(powerParams["inverter_efficiency"].toString());

    }

    // Load factor parameters
    if (config.contains("factors")) {
        QJsonObject factorParams = config["factors"].toObject();

        if (factorParams.contains("airpressure_coef"))
            ui->airpressure_coef->setText(factorParams["airpressure_coef"].toString());
        if (factorParams.contains("humidity_coef"))
            ui->humidity_coef->setText(factorParams["humidity_coef"].toString());
        if (factorParams.contains("radiation_coef"))
            ui->radiation_coef->setText(factorParams["radiation_coef"].toString());
      /*  if (factorParams.contains("radiation_fz_coef"))
            ui->radiation_fz_coef->setText(factorParams["radiation_fz_coef"].toString());
        if (factorParams.contains("scatter_coef"))
            ui->scatter_coef->setText(factorParams["scatter_coef"].toString());*/
        if (factorParams.contains("temperature_coef"))
            ui->temperature_coef->setText(factorParams["temperature_coef"].toString());
        if (factorParams.contains("winddirection_coef"))
            ui->winddirection_coef->setText(factorParams["winddirection_coef"].toString());
        if (factorParams.contains("windspeed_coef"))
            ui->windspeed_coef->setText(factorParams["windspeed_coef"].toString());

        // 新增：加载影响因子参数
               if (factorParams.contains("rainfall_coef"))
                   ui->rainfall_coef->setText(factorParams["rainfall_coef"].toString());
               if (factorParams.contains("cloud_coef"))
                   ui->cloud_coef->setText(factorParams["cloud_coef"].toString());
               if (factorParams.contains("power_coef"))
                   ui->power_coef->setText(factorParams["power_coef"].toString());
               if (factorParams.contains("meteorological_coef"))
                   ui->meteorological_coef->setText(factorParams["meteorological_coef"].toString());
    }

    // Update member variables
    applyIlluminationParams();
    applyPowerParams();
    applyFactorParams();

    append_log(QString("Configuration loaded from: %1").arg(configFile));
    return true;
}

// ... [保持其他代码不变]



// ============================================================================
// 第四批次新增：重置功能和完整集成
// ============================================================================

bool config_calc_paras_dlg::loadParametersFromDatabase()
{
    log_test_step("load_from_database", 6, 1, "start_loading",
                 "config_calc_paras_dlg", "loadParametersFromDatabase",
                 "step", "1/6");

    if (!checkDatabaseConnection()) {
        append_log("Failed to connect to database for loading");
        log_test_step("load_from_database", 6, 2, "check_connection",
                     "config_calc_paras_dlg", "loadParametersFromDatabase",
                     "connection_available", "false");
        return false;
    }

    log_test_step("load_from_database", 6, 2, "check_connection",
                 "config_calc_paras_dlg", "loadParametersFromDatabase",
                 "connection_available", "true");

    // Ensure tables exist
    if (!createTablesIfNotExist()) {
        append_log("Failed to create/verify database tables");
        log_test_step("load_from_database", 6, 3, "create_tables",
                     "config_calc_paras_dlg", "loadParametersFromDatabase",
                     "tables_created", "false");
        return false;
    }

    log_test_step("load_from_database", 6, 3, "create_tables",
                 "config_calc_paras_dlg", "loadParametersFromDatabase",
                 "tables_created", "true");

    bool allSuccess = true;

    // Load latest parameters from database
    bool illuminationLoaded = loadLatestIlluminationParams();
    log_test_step("load_from_database", 6, 4, "load_illumination",
                 "config_calc_paras_dlg", "loadParametersFromDatabase",
                 "illumination_loaded", illuminationLoaded ? "true" : "false");

    bool powerLoaded = loadLatestPowerParams();
    log_test_step("load_from_database", 6, 5, "load_power",
                 "config_calc_paras_dlg", "loadParametersFromDatabase",
                 "power_loaded", powerLoaded ? "true" : "false");

    bool factorLoaded = loadLatestFactorParams();
    log_test_step("load_from_database", 6, 6, "load_factors",
                 "config_calc_paras_dlg", "loadParametersFromDatabase",
                 "factors_loaded", factorLoaded ? "true" : "false");

    allSuccess = illuminationLoaded && powerLoaded && factorLoaded;

    if (allSuccess) {
        append_log("All parameters loaded from database successfully");
    } else {
        append_log("Some parameters failed to load from database");
    }

    return allSuccess;
}

bool config_calc_paras_dlg::loadLatestParametersFromDatabase()
{
    return loadParametersFromDatabase();
}

bool config_calc_paras_dlg::loadLatestIlluminationParams()
{
    log_test_step("load_illumination_db", 3, 1, "start_loading",
                 "config_calc_paras_dlg", "loadLatestIlluminationParams",
                 "step", "1/3");

    // 获取最新的记录（按 curtime 倒序）
    QString sql = "SELECT * FROM cal_paras ORDER BY curtime DESC LIMIT 1";

    QSqlQuery query(m_dbManager->m_temporaryDb);
    if (!query.exec(sql)) {
        append_log(QString("Failed to load illumination parameters: %1").arg(query.lastError().text()));
        log_test_step("load_illumination_db", 3, 2, "execute_query",
                     "config_calc_paras_dlg", "loadLatestIlluminationParams",
                     "query_executed", "false");
        return false;
    }

    log_test_step("load_illumination_db", 3, 2, "execute_query",
                 "config_calc_paras_dlg", "loadLatestIlluminationParams",
                 "query_executed", "true");

    if (query.next()) {
        // 从数据库加载数据到成员变量 - 原有字段
        m_cal_ill_m_phi = query.value("cal_ill_m_φ").toString();
        m_cal_ill_m_pvmodule_beta = query.value("cal_ill_m_pvmoduleβ").toString();
        m_cal_ill_m_pvmodule_gamma = query.value("cal_ill_m_pvmoduleγ").toString();
        m_cal_ill_m_h = query.value("cal_ill_m_h").toString();
        m_cal_ill_m_gamma = query.value("cal_ill_m_γ").toString();
        m_cal_ill_m_theta_z = query.value("cal_ill_m_θz").toString();
        m_cal_ill_m_theta = query.value("cal_ill_m_Θ").toString();
        m_cal_ill_m_delta = query.value("cal_ill_m_δ").toString();
        m_cal_ill_m_omega = query.value("cal_ill_m_ω").toString();
        m_cal_ill_m_dayyear = query.value("cal_ill_m_dayyear").toString();
        m_cal_ill_m_ai = query.value("cal_ill_m_ai").toString();
        m_cal_ill_m_bif = query.value("cal_ill_m_bif").toString();
        m_cal_ill_m_Hi = query.value("cal_ill_m_Hi").toString();
        m_cal_ill_m_a = query.value("cal_ill_m_a").toString();
        m_cal_ill_m_b = query.value("cal_ill_m_b").toString();
        m_cal_ill_m_c = query.value("cal_ill_m_c").toString();
        m_cal_ill_m_fn_1 = query.value("cal_ill_m_fn_1").toString();
        m_cal_ill_m_fn_2 = query.value("cal_ill_m_fn_2").toString();
        m_cal_ill_m_fn_3 = query.value("cal_ill_m_fn_3").toString();
        m_cal_ill_type = query.value("cal_ill_type").toString();

        // 新增：读取地理经度相关参数
        m_geographic_longitude = query.value("geographic_longitude").toString();
        m_coefficient_a = query.value("coefficient_a").toString();
        m_irradiance_utilization = query.value("irradiance_utilization").toString();

        // 新增：读取功率相关参数
        m_rated_power = query.value("rated_power").toString();
        m_component_count = query.value("component_count").toString();
        m_inverter_efficiency = query.value("inverter_efficiency").toString();

        // 更新UI - 原有字段
        ui->cal_ill_m_phi->setText(m_cal_ill_m_phi);
        ui->cal_ill_m_pvmodule_beta->setText(m_cal_ill_m_pvmodule_beta);
        ui->cal_ill_m_pvmodule_gamma->setText(m_cal_ill_m_pvmodule_gamma);
        ui->cal_ill_m_h->setText(m_cal_ill_m_h);
        ui->cal_ill_m_gamma->setText(m_cal_ill_m_gamma);
        ui->cal_ill_m_theta_z->setText(m_cal_ill_m_theta_z);
        ui->cal_ill_m_theta->setText(m_cal_ill_m_theta);
        ui->cal_ill_m_delta->setText(m_cal_ill_m_delta);
        ui->cal_ill_m_omega->setText(m_cal_ill_m_omega);
        ui->cal_ill_m_dayyear->setText(m_cal_ill_m_dayyear);
        ui->cal_ill_m_ai->setText(m_cal_ill_m_ai);
        ui->cal_ill_m_bif->setText(m_cal_ill_m_bif);
        ui->cal_ill_m_Hi->setText(m_cal_ill_m_Hi);
        ui->cal_ill_m_a->setText(m_cal_ill_m_a);
        ui->cal_ill_m_b->setText(m_cal_ill_m_b);
        ui->cal_ill_m_c->setText(m_cal_ill_m_c);
        ui->cal_ill_m_fn_1->setText(m_cal_ill_m_fn_1);
        ui->cal_ill_m_fn_2->setText(m_cal_ill_m_fn_2);
        ui->cal_ill_m_fn_3->setText(m_cal_ill_m_fn_3);
        ui->cal_ill_type->setText(m_cal_ill_type);

        // 修复：更新新增字段的UI - 使用正确的控件
        ui->geographic_longitude->setText(m_geographic_longitude);
        ui->coefficient_a->setText(m_coefficient_a);
        ui->irradiance_utilization->setText(m_irradiance_utilization);

        // 更新功率相关字段的UI
        ui->rated_power->setText(m_rated_power);
        ui->component_count->setText(m_component_count);
        ui->inverter_efficiency->setText(m_inverter_efficiency);


        // 调试信息：显示读取到的值
                append_log(QString("Loaded geographic_longitude: %1").arg(m_geographic_longitude));
                append_log(QString("Loaded coefficient_a: %1").arg(m_coefficient_a));
                append_log(QString("Loaded irradiance_utilization: %1").arg(m_irradiance_utilization));
                append_log(QString("Loaded rated_power: %1").arg(m_rated_power));
                append_log(QString("Loaded component_count: %1").arg(m_component_count));
                append_log(QString("Loaded inverter_efficiency: %1").arg(m_inverter_efficiency));


        append_log("Illumination and related parameters loaded from database successfully");
        log_test_step("load_illumination_db", 3, 3, "loading_complete",
                     "config_calc_paras_dlg", "loadLatestIlluminationParams",
                     "final_result", "success");
        return true;
    } else {
        append_log("No illumination parameters found in database");
        log_test_step("load_illumination_db", 3, 3, "loading_complete",
                     "config_calc_paras_dlg", "loadLatestIlluminationParams",
                     "final_result", "no_data");
        return false;
    }
}

bool config_calc_paras_dlg::loadLatestPowerParams()
{
    log_test_step("load_power_db", 3, 1, "start_loading",
                 "config_calc_paras_dlg", "loadLatestPowerParams",
                 "step", "1/3");

    // 获取最新的记录（按 curtime 倒序）
    QString sql = "SELECT * FROM cal_paras ORDER BY curtime DESC LIMIT 1";

    QSqlQuery query(m_dbManager->m_temporaryDb);
    if (!query.exec(sql)) {
        append_log(QString("Failed to load power parameters: %1").arg(query.lastError().text()));
        log_test_step("load_power_db", 3, 2, "execute_query",
                     "config_calc_paras_dlg", "loadLatestPowerParams",
                     "query_executed", "false");
        return false;
    }

    log_test_step("load_power_db", 3, 2, "execute_query",
                 "config_calc_paras_dlg", "loadLatestPowerParams",
                 "query_executed", "true");

    if (query.next()) {
        // 从数据库加载数据到成员变量
        m_cal_power_DEFAULT_INI_m_count = query.value("cal_power_DEFAULT_INI_m_count").toString();
        m_cal_power_DEFAULT_AGING_LOSS = query.value("cal_power_DEFAULT_AGING_LOSS").toString();
        m_cal_power_DEFAULT_MISMATCH_LOSS = query.value("cal_power_DEFAULT_MISMATCH_LOSS").toString();
        m_cal_power_DEFAULT_DUST_LOSS = query.value("cal_power_DEFAULT_DUST_LOSS").toString();
        m_cal_power_DEFAULT_LINE_LOSS = query.value("cal_power_DEFAULT_LINE_LOSS").toString();
        m_cal_power_DEFAULT_STATION_LOSS = query.value("cal_power_DEFAULT_STATION_LOSS").toString();
        m_cal_power_DEFAULT_INI_f_n1 = query.value("cal_power_DEFAULT_INI_f_n1").toString();
        m_cal_power_DEFAULT_INI_f_n2 = query.value("cal_power_DEFAULT_INI_f_n2").toString();
        m_cal_power_DEFAULT_INI_f_n3 = query.value("cal_power_DEFAULT_INI_f_n3").toString();
        m_cal_power_DEFAULT_INI_f_A = query.value("cal_power_DEFAULT_INI_f_A").toString();
        m_cal_power_DEFAULT_INI_f_Ta = query.value("cal_power_DEFAULT_INI_f_Ta").toString();
        m_cal_power_DEFAULT_INI_f_Tw = query.value("cal_power_DEFAULT_INI_f_Tw").toString();

        // 更新UI
        ui->cal_power_DEFAULT_INI_m_count->setText(m_cal_power_DEFAULT_INI_m_count);
        ui->cal_power_DEFAULT_AGING_LOSS->setText(m_cal_power_DEFAULT_AGING_LOSS);
        ui->cal_power_DEFAULT_MISMATCH_LOSS->setText(m_cal_power_DEFAULT_MISMATCH_LOSS);
        ui->cal_power_DEFAULT_DUST_LOSS->setText(m_cal_power_DEFAULT_DUST_LOSS);
        ui->cal_power_DEFAULT_LINE_LOSS->setText(m_cal_power_DEFAULT_LINE_LOSS);
        ui->cal_power_DEFAULT_STATION_LOSS->setText(m_cal_power_DEFAULT_STATION_LOSS);
        ui->cal_power_DEFAULT_INI_f_n1->setText(m_cal_power_DEFAULT_INI_f_n1);
        ui->cal_power_DEFAULT_INI_f_n2->setText(m_cal_power_DEFAULT_INI_f_n2);
        ui->cal_power_DEFAULT_INI_f_n3->setText(m_cal_power_DEFAULT_INI_f_n3);
        ui->cal_power_DEFAULT_INI_f_A->setText(m_cal_power_DEFAULT_INI_f_A);
        ui->cal_power_DEFAULT_INI_f_Ta->setText(m_cal_power_DEFAULT_INI_f_Ta);
        ui->cal_power_DEFAULT_INI_f_Tw->setText(m_cal_power_DEFAULT_INI_f_Tw);

        append_log("Power parameters loaded from database successfully");
        log_test_step("load_power_db", 3, 3, "loading_complete",
                     "config_calc_paras_dlg", "loadLatestPowerParams",
                     "final_result", "success");
        return true;
    } else {
        append_log("No power parameters found in database");
        log_test_step("load_power_db", 3, 3, "loading_complete",
                     "config_calc_paras_dlg", "loadLatestPowerParams",
                     "final_result", "no_data");
        return false;
    }
}

bool config_calc_paras_dlg::loadLatestFactorParams()
{
    log_test_step("load_factors_db", 3, 1, "start_loading",
                 "config_calc_paras_dlg", "loadLatestFactorParams",
                 "step", "1/3");

    // 获取最新的记录（按 curtime 倒序）
    QString sql = QString("SELECT * FROM fit2_power WHERE station_id = '%1' ORDER BY curtime DESC LIMIT 1")
        .arg(m_station_id);

    QSqlQuery query(m_dbManager->m_temporaryDb);
    if (!query.exec(sql)) {
        append_log(QString("Failed to load factor parameters: %1").arg(query.lastError().text()));
        log_test_step("load_factors_db", 3, 2, "execute_query",
                     "config_calc_paras_dlg", "loadLatestFactorParams",
                     "query_executed", "false");
        return false;
    }

    log_test_step("load_factors_db", 3, 2, "execute_query",
                 "config_calc_paras_dlg", "loadLatestFactorParams",
                 "query_executed", "true");

    if (query.next()) {
        // 从数据库加载数据到成员变量 - 原有字段
        m_airpressure_coef = query.value("airpressure_coef").toString();
        m_humidity_coef = query.value("humidity_coef").toString();
        m_radiation_coef = query.value("radiation_coef").toString();
        m_radiation_fz_coef = query.value("radiation_fz_coef").toString();
        m_scatter_coef = query.value("scatter_coef").toString();
        m_temperature_coef = query.value("temperature_coef").toString();
        m_winddirection_coef = query.value("winddirection_coef").toString();
        m_windspeed_coef = query.value("windspeed_coef").toString();

        // 新增：读取影响因子参数
        m_rainfall_coef = query.value("rainfall_coef").toString();
        m_cloud_coef = query.value("cloud_coef").toString();
        m_power_coef = query.value("power_coef").toString();
        m_meteorological_coef = query.value("meteorological_coef").toString();

        // 更新UI - 原有字段
        ui->airpressure_coef->setText(m_airpressure_coef);
        ui->humidity_coef->setText(m_humidity_coef);
        ui->radiation_coef->setText(m_radiation_coef);
        ui->temperature_coef->setText(m_temperature_coef);
        ui->winddirection_coef->setText(m_winddirection_coef);
        ui->windspeed_coef->setText(m_windspeed_coef);

        // 新增：更新影响因子UI
        ui->rainfall_coef->setText(m_rainfall_coef);
        ui->cloud_coef->setText(m_cloud_coef);
        ui->power_coef->setText(m_power_coef);
        ui->meteorological_coef->setText(m_meteorological_coef);

        append_log(QString("All factor parameters loaded from database successfully (station_id: %1)").arg(m_station_id));
        log_test_step("load_factors_db", 3, 3, "loading_complete",
                     "config_calc_paras_dlg", "loadLatestFactorParams",
                     "final_result", "success");
        return true;
    } else {
        append_log(QString("No factor parameters found in database for station_id: %1").arg(m_station_id));
        log_test_step("load_factors_db", 3, 3, "loading_complete",
                     "config_calc_paras_dlg", "loadLatestFactorParams",
                     "final_result", "no_data");
        return false;
    }
}

// 更新重置所有参数功能
void config_calc_paras_dlg::on_reset_all_btn_clicked()
{
    log_test_step("reset_all_button", 5, 1, "button_clicked",
                 "config_calc_paras_dlg", "on_reset_all_btn_clicked",
                 "button_name", "reset_all_btn");

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Reset",
                                 "Are you sure you want to reset all parameters?\n"
                                 "Priority: Database > Config File > Default Values",
                                 QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        append_log("Starting reset all parameters process...");

        bool resetSuccess = false;

        // 第一步：尝试从数据库加载
        if (m_databaseConnected) {
            append_log("Attempting to load parameters from database...");
            if (loadParametersFromDatabase()) {
                append_log("Parameters reset from database successfully");
                resetSuccess = true;
                log_test_step("reset_all_button", 5, 2, "reset_source",
                             "config_calc_paras_dlg", "on_reset_all_btn_clicked",
                             "source", "database");
            } else {
                append_log("Failed to load parameters from database, trying config file...");
            }
        }

        // 第二步：如果数据库失败，尝试从配置文件加载
        if (!resetSuccess) {
            append_log("Attempting to load parameters from config file...");
            if (loadConfigFromJson()) {
                append_log("Parameters reset from config file successfully");
                resetSuccess = true;
                log_test_step("reset_all_button", 5, 3, "reset_source",
                             "config_calc_paras_dlg", "on_reset_all_btn_clicked",
                             "source", "config_file");
            } else {
                append_log("Failed to load parameters from config file, using default values...");
            }
        }

        // 第三步：如果配置文件也失败，使用默认值
        if (!resetSuccess) {
            append_log("Using default values for reset...");
            setIlluminationDefaults();
            setPowerDefaults();
            setFactorDefaults();
            append_log("Parameters reset to default values successfully");
            resetSuccess = true;
            log_test_step("reset_all_button", 5, 4, "reset_source",
                         "config_calc_paras_dlg", "on_reset_all_btn_clicked",
                         "source", "default_values");
        }

        if (resetSuccess) {
            append_log("All parameters have been reset successfully!");
            log_test_step("reset_all_button", 5, 5, "reset_complete",
                         "config_calc_paras_dlg", "on_reset_all_btn_clicked",
                         "final_result", "success");
        } else {
            append_log("Failed to reset parameters from any source");
            log_test_step("reset_all_button", 5, 5, "reset_complete",
                         "config_calc_paras_dlg", "on_reset_all_btn_clicked",
                         "final_result", "failed");
        }
    } else {
        append_log("Reset operation cancelled by user");
        log_test_step("reset_all_button", 5, 5, "reset_complete",
                     "config_calc_paras_dlg", "on_reset_all_btn_clicked",
                     "final_result", "cancelled");
    }
}

// 更新加载当前值功能，实现数据库优先
void config_calc_paras_dlg::loadCurrentValues()
{
    log_test_step("load_current_values", 4, 1, "start_loading",
                 "config_calc_paras_dlg", "loadCurrentValues",
                 "step", "1/4");

    bool loaded = false;

    // 第一步：尝试从数据库加载（如果连接可用）
    if (m_databaseConnected) {
        append_log("Attempting to load parameters from database...");
        if (loadParametersFromDatabase()) {
            append_log("Parameters loaded from database successfully");
            loaded = true;
            log_test_step("load_current_values", 4, 2, "load_source",
                         "config_calc_paras_dlg", "loadCurrentValues",
                         "source", "database");
        } else {
            append_log("Failed to load parameters from database, trying config file...");
        }
    }

    // 第二步：如果数据库失败，尝试从配置文件加载
    if (!loaded) {
        append_log("Attempting to load parameters from config file...");
        if (loadConfigFromJson()) {
            append_log("Parameters loaded from file successfully");
            loaded = true;
            log_test_step("load_current_values", 4, 3, "load_source",
                         "config_calc_paras_dlg", "loadCurrentValues",
                         "source", "config_file");
        } else {
            append_log("Failed to load parameters from config file, using default values...");
        }
    }

    // 第三步：如果配置文件也失败，使用默认值
    if (!loaded) {
        setIlluminationDefaults();
        setPowerDefaults();
        setFactorDefaults();
        append_log("Loaded default values (database and config file not available)");
        log_test_step("load_current_values", 4, 4, "load_source",
                     "config_calc_paras_dlg", "loadCurrentValues",
                     "source", "default_values");
    }

    // 确保在加载后更新成员变量
       applyIlluminationParams();
       applyPowerParams();
       applyFactorParams();

    log_test_step("load_current_values", 4, 5, "loading_complete",
                 "config_calc_paras_dlg", "loadCurrentValues",
                 "final_result", "success");
}

// 更新保存所有设置按钮，包含完整的数据库保存
void config_calc_paras_dlg::on_save_all_btn_clicked()
{
    log_test_step("save_all_button", 5, 1, "button_clicked",
                 "config_calc_paras_dlg", "on_save_all_btn_clicked",
                 "button_name", "save_all_btn");

    applyIlluminationParams();
    applyPowerParams();
    applyFactorParams();

    bool fileSaved = false;
    bool dbSaved = false;

    // 保存到JSON文件
    fileSaved = saveConfigToJson();
    log_test_step("save_all_button", 5, 2, "file_save",
                 "config_calc_paras_dlg", "on_save_all_btn_clicked",
                 "file_saved", fileSaved ? "true" : "false");

    // 保存到数据库（如果连接可用）
    if (m_databaseConnected) {
        dbSaved = saveParametersToDatabase();
        log_test_step("save_all_button", 5, 3, "database_save",
                     "config_calc_paras_dlg", "on_save_all_btn_clicked",
                     "db_saved", dbSaved ? "true" : "false");
    } else {
        append_log("Database not connected, skipping database save");
        log_test_step("save_all_button", 5, 3, "database_save",
                     "config_calc_paras_dlg", "on_save_all_btn_clicked",
                     "db_saved", "skipped_no_connection");
    }

    if (fileSaved && (!m_databaseConnected || dbSaved)) {
        append_log("All parameters saved successfully!");
        log_test_step("save_all_button", 5, 4, "save_result",
                     "config_calc_paras_dlg", "on_save_all_btn_clicked",
                     "result", "success");
    } else if (fileSaved && m_databaseConnected && !dbSaved) {
        append_log("Parameters saved to file but failed to save to database");
        log_test_step("save_all_button", 5, 4, "save_result",
                     "config_calc_paras_dlg", "on_save_all_btn_clicked",
                     "result", "partial_success");
    } else if (!fileSaved && m_databaseConnected && dbSaved) {
        append_log("Parameters saved to database but failed to save to file");
        log_test_step("save_all_button", 5, 4, "save_result",
                     "config_calc_paras_dlg", "on_save_all_btn_clicked",
                     "result", "partial_success");
    } else {
        append_log("Failed to save parameters to both file and database");
        log_test_step("save_all_button", 5, 4, "save_result",
                     "config_calc_paras_dlg", "on_save_all_btn_clicked",
                     "result", "failed");
    }

    log_test_step("save_all_button", 5, 5, "save_complete",
                 "config_calc_paras_dlg", "on_save_all_btn_clicked",
                 "final_result", "complete");
}




void config_calc_paras_dlg::updateDatabaseStatusUI()
{
    QString statusText = m_databaseConnected ? "✅ Database Connected" : "❌ Database Disconnected";
    QString styleSheet = m_databaseConnected ? "color: green;" : "color: red;";

    // Update database status label if exists
    if (ui->database_status_label) {
        ui->database_status_label->setText(statusText);
        ui->database_status_label->setStyleSheet(styleSheet);
    }
}








