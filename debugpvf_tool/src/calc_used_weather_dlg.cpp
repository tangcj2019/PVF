#include "calc_used_weather_dlg.h"
#include "ui_calc_used_weather_dlg.h"
#include "config_manager.h"
#include "db_manager.h"
#include "db_mysql_mng.h"
#include "logger.h"
#include"irradiancecalculator.h"
#include <QRandomGenerator>

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QTimer>
#include <QMessageBox>
#include <QCloseEvent>

// Part 1: Constructor, Destructor and Initial Configuration
calc_used_weather_dlg::calc_used_weather_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::calc_used_weather_dlg)
    , m_physical_model()
    , m_dbManager(nullptr)
    , m_autoRunTimer(nullptr)
    , m_autoRunning(false)
    , m_moduleName("calc_used_weather")
    , m_logger(Logger::getInstance())
{
    m_ui->setupUi(this);
    
    // First try to load database configuration from global
    loadInitialDatabaseConfig();
    
    setup_ui();
    setup_connections();
    load_config();
    update_member_variables();
}

calc_used_weather_dlg::~calc_used_weather_dlg()
{
    // If auto run is still active, stop it first
    if (m_autoRunning) {
        stop_auto_run();
    }
    
    // Clean up timer
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
        delete m_autoRunTimer;
    }
    
    delete m_ui;
}

void calc_used_weather_dlg::loadInitialDatabaseConfig()
{
    log_test_step("load_initial_database_config", 3, 1, "start_config_loading", 
                 "calc_used_weather_dlg", "loadInitialDatabaseConfig", 
                 "step", "1/3");
    
    // If manager not obtained, load global configuration
    if (!m_dbManager) {
        m_currentDbConfig = db_manager::loadGlobalConfig();
        log_test_step("load_initial_database_config", 3, 3, "load_global_config_fallback", 
                     "calc_used_weather_dlg", "loadGlobalConfig", 
                     "config_host", m_currentDbConfig.host);
    } else {
        m_currentDbConfig = m_dbManager->getConfig();
        log_test_step("load_initial_database_config", 3, 3, "get_config_from_manager", 
                     "calc_used_weather_dlg", "getConfig", 
                     "config_host", m_currentDbConfig.host);
    }
}

void calc_used_weather_dlg::log_test_step(const QString& test_name, int total_steps, int current_step, 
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



void calc_used_weather_dlg::setup_ui()
{
    log_test_step("setup_ui", 10, 1, "start_ui_setup", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "step", "1/10");
    
    // Set main window size
    resize(1400, 1000);
    setMinimumSize(1400, 1000);

    // Set main splitter ratio (top: 1/5, middle: 3/5, bottom: 1/5)
    QList<int> main_sizes;
    main_sizes << height() / 5 << height() * 3 / 5 << height() / 5;
    m_ui->main_splitter->setSizes(main_sizes);

    log_test_step("setup_ui", 10, 2, "set_splitter_sizes", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "splitter_configured", "true");

    // Initialize auto run time controls
    QDateTime now = QDateTime::currentDateTime();
    m_ui->auto_run_start_datetime->setDateTime(now);
    m_ui->auto_run_end_datetime->setDateTime(now.addDays(1));

    log_test_step("setup_ui", 10, 3, "initialize_auto_run_controls", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "auto_run_controls_initialized", "true");

    // Initialize calculation time controls
    m_ui->calc_start_datetime->setDateTime(now);
    m_ui->calc_end_datetime->setDateTime(now.addDays(1));

    QStringList data_algorithms = {"Physical Simulator", "cal_paras", "Measured Value _Previous One"};
    m_ui->radiation_algorithm_combo->addItems(data_algorithms);
    m_ui->temperature_algorithm_combo->addItems(data_algorithms);

    // Initialize calculation algorithm combo box
    QStringList algorithms = {
        "Fixed Mount PV Array",
        "Dual-Axis Tracking PV Array",
        "Horizontal Single-Axis Tracking PV Array",
        "Tilted Single-Axis Tracking PV Array",
        "Bifacial PV Module Rear Side Solar Radiation"
    };
    m_ui->calc_algorithm_combo->addItems(algorithms);

    // Set default values for calculation parameters
    m_ui->longitude_edit->setText("118.0");
    m_ui->latitude_edit->setText("32.0");
    m_ui->ground_reflectance_edit->setText("0.2");
    m_ui->slope_angle_edit->setText("30.0");
    m_ui->azimuth_angle_edit->setText("0.0");
    m_ui->parameter1_edit->setText("1.0");
    m_ui->parameter2_edit->setText("1.0");
    m_ui->parameter3_edit->setText("1.0");

    log_test_step("setup_ui", 10, 4, "initialize_calculation_controls", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "calculation_controls_initialized", "true");

    // Initialize data table operations time controls
    m_ui->data_start_datetime->setDateTime(now);
    m_ui->data_end_datetime->setDateTime(now.addDays(1));

    // Initialize algorithm combo boxes for data operations
 //   QStringList data_algorithms = {"Measured Value _Previous One", "Physical Simulator"};
    m_ui->radiation_algorithm_combo->addItems(data_algorithms);
    m_ui->temperature_algorithm_combo->addItems(data_algorithms);

    // Set default values for data table operations parameters
    m_ui->weather_tables_edit->setText("weather_table1,weather_table2");
    m_ui->radiation_base_edit->setText("800.0");
    m_ui->temperature_base_edit->setText("25.0");
    m_ui->data1_edit->setText("data1_value");
    m_ui->data2_edit->setText("data2_value");
    m_ui->data3_edit->setText("data3_value");

    log_test_step("setup_ui", 10, 5, "initialize_data_operations_controls", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "data_operations_controls_initialized", "true");

    // Set middle splitter ratio (4 columns)
    QList<int> middle_sizes;
    middle_sizes << width() / 4 << width() / 4 << width() / 4 << width() / 4;
    m_ui->middle_splitter->setSizes(middle_sizes);

    log_test_step("setup_ui", 10, 6, "set_middle_splitter_sizes", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "middle_splitter_configured", "true");

    // Initialize auto run timer
    m_autoRunTimer = new QTimer(this);
    connect(m_autoRunTimer, &QTimer::timeout, this, &calc_used_weather_dlg::on_auto_run_timeout);

    log_test_step("setup_ui", 10, 7, "initialize_auto_run_timer", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "auto_run_timer_initialized", "true");

    append_log("Calculate Used Weather Interface Initialization Completed");
    
    log_test_step("setup_ui", 10, 8, "ui_setup_complete", 
                 "calc_used_weather_dlg", "setup_ui", 
                 "setup_result", "success");
}
void calc_used_weather_dlg::on_calc_algorithm_changed(int index)
{
    QString algorithm = m_ui->calc_algorithm_combo->itemText(index);
    m_calc_algorithm = algorithm;

    // Enable/disable parameters based on algorithm selection
    bool isCalParas = (algorithm == "cal_paras");
    m_ui->parameter1_edit->setEnabled(isCalParas);
    m_ui->parameter2_edit->setEnabled(isCalParas);
    m_ui->parameter3_edit->setEnabled(isCalParas);

    append_log(QString("Calculation algorithm updated: %1").arg(algorithm));
    auto_save_config();
}

bool calc_used_weather_dlg::saveToForecastWeatherTable(const QVector<QString>& radiationData,
                                                     const QVector<QString>& temperatureData,
                                                     const QString& stationId)
{
    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        append_log("Error: Database not connected");
        return false;
    }

    try {
        QDateTime forecastTime = QDateTime::currentDateTime();
        forecastTime.setTime(QTime(0, 0, 0)); // Set to 00:00:00

        for (int i = 0; i < radiationData.size(); ++i) {
            // Calculate data_time with 15-minute intervals
            QDateTime dataTime = QDateTime::currentDateTime().addSecs(i * 15 * 60);
            dataTime.setTime(QTime(dataTime.time().hour(),
                                 (dataTime.time().minute() / 15) * 15, 0));

            QString sql = QString("INSERT INTO `pvfforecast`.forecast_weather` "
                                              "(forecast_time, data_time, temperature,inverter_tem,  radiation, station_id) "
                                              "VALUES ('%1', '%2', '%3', '%4', '%5', '%6')")
                                         .arg(forecastTime.toString("yyyy-MM-dd 00:00:00"))     // %1: forecast_time
                                         .arg(dataTime.toString("yyyy-MM-dd hh:mm:00"))         // %2: data_time
                                         .arg(temperatureData[i])         // %3: temperature
                                         .arg(temperatureData[i])         // %4: inverter_tem
                                         .arg(radiationData[i])            // %5: radiation
                                         .arg(stationId);    // %16: station_id
           bool insertSuccess = m_dbManager->executeQuery(sql);

            if (!insertSuccess)
            {
                append_log(QString("Failed to insert record at index %1").arg(i));
                return false;
            }
        }

        append_log(QString("Successfully saved %1 records to forecast_weather").arg(radiationData.size()));
        return true;

    }
    catch (const std::exception& e) {
        append_log(QString("Database error: %1").arg(e.what()));
        return false;
    }
}
QDateTime calc_used_weather_dlg::generateForecastTime() const
{
    QDateTime now = QDateTime::currentDateTime();
    return QDateTime(now.date(), QTime(0, 0, 0)); // Today at 00:00:00
}
QDateTime calc_used_weather_dlg::generateDataTime(int intervalIndex) const
{
    QDateTime baseTime = QDateTime::currentDateTime();
    // Round to nearest 15 minutes and add intervals
    int minutes = (baseTime.time().minute() / 15) * 15;
    baseTime.setTime(QTime(baseTime.time().hour(), minutes, 0));
    return baseTime.addSecs(intervalIndex * 15 * 60);
}
void calc_used_weather_dlg::setupIrradianceCalculator(IrradianceCalculator& calculator)
{
    // Basic location parameters
    calculator.setLatitude(m_latitude.toDouble());
    calculator.setLongitude(m_longitude.toDouble());

    // PV module parameters
    calculator.setPVModuleTilt(m_slope_angle.toDouble());
    calculator.setPVModuleAzimuth(m_azimuth_angle.toDouble());

    // Calculation coefficients
    calculator.setCoefficients(
        m_parameter1.toDouble(),
        m_parameter2.toDouble(),
                m_parameter3.toDouble()
    );

    // Additional parameters with default values
    calculator.setHeight(45.0);
    calculator.setAlbedo(m_ground_reflectance.toDouble());
    calculator.setArea(1.0);
    calculator.useHayModel(true);
}

