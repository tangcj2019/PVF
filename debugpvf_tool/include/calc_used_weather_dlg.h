#ifndef CALC_USED_WEATHER_DLG_H
#define CALC_USED_WEATHER_DLG_H

#include <QDialog>
#include <QVector>
#include <QString>
#include <memory>

#include "db_mysql_mng.h"
#include "physical_model_generator.h"

namespace Ui {
class calc_used_weather_dlg;
}

class IrradianceCalculator;
class Logger;

class calc_used_weather_dlg : public QDialog
{
    Q_OBJECT

public:
    explicit calc_used_weather_dlg(QWidget *parent = nullptr);
    ~calc_used_weather_dlg();

    // Database management
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager);
    void updateDatabaseConfig(const db_config &newConfig);
    db_config getCurrentDatabaseConfig() const;
    void validateDatabaseConfig(const db_config& config);
    void applyDatabaseConfig(const db_config& config);
    void connectToGlobalConfigSignals();

    // Database operations
    bool checkDatabaseConnection();
    bool initializeDatabaseConnection();
    void cleanupDatabaseConnection();
    QString getConnectionName() const;
    bool check_database_connection(db_mysql_mng::ConnectionType type);

    // Business operations
    bool performCalculation();
    bool performDataFillOperation();
    bool performDataDedupOperation();
    bool performCalculationWithIrradianceCalculator();
    bool performCalculationWithPhysicalModel(const QString& algorithmType);
    bool saveToForecastWeatherTable(const QVector<QString>& radiationData,
                                   const QVector<QString>& temperatureData,
                                   const QString& stationId);

    // Configuration management
    void save_config();
    void load_config();
    void auto_save_config();
    void update_member_variables();

    // Logging
    void append_log(const QString &message);
    void log_test_step(const QString& test_name, int total_steps, int current_step,
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name = "",
                      const QString& variable_value = "");

private slots:
    // UI event handlers
    void on_auto_run_clicked();
    void on_stop_auto_run_clicked();
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_calculate_btn_clicked();
    void on_fill_data_btn_clicked();
    void on_dedup_data_btn_clicked();

    // Calculation parameter handlers
    void on_calc_start_datetime_changed(const QDateTime &datetime);
    void on_calc_end_datetime_changed(const QDateTime &datetime);
    void on_calc_algorithm_changed(int index);
    void on_longitude_changed();
    void on_latitude_changed();
    void on_ground_reflectance_changed();
    void on_slope_angle_changed();
    void on_azimuth_angle_changed();
    void on_parameter1_changed();
    void on_parameter2_changed();
    void on_parameter3_changed();

    // Data operations handlers
    void on_data_start_datetime_changed(const QDateTime &datetime);
    void on_data_end_datetime_changed(const QDateTime &datetime);
    void on_weather_tables_changed();
    void on_radiation_base_changed();
    void on_radiation_algorithm_changed(int index);
    void on_temperature_base_changed();
    void on_temperature_algorithm_changed(int index);
    void on_data1_changed();
    void on_data2_changed();
    void on_data3_changed();

    // Database signal handlers
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type);
    void onAutoRunStatusChanged(bool running, const QString& moduleName);

    // Auto run handlers
    void on_auto_run_timeout();
    void execute_auto_run_tasks();

private:
    // UI setup
    void setup_ui();
    void setup_connections();
    void set_operations_enabled(bool enabled);
    void loadInitialDatabaseConfig();

    // Auto run control
    void start_auto_run();
    void stop_auto_run();

    // Business logic implementation
    bool executeCalculationAlgorithm();
    bool executeDataFillAlgorithm();
    bool executeDataDedupAlgorithm();
    bool performCalculationOperationWithDB();
    bool performDataFillOperationWithDB();
    bool performDataDedupOperationWithDB();

    // Data generation methods
    QVector<QString> generateUsedWeatherData();
    QVector<QString> generateWeatherFillData();
    QVector<QString> generatePreviousValueData();
    QVector<QString> generateConstantData(const QDateTime &start_time, const QDateTime &end_time,
                                         double base_value, double variation_factor);
    QVector<QString> generateRadiationFillData(const QDateTime& start_time, const QDateTime& end_time);
    QVector<QString> generateTemperatureFillData(const QDateTime& start_time, const QDateTime& end_time);
    QVector<QString> generatePreviousValueRadiationData(const QDateTime& start_time, const QDateTime& end_time);
    QVector<QString> generatePreviousValueTemperatureData(const QDateTime& start_time, const QDateTime& end_time);

    // Database operations
    bool saveUsedWeatherDataToDB(const QVector<QString>& data);
    bool deduplicateWeatherDataInDB();
    bool fillDataToTable(const QString& table_name,
                        const QVector<QString>& radiation_data,
                        const QVector<QString>& temperature_data,
                        const QDateTime& start_time,
                        const QDateTime& end_time);
    bool deduplicateTable(const QString& table_name,
                         const QDateTime& start_time,
                         const QDateTime& end_time);
    QVector<QString> queryHistoricalTemperatureData(const QDateTime &start_time);

    // Irradiance calculator
    void setupIrradianceCalculator(IrradianceCalculator& calculator);
    QDateTime generateForecastTime() const;
    QDateTime generateDataTime(int intervalIndex) const;

private:
    Ui::calc_used_weather_dlg *m_ui;
    physical_model_generator m_physical_model;
    std::shared_ptr<db_mysql_mng> m_dbManager;
    QTimer *m_autoRunTimer;
    bool m_autoRunning;
    QString m_moduleName;
    std::shared_ptr<Logger> m_logger;

    // Database configuration
    db_config m_currentDbConfig;

    // Auto run parameters
    QString m_auto_run_start_datetime;
    QString m_auto_run_end_datetime;

    // Calculation parameters
    QString m_calc_start_datetime;
    QString m_calc_end_datetime;
    QString m_calc_algorithm;
    QString m_longitude;
    QString m_latitude;
    QString m_ground_reflectance;
    QString m_slope_angle;
    QString m_azimuth_angle;
    QString m_parameter1;
    QString m_parameter2;
    QString m_parameter3;

    // Data table operations parameters
    QString m_data_start_datetime;
    QString m_data_end_datetime;
    QString m_weather_tables;
    QString m_radiation_base;
    QString m_radiation_algorithm;
    QString m_temperature_base;
    QString m_temperature_algorithm;
    QString m_data1;
    QString m_data2;
    QString m_data3;
};

#endif // CALC_USED_WEATHER_DLG_H