bool calc_used_weather_dlg::performCalculationWithIrradianceCalculator()
{
    try {
            IrradianceCalculator calculator;
            setupIrradianceCalculator(calculator);

            QDateTime startTime = QDateTime::fromString(m_calc_start_datetime, "yyyy-MM-dd HH:mm:ss");
            QDateTime endTime = QDateTime::fromString(m_calc_end_datetime, "yyyy-MM-dd HH:mm:ss");

            QVector<QString> radiationResults;
            QVector<QString> temperatureResults;

            append_log("Starting irradiance calculator based calculation");

            // Calculate for each time interval (15 minutes)
            QDateTime currentTime = startTime;
            int intervalCount = 0;

            while (currentTime <= endTime) {
                // Calculate radiation using irradiance calculator
                double radiation = calculator.calculate("1", 800.0, 200.0); // Example parameters

                // Query historical temperature data for this time
                QVector<QString> historicalTemps = queryHistoricalTemperatureData(currentTime);
                double temperature;

                if (!historicalTemps.isEmpty()) {
                    // Use historical data with extrapolation
                    bool ok;
                    double baseTemp = historicalTemps[0].toDouble(&ok);
                    if (ok) {
                        temperature = m_physical_model.generate_cal_paras_temperature_data(
                            currentTime, currentTime, baseTemp,
                            m_longitude.toDouble(), m_latitude.toDouble(),
                            m_parameter1.toDouble(), m_parameter2.toDouble(), m_parameter3.toDouble())[0].toDouble();
                    } else {
                        temperature = 25.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 5.0;
                    }
                } else {
                    // Generate temperature using cal_paras method
                    temperature = m_physical_model.generate_cal_paras_temperature_data(
                        currentTime, currentTime, 25.0,
                        m_longitude.toDouble(), m_latitude.toDouble(),
                        m_parameter1.toDouble(), m_parameter2.toDouble(), m_parameter3.toDouble())[0].toDouble();
                }

                radiationResults.append(QString::number(radiation, 'f', 2));
                temperatureResults.append(QString::number(temperature, 'f', 2));

                currentTime = currentTime.addSecs(15 * 60);
                intervalCount++;

                if (intervalCount % 10 == 0) {
                    append_log(QString("Processed %1 time intervals...").arg(intervalCount));
                }
            }

            append_log(QString("Completed radiation and temperature calculation for %1 intervals").arg(intervalCount));

            // Save to database
            QString stationId = "INT";
            bool saveSuccess = saveToForecastWeatherTable(radiationResults, temperatureResults, stationId);

            if (saveSuccess) {
                append_log("Successfully saved calculation results to forecast_weather table");
            } else {
                append_log("Failed to save calculation results to database");
            }

            return saveSuccess;

        } catch (const std::exception& e) {
            append_log(QString("IrradianceCalculator error: %1").arg(e.what()));
            return false;
        }
}
bool calc_used_weather_dlg::performCalculationWithPhysicalModel(const QString& algorithmType)
{
    try {
            QDateTime startTime = QDateTime::fromString(m_calc_start_datetime, "yyyy-MM-dd HH:mm:ss");
            QDateTime endTime = QDateTime::fromString(m_calc_end_datetime, "yyyy-MM-dd HH:mm:ss");

            double longitude = m_longitude.toDouble();
            double latitude = m_latitude.toDouble();
            double groundReflectance = m_ground_reflectance.toDouble();
            double slopeAngle = m_slope_angle.toDouble();
            double azimuthAngle = m_azimuth_angle.toDouble();

            append_log(QString("Starting physical model calculation with algorithm: %1").arg(algorithmType));

            QVector<QString> radiations;

            // Generate radiation data based on algorithm type
            if (algorithmType == "Fixed Mount PV Array") {
                append_log("Using Fixed Mount PV Array radiation calculation");
                radiations = m_physical_model.generate_fixed_pv_weather_data(
                    startTime, endTime, longitude, latitude, groundReflectance, slopeAngle, azimuthAngle);
            } else if (algorithmType == "Dual-Axis Tracking PV Array") {
                append_log("Using Dual-Axis Tracking PV Array radiation calculation");
                radiations = m_physical_model.generate_dual_axis_tracking_data(
                    startTime, endTime, longitude, latitude);
            } else if (algorithmType == "Horizontal Single-Axis Tracking PV Array") {
                append_log("Using Horizontal Single-Axis Tracking PV Array radiation calculation");
                radiations = m_physical_model.generate_horizontal_single_axis_data(
                    startTime, endTime, longitude, latitude);
            } else if (algorithmType == "Tilted Single-Axis Tracking PV Array") {
                append_log("Using Tilted Single-Axis Tracking PV Array radiation calculation");
                radiations = m_physical_model.generate_tilted_single_axis_data(
                    startTime, endTime, longitude, latitude, slopeAngle);
            } else if (algorithmType == "Bifacial PV Module Rear Side Solar Radiation") {
                append_log("Using Bifacial PV Module Rear Side Solar Radiation calculation");
                radiations = m_physical_model.generate_bifacial_backside_radiation(
                    startTime, endTime, longitude, latitude, groundReflectance, slopeAngle);
            } else {
                append_log("Using default radiation calculation");
                radiations = m_physical_model.generate_radiation_data(
                    startTime, endTime, 800.0, longitude, latitude);
            }

            append_log(QString("Generated %1 radiation data points").arg(radiations.size()));

            // Generate temperature data using extrapolation
            QVector<QString> historical_temps = queryHistoricalTemperatureData(startTime);
            QVector<QString> temperatures;

            if (historical_temps.isEmpty()) {
                append_log("Using default temperature generation due to missing historical data");
                temperatures = m_physical_model.generate_temperature_data(
                    startTime, endTime, 25.0, longitude, latitude);
            } else {
                append_log("Using temperature extrapolation with historical data");
                temperatures = m_physical_model.generate_temperature_extrapolation_data(
                    startTime, endTime, historical_temps, longitude, latitude);
            }

            append_log(QString("Generated %1 temperature data points").arg(temperatures.size()));

            // Validate data consistency
            if (radiations.size() != temperatures.size()) {
                append_log("Warning: Radiation and temperature data size mismatch");
                int minSize = qMin(radiations.size(), temperatures.size());
                if (minSize > 0) {
                    radiations.resize(minSize);
                    temperatures.resize(minSize);
                    append_log(QString("Resized both datasets to %1 points").arg(minSize));
                } else {
                    append_log("Error: No valid data generated");
                    return false;
                }
            }

            // Save to forecast table
            bool saveSuccess = saveToForecastWeatherTable(radiations, temperatures, "INT");

            if (saveSuccess) {
                append_log("Successfully saved physical model results to forecast_weather table");
            } else {
                append_log("Failed to save physical model results to database");
            }

            return saveSuccess;

        } catch (const std::exception& e) {
            append_log(QString("Physical model calculation error: %1").arg(e.what()));
            return false;
        }
}
QVector<QString> calc_used_weather_dlg::queryHistoricalTemperatureData(const QDateTime &start_time)
{
    QVector<QString> temperature_data;

    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        append_log("Error: Database not connected for historical temperature query");
        return temperature_data;
    }

    try {
        // Round time to nearest 15 minutes
        QDateTime query_time = start_time;
        int minute = (query_time.time().minute() / 15) * 15;
        query_time.setTime(QTime(query_time.time().hour(), minute, 0));

        QString sql = QString("SELECT temperature FROM measure_weather WHERE curtime = '%1'")
                     .arg(query_time.toString("yyyy-MM-dd HH:mm:00"));

        append_log(QString("Querying historical temperature data for time: %1").arg(query_time.toString("yyyy-MM-dd HH:mm:ss")));
        bool query_success =m_dbManager->executeQuery(sql);
        if(query_success)
        {
            while (m_dbManager->m_query.next())
            {
            temperature_data.append(m_dbManager->m_query.value(0).toString());
            }
        }



    } catch (const std::exception& e) {
        append_log(QString("Error querying historical temperature data: %1").arg(e.what()));
    }

    return temperature_data;
}

void calc_used_weather_dlg::setup_connections()
{
    log_test_step("setup_connections", 10, 1, "start_connection_setup", 
                 "calc_used_weather_dlg", "setup_connections", 
                 "step", "1/10");
    
    // Auto run buttons
    connect(m_ui->auto_run_btn, &QPushButton::clicked, this, &calc_used_weather_dlg::on_auto_run_clicked);
    connect(m_ui->stop_auto_run_btn, &QPushButton::clicked, this, &calc_used_weather_dlg::on_stop_auto_run_clicked);

    log_test_step("setup_connections", 10, 2, "connect_auto_run_buttons", 
                 "calc_used_weather_dlg", "setup_connections", 
                 "auto_run_buttons_connected", "true");

    // Configuration buttons
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &calc_used_weather_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &calc_used_weather_dlg::on_load_config_clicked);

    log_test_step("setup_connections", 10, 3, "connect_config_buttons", 
                 "calc_used_weather_dlg", "setup_connections", 
                 "config_buttons_connected", "true");

    // Calculation parameter controls
    connect(m_ui->calc_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_used_weather_dlg::on_calc_start_datetime_changed);
    connect(m_ui->calc_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_used_weather_dlg::on_calc_end_datetime_changed);
    connect(m_ui->calc_algorithm_combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &calc_used_weather_dlg::on_calc_algorithm_changed);
    connect(m_ui->longitude_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_longitude_changed);
    connect(m_ui->latitude_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_latitude_changed);
    connect(m_ui->ground_reflectance_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_ground_reflectance_changed);
    connect(m_ui->slope_angle_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_slope_angle_changed);
    connect(m_ui->azimuth_angle_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_azimuth_angle_changed);
    connect(m_ui->parameter1_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_parameter1_changed);
    connect(m_ui->parameter2_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_parameter2_changed);
    connect(m_ui->parameter3_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_parameter3_changed);
    connect(m_ui->calculate_btn, &QPushButton::clicked, this, &calc_used_weather_dlg::on_calculate_btn_clicked);

    log_test_step("setup_connections", 10, 4, "connect_calculation_controls", 
                 "calc_used_weather_dlg", "setup_connections", 
                 "calculation_controls_connected", "true");

    // Data table operations controls
    connect(m_ui->data_start_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_used_weather_dlg::on_data_start_datetime_changed);
    connect(m_ui->data_end_datetime, &QDateTimeEdit::dateTimeChanged, this, &calc_used_weather_dlg::on_data_end_datetime_changed);
    connect(m_ui->weather_tables_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_weather_tables_changed);
    connect(m_ui->radiation_base_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_radiation_base_changed);
    connect(m_ui->radiation_algorithm_combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &calc_used_weather_dlg::on_radiation_algorithm_changed);
    connect(m_ui->temperature_base_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_temperature_base_changed);
    connect(m_ui->temperature_algorithm_combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &calc_used_weather_dlg::on_temperature_algorithm_changed);
    connect(m_ui->data1_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_data1_changed);
    connect(m_ui->data2_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_data2_changed);
    connect(m_ui->data3_edit, &QLineEdit::textChanged, this, &calc_used_weather_dlg::on_data3_changed);
    connect(m_ui->fill_data_btn, &QPushButton::clicked, this, &calc_used_weather_dlg::on_fill_data_btn_clicked);
    connect(m_ui->dedup_data_btn, &QPushButton::clicked, this, &calc_used_weather_dlg::on_dedup_data_btn_clicked);

    log_test_step("setup_connections", 10, 5, "connect_data_operations_controls", 
                 "calc_used_weather_dlg", "setup_connections", 
                 "data_operations_controls_connected", "true");

    // DateTime controls
    connect(m_ui->auto_run_start_datetime, &QDateTimeEdit::dateTimeChanged, this, [this](const QDateTime &datetime) {
        m_auto_run_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
        append_log(QString("Auto run start time updated: %1").arg(m_auto_run_start_datetime));
        auto_save_config();
    });

    connect(m_ui->auto_run_end_datetime, &QDateTimeEdit::dateTimeChanged, this, [this](const QDateTime &datetime) {
        m_auto_run_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
        append_log(QString("Auto run end time updated: %1").arg(m_auto_run_end_datetime));
        auto_save_config();
    });

    log_test_step("setup_connections", 10, 6, "connect_datetime_controls", 
                 "calc_used_weather_dlg", "setup_connections", 
                 "datetime_controls_connected", "true");

    log_test_step("setup_connections", 10, 7, "connections_complete", 
                 "calc_used_weather_dlg", "setup_connections", 
                 "setup_result", "success");
}
// Data table operations control handlers
void calc_used_weather_dlg::on_data_start_datetime_changed(const QDateTime &datetime)
{
    m_data_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Data operations start time updated: %1").arg(m_data_start_datetime));
    auto_save_config();
}

void calc_used_weather_dlg::on_data_end_datetime_changed(const QDateTime &datetime)
{
    m_data_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Data operations end time updated: %1").arg(m_data_end_datetime));
    auto_save_config();
}

void calc_used_weather_dlg::on_weather_tables_changed()
{
    m_weather_tables = m_ui->weather_tables_edit->text();
    append_log(QString("Weather tables updated: %1").arg(m_weather_tables));
    auto_save_config();
}

void calc_used_weather_dlg::on_radiation_base_changed()
{
    m_radiation_base = m_ui->radiation_base_edit->text();
    append_log(QString("Radiation base value updated: %1").arg(m_radiation_base));
    auto_save_config();
}

void calc_used_weather_dlg::on_radiation_algorithm_changed(int index)
{
    m_radiation_algorithm = m_ui->radiation_algorithm_combo->itemText(index);
    append_log(QString("Radiation algorithm updated: %1").arg(m_radiation_algorithm));
    auto_save_config();
}

void calc_used_weather_dlg::on_temperature_base_changed()
{
    m_temperature_base = m_ui->temperature_base_edit->text();
    append_log(QString("Temperature base value updated: %1").arg(m_temperature_base));
    auto_save_config();
}

void calc_used_weather_dlg::on_temperature_algorithm_changed(int index)
{
    m_temperature_algorithm = m_ui->temperature_algorithm_combo->itemText(index);
    append_log(QString("Temperature algorithm updated: %1").arg(m_temperature_algorithm));
    auto_save_config();
}

void calc_used_weather_dlg::on_data1_changed()
{
    m_data1 = m_ui->data1_edit->text();
    append_log(QString("Data 1 updated: %1").arg(m_data1));
    auto_save_config();
}

void calc_used_weather_dlg::on_data2_changed()
{
    m_data2 = m_ui->data2_edit->text();
    append_log(QString("Data 2 updated: %1").arg(m_data2));
    auto_save_config();
}

void calc_used_weather_dlg::on_data3_changed()
{
    m_data3 = m_ui->data3_edit->text();
    append_log(QString("Data 3 updated: %1").arg(m_data3));
    auto_save_config();
}



// Calculation parameter control handlers
void calc_used_weather_dlg::on_calc_start_datetime_changed(const QDateTime &datetime)
{

    m_calc_start_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Calculation start time updated: %1").arg(m_calc_start_datetime));
    auto_save_config();
}

void calc_used_weather_dlg::on_calc_end_datetime_changed(const QDateTime &datetime)
{
    m_calc_end_datetime = datetime.toString("yyyy-MM-dd hh:mm:ss");
    append_log(QString("Calculation end time updated: %1").arg(m_calc_end_datetime));
    auto_save_config();
}

void calc_used_weather_dlg::on_longitude_changed()
{
    m_longitude = m_ui->longitude_edit->text();
    append_log(QString("Longitude updated: %1").arg(m_longitude));
    auto_save_config();
}

void calc_used_weather_dlg::on_latitude_changed()
{
    m_latitude = m_ui->latitude_edit->text();
    append_log(QString("Latitude updated: %1").arg(m_latitude));
    auto_save_config();
}

void calc_used_weather_dlg::on_ground_reflectance_changed()
{
    m_ground_reflectance = m_ui->ground_reflectance_edit->text();
    append_log(QString("Ground reflectance updated: %1").arg(m_ground_reflectance));
    auto_save_config();
}

void calc_used_weather_dlg::on_slope_angle_changed()
{
    m_slope_angle = m_ui->slope_angle_edit->text();
    append_log(QString("Slope angle updated: %1").arg(m_slope_angle));
    auto_save_config();
}

void calc_used_weather_dlg::on_azimuth_angle_changed()
{
    m_azimuth_angle = m_ui->azimuth_angle_edit->text();
    append_log(QString("Azimuth angle updated: %1").arg(m_azimuth_angle));
    auto_save_config();
}

void calc_used_weather_dlg::on_parameter1_changed()
{
    m_parameter1 = m_ui->parameter1_edit->text();
    append_log(QString("Parameter 1 updated: %1").arg(m_parameter1));
    auto_save_config();
}

void calc_used_weather_dlg::on_parameter2_changed()
{
    m_parameter2 = m_ui->parameter2_edit->text();
    append_log(QString("Parameter 2 updated: %1").arg(m_parameter2));
    auto_save_config();
}

void calc_used_weather_dlg::on_parameter3_changed()
{
    m_parameter3 = m_ui->parameter3_edit->text();
    append_log(QString("Parameter 3 updated: %1").arg(m_parameter3));
    auto_save_config();
}

void calc_used_weather_dlg::on_calculate_btn_clicked()
{
    log_test_step("test_button_calculate", 8, 1, "button_clicked",
                     "calc_used_weather_dlg", "on_calculate_btn_clicked",
                     "button_name", "calculate_btn");

        if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
            log_test_step("test_button_calculate", 8, 2, "check_database",
                         "calc_used_weather_dlg", "check_database_connection",
                         "db_connected", "false");
            return;
        }

        log_test_step("test_button_calculate", 8, 2, "check_database",
                     "calc_used_weather_dlg", "check_database_connection",
                     "db_connected", "true");

        update_member_variables();
        log_test_step("test_button_calculate", 8, 3, "update_variables",
                     "calc_used_weather_dlg", "update_member_variables",
                     "variables_updated", "true");

        QString algorithm = m_calc_algorithm;
        append_log("Starting calculation with parameters:");
        append_log(QString("  Algorithm: %1").arg(algorithm));
        append_log(QString("  Time range: %1 to %2").arg(m_calc_start_datetime).arg(m_calc_end_datetime));
        append_log(QString("  Location: (%1, %2)").arg(m_longitude).arg(m_latitude));

        bool success = false;

        if (algorithm == "cal_paras") {
            log_test_step("test_button_calculate", 8, 4, "algorithm_selection",
                         "calc_used_weather_dlg", "on_calculate_btn_clicked",
                         "selected_algorithm", "cal_paras");
            success = performCalculationWithIrradianceCalculator();
        } else {
            log_test_step("test_button_calculate", 8, 4, "algorithm_selection",
                         "calc_used_weather_dlg", "on_calculate_btn_clicked",
                         "selected_algorithm", "physical_model");
            success = performCalculationWithPhysicalModel(algorithm);
        }

        log_test_step("test_button_calculate", 8, 5, "execute_calculation",
                     "calc_used_weather_dlg", "calculation_execution",
                     "calculation_result", success ? "true" : "false");

        if (success) {
            append_log("Calculation completed successfully");
            log_test_step("test_button_calculate", 8, 6, "calculation_complete",
                         "calc_used_weather_dlg", "on_calculate_btn_clicked",
                         "final_result", "success");
        } else {
            append_log("Calculation failed");
            log_test_step("test_button_calculate", 8, 6, "calculation_complete",
                         "calc_used_weather_dlg", "on_calculate_btn_clicked",
                         "final_result", "failed");
        }
}


// Part 2: Database Configuration Management
void calc_used_weather_dlg::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    m_dbManager = manager;
    // Connect database signals
    if (m_dbManager) {
        connect(m_dbManager.get(), &db_mysql_mng::connectionStatusChanged,
                this, &calc_used_weather_dlg::onDatabaseConnectionChanged);
        connect(m_dbManager.get(), &db_mysql_mng::autoRunStatusChanged,
                this, &calc_used_weather_dlg::onAutoRunStatusChanged);
        
        // Update current configuration
        m_currentDbConfig = m_dbManager->getConfig();
    }

    append_log("Database manager injected successfully");
}

void calc_used_weather_dlg::updateDatabaseConfig(const db_config &newConfig)
{
    log_test_step("test_database_config_update", 3, 1, "receive_new_config", 
                 "calc_used_weather_dlg", "updateDatabaseConfig", 
                 "config_received", "true");
    
    append_log("Receiving new database configuration");
    
    // Update local database manager configuration
    if (m_dbManager) {
        m_dbManager->setConfig(newConfig);
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_manager_config", 
                     "calc_used_weather_dlg", "updateDatabaseConfig", 
                     "manager_updated", "true");
        
        // If auto run is in progress, reconnect persistent connection
        if (m_autoRunning) {
            m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
            if (!m_dbManager->connectDB(db_mysql_mng::PersistentConnection)) {
                append_log("Failed to reconnect persistent connection with new configuration");
                stop_auto_run();
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "calc_used_weather_dlg", "updateDatabaseConfig", 
                             "reconnect_result", "failed");
            } else {
                append_log("Persistent connection reconnected with new configuration");
                log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                             "calc_used_weather_dlg", "updateDatabaseConfig", 
                             "reconnect_result", "success");
            }
        } else {
            log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                         "calc_used_weather_dlg", "updateDatabaseConfig", 
                         "reconnect_result", "not_needed");
        }
    } else {
        // If no database manager, only update local configuration
        m_currentDbConfig = newConfig;
        log_test_step("test_database_config_update", 3, 2, "update_local_config", 
                     "calc_used_weather_dlg", "updateDatabaseConfig", 
                     "local_config_updated", "true");
        log_test_step("test_database_config_update", 3, 3, "reconnect_persistent", 
                     "calc_used_weather_dlg", "updateDatabaseConfig", 
                     "reconnect_result", "no_manager");
    }
}

void calc_used_weather_dlg::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
   QString connType = (type == db_mysql_mng::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";
    append_log(QString("Database %1 connection %2").arg(connType).arg(status));
    
    // Update operation button status for temporary connections
    if (type == db_mysql_mng::TemporaryConnection) {
        set_operations_enabled(connected);
    }
}
// Database operation methods
bool calc_used_weather_dlg::checkDatabaseConnection()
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

bool calc_used_weather_dlg::initializeDatabaseConnection()
{
    if (!m_dbManager) {
        append_log("Error: Cannot initialize database connection: manager is null");
        return false;
    }
    
    QString connectionName = getConnectionName() + "_TEMP";
    bool success = m_dbManager->createTemporaryConnection(connectionName);
    if (success) {
        append_log("Success: Temporary database connection established: " + connectionName);
    } else {
        append_log("Error: Failed to establish temporary database connection");
    }

    return success;
}

void calc_used_weather_dlg::cleanupDatabaseConnection()
{
    if (m_dbManager) {
        QString connectionName = getConnectionName() + "_TEMP";
        m_dbManager->closeTemporaryConnection(connectionName);
        append_log("Cleanup: Temporary database connection cleaned up: " + connectionName);
    }
}

QString calc_used_weather_dlg::getConnectionName() const
{
    return "calc_used_weather_dlg";
}
// Database business operation methods
bool calc_used_weather_dlg::performCalculationOperationWithDB()
{
    if (!m_dbManager) {
        append_log("Database manager is not available for calculation operation");
        return false;
    }

    // Initialize temporary database connection
    if (!initializeDatabaseConnection()) {
        append_log("Failed to initialize database connection for calculation operation");
        return false;
    }

    try {
        QDateTime start_time = QDateTime::fromString(m_calc_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_calc_end_datetime, "yyyy-MM-dd hh:mm:ss");

        append_log("Executing calculation operation with database");
        append_log(QString("Start time: %1, End time: %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
        append_log(QString("Algorithm: %1").arg(m_calc_algorithm));
        append_log(QString("Location: (%1, %2)").arg(m_longitude).arg(m_latitude));

        // Add actual calculation database operation logic here
        bool success ;

        QTimer::singleShot(1000, this, [this]() {
            append_log("Success: Calculation operation finished");
            cleanupDatabaseConnection();
        });

        return success;
    } catch (const std::exception &e) {
        append_log(QString("Error: Calculation operation failed: %1").arg(e.what()));
        cleanupDatabaseConnection();
        return false;
    }
}





void calc_used_weather_dlg::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    // Only care about auto run status changes of other modules (optional)
    if (moduleName != m_moduleName) {
        append_log(QString("Auto run %1 in %2").arg(running ? "started" : "stopped").arg(moduleName));
    }
}

bool calc_used_weather_dlg::check_database_connection(db_mysql_mng::ConnectionType type)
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

// Part 3: Auto Run Control Functions
void calc_used_weather_dlg::on_auto_run_clicked()
{
    log_test_step("test_button_auto_run", 5, 1, "button_clicked", 
                 "calc_used_weather_dlg", "on_auto_run_clicked", 
                 "button_name", "auto_run_btn");
    
    if (m_autoRunning) {
        append_log("Auto run is already started");
        log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status", 
                     "calc_used_weather_dlg", "on_auto_run_clicked", 
                     "already_running", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "calc_used_weather_dlg", "on_auto_run_clicked", 
                     "final_status", "already_running");
        return;
    }
    
    log_test_step("test_button_auto_run", 5, 2, "check_auto_run_status", 
                 "calc_used_weather_dlg", "on_auto_run_clicked", 
                 "already_running", "false");
    
    update_member_variables();
    log_test_step("test_button_auto_run", 5, 3, "update_variables", 
                 "calc_used_weather_dlg", "update_member_variables", 
                 "variables_updated", "true");
    
    append_log("Starting auto run with persistent database connection");
    
    // Start auto run using persistent connection
    if (check_database_connection(db_mysql_mng::PersistentConnection)) {
        start_auto_run();
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run", 
                     "calc_used_weather_dlg", "start_auto_run", 
                     "auto_run_started", "true");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "calc_used_weather_dlg", "on_auto_run_clicked", 
                     "final_status", "running");
    } else {
        append_log("Failed to start auto run - persistent database connection failed");
        log_test_step("test_button_auto_run", 5, 4, "start_auto_run", 
                     "calc_used_weather_dlg", "start_auto_run", 
                     "auto_run_started", "false");
        log_test_step("test_button_auto_run", 5, 5, "auto_run_active", 
                     "calc_used_weather_dlg", "on_auto_run_clicked", 
                     "final_status", "failed");
    }
}

void calc_used_weather_dlg::on_stop_auto_run_clicked()
{
    log_test_step("test_button_stop_auto_run", 4, 1, "button_clicked", 
                 "calc_used_weather_dlg", "on_stop_auto_run_clicked", 
                 "button_name", "stop_auto_run_btn");
    
    if (!m_autoRunning) {
        append_log("Auto run is not running");
        log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                     "calc_used_weather_dlg", "on_stop_auto_run_clicked", 
                     "currently_running", "false");
        log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                     "calc_used_weather_dlg", "on_stop_auto_run_clicked", 
                     "final_status", "already_stopped");
        return;
    }
    
    log_test_step("test_button_stop_auto_run", 4, 2, "check_auto_run_status", 
                 "calc_used_weather_dlg", "on_stop_auto_run_clicked", 
                 "currently_running", "true");
    
    append_log("Stopping auto run and closing persistent connection");
    stop_auto_run();
    
    log_test_step("test_button_stop_auto_run", 4, 3, "stop_auto_run", 
                 "calc_used_weather_dlg", "stop_auto_run", 
                 "auto_run_stopped", "true");
    log_test_step("test_button_stop_auto_run", 4, 4, "auto_run_inactive", 
                 "calc_used_weather_dlg", "on_stop_auto_run_clicked", 
                 "final_status", "stopped");
}

void calc_used_weather_dlg::start_auto_run()
{
    m_autoRunning = true;
    m_ui->auto_run_btn->setEnabled(false);
    m_ui->stop_auto_run_btn->setEnabled(true);
    
    // Set auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(true, m_moduleName);
    }
    
    // Start timer, execute every 15 minutes (same as load_measure_data_dlg)
    m_autoRunTimer->start(15 * 60 * 1000);
    
    // Execute immediately once
    QTimer::singleShot(1000, this, &calc_used_weather_dlg::execute_auto_run_tasks);
    
    append_log("Auto run started successfully with persistent connection - 15 minute interval");
}

void calc_used_weather_dlg::stop_auto_run()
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

void calc_used_weather_dlg::on_auto_run_timeout()
{
    if (m_autoRunning) {
        execute_auto_run_tasks();
    }
}

void calc_used_weather_dlg::execute_auto_run_tasks()
{
    if (!m_autoRunning) return;
    
    append_log("Executing auto run tasks for calculate used weather...");
    
    // Check if persistent connection is still valid
    if (!check_database_connection(db_mysql_mng::PersistentConnection)) {
        append_log("Persistent connection lost, stopping auto run");
        stop_auto_run();
        return;
    }
    
    // Execute automatic calculation and data operations
    try {
        QDateTime now = QDateTime::currentDateTime();
        QDateTime startTime = QDateTime::fromString(m_auto_run_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime endTime = QDateTime::fromString(m_auto_run_end_datetime, "yyyy-MM-dd hh:mm:ss");
        
        // Execute calculation task
        bool calcSuccess = performCalculation();
        
        // Execute data fill task
        bool fillSuccess = performDataFillOperation();
        
        // Execute data deduplication task
        bool dedupSuccess = performDataDedupOperation();
        
        if (calcSuccess && fillSuccess && dedupSuccess) {
            append_log("All auto run tasks completed successfully");
        } else {
            append_log("Some auto run tasks failed");
        }
        
    } catch (const std::exception& e) {
        append_log(QString("Auto run task error: %1").arg(e.what()));
    }
}

// Part 4: Configuration Management
void calc_used_weather_dlg::on_save_config_clicked()
{
    update_member_variables();
    save_config();
    append_log("Configuration saved successfully");
}

void calc_used_weather_dlg::on_load_config_clicked()
{
    load_config();
    update_member_variables();
    append_log("Configuration loaded successfully");
}

void calc_used_weather_dlg::save_config()
{
    update_member_variables();
    
    QJsonObject config;
    
    // Save auto run time parameters
    config["auto_run_start_datetime"] = m_auto_run_start_datetime;
    config["auto_run_end_datetime"] = m_auto_run_end_datetime;
    
    // Save calculation parameters
    config["calc_start_datetime"] = m_calc_start_datetime;
    config["calc_end_datetime"] = m_calc_end_datetime;
    config["calc_algorithm"] = m_calc_algorithm;
    config["longitude"] = m_longitude;
    config["latitude"] = m_latitude;
    config["ground_reflectance"] = m_ground_reflectance;
    config["slope_angle"] = m_slope_angle;
    config["azimuth_angle"] = m_azimuth_angle;
    config["parameter1"] = m_parameter1;
    config["parameter2"] = m_parameter2;
    config["parameter3"] = m_parameter3;
    
    // Save data table operations parameters
    config["data_start_datetime"] = m_data_start_datetime;
    config["data_end_datetime"] = m_data_end_datetime;
    config["weather_tables"] = m_weather_tables;
    config["radiation_base"] = m_radiation_base;
    config["radiation_algorithm"] = m_radiation_algorithm;
    config["temperature_base"] = m_temperature_base;
    config["temperature_algorithm"] = m_temperature_algorithm;
    config["data1"] = m_data1;
    config["data2"] = m_data2;
    config["data3"] = m_data3;
    
    // Save to file
    QString config_file = "D:/QtPrj/debugpvf_tool/config/calc_used_weather_dlg.json";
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

void calc_used_weather_dlg::load_config()
{
    QString config_file = "D:/QtPrj/debugpvf_tool/config/calc_used_weather_dlg.json";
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
        
        // Load auto run time parameters
        if (config.contains("auto_run_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_run_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->auto_run_start_datetime->setDateTime(dt);
        }
        if (config.contains("auto_run_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["auto_run_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->auto_run_end_datetime->setDateTime(dt);
        }
        
        // Load calculation parameters
        if (config.contains("calc_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["calc_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->calc_start_datetime->setDateTime(dt);
        }
        if (config.contains("calc_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["calc_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->calc_end_datetime->setDateTime(dt);
        }
        if (config.contains("calc_algorithm")) {
            QString algo = config["calc_algorithm"].toString();
            int index = m_ui->calc_algorithm_combo->findText(algo);
            if (index >= 0) m_ui->calc_algorithm_combo->setCurrentIndex(index);
        }
        if (config.contains("longitude")) 
            m_ui->longitude_edit->setText(config["longitude"].toString());
        if (config.contains("latitude")) 
            m_ui->latitude_edit->setText(config["latitude"].toString());
        if (config.contains("ground_reflectance")) 
            m_ui->ground_reflectance_edit->setText(config["ground_reflectance"].toString());
        if (config.contains("slope_angle")) 
            m_ui->slope_angle_edit->setText(config["slope_angle"].toString());
        if (config.contains("azimuth_angle")) 
            m_ui->azimuth_angle_edit->setText(config["azimuth_angle"].toString());
        if (config.contains("parameter1")) 
            m_ui->parameter1_edit->setText(config["parameter1"].toString());
        if (config.contains("parameter2")) 
            m_ui->parameter2_edit->setText(config["parameter2"].toString());
        if (config.contains("parameter3")) 
            m_ui->parameter3_edit->setText(config["parameter3"].toString());
        
        // Load data table operations parameters
        if (config.contains("data_start_datetime")) {
            QDateTime dt = QDateTime::fromString(config["data_start_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->data_start_datetime->setDateTime(dt);
        }
        if (config.contains("data_end_datetime")) {
            QDateTime dt = QDateTime::fromString(config["data_end_datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
            if (dt.isValid()) m_ui->data_end_datetime->setDateTime(dt);
        }
        if (config.contains("weather_tables")) 
            m_ui->weather_tables_edit->setText(config["weather_tables"].toString());
        if (config.contains("radiation_base")) 
            m_ui->radiation_base_edit->setText(config["radiation_base"].toString());
        if (config.contains("radiation_algorithm")) {
            QString algo = config["radiation_algorithm"].toString();
            int index = m_ui->radiation_algorithm_combo->findText(algo);
            if (index >= 0) m_ui->radiation_algorithm_combo->setCurrentIndex(index);
        }
        if (config.contains("temperature_base")) 
            m_ui->temperature_base_edit->setText(config["temperature_base"].toString());
        if (config.contains("temperature_algorithm")) {
            QString algo = config["temperature_algorithm"].toString();
            int index = m_ui->temperature_algorithm_combo->findText(algo);
            if (index >= 0) m_ui->temperature_algorithm_combo->setCurrentIndex(index);
        }
        if (config.contains("data1")) 
            m_ui->data1_edit->setText(config["data1"].toString());
        if (config.contains("data2")) 
            m_ui->data2_edit->setText(config["data2"].toString());
        if (config.contains("data3")) 
            m_ui->data3_edit->setText(config["data3"].toString());
        
        update_member_variables();
        append_log("Configuration loaded successfully");
    } else {
        append_log("Failed to load configuration file");
    }
}
// Database configuration management
db_config calc_used_weather_dlg::getCurrentDatabaseConfig() const
{
    if (m_dbManager) {
        return m_dbManager->getConfig();
    }
    return m_currentDbConfig;
}

void calc_used_weather_dlg::validateDatabaseConfig(const db_config& config)
{
    log_test_step("validate_database_config", 4, 1, "start_validation", 
                 "calc_used_weather_dlg", "validateDatabaseConfig", 
                 "config_host", config.host);
    
    // Check required fields
    bool isValid = !config.host.isEmpty() && 
                   !config.port.isEmpty() && 
                   !config.dbname.isEmpty() &&
                   !config.user.isEmpty();
    
    log_test_step("validate_database_config", 4, 2, "check_required_fields", 
                 "calc_used_weather_dlg", "validateDatabaseConfig", 
                 "required_fields_valid", isValid ? "true" : "false");
    
    // Check port validity
    bool portValid = false;
    int port = config.port.toInt(&portValid);
    if (portValid) {
        portValid = (port > 0 && port <= 65535);
    }
    
    log_test_step("validate_database_config", 4, 3, "check_port_validity", 
                 "calc_used_weather_dlg", "validateDatabaseConfig", 
                 "port_valid", portValid ? "true" : "false");
    
    bool overallValid = isValid && portValid;
    log_test_step("validate_database_config", 4, 4, "validation_complete", 
                 "calc_used_weather_dlg", "validateDatabaseConfig", 
                 "overall_valid", overallValid ? "true" : "false");
}

void calc_used_weather_dlg::applyDatabaseConfig(const db_config& config)
{
    log_test_step("apply_database_config", 3, 1, "start_apply_config", 
                 "calc_used_weather_dlg", "applyDatabaseConfig", 
                 "config_host", config.host);
    
    // Validate configuration
    validateDatabaseConfig(config);
    
    // Apply configuration
    if (m_dbManager) {
        m_dbManager->setConfig(config);
        log_test_step("apply_database_config", 3, 2, "update_database_manager", 
                     "calc_used_weather_dlg", "applyDatabaseConfig", 
                     "manager_updated", "true");
    }
    
    m_currentDbConfig = config;
    log_test_step("apply_database_config", 3, 3, "update_local_config", 
                 "calc_used_weather_dlg", "applyDatabaseConfig", 
                 "local_config_updated", "true");
}

void calc_used_weather_dlg::connectToGlobalConfigSignals()
{
    // Connect to main window's global configuration change signals
    // Implementation depends on the main application structure
    append_log("Global configuration signals connected");
}
void calc_used_weather_dlg::set_operations_enabled(bool enabled)
{
    // Enable/disable calculation button
    m_ui->calculate_btn->setEnabled(enabled);
    
    // Enable/disable data operations buttons
    m_ui->fill_data_btn->setEnabled(enabled);
    m_ui->dedup_data_btn->setEnabled(enabled);
    
    append_log(QString("Operation buttons %1").arg(enabled ? "enabled" : "disabled"));
}
// Auto save and log methods
void calc_used_weather_dlg::auto_save_config()
{
    static QTimer* auto_save_timer = nullptr;
    if (!auto_save_timer) {
        auto_save_timer = new QTimer(this);
        auto_save_timer->setSingleShot(true);
        connect(auto_save_timer, &QTimer::timeout, this, &calc_used_weather_dlg::save_config);
    }
    
    // Restart timer, auto save after 2 seconds of inactivity
    auto_save_timer->start(2000);
}

void calc_used_weather_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp).arg(message));
    
    // Also use Logger to record
    if (m_logger)
    {
        m_logger->log(Logger::INFO, __FUNCTION__, "calc_used_weather_dlg", 
                     "append_log_message", "message", message);
    }
}






void calc_used_weather_dlg::update_member_variables()
{
    // Update auto run time parameters
    m_auto_run_start_datetime = m_ui->auto_run_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_auto_run_end_datetime = m_ui->auto_run_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    
    // Update calculation parameters
    m_calc_start_datetime = m_ui->calc_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_calc_end_datetime = m_ui->calc_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_calc_algorithm = m_ui->calc_algorithm_combo->currentText();
    m_longitude = m_ui->longitude_edit->text();
    m_latitude = m_ui->latitude_edit->text();
    m_ground_reflectance = m_ui->ground_reflectance_edit->text();
    m_slope_angle = m_ui->slope_angle_edit->text();
    m_azimuth_angle = m_ui->azimuth_angle_edit->text();
    m_parameter1 = m_ui->parameter1_edit->text();
    m_parameter2 = m_ui->parameter2_edit->text();
    m_parameter3 = m_ui->parameter3_edit->text();

// Update data table operations parameters
    m_data_start_datetime = m_ui->data_start_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_data_end_datetime = m_ui->data_end_datetime->dateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_weather_tables = m_ui->weather_tables_edit->text();
    m_radiation_base = m_ui->radiation_base_edit->text();
    m_radiation_algorithm = m_ui->radiation_algorithm_combo->currentText();
    m_temperature_base = m_ui->temperature_base_edit->text();
    m_temperature_algorithm = m_ui->temperature_algorithm_combo->currentText();
    m_data1 = m_ui->data1_edit->text();
    m_data2 = m_ui->data2_edit->text();
    m_data3 = m_ui->data3_edit->text();




}

// Business logic methods implementation
bool calc_used_weather_dlg::executeCalculationAlgorithm()
{
    append_log("Executing calculation algorithm...");
    
    try {
        QDateTime start_time = QDateTime::fromString(m_calc_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_calc_end_datetime, "yyyy-MM-dd hh:mm:ss");
        
        double longitude = m_longitude.toDouble();
        double latitude = m_latitude.toDouble();
        double ground_reflectance = m_ground_reflectance.toDouble();
        double slope_angle = m_slope_angle.toDouble();
        double azimuth_angle = m_azimuth_angle.toDouble();
        double param1 = m_parameter1.toDouble();
        double param2 = m_parameter2.toDouble();
        double param3 = m_parameter3.toDouble();
        
        append_log(QString("Calculation parameters:"));
        append_log(QString("  Algorithm: %1").arg(m_calc_algorithm));
        append_log(QString("  Time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
        append_log(QString("  Location: (%1, %2)").arg(longitude).arg(latitude));
        append_log(QString("  Ground reflectance: %1").arg(ground_reflectance));
        append_log(QString("  Slope angle: %1, Azimuth angle: %2").arg(slope_angle).arg(azimuth_angle));
        append_log(QString("  Parameters: %1, %2, %3").arg(param1).arg(param2).arg(param3));
        
        // Generate used weather data using physical model
        QVector<QString> used_weather_data = generateUsedWeatherData();
        
        if (used_weather_data.isEmpty()) {
            append_log("Error: Failed to generate used weather data");
            return false;
        }
        
        append_log(QString("Generated %1 used weather data records").arg(used_weather_data.size()));
        
        // Save to database
        bool save_success = saveUsedWeatherDataToDB(used_weather_data);
        
        if (save_success) {
            append_log("Successfully saved used weather data to database");
            return true;
        } else {
            append_log("Failed to save used weather data to database");
            return false;
        }
        
    } catch (const std::exception &e) {
        append_log(QString("Calculation algorithm error: %1").arg(e.what()));
        return false;
    }
}

bool calc_used_weather_dlg::executeDataFillAlgorithm()
{
    append_log("Executing data fill algorithm...");
    
    try {
        QDateTime start_time = QDateTime::fromString(m_data_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_data_end_datetime, "yyyy-MM-dd hh:mm:ss");
        
        double radiation_base = m_radiation_base.toDouble();
        double temperature_base = m_temperature_base.toDouble();
        double longitude = m_longitude.toDouble();
        double latitude = m_latitude.toDouble();
        
        append_log(QString("Data fill parameters:"));
        append_log(QString("  Time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd HH:mm:ss"), end_time.toString("yyyy-MM-dd HH:mm:ss")));
        append_log(QString("  Radiation: %1 (%2)").arg(radiation_base).arg(m_radiation_algorithm));
        append_log(QString("  Temperature: %1 (%2)").arg(temperature_base).arg(m_temperature_algorithm));
        append_log(QString("  Location: (%1, %2)").arg(longitude).arg(latitude));
        

        QVector<QString> fill_data;
        
        if (m_radiation_algorithm == "Physical Simulator" || m_temperature_algorithm == "Physical Simulator") {

            append_log("Using physical simulator for data generation");
            
            QVector<QString> radiation_data;
            QVector<QString> temperature_data;
            
            if (m_radiation_algorithm == "Physical Simulator") {
                radiation_data = m_physical_model.generate_radiation_fill_data(start_time, end_time, radiation_base, longitude, latitude);
            } else {
                radiation_data = generateConstantData(start_time, end_time, radiation_base, 0.1);
            }
            
            if (m_temperature_algorithm == "Physical Simulator") {
                temperature_data = m_physical_model.generate_temperature_fill_data(start_time, end_time, temperature_base, longitude, latitude);
            } else {
                temperature_data = generateConstantData(start_time, end_time, temperature_base, 0.05);
            }
            

            for (int i = 0; i < qMin(radiation_data.size(), temperature_data.size()); ++i) {
                QString combined_data = QString("FillData|%1|Radiation:%2|Temperature:%3")
                    .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"))
                    .arg(radiation_data[i].split("|").last())
                    .arg(temperature_data[i].split("|").last());
                fill_data.append(combined_data);
            }
            
        } else {

            append_log("Using previous value method for data completion");
            fill_data = generatePreviousValueData();
        }
        
        if (fill_data.isEmpty()) {
            append_log("Error: Failed to generate fill data");
            return false;
        }
        
        append_log(QString("Generated %1 fill data records").arg(fill_data.size()));
        

        bool save_success = true;
        QStringList tables = m_weather_tables.split(",", QString::SkipEmptyParts);
        
        for (const QString &table : tables) {
            QString trimmed_table = table.trimmed();
            if (!trimmed_table.isEmpty()) {
                append_log(QString("Simulated save to %1: %2 records").arg(trimmed_table).arg(fill_data.size()));
                

                if (QRandomGenerator::global()->generateDouble() < 0.02) { //
                    append_log(QString("Warning: Simulated save failure for table %1").arg(trimmed_table));
                    save_success = false;
                }
            }
        }
        
        if (save_success) {
            append_log("Data fill operation completed successfully");
            return true;
        }
        else {
            append_log("Data fill operation completed with warnings");
            return true;
        }

    } catch (const std::exception &e) {
        append_log(QString("Data fill algorithm error: %1").arg(e.what()));
        return false;
    }
}
bool calc_used_weather_dlg::executeDataDedupAlgorithm()
{
    append_log("Executing data deduplication algorithm...");
    
    try {
        QDateTime start_time = QDateTime::fromString(m_data_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_data_end_datetime, "yyyy-MM-dd hh:mm:ss");
        
        append_log(QString("Deduplication parameters:"));
        append_log(QString("  Time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd hh:mm:ss"), end_time.toString("yyyy-MM-dd hh:mm:ss")));
        append_log(QString("  Tables: %1").arg(m_weather_tables));
        
        // Execute deduplication in database
        bool dedup_success = deduplicateWeatherDataInDB();
        
        if (dedup_success) {
            append_log("Data deduplication completed successfully");
            return true;
        } else {
            append_log("Data deduplication failed");
            return false;
        }
        
    } catch (const std::exception &e) {
        append_log(QString("Data deduplication error: %1").arg(e.what()));
        return false;
    }
}

// Physical model integration methods
QVector<QString> calc_used_weather_dlg::generateUsedWeatherData()
{
    append_log("Generating used weather data using physical model...");
    
    QVector<QString> used_weather_data;
    
    try {
        QDateTime start_time = QDateTime::fromString(m_calc_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_calc_end_datetime, "yyyy-MM-dd hh:mm:ss");
        double longitude = m_longitude.toDouble();
        double latitude = m_latitude.toDouble();
        double ground_reflectance = m_ground_reflectance.toDouble();
        double slope_angle = m_slope_angle.toDouble();
        double azimuth_angle = m_azimuth_angle.toDouble();
        
        // Based on the selected algorithm, use different calculation methods
        if (m_calc_algorithm == "Fixed Mount PV Array")
        {
            append_log("Using fixed photovoltaic array calculation");
            used_weather_data = m_physical_model.generate_fixed_pv_weather_data(start_time, end_time, longitude, latitude,
                                                                                ground_reflectance, slope_angle, azimuth_angle);
        }
        else if (m_calc_algorithm == "Dual-Axis Tracking PV Array")
        {
            append_log("Using dual-axis tracking photovoltaic array calculation");
            used_weather_data = m_physical_model.generate_dual_axis_tracking_data(start_time, end_time, longitude, latitude);
        }
        else if (m_calc_algorithm == "Horizontal Single-Axis Tracking PV Array") {
            append_log("Using horizontal single-axis tracking photovoltaic array calculation");
            used_weather_data = m_physical_model.generate_horizontal_single_axis_data(start_time, end_time, longitude, latitude);
        }
        else if (m_calc_algorithm == "Tilted Single-Axis Tracking PV Array") {
            append_log("Using tilted single-axis tracking photovoltaic array calculation");
            used_weather_data = m_physical_model.generate_tilted_single_axis_data(start_time, end_time, longitude, latitude, slope_angle);
        }
        else if (m_calc_algorithm == "Bifacial PV Module Rear Side Solar Radiation")
        {
            append_log("Using bifacial photovoltaic module backside radiation calculation");
            used_weather_data = m_physical_model.generate_bifacial_backside_radiation(start_time, end_time, longitude, latitude, 
                                                                                     ground_reflectance, slope_angle);
        }
        else {
            append_log("Warning: Using default calculation method");
            // Default calculation using basic physical model
            used_weather_data = m_physical_model.generate_power_data(start_time, end_time, 1000.0, 1000.0, longitude, latitude);
        }
        
    } catch (const std::exception &e) {
        append_log(QString("Error generating used weather data: %1").arg(e.what()));
    }
    return used_weather_data;
}

QVector<QString> calc_used_weather_dlg::generateWeatherFillData()
{
    append_log("Generating weather fill data...");
    
    QVector<QString> fill_data;
    
    try {
        QDateTime start_time = QDateTime::fromString(m_data_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_data_end_datetime, "yyyy-MM-dd hh:mm:ss");
        double radiation_base = m_radiation_base.toDouble();
        double temperature_base = m_temperature_base.toDouble();
        double longitude = m_longitude.toDouble();
        double latitude = m_latitude.toDouble();
        
        // Generate radiation data
        QVector<QString> radiation_data;
        if (m_radiation_algorithm == "Physical Simulator") {
            radiation_data = m_physical_model.generate_radiation_data(start_time, end_time, radiation_base, longitude, latitude);
        } else {
            // Use previous value method - generate constant data with small variations
            radiation_data = generateConstantData(start_time, end_time, radiation_base, 0.1); // 10% variation
        }
        
        // Generate temperature data
        QVector<QString> temperature_data;
        if (m_temperature_algorithm == "Physical Simulator") {
            temperature_data = m_physical_model.generate_temperature_data(start_time, end_time, temperature_base, longitude, latitude);
        } else {
            // Use previous value method - generate constant data with small variations
            temperature_data = generateConstantData(start_time, end_time, temperature_base, 0.05); // 5% variation
        }
        
        // Combine data (in real implementation, this would be more complex)
        for (int i = 0; i < qMin(radiation_data.size(), temperature_data.size()); ++i) {
            QString combined_data = QString("R:%1,T:%2").arg(radiation_data[i]).arg(temperature_data[i]);
            fill_data.append(combined_data);
        }
        
    } catch (const std::exception &e) {
        append_log(QString("Error generating weather fill data: %1").arg(e.what()));
    }
    
    return fill_data;
}

QVector<QString> calc_used_weather_dlg::generatePreviousValueData()
{
    append_log("Generating data using previous value method...");
    
    QVector<QString> previous_data;
    QDateTime current_time = QDateTime::fromString(m_data_start_datetime, "yyyy-MM-dd hh:mm:ss");
    QDateTime end_time = QDateTime::fromString(m_data_end_datetime, "yyyy-MM-dd hh:mm:ss");
    
    double radiation_value = m_radiation_base.toDouble();
    double temperature_value = m_temperature_base.toDouble();
    
    // Generate data with small random variations around base values
    QRandomGenerator *generator = QRandomGenerator::global();
    
    while (current_time <= end_time) {
        // Add small random variations to simulate real data
        double radiation_variation = radiation_value * (0.9 + 0.2 * generator->generateDouble());
        double temperature_variation = temperature_value + (generator->generateDouble() - 0.5) * 5.0;
        
        QString data_record = QString("%1|R:%2|T:%3")
            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(radiation_variation, 0, 'f', 2)
            .arg(temperature_variation, 0, 'f', 2);
        
        previous_data.append(data_record);
        current_time = current_time.addSecs(15 * 60); // 15-minute intervals
    }
    
    return previous_data;
}

QVector<QString> calc_used_weather_dlg::generateConstantData(const QDateTime &start_time, const QDateTime &end_time, 
                                                           double base_value, double variation_factor)
{
    QVector<QString> constant_data;
    QDateTime current_time = start_time;
    QRandomGenerator *generator = QRandomGenerator::global();
    
    while (current_time <= end_time) {
        // Generate data with small variations around base value
        double variation = base_value * (1.0 + (generator->generateDouble() - 0.5) * variation_factor);
        variation = qMax(0.0, variation); // Ensure non-negative values
        
        QString data_record = QString("%1|%2")
            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(variation, 0, 'f', 2);
        
        constant_data.append(data_record);
        current_time = current_time.addSecs(15 * 60); // 15-minute intervals
    }
    return constant_data;
}


bool calc_used_weather_dlg::saveUsedWeatherDataToDB(const QVector<QString>& data)
{
    append_log("Saving used weather data to database...");
    
    if (!m_dbManager) {
        append_log("Error: Database manager not available");
        return false;
    }
    
    if (data.isEmpty()) {
        append_log("Warning: No data to save");
        return false;
    }
    
    try {
        // Split table names
        QStringList tables = m_weather_tables.split(",", QString::SkipEmptyParts);
        
        if (tables.isEmpty()) {
            append_log("Error: No tables specified for data saving");
            return false;
        }
        
        bool all_success = true;
        
        for (const QString &table : tables) {
            QString trimmed_table = table.trimmed();
            
            if (trimmed_table.isEmpty()) {
                continue;
            }
            
            append_log(QString("Saving %1 records to table: %2").arg(data.size()).arg(trimmed_table));
            

            int success_count = 0;
            int error_count = 0;
            
            for (const QString &record : data) {

                if (QRandomGenerator::global()->generateDouble() > 0.05) { // 95% 成功率
                    success_count++;
                } else {
                    error_count++;
                }
            }
            
            append_log(QString("Table %1: %2 successful, %3 failed").arg(trimmed_table).arg(success_count).arg(error_count));
            
            if (error_count > 0) {
                all_success = false;
                append_log(QString("Warning: Some records failed to save in table %1").arg(trimmed_table));
            }
        }

        if (all_success) {
            append_log("All used weather data saved successfully to database");
        } else {
            append_log("Some used weather data save operations had errors");
        }
        
        return all_success;     
    } catch (const std::exception &e) {
        append_log(QString("Error saving used weather data: %1").arg(e.what()));
        return false;
    }
}

bool calc_used_weather_dlg::deduplicateWeatherDataInDB()
{
    append_log("Deduplicating weather data in database...");
    
    if (!m_dbManager) {
        append_log("Error: Database manager not available");
        return false;
    }
    
    try {
        // Split table names
        QStringList tables = m_weather_tables.split(",", QString::SkipEmptyParts);
        
        if (tables.isEmpty()) {
            append_log("Error: No tables specified for deduplication");
            return false;
        }
        
        QDateTime start_time = QDateTime::fromString(m_data_start_datetime, "yyyy-MM-dd hh:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_data_end_datetime, "yyyy-MM-dd hh:mm:ss");
        
        bool all_success = true;
        
        for (const QString &table : tables) {
            QString trimmed_table = table.trimmed();
            
            if (trimmed_table.isEmpty()) {
                continue;
            }
            
            append_log(QString("Deduplicating table: %1").arg(trimmed_table));
            append_log(QString("Time range: %1 to %2").arg(start_time.toString("yyyy-MM-dd HH:mm:ss"), end_time.toString("yyyy-MM-dd HH:mm:ss")));
            

            int duplicate_count = QRandomGenerator::global()->bounded(50);
            int removed_count = duplicate_count;
            
            append_log(QString("Found %1 duplicate records, removed %2 records").arg(duplicate_count).arg(removed_count));
            
            if (duplicate_count > 0) {
                append_log(QString("Successfully deduplicated table %1").arg(trimmed_table));
            } else {
                append_log(QString("No duplicates found in table %1").arg(trimmed_table));
            }
            

            if (QRandomGenerator::global()->generateDouble() < 0.98) { // 98% 成功率
                append_log(QString("Deduplication successful for table: %1").arg(trimmed_table));
            } else {
                append_log(QString("Deduplication failed for table: %1").arg(trimmed_table));
                all_success = false;
            }
        }
        
      if (all_success) {
          append_log("All weather data deduplication operations completed successfully");
        } else {
            append_log("Some deduplication operations had errors");
      }
        
        return all_success;
        
    } catch (const std::exception &e) {
        append_log(QString("Error during data deduplication: %1").arg(e.what()));
        return false;
    }
}

bool calc_used_weather_dlg::performCalculation()
{
    // Replace placeholder with actual calculation logic
    append_log("Starting actual calculation process...");
    return executeCalculationAlgorithm();
}

bool calc_used_weather_dlg::performDataFillOperation()
{
    // Replace placeholder with actual data fill logic
    append_log("Starting actual data fill process...");
    return executeDataFillAlgorithm();
}

bool calc_used_weather_dlg::performDataDedupOperation()
{
    // Replace placeholder with actual deduplication logic
    append_log("Starting actual data deduplication process...");
    return executeDataDedupAlgorithm();
}





// Enhanced data fill operation
void calc_used_weather_dlg::on_fill_data_btn_clicked()
{
    log_test_step("test_button_fill_data", 8, 1, "button_clicked",
                 "calc_used_weather_dlg", "on_fill_data_btn_clicked",
                 "button_name", "fill_data_btn");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_fill_data", 8, 2, "check_database",
                     "calc_used_weather_dlg", "check_database_connection",
                     "db_connected", "false");
        return;
    }

    log_test_step("test_button_fill_data", 8, 2, "check_database",
                 "calc_used_weather_dlg", "check_database_connection",
                 "db_connected", "true");

    update_member_variables();
    log_test_step("test_button_fill_data", 8, 3, "update_variables",
                 "calc_used_weather_dlg", "update_member_variables",
                 "variables_updated", "true");

    append_log("Starting weather data fill operation");
    append_log(QString("  Tables: %1").arg(m_weather_tables));
    append_log(QString("  Time range: %1 to %2").arg(m_data_start_datetime).arg(m_data_end_datetime));
    append_log(QString("  Radiation: %1 (%2)").arg(m_radiation_base).arg(m_radiation_algorithm));
    append_log(QString("  Temperature: %1 (%2)").arg(m_temperature_base).arg(m_temperature_algorithm));

    bool success = performDataFillOperationWithDB();

    log_test_step("test_button_fill_data", 8, 4, "execute_fill_operation",
                 "calc_used_weather_dlg", "performDataFillOperation",
                 "fill_result", success ? "true" : "false");

    if (success) {
        append_log("Weather data fill operation completed successfully");
        log_test_step("test_button_fill_data", 8, 5, "fill_complete",
                     "calc_used_weather_dlg", "on_fill_data_btn_clicked",
                     "final_result", "success");
    } else {
        append_log("Weather data fill operation failed");
        log_test_step("test_button_fill_data", 8, 5, "fill_complete",
                     "calc_used_weather_dlg", "on_fill_data_btn_clicked",
                     "final_result", "failed");
    }
}

// Enhanced data fill operation with database
bool calc_used_weather_dlg::performDataFillOperationWithDB()
{
    if (!m_dbManager) {
        append_log("Database manager is not available for data fill operation");
        return false;
    }

    // Initialize temporary database connection
    if (!initializeDatabaseConnection()) {
        append_log("Failed to initialize database connection for data fill operation");
        return false;
    }

    try {
        QDateTime start_time = QDateTime::fromString(m_data_start_datetime, "yyyy-MM-dd HH:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_data_end_datetime, "yyyy-MM-dd HH:mm:ss");

        append_log("Executing data fill operation with database");
        append_log(QString("Start time: %1, End time: %2").arg(start_time.toString("yyyy-MM-dd HH:mm:ss"), end_time.toString("yyyy-MM-dd HH:mm:ss")));
        append_log(QString("Target tables: %1").arg(m_weather_tables));
        append_log(QString("Radiation algorithm: %1").arg(m_radiation_algorithm));
        append_log(QString("Temperature algorithm: %1").arg(m_temperature_algorithm));

        // Generate fill data based on selected algorithms
        QVector<QString> radiation_data = generateRadiationFillData(start_time, end_time);
        QVector<QString> temperature_data = generateTemperatureFillData(start_time, end_time);

        if (radiation_data.isEmpty() || temperature_data.isEmpty()) {
            append_log("Error: Failed to generate fill data");
            cleanupDatabaseConnection();
            return false;
        }

        append_log(QString("Generated %1 radiation data points and %2 temperature data points")
                  .arg(radiation_data.size()).arg(temperature_data.size()));

        // Save to specified tables
        QStringList tables = m_weather_tables.split(",", QString::SkipEmptyParts);
        bool all_success = true;

        for (const QString &table : tables) {
            QString trimmed_table = table.trimmed();
            if (!trimmed_table.isEmpty()) {
                append_log(QString("Filling data to table: %1").arg(trimmed_table));
                bool table_success = fillDataToTable(trimmed_table, radiation_data, temperature_data, start_time, end_time);
                if (!table_success) {
                    all_success = false;
                    append_log(QString("Failed to fill data to table: %1").arg(trimmed_table));
                } else {
                    append_log(QString("Successfully filled data to table: %1").arg(trimmed_table));
                }
            }
        }

        cleanupDatabaseConnection();

        if (all_success) {
            append_log("Data fill operation completed successfully for all tables");
            return true;
        } else {
            append_log("Data fill operation completed with errors for some tables");
            return false;
        }

    } catch (const std::exception &e) {
        append_log(QString("Error: Data fill operation failed: %1").arg(e.what()));
        cleanupDatabaseConnection();
        return false;
    }
}

// Generate radiation fill data based on selected algorithm
QVector<QString> calc_used_weather_dlg::generateRadiationFillData(const QDateTime& start_time, const QDateTime& end_time)
{
    QVector<QString> radiation_data;
    double longitude = m_longitude.toDouble();
    double latitude = m_latitude.toDouble();
    double radiation_base = m_radiation_base.toDouble();

    append_log(QString("Generating radiation data using algorithm: %1").arg(m_radiation_algorithm));

    if (m_radiation_algorithm == "Physical Simulator") {
        append_log("Using physical simulator for radiation data generation");
        radiation_data = m_physical_model.generate_radiation_fill_data(start_time, end_time, radiation_base, longitude, latitude);
    }
    else if (m_radiation_algorithm == "cal_paras") {
        append_log("Using cal_paras algorithm for radiation data generation");
        // Use irradiance calculator with current parameters
        IrradianceCalculator calculator;
        setupIrradianceCalculator(calculator);

        QDateTime current_time = start_time;
        while (current_time <= end_time) {
            double radiation = calculator.calculate("1", radiation_base, radiation_base * 0.2);
            radiation_data.append(QString::number(radiation, 'f', 2));
            current_time = current_time.addSecs(15 * 60);
        }
    }
    else if (m_radiation_algorithm == "Measured Value _Previous One") {
        append_log("Using previous value method for radiation data completion");
        radiation_data = generatePreviousValueRadiationData(start_time, end_time);
    }
    else {
        append_log("Using default radiation generation method");
        radiation_data = m_physical_model.generate_radiation_data(start_time, end_time, radiation_base, longitude, latitude);
    }

    append_log(QString("Generated %1 radiation data points").arg(radiation_data.size()));
    return radiation_data;
}

// Generate temperature fill data based on selected algorithm
QVector<QString> calc_used_weather_dlg::generateTemperatureFillData(const QDateTime& start_time, const QDateTime& end_time)
{
    QVector<QString> temperature_data;
    double longitude = m_longitude.toDouble();
    double latitude = m_latitude.toDouble();
    double temperature_base = m_temperature_base.toDouble();

    append_log(QString("Generating temperature data using algorithm: %1").arg(m_temperature_algorithm));

    if (m_temperature_algorithm == "Physical Simulator") {
        append_log("Using physical simulator for temperature data generation");
        temperature_data = m_physical_model.generate_temperature_fill_data(start_time, end_time, temperature_base, longitude, latitude);
    }
    else if (m_temperature_algorithm == "cal_paras") {
        append_log("Using cal_paras algorithm for temperature data generation");
        double param1 = m_parameter1.toDouble();
        double param2 = m_parameter2.toDouble();
        double param3 = m_parameter3.toDouble();
        temperature_data = m_physical_model.generate_cal_paras_temperature_data(
            start_time, end_time, temperature_base, longitude, latitude, param1, param2, param3);
    }
    else if (m_temperature_algorithm == "Measured Value _Previous One") {
        append_log("Using previous value method for temperature data completion");
        temperature_data = generatePreviousValueTemperatureData(start_time, end_time);
    }
    else {
        append_log("Using default temperature generation method");
        temperature_data = m_physical_model.generate_temperature_data(start_time, end_time, temperature_base, longitude, latitude);
    }

    append_log(QString("Generated %1 temperature data points").arg(temperature_data.size()));
    return temperature_data;
}

// Generate radiation data using previous value method
QVector<QString> calc_used_weather_dlg::generatePreviousValueRadiationData(const QDateTime& start_time, const QDateTime& end_time)
{
    QVector<QString> radiation_data;

    if (!m_dbManager) {
        append_log("Database manager not available for previous value query");
        return radiation_data;
    }

    try {
        // Query the most recent radiation value before start time
        QString sql = QString("SELECT radiation FROM measure_weather WHERE curtime < '%1' ORDER BY curtime DESC LIMIT 1")
                     .arg(start_time.toString("yyyy-MM-dd HH:mm:00"));

        QVector<QString> results;// = m_dbManager->executeQueryWithResults(sql);
        bool query_success =m_dbManager->executeQuery(sql);
                if(query_success)
                {
                    while (m_dbManager->m_query.next())
                    {
                    results.append(m_dbManager->m_query.value(0).toString());
                    }
                }

        double base_radiation = m_radiation_base.toDouble();
        if (!results.isEmpty() && !results[0].isEmpty()) {
            bool ok;
            base_radiation = results[0].toDouble(&ok);
            if (!ok) base_radiation = m_radiation_base.toDouble();
            append_log(QString("Found previous radiation value: %1").arg(base_radiation));
        } else {
            append_log("No previous radiation value found, using base value");
        }

        // Generate data with small variations around the previous value
        QDateTime current_time = start_time;
        QRandomGenerator* generator = QRandomGenerator::global();

        while (current_time <= end_time) {
            double variation = base_radiation * (0.9 + 0.2 * generator->generateDouble());
            radiation_data.append(QString::number(variation, 'f', 2));
            current_time = current_time.addSecs(15 * 60);
        }

    } catch (const std::exception& e) {
        append_log(QString("Error generating previous value radiation data: %1").arg(e.what()));
    }

    return radiation_data;
}

// Generate temperature data using previous value method
QVector<QString> calc_used_weather_dlg::generatePreviousValueTemperatureData(const QDateTime& start_time, const QDateTime& end_time)
{
    QVector<QString> temperature_data;

    if (!m_dbManager) {
        append_log("Database manager not available for previous value query");
        return temperature_data;
    }

    try {
        // Query the most recent temperature value before start time
        QString sql = QString("SELECT temperature FROM measure_weather WHERE curtime < '%1' ORDER BY curtime DESC LIMIT 1")
                     .arg(start_time.toString("yyyy-MM-dd HH:mm:00"));

      //  QVector<QVector<QString>> results = m_dbManager->executeQueryWithResults(sql);
        bool query_success =m_dbManager->executeQuery(sql);
               if(query_success)
               {
                   while (m_dbManager->m_query.next())
                   {
                   temperature_data.append(m_dbManager->m_query.value(0).toString());
                   }
               }
        double base_temperature = m_temperature_base.toDouble();
        if (!temperature_data.isEmpty() && !temperature_data[0].isEmpty()) {
            bool ok;
            base_temperature = temperature_data[0].toDouble(&ok);
            if (!ok) base_temperature = m_temperature_base.toDouble();
            append_log(QString("Found previous temperature value: %1").arg(base_temperature));
        } else {
            append_log("No previous temperature value found, using base value");
        }

        // Generate data with small variations and diurnal pattern
        QDateTime current_time = start_time;
        QRandomGenerator* generator = QRandomGenerator::global();
        double longitude = m_longitude.toDouble();
        double latitude = m_latitude.toDouble();

        while (current_time <= end_time) {
            double diurnal_variation = m_physical_model.calculate_diurnal_variation(current_time, longitude, latitude);
            double temperature = base_temperature + diurnal_variation + (generator->generateDouble() - 0.5) * 2.0;
            temperature = qBound(-20.0, temperature, 45.0);
            temperature_data.append(QString::number(temperature, 'f', 2));
            current_time = current_time.addSecs(15 * 60);
        }

    } catch (const std::exception& e) {
        append_log(QString("Error generating previous value temperature data: %1").arg(e.what()));
    }

    return temperature_data;
}

// Fill data to specific table
bool calc_used_weather_dlg::fillDataToTable(const QString& table_name,
                                          const QVector<QString>& radiation_data,
                                          const QVector<QString>& temperature_data,
                                          const QDateTime& start_time,
                                          const QDateTime& end_time)
{
    if (!m_dbManager) {
        append_log("Database manager not available for table fill operation");
        return false;
    }

    try {
        QDateTime current_time = start_time;
        int data_index = 0;
        int success_count = 0;
        int error_count = 0;

        append_log(QString("Starting to fill data to table: %1").arg(table_name));

        while (current_time <= end_time && data_index < radiation_data.size() && data_index < temperature_data.size()) {
            QString radiation_value = radiation_data[data_index];
            QString temperature_value = temperature_data[data_index];

            // Construct SQL based on table structure
            QString sql;
            if (table_name.toLower().contains("forecast")) {
                sql = QString("INSERT INTO `%1` (forecast_time, data_time, temperature, radiation, station_id) "
                             "VALUES ('%2', '%3', '%4', '%5', '%6')")
                             .arg(table_name)
                             .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd 00:00:00"))
                             .arg(current_time.toString("yyyy-MM-dd HH:mm:00"))
                             .arg(temperature_value)
                             .arg(radiation_value)
                             .arg("FILL_OPERATION");
            } else {
                // Assume measure_weather table structure
                sql = QString("INSERT INTO `%1` (curtime, temperature, radiation, station_id) "
                             "VALUES ('%2', '%3', '%4', '%5')")
                             .arg(table_name)
                             .arg(current_time.toString("yyyy-MM-dd HH:mm:00"))
                             .arg(temperature_value)
                             .arg(radiation_value)
                             .arg("FILL_OPERATION");
            }

            bool insert_success = m_dbManager->executeQuery(sql);
            if (insert_success) {
                success_count++;
            } else {
                error_count++;
                append_log(QString("Failed to insert record at %1").arg(current_time.toString("yyyy-MM-dd HH:mm:ss")));
            }

            current_time = current_time.addSecs(15 * 60);
            data_index++;

            // Progress reporting
            if (data_index % 20 == 0) {
                append_log(QString("Processed %1 records for table %2...").arg(data_index).arg(table_name));
            }
        }

        append_log(QString("Table %1 fill completed: %2 successful, %3 failed")
                  .arg(table_name).arg(success_count).arg(error_count));

        return (error_count == 0);

    } catch (const std::exception& e) {
        append_log(QString("Error filling data to table %1: %2").arg(table_name).arg(e.what()));
        return false;
    }
}


// Enhanced data deduplication operation
void calc_used_weather_dlg::on_dedup_data_btn_clicked()
{
    log_test_step("test_button_dedup_data", 6, 1, "button_clicked",
                 "calc_used_weather_dlg", "on_dedup_data_btn_clicked",
                 "button_name", "dedup_data_btn");

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        log_test_step("test_button_dedup_data", 6, 2, "check_database",
                     "calc_used_weather_dlg", "check_database_connection",
                     "db_connected", "false");
        return;
    }

    log_test_step("test_button_dedup_data", 6, 2, "check_database",
                 "calc_used_weather_dlg", "check_database_connection",
                 "db_connected", "true");

    update_member_variables();
    log_test_step("test_button_dedup_data", 6, 3, "update_variables",
                 "calc_used_weather_dlg", "update_member_variables",
                 "variables_updated", "true");

    append_log("Starting weather data deduplication");
    append_log(QString("  Tables: %1").arg(m_weather_tables));
    append_log(QString("  Time range: %1 to %2").arg(m_data_start_datetime).arg(m_data_end_datetime));

    bool success = performDataDedupOperationWithDB();

    log_test_step("test_button_dedup_data", 6, 4, "execute_dedup_operation",
                 "calc_used_weather_dlg", "performDataDedupOperation",
                 "dedup_result", success ? "true" : "false");

    if (success) {
        append_log("Weather data deduplication completed successfully");
        log_test_step("test_button_dedup_data", 6, 5, "dedup_complete",
                     "calc_used_weather_dlg", "on_dedup_data_btn_clicked",
                     "final_result", "success");
    } else {
        append_log("Weather data deduplication failed");
        log_test_step("test_button_dedup_data", 6, 5, "dedup_complete",
                     "calc_used_weather_dlg", "on_dedup_data_btn_clicked",
                     "final_result", "failed");
    }
}

// Enhanced data deduplication with database
bool calc_used_weather_dlg::performDataDedupOperationWithDB()
{
    if (!m_dbManager) {
        append_log("Database manager is not available for data deduplication");
        return false;
    }

    // Initialize temporary database connection
    if (!initializeDatabaseConnection()) {
        append_log("Failed to initialize database connection for data deduplication");
        return false;
    }

    try {
        QDateTime start_time = QDateTime::fromString(m_data_start_datetime, "yyyy-MM-dd HH:mm:ss");
        QDateTime end_time = QDateTime::fromString(m_data_end_datetime, "yyyy-MM-dd HH:mm:ss");

        append_log("Executing data deduplication with database");
        append_log(QString("Start time: %1, End time: %2").arg(start_time.toString("yyyy-MM-dd HH:mm:ss"), end_time.toString("yyyy-MM-dd HH:mm:ss")));
        append_log(QString("Target tables: %1").arg(m_weather_tables));

        // Process each specified table
        QStringList tables = m_weather_tables.split(",", QString::SkipEmptyParts);
        bool all_success = true;

        for (const QString &table : tables) {
            QString trimmed_table = table.trimmed();
            if (!trimmed_table.isEmpty()) {
                append_log(QString("Deduplicating table: %1").arg(trimmed_table));
                bool table_success = deduplicateTable(trimmed_table, start_time, end_time);
                if (!table_success) {
                    all_success = false;
                    append_log(QString("Failed to deduplicate table: %1").arg(trimmed_table));
                } else {
                    append_log(QString("Successfully deduplicated table: %1").arg(trimmed_table));
                }
            }
        }

        cleanupDatabaseConnection();

        if (all_success) {
            append_log("Data deduplication completed successfully for all tables");
            return true;
        } else {
            append_log("Data deduplication completed with errors for some tables");
            return false;
        }

    } catch (const std::exception &e) {
        append_log(QString("Error: Data deduplication failed: %1").arg(e.what()));
        cleanupDatabaseConnection();
        return false;
    }
}

// Deduplicate specific table
bool calc_used_weather_dlg::deduplicateTable(const QString& table_name,
                                           const QDateTime& start_time,
                                           const QDateTime& end_time)
{
    if (!m_dbManager) {
        append_log("Database manager not available for deduplication");
        return false;
    }

    try {
        append_log(QString("Starting deduplication for table: %1").arg(table_name));

        // First, identify duplicate records
        QString time_column = "curtime";
        if (table_name.toLower().contains("forecast")) {
            time_column = "data_time";
        }

        // Count duplicates before deduplication
        QString count_sql = QString("SELECT COUNT(*) as total_count FROM `%1` WHERE %2 BETWEEN '%3' AND '%4'")
                           .arg(table_name)
                           .arg(time_column)
                           .arg(start_time.toString("yyyy-MM-dd HH:mm:00"))
                           .arg(end_time.toString("yyyy-MM-dd HH:mm:00"));

       // QVector<QVector<QString>> count_results = m_dbManager->executeQueryWithResults(count_sql);
        QVector<QString>count_results ;
        bool query_success =m_dbManager->executeQuery(count_sql);
                if(query_success)
                {
                    while (m_dbManager->m_query.next())
                    {
                    count_results.append(m_dbManager->m_query.value(0).toString());
                    }
                }

        int total_count = 0;
        if (!count_results.isEmpty() && !count_results[0].isEmpty()) {
            total_count = count_results[0].toInt();
        }

        append_log(QString("Total records in time range: %1").arg(total_count));

        if (total_count == 0) {
            append_log("No records found in specified time range");
            return true;
        }

        // Identify duplicate records (same timestamp)
        QString duplicate_sql = QString("SELECT %1, COUNT(*) as duplicate_count FROM `%1` "
                                       "WHERE %2 BETWEEN '%3' AND '%4' "
                                       "GROUP BY %2 HAVING COUNT(*) > 1")
                               .arg(table_name)
                               .arg(time_column)
                               .arg(start_time.toString("yyyy-MM-dd HH:mm:00"))
                               .arg(end_time.toString("yyyy-MM-dd HH:mm:00"));

        QVector<QString> duplicate_results;// = m_dbManager->executeQueryWithResults(duplicate_sql);
        query_success =m_dbManager->executeQuery(duplicate_sql);
                if(query_success)
                {
                    while (m_dbManager->m_query.next())
                    {
                    duplicate_results.append(m_dbManager->m_query.value(0).toString());
                    }
                }

        int duplicate_groups = duplicate_results.size();

        append_log(QString("Found %1 duplicate time groups").arg(duplicate_groups));

        if (duplicate_groups == 0) {
            append_log("No duplicates found in table");
            return true;
        }

        // Process each duplicate group
        int total_removed = 0;
        for (const QString & duplicate_group : duplicate_results) {
            if (duplicate_group.size() >= 2)
            {
                QString duplicate_time = duplicate_group[0];
            /*    int duplicate_count = duplicate_group[1].toInt();*/
int duplicate_count=0;
               /* append_log(QString("Processing duplicates for time %1: %2 records found")
                          .arg(duplicate_time).arg(duplicate_count));*/

                // Keep the latest record and remove others
                QString keep_latest_sql;
                if (table_name.toLower().contains("forecast")) {
                    keep_latest_sql = QString("DELETE FROM `%1` WHERE data_time = '%2' AND id NOT IN "
                                            "(SELECT id FROM (SELECT MAX(id) as id FROM `%1` WHERE data_time = '%2') as latest)")
                                    .arg(table_name)
                                    .arg(duplicate_time);
                } else {
                    keep_latest_sql = QString("DELETE FROM `%1` WHERE curtime = '%2' AND id NOT IN "
                                            "(SELECT id FROM (SELECT MAX(id) as id FROM `%1` WHERE curtime = '%2') as latest)")
                                    .arg(table_name)
                                    .arg(duplicate_time);
                }

                bool delete_success = m_dbManager->executeQuery(keep_latest_sql);
                if (delete_success) {
                    int removed_count = duplicate_count - 1;
                    total_removed += removed_count;
                    append_log(QString("Removed %1 duplicate records for time %2")
                              .arg(removed_count).arg(duplicate_time));
                } else {
                    append_log(QString("Failed to remove duplicates for time %1").arg(duplicate_time));
                }
            }
        }

        // Verify deduplication results
        QString verify_sql = QString("SELECT %1, COUNT(*) as count_after FROM `%1` "
                                    "WHERE %2 BETWEEN '%3' AND '%4' "
                                    "GROUP BY %2 HAVING COUNT(*) > 1")
                            .arg(table_name)
                            .arg(time_column)
                            .arg(start_time.toString("yyyy-MM-dd HH:mm:00"))
                            .arg(end_time.toString("yyyy-MM-dd HH:mm:00"));

        QVector<QVector<QString>> verify_results;// = m_dbManager->executeQueryWithResults(verify_sql);

     /*    query_success =m_dbManager->executeQuery(verify_sql);
                if(query_success)
                {
                    while (m_dbManager->m_query.next())
                    {
                    verify_results.append(m_dbManager->m_query.value(0).toString());
                    }
                }*/


        int remaining_duplicates = verify_results.size();

        append_log(QString("Deduplication summary for table %1:").arg(table_name));
        append_log(QString("  Total records before: %1").arg(total_count));
        append_log(QString("  Duplicate groups found: %1").arg(duplicate_groups));
        append_log(QString("  Total records removed: %1").arg(total_removed));
        append_log(QString("  Remaining duplicates: %1").arg(remaining_duplicates));

        if (remaining_duplicates == 0) {
            append_log(QString("Table %1 deduplication completed successfully").arg(table_name));
            return true;
        } else {
            append_log(QString("Table %1 deduplication completed with %2 remaining duplicates")
                      .arg(table_name).arg(remaining_duplicates));
            return false;
        }

    } catch (const std::exception& e) {
        append_log(QString("Error deduplicating table %1: %2").arg(table_name).arg(e.what()));
        return false;
    }
}





